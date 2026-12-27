#include "platform/flash_device.hpp"

#include <cstring>

#include "hardware/flash.h"
#include "hardware/sync.h"
#if PICO_RP2350
#include "hardware/structs/qmi.h"
#endif

// Names supplied by the Pico SDK linker scripts for both targets.
extern uint8_t flash_base[] asm("__flash_binary_start");
extern uint8_t flash_limit[] asm("__flash_binary_end");

namespace platform::flash::device {

static_assert(kPage == FLASH_PAGE_SIZE && kSector == FLASH_SECTOR_SIZE);
static_assert(kEnd <= PICO_FLASH_SIZE_BYTES);
namespace {
uint32_t physical_base;
void (*display_guard)(bool);
}  // namespace

void set_display_guard(void (*guard)(bool)) {
    display_guard = guard;
}

const uint8_t* mapped(uint32_t offset) {
    return flash_base + offset;
}

bool check_layout() {
    // The boot menu appends one page to the program. Never reclaim that page.
    if (get_core_num() != 0 ||
        reinterpret_cast<uintptr_t>(flash_limit) > XIP_BASE + kBegin - kPage) {
        return false;
    }
#if PICO_RP2350
    // SDK erase/program use physical offsets. XIP reads are translated.
    const uint32_t map = qmi_hw->atrans[0];
    const uint32_t base = (map & QMI_ATRANS0_BASE_BITS) >> QMI_ATRANS0_BASE_LSB;
    const uint32_t size = (map & QMI_ATRANS0_SIZE_BITS) >> QMI_ATRANS0_SIZE_LSB;
    if ((base != 0 && base != 2) || size < kEnd / kSector ||
        kEnd + base * kSector > PICO_FLASH_SIZE_BYTES) {
        return false;
    }
    physical_base = base * kSector;
    return true;
#else
    const auto* info = reinterpret_cast<const volatile uint32_t*>(mapped(0x110));
    return info[0] != 0xe98cc638u || info[1] >= XIP_BASE + kEnd;
#endif
}

bool change(uint32_t offset, const void* page) {
    if (get_core_num() != 0 || offset < kBegin || offset >= kEnd ||
        offset % (page ? kPage : kSector) != 0) {
        return false;
    }
    // A caller may be writing data that itself lives in XIP.
    alignas(4) static uint8_t staging[kPage];
    if (page) {
        std::memcpy(staging, page, kPage);
    }
    if (display_guard) {
        display_guard(true);
    }
    const uint32_t irq = save_and_disable_interrupts();
    if (page) {
        flash_range_program(physical_base + offset, staging, kPage);
    } else {
        flash_range_erase(physical_base + offset, kSector);
    }
    restore_interrupts(irq);
    if (display_guard) {
        display_guard(false);
    }
    if (page) {
        return std::memcmp(mapped(offset), staging, kPage) == 0;
    }
    for (uint32_t i = 0; i < kSector; ++i) {
        if (mapped(offset)[i] != 0xff) {
            return false;
        }
    }
    return true;
}

}  // namespace platform::flash::device
