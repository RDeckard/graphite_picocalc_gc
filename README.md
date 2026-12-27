# Graphite — a graphing calculator for the PicoCalc

[![Build](https://github.com/RDeckard/graphite_picocalc_gc/actions/workflows/build.yml/badge.svg)](https://github.com/RDeckard/graphite_picocalc_gc/actions/workflows/build.yml)
[![Docs](https://github.com/RDeckard/graphite_picocalc_gc/actions/workflows/docs.yml/badge.svg)](https://github.com/RDeckard/graphite_picocalc_gc/actions/workflows/docs.yml)
[![Release](https://img.shields.io/github/v/release/moodoki/graphite_picocalc_gc?label=upstream)](https://github.com/moodoki/graphite_picocalc_gc/releases/latest)
[![License](https://img.shields.io/badge/license-MIT%20%C2%B7%20firmware%20GPL--2.0-blue)](NOTICE.md)

TI-83/84-inspired graphing calculator firmware for the
[ClockworkPi PicoCalc](https://www.clockworkpi.com/picocalc), written in C++17
on the Raspberry Pi Pico SDK. This fork adds standby, internal storage and
an SD boot menu on Pico 1 and Pico 2 W.

**[Install this fork](#install)** · [First steps](docs-site/getting-started/first-steps.md)
· [Features](FEATURES.md) · [How to use it](USAGE.md) ·
[Roadmap](ROADMAP.md) · [Contributing](CONTRIBUTING.md)

<p align="center">
  <img src="homepage/screenshot-graph.jpg" width="380"
       alt="The PicoCalc screen showing seven functions plotted at once in different colours over a grid, with a GRAPH FUNC status bar and a softkey bar reading 1:Y= 2:WIN 3:MODE 4:TRC 5:TBL 6:CALC.">
  <br>
  <em>Seven functions at once, on the real hardware.</em>
</p>

After installation, you can calculate, plot and save work without a card.
Graphite keeps preferences in flash. Start with an SD card to use the files
and history on it, or without one to use a separate set in internal flash.
Restart to switch between them. Graphite never merges them. Screenshots require
a writable SD card. See [Storage](USAGE.md#storage).

## What it does

- **Scientific and symbolic** — natural math display with stacked fractions and
  raised exponents; exact forms (`sqrt(8)` shows as `2√2`, `sin(pi/3)` in radians as
  `√3/2`); a CAS with `simplify`, `expand`, `factor`, `diff`, `integ` and
  `solve`.
- **Graphing** — function, parametric, polar and sequence modes, with trace,
  zoom, shading, a TI-84-style CALC menu (zero, min/max, intersect, `dy/dx`,
  `fnInt`), value tables, and split-screen graph|table.
- **Statistics** — six lists plus named lists, 1-var and 2-var stats, ten
  regression models, seven distributions, the full inference suite, and stat
  plots.
- **Linear algebra** — ten matrix variables with determinant, inverse,
  row-echelon form, eigenvalues and eigenvectors.
- **Complex numbers** throughout — `a+bi` and `r∠θ` modes, with complex-valued
  variables, lists and matrices.
- **Apps** — take notes, manage files and write [MicroPython scripts](docs-site/guide/16-micropython.md).
  Use `import calc` for the calculator's variables, CAS, plots and keyboard.

<p align="center">
  <img src="docs-site/images/natural-math.png" width="320"
       alt="The home screen showing a square-root sign over 2, a stacked one-third fraction, and 1024, each entered expression echoed on the left and its result right-aligned.">
  <br>
  <em>Natural math display. Unlike the photograph above, this one is rendered
  by the firmware itself and regenerated on every build — see
  <a href="docs-site/images/">docs-site/images</a>.</em>
</p>

The full list is in [FEATURES.md](FEATURES.md). The TI-83/84 is the reference
for behaviour, but the UI is modernized for the PicoCalc's $320\times320$ color
display rather than reproducing a $96\times64$ monochrome one.

## Hardware

| | Pico 1 (RP2040) | Pico 2 W (RP2350) |
|---|---|---|
| CPU | $2\times$ Cortex-M0+ @ 125 MHz | $2\times$ Cortex-M33 @ 150 MHz |
| SRAM | 264 KB | 520 KB |
| Flash | 2 MB | 4 MB |
| FPU | None (ROM softfloat) | Single-precision hardware |

Mainboard (shared): 4" $320\times320$ IPS LCD (ST7365P over SPI), 67-key QWERTY
keyboard (STM32 co-processor over I2C), 8 MB PSRAM, SD card, piezo buzzer.
Details in [docs/hardware.md](docs/hardware.md).

## Install

**Using [UF2 Loader](https://github.com/RDeckard/uf2loader)?** Use its current
PCVOL1 menu and the packaged `Graphite.uf2` for your board. Back up your work
first. USB flashing bypasses the menu's backup and can overwrite the bootloader
or internal data.

| Board | Build target | Menu at the SD root | Copy the package to |
| --- | --- | --- | --- |
| Pico 1 | `pico` | `BOOT2040.UF2` | `pico1-apps/Graphite.uf2` |
| Pico 2 W | `pico2_w` | `BOOT2350.UF2` | `pico2-apps/Graphite.uf2` |

Keep the same FAT32 card with this PicoCalc. Hold **F1** at power-on and
select **Graphite.uf2** to review the installation. **Run** starts the OS
already in flash. The first upgrade from the SD-only version starts with
an empty internal volume. Your files stay on the card. Set your preferences
again in `settings` and **F3 MODE**.

For French help and messages, copy [i18n.fr.txt](help/i18n.fr.txt) to
`/Graphite/i18n.fr.txt` on the card. Type `help` at Home, press **Enter**
and use **L** to [choose the language](USAGE.md).

**Standalone USB installation** is separate. Follow the
[USB instructions](docs-site/getting-started/build-and-flash.md#standalone-usb-installation)
only on devices without UF2 Loader.

## Quick start (building from source)

Follow [Build and flash](docs-site/getting-started/build-and-flash.md) for
dependencies, checkout and commands for both targets. The SD packaging step
adds the internal volume declaration to the raw build. Use the same build
identifier for CMake and `tools/package_sd.py`.

**Upstream Graphite** · **[Download v0.5.2](https://github.com/moodoki/graphite_picocalc_gc/releases/tag/v0.5.2)**
provides standalone Pico 1 and Pico 2 builds. Those files lack this fork's
internal storage, standby and return to the SD menu.

## Documentation

| If you want to… | Read |
|---|---|
| Use the calculator | [USAGE.md](USAGE.md), and `help` on the device |
| Know what it can do | [FEATURES.md](FEATURES.md) |
| See what's built and what's next | [ROADMAP.md](ROADMAP.md) |
| Build, test or contribute | [CONTRIBUTING.md](CONTRIBUTING.md) |
| Run it on your desktop, without hardware | [docs/host-build.md](docs/host-build.md) |
| Understand *how* it works | [docs/architecture.md](docs/architecture.md) and the decision log, [docs/notes/decisions.md](docs/notes/decisions.md) |
| Work on it as an AI agent | [AGENTS.md](AGENTS.md) |

The decision log is the one to read if you are curious rather than
contributing. It records why things are the way they are — including the
mistakes, the rejected alternatives, and the several bugs that only appeared
on hardware.

## Acknowledgments

- [Coyote OS](https://github.com/laingcc/Picocalc-Coyote-OS) by laingcc —
  peripheral drivers and foundational reference
- [Delta Pico](https://github.com/AaronC81/delta-pico) by Aaron Christiansen —
  the `rbop` natural math renderer architecture, a design reference
- [DB48X](https://github.com/c3d/db48x) by Christophe de Dinechin — embedded
  CAS reference architecture
- [tinyexpr](https://github.com/codeplea/tinyexpr) by Lewis Van Winkle —
  expression parser
- [ClockworkPi](https://www.clockworkpi.com/) — the PicoCalc hardware

## Support

Graphite is free and open source, built for the fun of it. If it is useful to
you and you would like to say thanks:

<a href="https://buymeacoffee.com/moodoki"><img src="https://img.buymeacoffee.com/button-api/?text=Buy%20me%20a%20coffee&emoji=&slug=moodoki&button_colour=b25a00&font_colour=ffffff&font_family=Inter&outline_colour=ffffff&coffee_colour=FFDD00" height="40" alt="Buy me a coffee"></a>

No obligation, and nothing in the firmware is gated behind it.

## License

A personal project, for fun, education and sharing.

- **This project's own code** (`src/`, `tests/`, `scripts/`, `docs/`) is
  **MIT** — see [LICENSE](LICENSE). Reuse the math engine, graph subsystem or
  renderer freely.
- **The combined firmware binary** links GPL-2.0 vendored drivers (display and
  keyboard, from Coyote OS), so the firmware as a whole is distributed under
  **GPL-2.0**.
- **The font headers** in `src/gfx/fonts/` carry their upstream fonts'
  licenses (SIL OFL 1.1, BSD-2-Clause, public domain), not MIT.

[NOTICE.md](NOTICE.md) has the full component table and scopes what a fully
permissive firmware would take — a future option, not a roadmap item.
