#include "platform/boot_menu.hpp"

#include "hardware/watchdog.h"
#include "pico/binary_info.h"

#include "platform/power.hpp"
#include "platform/sd_card.hpp"
#include "platform/standby.hpp"
#include "platform/storage.hpp"
#include "uf2loader/pc_bootmenu.h"

extern "C" {
#include "ff.h"
}

namespace platform {
namespace {

bool read_block(void* ctx, uint8_t* dest) {
    UINT bytes = 0;
    return f_read(static_cast<FIL*>(ctx), dest, 512, &bytes) == FR_OK && bytes == 512;
}

}  // namespace

MenuLanguage take_menu_language() {
    // tools/package_sd.py advertises this feature only for supporting builds.
    bi_decl_if_func_used(bi_program_feature("Graphite PCLANG1"));
    if (watchdog_hw->scratch[1] != 0x50434c31u) {
        return MenuLanguage::kNone;
    }
    const auto value = watchdog_hw->scratch[2];
    watchdog_hw->scratch[1] = 0;
    watchdog_hw->scratch[2] = 0;
    switch (value) {
        case 0x4c31656eu:
            return MenuLanguage::kEnglish;
        case 0x4c316672u:
            return MenuLanguage::kFrench;
        default:
            return MenuLanguage::kNone;
    }
}

BootMenuError reboot_sd_menu() {
    if (!pc_menu_mapped()) {
        return BootMenuError::kNoLoader;
    }
    if (!sd_storage().mounted() || !sd::card_present()) {
        return BootMenuError::kMissing;
    }
    FIL menu;
    const FRESULT opened = f_open(&menu, "/" PC_MENU_FILE, FA_READ);
    if (opened != FR_OK) {
        return opened == FR_NO_FILE ? BootMenuError::kMissing : BootMenuError::kRead;
    }
    const bool valid = pc_menu_valid(&menu, f_size(&menu), read_block);
    const bool failed = f_error(&menu) != 0;
    if (f_close(&menu) != FR_OK || failed || !sd::card_present()) {
        return BootMenuError::kRead;
    }
    if (!valid) {
        return BootMenuError::kInvalid;
    }

    // All other files are closed synchronously. As on shutdown, sample the
    // BIOS shortcuts and finish any pending preference write and readback.
    if (!power::flush() || !sd::card_present()) {
        return BootMenuError::kSave;
    }
    if (!standby::leave_shutdown()) {
        return BootMenuError::kController;
    }
    pc_menu_reboot();
}

}  // namespace platform
