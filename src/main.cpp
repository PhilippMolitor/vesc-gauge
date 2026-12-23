#include "board_config.h"

#include <esp_heap_caps.h>
#include <esp_log.h>

#include <Arduino.h>
#include <Wire.h>

#include <ReactESP.h>
#include <freertos/idf_additions.h>

#include "ui/ui.h"

#include "drivers/display/display.h"
#include "drivers/tca9554pwr/tca9554.h"
#include "logic/utils/boot_windows.h"
#include "utils/macros.h"
#include "settings_store/store.h"
#include "telemetry/telemetry.h"
#include "ui_bindings/lvgl_lock.h"
#include "ui_bindings/profile_bindings.h"
#include "ui_bindings/settings_bindings.h"
#include "ui_bindings/ui_bindings.h"
#include "vehicle/vehicle.h"
#include "wled_esp_now/wled_esp_now.h"
#include "wled_esp_now/wled_service.h"

using namespace reactesp;

static const char* LOG_TAG = "main";
static constexpr uint32_t I2C_CLOCK_HZ = 400000;

// handles
static EventLoop runtime;
static Vehicle vehicle_io(Wire, PCF8575_ADDRESS);
SemaphoreHandle_t lvgl_mutex;

// The LVGL task (docs/architecture.md, Threads; docs/rendering.md, LVGL task).
// Its stack lives in internal RAM: every call and local of the renderer goes through it, and a
// PSRAM stack makes each of them a trip through the data cache.
static constexpr uint32_t LVGL_TASK_STACK_BYTES = 32 * 1024;
// Core 1, with the RGB panel's bounce-buffer interrupt. On core 0 the flush's copy into PSRAM ran at the
// same time as that interrupt's reads from PSRAM, the bounce buffers ran dry and the screen flickered
// on every update, even with twice the bounce buffer (docs/rendering.md, LVGL task).
static constexpr BaseType_t LVGL_TASK_CORE = 1;
static constexpr uint32_t LVGL_TASK_DELAY_MIN_MS = 1;
static constexpr uint32_t LVGL_TASK_DELAY_MAX_MS = 10; // touch is read on LVGL's timers; keep it responsive
static TaskHandle_t lvgl_task = NULL;
static bool lvgl_task_stack_internal = false;

static void lvgl_task_run(void*)
{
  for (;;) {
    uint32_t next_ms = LVGL_TASK_DELAY_MAX_MS;
    lvgl_locked([&] { next_ms = lv_timer_handler(); });
    // Sleep until LVGL's next timer is due instead of polling at a fixed rate.
    if (next_ms < LVGL_TASK_DELAY_MIN_MS)
      next_ms = LVGL_TASK_DELAY_MIN_MS;
    if (next_ms > LVGL_TASK_DELAY_MAX_MS)
      next_ms = LVGL_TASK_DELAY_MAX_MS;
    vTaskDelay(pdMS_TO_TICKS(next_ms));
  }
}

static void lvgl_task_start()
{
  lvgl_task_stack_internal = xTaskCreatePinnedToCoreWithCaps(
                                 lvgl_task_run, "lvgl", LVGL_TASK_STACK_BYTES, NULL, 5, &lvgl_task, LVGL_TASK_CORE,
                                 MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)
      == pdPASS;
  if (lvgl_task_stack_internal)
    return;

  // Short of internal RAM: a PSRAM stack draws slower but draws.
  ESP_LOGE(LOG_TAG, "no internal RAM for the lvgl stack, using PSRAM");
  if (xTaskCreatePinnedToCoreWithCaps(
          lvgl_task_run, "lvgl", LVGL_TASK_STACK_BYTES, NULL, 5, &lvgl_task, LVGL_TASK_CORE,
          MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT)
      != pdPASS) {
    lvgl_task = NULL;
    ESP_LOGE(LOG_TAG, "lvgl task not started, the screen stays still");
  }
}

// The boot screen is on the panel before the other screens exist (docs/architecture.md, Boot). Until they are
// filled and bound, nothing may write to them or read the settings back from them.
static bool ui_ready = false;
static uint32_t boot_screen_ms = 0;

// tasks

// Fills one screen per call, then hooks up the firmware's side of the UI.
void task_ui_build()
{
  if (ui_ready || !boot::mayWork(millis() - boot_screen_ms))
    return;

  const uint32_t started = millis();
  bool more = false;
  lvgl_locked([&] { more = ui_build_next(); });
  if (!more) {
    ui_bindings_begin();
    settings_bindings_begin();
    profile_bindings_begin();
    ui_ready = true;
  }
  ESP_LOGI(LOG_TAG, "ui build step at %u ms took %u ms%s", (unsigned)started, (unsigned)(millis() - started),
      ui_ready ? ", ui ready" : "");
}

void task_vesc_io()
{
  telemetry_tick();
}

void task_ui_publish()
{
  if (!ui_ready)
    return;
  ui_bindings_publish(telemetry_get());
}

void task_automations()
{
  wled_service_automations_tick();
}

void task_wled()
{
  wled_service_send_tick();
}

void task_settings()
{
  if (!ui_ready)
    return;
  settings_bindings_poll();
  profile_bindings_poll();
  settings_tick();
}

