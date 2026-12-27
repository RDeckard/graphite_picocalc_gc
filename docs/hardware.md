# Hardware reference

The PicoCalc mainboard provides the display, keyboard, SD socket,
external RAM and power management. Check the installed Raspberry Pi
module before selecting a firmware image.

## Modules for the SD menu

| | Pico 1 | Pico 2 W |
|---|---|---|
| CMake board | `pico` | `pico2_w` |
| Processor | RP2040, two Cortex-M0+ cores | RP2350, two Cortex-M33 cores |
| Standard clock | 125 MHz | 150 MHz |
| SRAM | 264 KiB | 520 KiB |
| Onboard flash | 2 MiB | 4 MiB |
| Floating point | Software | Single-precision hardware |
| SD menu file | `BOOT2040.UF2` | `BOOT2350.UF2` |

For USB programming or serial logs, use the Pico module's **micro-USB**
port. The carrier board's USB-C connector provides charging. With UF2
Loader installed, use the [SD installation procedure](../docs-site/getting-started/build-and-flash.md#install-with-uf2-loader)
to preserve the resident loader and protect the internal volume.

## Pin assignments

These are GPIO numbers on the Pico. The linked implementation files
specify the mapping used in this tree.

| Device | GPIO | Source |
|---|---|---|
| LCD | SCK 10, MOSI 11, MISO 12, CS 13, DC 14, reset 15 | [lcdspi.h](../drivers/lcdspi/lcdspi.h) |
| Keyboard controller | I2C1 SDA 6, SCL 7, address `0x1F` | [i2ckbd.h](../drivers/i2ckbd/i2ckbd.h) |
| Standby wake input | 9 | [standby_io.cpp](../src/platform/standby_io.cpp) |
| PSRAM | SCK 21, MOSI 2, MISO 3, CS 20 | [CMakeLists.txt](../CMakeLists.txt) |
| SD card | SPI0 SCK 18, MOSI 19, MISO 16, CS 17, detect 22 | [sd_card.cpp](../src/platform/sd_card.cpp) |
| Audio PWM (unused) | Left 26, right 27 | [pwm_sound.h](../drivers/pwm_sound/pwm_sound.h) |

## Display

Graphite renders RGB565 on a 320 by 320 display. The
[display driver](../src/platform/display.cpp) expands pixels to the
three-byte RGB666 wire format and uses hardware SPI and DMA. The two
targets use different rendering buffers. See [Architecture](architecture.md#targets-and-memory).

## Keyboard and power

The STM32 scans the keyboard and controls both backlights.
[system.cpp](../src/platform/system.cpp) polls its battery register
and caches the result. The Pico's internal ADC temperature channel
reads the die temperature. Older STM32 firmware may lack the battery
register or coordinated shutdown. See
[Standby and power-off](../USAGE.md#standby-and-power-off).

## Memory and storage

The mainboard has 8 MiB of SPI-attached PSRAM for working memory.
Arrange transfers in contiguous blocks where practical. The SD path
uses [FatFs](../drivers/README.md) with a FAT32 card. Internal flash
holds preferences and a separate store for sessions started without
a card. See [Storage](../USAGE.md#storage).

## Schematic and datasheets

- [ClockworkPi mainboard v2.0 schematic](https://github.com/clockworkpi/PicoCalc/blob/master/clockwork_Mainboard_V2.0_Schematic.pdf)
- [ST7365P display controller](https://github.com/clockworkpi/PicoCalc/blob/master/ST7365P_SPEC_V1.0.pdf)
- [RP2040](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)
- [RP2350](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf)
