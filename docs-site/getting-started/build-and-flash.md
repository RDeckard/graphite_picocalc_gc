# Build and flash

Choose your installation method before copying a UF2. If you have
[UF2 Loader](https://github.com/RDeckard/uf2loader), use the
[SD package](#install-with-uf2-loader) to protect the internal volume.
Direct USB programming can overwrite the bootloader or user data. Back up
your files before changing firmware.

## Install dependencies (macOS)

Use the command line tools for the host C compiler and `make`. MicroPython
needs both during configuration. You also need Git, CMake 3.20 or newer,
Ninja, Python 3, picotool and an Arm toolchain with newlib.

```bash
brew install cmake ninja git python3 picotool
brew install --cask gcc-arm-embedded   # ARM GNU Toolchain -> /Applications/ArmGNUToolchain
```

Do **not** use the Homebrew *formula* `arm-none-eabi-gcc` — it ships
without newlib and fails at link time with
`nosys.specs: No such file or directory`. Use the cask above instead.

## Clone the repository and the Pico SDK

```bash
git clone --recurse-submodules https://github.com/RDeckard/graphite_picocalc_gc.git
cd graphite_picocalc_gc
git clone -b 2.2.0 --recurse-submodules https://github.com/raspberrypi/pico-sdk.git
```

## Set environment variables

```bash
export PICO_SDK_PATH="$PWD/pico-sdk"
export PICO_TOOLCHAIN_PATH="/Applications/ArmGNUToolchain/16.2.rel1/arm-none-eabi"
```

Adjust the toolchain version path to whatever the cask installed.

## Build

Run the following from the repository root. Set `board=pico` for Pico 1 or
`board=pico2_w` for Pico 2 W. The example uses this revision's build ID.
Choose a new ID of up to 19 printable ASCII characters for your own release.

```bash
board=pico
release=1f5430a-rd4.8
build="build/$board"
cmake -S . -B "$build" -G Ninja -DPICO_BOARD="$board" -DPICOCALC_BUILD_ID="$release"
cmake --build "$build" --target picocalc_graphcalc
```

The raw output is `picocalc_graphcalc.uf2` in the board's build directory.
Keep the same shell open for the packaging step.

## Install with UF2 Loader

Use the current storage-aware menu. Run the command once per build. It
checks for the build ID and the internal filesystem marker. It refuses to
replace an existing package. Move any previous package aside before rebuilding.

```bash
python3 tools/package_sd.py "$board" "$build/picocalc_graphcalc.uf2" "$build/Graphite.uf2" "$release"
```

| Board | Menu at the root of the FAT32 card | File to copy | Destination on the card |
| --- | --- | --- | --- |
| Pico 1 | `BOOT2040.UF2` | `build/pico/Graphite.uf2` | `pico1-apps/Graphite.uf2` |
| Pico 2 W | `BOOT2350.UF2` | `build/pico2_w/Graphite.uf2` | `pico2-apps/Graphite.uf2` |

1. Keep the same card with the PicoCalc. Leave its `UF2Loader/` folder intact.
2. Hold **F1** at power-on and select **Graphite.uf2**. Check **SD version**.
   **Run** starts the installed version.
3. Press **Enter** for **Review**. Check the names and the proposed action
   for internal data. An empty volume is expected on the first installation
   with internal storage. If you expected a restore, press **Esc** instead.
4. Confirm with the key shown. **F2** warns that an OS lacks a storage
   declaration and its internal data could be lost. Keep the card inserted
   and power connected until restart.

Already running this fork? Save notes and scripts with **F2**, then use
**Home → F3 MODE → Bootloader (SD) → Enter** or type `bootloader` at Home
to open the menu once.

## Standalone USB installation

Use this route only if you intend to run Graphite directly on a Pico without
UF2 Loader. Back up the entire flash first. The SD menu's automatic backup
does not run during USB programming.

1. With the device off, hold **BOOTSEL** on the Pico module while connecting
   its **micro-USB** port to the computer. The mainboard's USB-C connector
   serves a different purpose. From this fork you can also save your work
   and select **Home → F3 MODE → USB BOOTSEL → Enter**.
2. Copy the **raw** `picocalc_graphcalc.uf2` from your board's build directory
   to the drive that appears. Wait for the Pico to restart before unplugging.
3. Start Graphite with the card you want to use, or without one for internal
   storage. Existing, unrecognized data in the reserved flash area can
   prevent internal saves. Keep your backup and check any storage errors
   before relying on persistence.

## Next

Continue to [First steps](first-steps.md) to try a calculation, save a
variable and plot a graph.
