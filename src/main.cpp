#include "settings.h"

#include <esp_log.h>

#include <Arduino.h>
#include <Wire.h>

#include <ReactESP.h>
#include <freertos/idf_additions.h>

#include "ui.h"

#include "drivers/display/display.h"
#include "drivers/tca9554pwr/tca9554.h"
#include "utils/fifo.h"
#include "utils/macros.h"
#include "utils/wmavg.h"
#include "telemetry/telemetry.h"
#include "vehicle/vehicle.h"
#include "wled_esp_now/wled_esp_now.h"

using namespace reactesp;

static const char* LOG_TAG = "main";

// handles
static EventLoop runtime;
static Vehicle vehicle_io(PCF8575_ADDRESS, Wire);
static SemaphoreHandle_t lvgl_mutex;

template <typename F>
static inline void lvgl_locked(F&& fn)
{
  xSemaphoreTake(lvgl_mutex, portMAX_DELAY);
  fn();
  xSemaphoreGive(lvgl_mutex);
}

// service state
static FastFIFO<wled_wizmote_cmd, 16> state_wled_cmd;

// ui state
static WeightedMovingAverage<1000, 100> speed;

// ui event hooks
void ui_cb_wled_switch(lv_event_t* e)
{
  state_wled_cmd.enqueue(
      lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED)
          ? wled_wizmote_cmd::POWER_ON
          : wled_wizmote_cmd::POWER_OFF);
}

void ui_cb_wled_channel(lv_event_t* e)
{
  auto value = lv_dropdown_get_selected(lv_event_get_target_obj(e));
  wled_esp_now_channel_set(value);
}

void ui_cb_wled_brightness_set(lv_event_t* e)
{
  auto obj = lv_event_get_target_obj(e);
  auto value = lv_slider_get_value(obj);
  auto min = lv_slider_get_min_value(obj);
  auto max = lv_slider_get_max_value(obj);

  uint8_t offset = map(value, min, max, 0, WLED_ESP_NOW_COUNT_BRIGHTNESS - 1);
  state_wled_cmd.enqueue(static_cast<wled_wizmote_cmd>(wled_wizmote_cmd::BRIGHTNESS_1 + offset));
}

// tasks

void task_vesc_io()
{
  telemetry_tick();
}

void task_vesc_uidata()
{
  // Default scales until the settings module provides them (docs/settings.md).
  static constexpr float POWER_SCALE_W = 6000.0f;

  static float cache_speed = -1.0f;
  static int cache_power_watt = INT32_MIN;
  static int cache_soc = -1;
  static uint32_t cache_sequence = UINT32_MAX;

  const auto& t = telemetry_get();
  if (t.sequence() == cache_sequence)
    return;
  cache_sequence = t.sequence();

  const auto& d = t.derived();
  speed.update(d.speedAbsKmh);

  auto rounded = roundf(speed.filteredValue());
  int power_watt = static_cast<int>(roundf(d.batteryPowerW));
  int soc = static_cast<int>(roundf(d.batteryPercent));

  if (rounded == cache_speed && power_watt == cache_power_watt && soc == cache_soc)
    return;

  lvgl_locked([&] {
    if (rounded != cache_speed) {
      lv_subject_set_float(&speed_kmh, rounded);
      lv_subject_set_float(&speed_ms, roundf(rounded / 3.6f));
      lv_subject_set_float(&speed_mph, roundf(rounded * 0.621371f));
    }
    if (power_watt != cache_power_watt) {
      float pct = fabsf(d.batteryPowerW) / POWER_SCALE_W * 100.0f;
      lv_subject_set_int(&esc_power_watt, power_watt);
      lv_subject_set_int(&esc_power_percent, static_cast<int>(constrain(pct, 0.0f, 100.0f)));
      lv_subject_set_int(&esc_power_state, power_watt < 0 ? -1 : (pct < 40.0f ? 0 : (pct < 75.0f ? 1 : 2)));
    }
    if (soc != cache_soc) {
      lv_subject_set_int(&bat_soc_percent, soc);
      lv_subject_set_int(&bat_soc_state, soc < 20 ? 0 : (soc < 50 ? 1 : 2));
      lv_subject_set_float(&bat_voltage, t.values().voltageIn);
    }
  });

  cache_speed = rounded;
  cache_power_watt = power_watt;
  cache_soc = soc;
}

void task_wled()
{
  static bool initialized = false;

  if (!initialized) {
    // set esp-now mac address in UI
    uint8_t wled_mac[6];
    wled_esp_now_mac_get(wled_mac);
    char wled_mac_str[18];
    snprintf(wled_mac_str, sizeof(wled_mac_str), "%02X:%02X:%02X:%02X:%02X:%02X",
        wled_mac[0], wled_mac[1], wled_mac[2], wled_mac[3], wled_mac[4], wled_mac[5]);

    // TODO: update LVGL subject here

    initialized = true;
  }

  wled_wizmote_cmd cmd;
  if (state_wled_cmd.dequeue(&cmd))
    wled_esp_now_wizmote_cmd(static_cast<wled_wizmote_cmd>(cmd));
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
  Wire.begin(SDA, SCL);

  // ADC
  analogReadResolution(ANALOG_READ_RESOLUTION);

  // IO expander
  tca9554pwr_init(0x00);
  // turn off buzzer
  tca9554pwr_write(PIN_TCA9554PWR_BUZZER, LOW);

  // important: this must be done before initializing the display,
  // otherwise the microcontroller will crash.
  wled_esp_now_init();

  vehicle_io.begin();

  display_init();
  ui_init(NULL);
  lv_screen_load(boot_red_create());

  lvgl_mutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCoreWithCaps(
      [](void*) {
        for (;;) {
          lvgl_locked([] { lv_task_handler(); });
          vTaskDelay(pdMS_TO_TICKS(5));
        }
      },
      "lvgl", 65536, NULL, 5, NULL, 1,
      MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

  // tasks
  runtime.onTick(task_vesc_io);
  runtime.onRepeat(Hz(30), task_vesc_uidata);
  runtime.onRepeat(Hz(8), task_wled);
  runtime.onRepeat(Hz(60), task_vehicle);

  // debugging
  runtime.onRepeat(Hz(0.1), task_debug_perfmon);
}

void loop()
{
  runtime.tick();
}
