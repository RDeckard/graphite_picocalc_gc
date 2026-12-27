# Hardware

This fork targets two Raspberry Pi modules on the ClockworkPi PicoCalc
mainboard. Check the marking on the module before choosing a UF2.

| | Pico 1 | Pico 2 W |
|---|---|---|
| Chip | RP2040 | RP2350 |
| CPU | Two Cortex-M0+ cores at 125 MHz | Two Cortex-M33 cores at 150 MHz |
| SRAM | 264 KiB | 520 KiB |
| Flash | 2 MiB | 4 MiB |
| SD package directory | `pico1-apps/` | `pico2-apps/` |

The mainboard provides a 320 by 320 display, a keyboard controlled by
an STM32, 8 MiB of external RAM, a full-size SD card slot and USB-C
charging. For direct USB programming use the **micro-USB port on the
Pico module**. If UF2 Loader is installed, use the
[SD package](../getting-started/build-and-flash.md#install-with-uf2-loader)
to preserve the resident loader and protect internal data.

Settings live in flash. The SD card present at startup determines where
Graphite saves files. See [Persistence](../guide/02-variables-and-storage.md#persistence)
and the [hardware reference](https://github.com/RDeckard/graphite_picocalc_gc/blob/main/docs/hardware.md)
for pin assignments.
