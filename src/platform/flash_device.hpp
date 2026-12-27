#pragma once

#include <cstdint>

namespace platform::flash::device {

// Application-relative offsets, also advertised in the SD image's PCVOL1 page.
#if PICOCALC_PICO2
constexpr uint32_t kBegin = 0x128000;
constexpr uint32_t kEnd = 0x3fe000;
#else
constexpr uint32_t kBegin = 0x100000;
constexpr uint32_t kEnd = 0x1fc000;
#endif
constexpr uint32_t kPage = 256;
constexpr uint32_t kSector = 4096;

// Registered when a display service starts on the second core.
void set_display_guard(void (*guard)(bool));
bool check_layout();
const uint8_t* mapped(uint32_t offset);
// A null page requests a sector erase.
bool change(uint32_t offset, const void* page);

}  // namespace platform::flash::device
