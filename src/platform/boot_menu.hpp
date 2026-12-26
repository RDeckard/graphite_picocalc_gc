#pragma once

namespace platform {

enum class BootMenuError { kNoLoader, kMissing, kInvalid, kRead, kSave, kController };

// Between frames, with the editor clean, display idle and keyboard bus free.
// Returns only on failure. The separate USB BOOTSEL action is unchanged.
BootMenuError reboot_sd_menu();

}  // namespace platform