void task_vehicle()
{
  static bool initialized = false;
  static vehicle::BrakeDetector brake;

  if (!initialized) {
    vehicle_io.onChange([](const vehicle::Lights& lights, const vehicle::Events& events) {
      const auto turn = lights.turnSignal();
      const int turn_subject = turn == vehicle::TurnSignal::LEFT ? -1
          : turn == vehicle::TurnSignal::RIGHT                  ? 1
          : turn == vehicle::TurnSignal::HAZARD                 ? 2
                                                                : 0;
      if (events.lightsChanged)
        ESP_LOGI(LOG_TAG, "lights %s", lights.lightsOn() ? "on" : "off");
      if (events.turnSignalChanged)
        ESP_LOGI(LOG_TAG, "turn signal %d", turn_subject);
      if (events.profileUp || events.profileDown)
        ESP_LOGI(LOG_TAG, "profile %s pressed", events.profileUp ? "up" : "down");

      lvgl_locked([&] {
        lv_subject_set_int(&periph_lights_enabled, lights.lightsOn() ? 1 : 0);
        lv_subject_set_int(&periph_headlight, lights.outputs().headlight ? 1 : 0);
        lv_subject_set_int(&periph_taillight, lights.outputs().taillight ? 1 : 0);
        lv_subject_set_int(&periph_breaklight, lights.braking() ? 1 : 0);
        lv_subject_set_int(&periph_turnsignal, turn_subject);
      });
    });
    initialized = true;
  }

  const auto& t = telemetry_get();
  const bool braking = brake.update(t.values().currentMotor, t.link() == vesc::Link::OK);
  vehicle_io.update(braking, millis());
}

void task_debug_perfmon()
{
  ESP_LOGD(LOG_TAG, "heap: %.1fkB free of %.1fkB",
      ESP.getFreeHeap() / 1024.0,
      ESP.getHeapSize() / 1024.0);
  ESP_LOGD(LOG_TAG, "psram: %.1fkB free of %.1fkB",
      ESP.getFreePsram() / 1024.0,
      ESP.getPsramSize() / 1024.0);
  ESP_LOGD(LOG_TAG, "internal: %.1fkB free, largest block %.1fkB, lowest free %.1fkB",
      heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024.0,
      heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL) / 1024.0,
      heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024.0);

  // Rendering budget (docs/rendering.md, Measuring)
  lv_mem_monitor_t mem {};
  lvgl_locked([&] { lv_mem_monitor(&mem); });
  const auto disp = display_get_stats();
  ESP_LOGD(LOG_TAG, "lvgl: pool %u%% used, peak %.1fkB of %.1fkB, frag %u%%; draw buf %u lines in %s; stack %s, %u bytes never used",
      mem.used_pct, mem.max_used / 1024.0, mem.total_size / 1024.0, mem.frag_pct,
      disp.draw_buf_lines, disp.draw_buf_internal ? "internal" : "PSRAM",
      lvgl_task_stack_internal ? "internal" : "PSRAM",
      lvgl_task ? (unsigned)uxTaskGetStackHighWaterMark(lvgl_task) : 0u);

  const auto stats = telemetry_stats();
  ESP_LOGD(LOG_TAG, "vesc: link %s, tx %u rx %u matched %u timeouts %u crc %u framing %u refused %u unsolicited %u",
      vesc::linkName(telemetry_get().link()), stats.framesSent, stats.framesReceived, stats.repliesMatched,
      stats.timeouts, stats.crcErrors, stats.framingErrors, stats.refused, stats.unsolicited);
}

void setup()
{
  // USB UART
  Serial.begin(115200);

  // VESC UART
  Serial1.setPins(PIN_SERIAL_RX, PIN_SERIAL_TX);
  Serial1.begin(115200);
  telemetry_begin(Serial1);

  // I2C bus
  // 400 kHz: every part on the bus supports it, and the touch read in the LVGL task takes half as long
  Wire.begin(SDA, SCL, I2C_CLOCK_HZ);

  // ADC
  analogReadResolution(ANALOG_READ_RESOLUTION);

  // IO expander
  tca9554pwr_init(0x00);
  // turn off buzzer
  tca9554pwr_write(PIN_TCA9554PWR_BUZZER, LOW);

  // important: this must be done before initializing the display,
  // otherwise the microcontroller will crash.
  wled_esp_now_init();

  vehicle_io.begin(millis());

  display_init();
  ui_init(NULL);
  lv_screen_load(boot_red_create());

  // The boot screen draws from here on; everything after this runs behind it.
  lvgl_mutex = xSemaphoreCreateMutex();
  boot_screen_ms = millis();
  lvgl_task_start();
  ESP_LOGI(LOG_TAG, "boot screen up at %u ms", (unsigned)boot_screen_ms);

  // settings, and the modules that read them
  settings_begin();
  settings_on_change([](const settings::Settings& s) {
    telemetry_set_can_id(s.vesc_can_id);
    wled_service_apply(s);
    dash::Scales scales;
    scales.speedKmh = s.speed_scale_kmh;
    scales.powerW = s.power_scale_w;
    scales.regenW = s.regen_scale_w;
    scales.motorWarnC = s.motor_warn_c;
    scales.motorMaxC = s.motor_max_c;
    scales.fetWarnC = s.fet_warn_c;
    scales.fetMaxC = s.fet_max_c;
    ui_bindings_set_scales(scales);
  });

  // tasks
  runtime.onTick(task_ui_build);
  runtime.onTick(task_vesc_io);
  runtime.onTick(task_wled);
  runtime.onRepeat(Hz(30), task_ui_publish);
  runtime.onRepeat(Hz(4), task_automations);
  runtime.onRepeat(Hz(10), task_settings);
  runtime.onRepeat(Hz(60), task_vehicle);

  // debugging
  runtime.onRepeat(Hz(0.1), task_debug_perfmon);
}

void loop()
{
  runtime.tick();
}
