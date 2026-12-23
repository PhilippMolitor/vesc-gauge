#pragma once

// When the firmware may do slow work behind the boot screen (docs/architecture.md, Boot). Filling a screen holds the
// LVGL lock, so nothing moves meanwhile. The work therefore starts while the boot animation stands still anyway.

#include <cstdint>

namespace boot {

// The still parts of src/ui/screens/boot_red.xml, in ms since it was loaded. Keep both in step.
constexpr uint32_t BAR_SHOWN_MS = 700; // the red bar has faded in
constexpr uint32_t LOGO_STARTS_MS = 1000;
constexpr uint32_t LOGO_SHOWN_MS = 2500;
constexpr uint32_t LABEL_STARTS_MS = 3000;
constexpr uint32_t LABEL_SHOWN_MS = 3500; // from here only the small spinner turns

// True when a slow step may start. Always true from LABEL_SHOWN_MS on, so the work ends however long it takes.
constexpr bool mayWork(uint32_t elapsed_ms)
{
  return (elapsed_ms >= BAR_SHOWN_MS && elapsed_ms < LOGO_STARTS_MS)
      || (elapsed_ms >= LOGO_SHOWN_MS && elapsed_ms < LABEL_STARTS_MS)
      || elapsed_ms >= LABEL_SHOWN_MS;
}

} // namespace boot
