#include "platform/power.hpp"

#include <cstdint>
#include <cstring>

#include "platform/flash_store.hpp"
#include "platform/keyboard.hpp"
#include "platform/standby.hpp"
#include "platform/system.hpp"

namespace platform::power {

namespace {

constexpr auto kPower = flash::Preference::kPower;
constexpr char kMagic[4] = {'P', 'C', 'S', '1'};

struct Image {
    char magic[4];
    uint8_t lcd_level;
    uint8_t reserved;  // Former keyboard level. Read as padding, always write zero.
    uint16_t apd_minutes;
};
static_assert(sizeof(Image) == 8);

Settings g_settings;
Settings g_saved;
uint32_t g_last_activity_ms = 0;
uint32_t g_changed_ms = 0;
uint32_t g_sampled_ms = 0;
uint32_t g_last_write_ms = 0;
bool g_loaded = false;
bool g_refresh = false;
bool g_visible = false;
bool g_save_failed = false;
bool (*g_retry)() = nullptr;

bool finish_saves() {
    if (g_retry && g_retry()) {
        g_retry = nullptr;
    }
    return !g_retry;
}

// Only touch the register that changed. Reapplying both would cancel a
// brightness shortcut handled locally by the BIOS on the other light.
constexpr uint8_t kLcd = 1;
constexpr uint8_t kKeyboard = 2;
uint8_t g_pending = 0;
uint8_t g_last_light = kLcd;
constexpr uint32_t kWriteSpacingMs = 250;
constexpr uint32_t kSampleMs = 2'000;
constexpr uint32_t kSettleMs = 800;
constexpr uint32_t kRetryMs = 5'000;

bool changed() {
    // A failed readback leaves the actual flash contents unknown, even
    // when the next edit returns to the last verified setting.
    return g_save_failed || g_settings.lcd_level != g_saved.lcd_level ||
           g_settings.apd_minutes != g_saved.apd_minutes;
}

bool store() {
    if (!changed()) {
        return true;
    }
    if (!g_loaded || !flash::ready()) {
        return false;
    }
    Image img{};
    std::memcpy(img.magic, kMagic, sizeof(kMagic));
    img.lcd_level = g_settings.lcd_level;
    img.apd_minutes = g_settings.apd_minutes;
    Image check{};
    if (!flash::set(kPower, &img, sizeof(img)) ||
        flash::get(kPower, &check, sizeof(check)) != static_cast<int>(sizeof(check)) ||
        std::memcmp(&img, &check, sizeof(img)) != 0) {
        g_changed_ms = uptime_ms();
        g_save_failed = true;
        return false;
    }
    g_saved = g_settings;
    g_save_failed = false;
    return true;
}

// The BIOS consumes Alt+, and Alt+. without reporting either punctuation
// key. Never let a bus error, a dark LCD or an older sample override a
// pending edit or the last visible level.
void observe_lcd(int lcd) {
    if (!(g_pending & kLcd) && lcd >= kLcdStep && lcd <= kLcdMax && lcd % kLcdStep == 0 &&
        lcd != g_settings.lcd_level) {
        g_visible = true;
        g_settings.lcd_level = static_cast<uint8_t>(lcd);
        g_changed_ms = uptime_ms();
    }
}

void before_standby(standby::Lights& resume) {
    observe_lcd(resume.lcd);
    if (!(g_pending & kKeyboard)) {
        g_settings.kbd_level = resume.keyboard;
    }
    // If the display has never lit, recover at the controller minimum.
    if (!resume.lcd && !g_visible && !(g_pending & kLcd)) {
        g_settings.lcd_level = kLcdStep;
    }
    resume = {g_settings.lcd_level, g_settings.kbd_level};
    // Both levels need restoring. A shutdown flush while dark must not
    // sample the controller's clamped minimum as the user's brightness.
    g_pending |= kLcd | kKeyboard;
    store();
    finish_saves();
}

void apply(uint8_t light) {
    const bool screen = light == kLcd;
    const auto level = screen ? g_settings.lcd_level : g_settings.kbd_level;
    if ((screen ? stm32_lcd(level) : stm32_value(0x8a, level)) == level) {
        g_pending &= ~light;
        g_visible = g_visible || screen;
    }
    g_last_light = light;
    g_last_write_ms = uptime_ms();
}

}  // namespace

Settings& settings() {
    return g_settings;
}

void reset_keyboard_light() {
    // The STM32 can remain powered through a Pico-only reset. Do this
    // before display initialization. Retry lost replies in tick().
    g_settings.kbd_level = 0;
    g_pending |= kKeyboard;
    apply(kKeyboard);
}

void light_display() {
    g_pending |= kLcd;
    apply(kLcd);
    g_sampled_ms = uptime_ms();
}

void request_apply(const Settings& previous) {
    if (previous.lcd_level != g_settings.lcd_level) {
        g_pending |= kLcd;
    }
    if (previous.kbd_level != g_settings.kbd_level) {
        g_pending |= kKeyboard;
    }
    if (previous.lcd_level != g_settings.lcd_level ||
        previous.apd_minutes != g_settings.apd_minutes) {
        g_changed_ms = uptime_ms();
    }
}

void request_refresh() {
    g_refresh = true;
}

void retry_on_exit(bool (*retry)()) {
    g_retry = retry;
}

bool flush() {
    if (!(g_pending & kLcd) && keyboard().bus_idle()) {
        observe_lcd(stm32_value(0x05));
    }
    const bool saved = store();
    return finish_saves() && saved;
}

void note_activity() {
    g_last_activity_ms = uptime_ms();
}

bool standby_due() {
    if (!keyboard().bus_idle()) {
        return false;
    }
    if (keyboard().power_requested()) {
        return true;
    }
    return keyboard().fifo_empty() && g_settings.apd_minutes > 0 &&
           uptime_ms() - g_last_activity_ms >= g_settings.apd_minutes * 60'000U;
}

void suspend(void (*before_resume)()) {
    standby::Lights resume{};
    const bool restored = standby::run(resume, before_standby, before_resume);
    // If the initial read failed, nothing was darkened. Leave the queue
    // alone. A lost restoration reply instead needs a paced retry.
    if (resume.lcd) {
        g_pending = restored ? 0 : kLcd | kKeyboard;
    }
    keyboard().reset_after_standby();
    note_activity();
    g_last_write_ms = g_sampled_ms = g_last_activity_ms;
}

bool tick() {
    const uint32_t now = uptime_ms();
    if (g_last_activity_ms == 0) {
        g_last_activity_ms = now;
    }
    if (!keyboard().bus_idle()) {
        return false;
    }
    if (g_pending && now - g_last_write_ms >= kWriteSpacingMs) {
        // One absent register must not starve the other.
        const bool both = g_pending == (kKeyboard | kLcd);
        apply(both ? (g_last_light == kKeyboard ? kLcd : kKeyboard) : g_pending);
    }

    const Settings previous = g_settings;
    if (!(g_pending & kLcd) && (g_refresh || now - g_sampled_ms >= kSampleMs)) {
        // An Alt release requests both lights. The slow LCD poll also
        // covers missed releases and input consumed by a Python script.
        observe_lcd(stm32_value(0x05));
        if (g_refresh && !(g_pending & kKeyboard)) {
            const int kbd = stm32_value(0x0a);
            if (kbd >= 0) {
                g_settings.kbd_level = static_cast<uint8_t>(kbd);
            }
        }
        g_refresh = false;
        g_sampled_ms = uptime_ms();
    }
    if (changed() && flash::ready() && g_loaded &&
        uptime_ms() - g_changed_ms >= (g_save_failed ? kRetryMs : kSettleMs)) {
        store();
    }
    return previous.lcd_level != g_settings.lcd_level || previous.kbd_level != g_settings.kbd_level;
}

bool load() {
    g_loaded = false;
    Image img{};
    const int n = flash::get(kPower, &img, sizeof(img));
    if (n != 0) {
        if (n != sizeof(img) || std::memcmp(img.magic, kMagic, sizeof(kMagic)) != 0 ||
            img.lcd_level < kLcdStep || img.lcd_level > kLcdMax || img.lcd_level % kLcdStep) {
            return false;
        }
        g_settings.lcd_level = img.lcd_level;
        g_settings.apd_minutes = img.apd_minutes;
        g_pending |= kLcd;
    }
    g_saved = g_settings;
    g_save_failed = false;
    g_loaded = true;
    return true;
}

}  // namespace platform::power
