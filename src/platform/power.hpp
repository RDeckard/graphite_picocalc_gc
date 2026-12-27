#pragma once

#include <cstdint>

namespace platform {

// Standby is only entered by the main loop, between application calls.
namespace power {

// BIOS register granularity. Zero is reserved for LCD blanking.
constexpr uint8_t kLcdStep = 16;
constexpr uint8_t kLcdMax = 240;
constexpr uint8_t kKbdStep = 32;
constexpr uint8_t kKbdMax = 224;

struct Settings {
    uint8_t lcd_level = kLcdStep;  // Until a visible preference is loaded.
    uint8_t kbd_level = 0;         // Session only, including ordinary wake.
    uint16_t apd_minutes = 5;      // Standby timeout, 0 = never.
};

Settings& settings();
void reset_keyboard_light();
void light_display();
void request_apply(const Settings& previous);
void request_refresh();

// Use the idle keyboard bus between frames. True asks the settings
// screen to refresh its values after a shortcut handled by the BIOS.
bool tick();
void note_activity();
bool standby_due();
// A wake can mean either resume or shutdown. Check before restoring the lights.
void suspend(void (*before_resume)());

// Internal flash stores LCD and idle timeout. Key lighting is session-only.
// Flush on explicit exits, even before the normal settling interval.
// A failed mode write can be retried on standby, shutdown or reboot.
void retry_on_exit(bool (*retry)());
bool flush();
bool load();

}  // namespace power

}  // namespace platform
