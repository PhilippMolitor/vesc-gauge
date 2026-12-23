# Hard rules, long form

`AGENTS.md` lists every hard rule in short. A rule shortened there has its full text here, under the same number.

## 1. Never crash, never hang

A crash or a hang while riding takes away speed, warnings and lights at once. Both outrank feature work.

- Bytes from the UART, ESP-NOW, NVS and touch are hostile. Parsers read through a bounds-checked reader (`vesc::Reader` latches a failure instead of reading past the end) and return `false` on anything short or malformed.
- Every buffer has a fixed capacity. A frame or blob larger than the cap is dropped, never grown into.
- Every loop is bounded by its input or a constant. The decoder drops one byte per failed attempt, so it always makes progress.
- No heap allocation on the hot path (UART, UI publish, automations). `std::function` callbacks are set up once at start.
- Every wait has a timeout: VESC requests (100 ms), ESP-NOW send callbacks (10 ms), the LVGL lock is held only for subject writes.

## 2. Headless first

Logic that can be wrong without hardware belongs in a headless module: `lib/VESC`, `src/automations`, `src/settings` model and codec, `src/vehicle` input decoding.
Headless code lives in `src/logic/`, which `unit-tests` compiles without the rest of `src/`. A headless module includes only the C++ standard library and other headless modules. Time comes in as an argument or a clock function, bytes through `Stream` (mocked by `TestStream` in tests).
The `unit-tests` environment builds them natively; if a module needs an Arduino header to compile, it is not headless.

## 3. Only the LVGL task touches LVGL objects

LVGL is not thread-safe. The `lvgl` task holds `lvgl_mutex` while it runs `lv_task_handler`.
Code on the main loop writes subjects inside `lvgl_locked`, keeps the critical section to the writes themselves, and never builds or deletes objects.
UI event handlers run on the `lvgl` task with the lock held: they must not take the lock again and must not block (no ESP-NOW send, no flash write). They record intent and return.

## 4. Generated code is never edited by hand

`src/ui/**/*_gen.c`, `*_gen.h`, `ui_gen.*`, `file_list_gen.cmake` and `component_lib_list_gen.cmake` are output of `lvglpro generate`. A hand edit is lost at the next generation.
Custom C code for the UI goes in `ui.c` or in `src/ui_bindings/`.

## 5. Persisted data is versioned

The settings blob carries a version. A layout change bumps it, adds a migration from the previous version, a test that decodes a blob of the previous version, and a row in `docs/settings.md`, Version history.
