#pragma once

// The one lock around LVGL (docs/architecture.md, Threads). The lvgl task holds it while it runs
// lv_task_handler; any other code takes it before touching subjects.

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

extern SemaphoreHandle_t lvgl_mutex;

template <typename F>
inline void lvgl_locked(F&& fn)
{
  xSemaphoreTake(lvgl_mutex, portMAX_DELAY);
  fn();
  xSemaphoreGive(lvgl_mutex);
}
