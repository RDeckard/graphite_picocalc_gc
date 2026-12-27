#include "platform/boot_menu.hpp"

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
