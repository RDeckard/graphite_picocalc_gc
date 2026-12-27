# Architecture

## Source map

Graphite shares its calculator code between firmware and a native
[host build](host-build.md). The firmware entry point is
[`src/main.cpp`](../src/main.cpp). Shared source lists live in
[`cmake/graphite-sources.cmake`](../cmake/graphite-sources.cmake).

| Directory under `src/` | Responsibility |
|---|---|
| `apps/` | Screens, commands and navigation |
| `ui/` | Screen stack, input widgets, status bar and softkeys |
| `math/` | Expressions, variables, lists, statistics, matrices and the CAS |
| `graph/` | Viewport, sampling, trace, analysis and graph state |
| `render/` | Typesetting and layout of mathematical expressions |
| `scripting/` | MicroPython runtime and the `calc` bindings |
| `gfx/` | Pixels, fonts, drawing primitives and the framebuffer pipeline |
| `platform/` | Display, keyboard, storage, power and other board interfaces |

The evaluator includes the C version of tinyexpr and Graphite's unified
compiler and virtual machine. For available functions see
[`catalog.cpp`](../src/math/catalog.cpp). The Python bindings convert
arguments on the C side of the interface. Preserve the separation from
the C++ implementations in `calc_api.cpp` so MicroPython exceptions do
not jump over live C++ objects.

## Layer rules

- Keep dependencies pointing from screens to services. For example,
  `math/` must stay independent of `apps/`, and `gfx/` of `ui/`.
- Use the platform interfaces from application code. Keep Pico SDK
  calls and hardware access out of screens and the calculator engine.
  The host supplies its own platform implementations.
- Treat vendored code in [drivers/](../drivers/README.md) as read-only
  by default. Put adaptations in wrappers and record unavoidable local
  patches as described in that directory.
- Pair public interfaces with implementation files and keep shared
  configuration in [src/config.hpp](../src/config.hpp).

## Targets and memory

Use [Build and flash](../docs-site/getting-started/build-and-flash.md)
for this fork's SD targets. CMake also accepts the upstream non-wireless
`pico2` board. Select the actual module when building a package.

| Setting | Pico 1 (`pico`) | Pico 2 W (`pico2_w`) |
|---|---|---|
| SRAM | 264 KiB | 520 KiB |
| `config::kUseFullFramebuffer` | `false` | `true` |
| RGB565 rendering | Two 320 by 8 strips, 10,240 bytes total | One 320 by 320 frame, 204,800 bytes |
| `config::kPythonHeapSize` | 40 KiB | 96 KiB |

The Python heap is a static SRAM array. The CAS expression pool uses
the shared [math scratch region](../src/math/scratch.hpp). Nodes and
temporary arrays share its capacity. Respect ownership when entering
another computation. Large lists and matrices can use SPI-attached
PSRAM. See the [hardware reference](hardware.md).

## Core synchronization

Core 0 handles input, screen transitions, calculations, drawing and file
operations. The application stack is 4 KiB. Core 1 runs the display
service on its own stack. Measure stack use when adding nested operations,
particularly at MicroPython binding entry. The firmware option
`-DPICOCALC_STACK_PROBE=ON` enables that diagnostic.

In [framebuffer.cpp](../src/gfx/framebuffer.cpp) core 0 sends a job pointer
through the multicore FIFO. Core 1 transfers pixels to the LCD by DMA and
acknowledges completion. The buffers must remain unchanged until the
corresponding acknowledgement. Before the service starts, pushes are
synchronous. The host also renders synchronously.

The FIFO protocol reserves a zero word for parking the display. Drain
outstanding jobs first. Keep the memory barriers and acknowledgements
paired when changing [standby handling](../src/platform/standby_io.cpp).
Keep USB logging and allocation off the display core.

## Storage

Graphite keeps language, power and MODE preferences in internal flash.
At startup it selects one store for user data. With a card present, use
SD. Without one, use the internal volume. A card error must surface to
the caller. Insertion and removal never migrate or redirect a session's
files. Screenshots and the return to UF2 Loader require mounted SD
storage even during an internal session.

The firmware stores these preferences as private attributes on the
root of its LittleFS volume. The first 4 KiB sector holds the
`GRAPHFS1` owner marker and the `MOUNTED1` completion marker. Unknown
contents prevent automatic formatting. See `src/platform/flash_store.cpp`
and `src/platform/flash_device.hpp` for the layout.

| Board | Start offset | Exclusive end offset |
|---|---|---|
| Pico 1 | `0x100000` | `0x1fc000` |
| Pico 2 W | `0x128000` | `0x3fe000` |

These offsets are relative to the application mapping. The PCVOL1
declaration uses format 1 and UUID `2658803c-9937-4ad5-8810-fa6834b52805`.
The previous UUID ending in `04` described a build without an internal
volume. The new identity keeps those declarations separate.

The [SD packaging tool](../tools/package_sd.py) declares Graphite's
internal volume to UF2 Loader. Keep the firmware layout and declaration
in sync. An empty volume and a restored backup are distinct installation
outcomes. See [Storage](../USAGE.md#storage).

The SD package marks support for a boot menu language hint with
`PCLANG1` and a NUL in bytes 288–295 of the final UF2 block, outside
the payload. The firmware reads this one-time hint before the PSRAM
test reuses watchdog scratch register 1. See
[`take_menu_language()`](../src/platform/boot_menu.cpp). LittleFS
attribute 3 stores a HELP choice as `en` or `fr`. A menu default uses
`EN` or `FR` so a later OS switch can replace it. An unset attribute
defaults to English. Loading a translation never changes this setting.

## Errors and diagnostics

The firmware builds without C++ exceptions. Return status and error
details explicitly, and reserve assertions for development invariants.
Keep local buffers small on the limited stack. Inspect USB serial output
for startup diagnostics, fault addresses and measurement probes. See
[Contributing](../CONTRIBUTING.md#on-device-testing) for the console.
