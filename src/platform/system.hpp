#pragma once

#include <cstdint>

namespace platform {

// One paced transaction with the keyboard controller. Only while the
// keyboard bus is idle. Bit 7 selects a write. Returns a raw word or -1.
int stm32_exchange(uint8_t reg, uint8_t value = 0);

// For registers whose low reply byte echoes the selected register.
inline int stm32_value(uint8_t reg, uint8_t arg = 0) {
    const int reply = stm32_exchange(reg, arg);
    return reply >= 0 && (reply & 0xff) == (reg & 0x7f) ? reply >> 8 : -1;
}

// Ask for a true blackout only after the exact capability reply. A legacy
// BIOS may clamp zero to 16. Never repeat a write after losing its reply.
inline int stm32_lcd(uint8_t level) {
    if (!level && stm32_value(0x29) == 0xb0) {
        return stm32_value(0xa9, 0) == 0 ? 0 : -1;
    }
    return stm32_value(0x85, level);
}

// Battery state from the STM32 south bridge.
struct BatteryInfo {
    int percent = -1;  // -1 if unavailable
    bool charging = false;
};

// Raw read. Blocks ~21 ms on the 10 kHz keyboard I2C bus — do not call
// per frame; use battery_status() / battery_poll() instead.
BatteryInfo read_battery_info();

// Cached battery state for UI. Never touches I2C — safe to call from
// render code every strip/frame. The cache is only as fresh as the
// last battery_poll().
BatteryInfo battery_status();

// Refresh the cache from the STM32 when due (every ~5 s on success,
// backed off on failure), and only while the keyboard poll state
// machine is idle (the bus is shared — see Keyboard::bus_idle).
// Call from the main loop only; a successful refresh blocks ~21 ms.
BatteryInfo battery_poll();

uint64_t uptime_us();
uint32_t uptime_ms();

// On-chip die temperature in degrees Celsius, from the RP2040/RP2350
// internal temperature sensor (ADC input 4 — no external pin). This is
// junction temperature, so it reads above ambient (self-heating, more so
// with the Pico 1 overclock + core-1 display service). Lazily initialises
// the ADC on first call. Returns NaN if the reading is unavailable.
float die_temp_c();

// Reboot into the USB bootloader (BOOTSEL) on hardware, or exit cleanly on
// the desktop host build.
void reboot_bootloader();

}  // namespace platform
