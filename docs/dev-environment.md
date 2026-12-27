# Development Environment

For the shortest path to firmware, follow
[Build and flash](../docs-site/getting-started/build-and-flash.md).
This page covers a macOS Apple Silicon development setup. For native
testing on Linux or macOS see [The host build](host-build.md).

## Build and development tools

| Tool | Version | Purpose |
|------|---------|---------|
| **arm-none-eabi-gcc** | ARM GNU Toolchain, the version in `scripts/arm-toolchain.env` | ARM cross-compiler for RP2040/RP2350 |
| **CMake** | $\geq$ 3.20 | Build system generator |
| **Ninja** | latest | Fast build system (preferred over Make) |
| **clangd** | $\geq$ 18 | C++ language server |
| **clang-format** | matches clangd | Code formatter |
| **clang-tidy** | matches clangd | Static analysis |
| **picotool** | $\geq$ 2.0 | UF2 generation (required by Pico SDK 2.x) |
| **Python** | 3.10+ | Build helper scripts, markdown validation |
| **Git** | any modern | Version control, submodule management |

## Installation (macOS Apple Silicon)

### 1. Install the toolchain

Start with the command line tools for the native C compiler and `make`.
The MicroPython embed step needs both, even when using Ninja.

```bash
brew install cmake ninja git python3 llvm picotool
brew install --cask gcc-arm-embedded
export PATH="$(brew --prefix llvm)/bin:$PATH"
```

Check the version against [scripts/arm-toolchain.env](../scripts/arm-toolchain.env).
Use an Arm toolchain with newlib. A compiler without it can fail to link
with a missing `nosys.specs` message. The cask installation directory
depends on its version. Adjust the example below to your installation.

```bash
export PICO_TOOLCHAIN_PATH="/Applications/ArmGNUToolchain/16.2.rel1/arm-none-eabi"
"$PICO_TOOLCHAIN_PATH/bin/arm-none-eabi-gcc" --version
```

### 2. Prepare dependencies

From the Graphite repository root, initialize the MicroPython submodule
and check out Pico SDK 2.2.0. Skip the clone if you already have the SDK
and set `PICO_SDK_PATH` to that checkout.

```bash
git submodule update --init --recursive
git clone -b 2.2.0 --recurse-submodules https://github.com/raspberrypi/pico-sdk.git
export PICO_SDK_PATH="$PWD/pico-sdk"
```

### 3. Check both boards

Run the [firmware build](../docs-site/getting-started/build-and-flash.md#build)
once with `board=pico` and once with `board=pico2_w`. Keep separate
build directories. Before copying files to a card, run the SD packaging
step for each board with the matching build ID. The upstream
`scripts/build-all.sh` builds `pico` and `pico2` and stops at raw UF2s.

## Editor / IDE setup

### VS Code (recommended)

Install:

- **C/C++** by Microsoft (or **clangd** by LLVM — pick one, they conflict)
- **CMake Tools** by Microsoft

Recommended: use **clangd** rather than the Microsoft C/C++ extension's IntelliSense. The Microsoft one struggles with cross-compilation and the Pico SDK's macro-heavy headers; clangd handles them cleanly with `--query-driver`.

If using clangd, disable the Microsoft IntelliSense:

```jsonc
// .vscode/settings.json
{
  "C_Cpp.intelliSenseEngine": "disabled",
  "clangd.path": "/opt/homebrew/opt/llvm/bin/clangd",
  "clangd.arguments": [
    "--background-index",
    "--clang-tidy",
    "--header-insertion=never",
    "--query-driver=/Applications/ArmGNUToolchain/**/bin/arm-none-eabi-*"
  ]
}
```

The `--query-driver` flag is critical — it tells clangd to ask the cross-compiler about its built-in include paths and predefined macros, so clangd's parser sees the same world the actual compiler does.

### Other editors

- **Neovim**: use built-in LSP support or `nvim-lspconfig` with clangd. Same `--query-driver` flag.
- **Emacs**: use `eglot` or `lsp-mode` with clangd.
- **CLion**: native CMake support; configure the toolchain to point at `arm-none-eabi-gcc`.
- **Sublime Text**: use the LSP package with `LSP-clangd`.

## clangd configuration

clangd reads `compile_commands.json` to know how each source file is compiled. CMake generates this when configured with `CMAKE_EXPORT_COMPILE_COMMANDS=ON` (set in our top-level `CMakeLists.txt`).

After running `cmake -B build/pico ...`, symlink the database to the project root:

```bash
ln -sf build/pico/compile_commands.json compile_commands.json
```

Or run `./scripts/setup-clangd.sh`. The symlinked file is gitignored.

When you switch which board you're "actively developing" against, re-run `setup-clangd.sh` with the other build directory. The symlink target controls which compile flags clangd uses for each translation unit.

The repo-level `.clangd/config.yaml` adds project-wide settings (e.g., header preferences, suppressed diagnostics). Don't put per-developer settings there; use VS Code workspace settings or `~/.config/clangd/config.yaml` for those.

## Troubleshooting

### Missing tools or headers

- If CMake cannot locate `arm-none-eabi-g++`, check the directory above
  `bin/` in `PICO_TOOLCHAIN_PATH`. Confirm that both the C and C++
  compilers exist there.
- A missing `nosys.specs` at link time usually means the selected compiler
  lacks newlib. Check the compiler paths in the build's `CMakeCache.txt`.
- CMake caches absolute paths. After a toolchain upgrade, export the new
  location, configure in a fresh build directory and update the
  `compile_commands.json` link. Stale paths also cause missing C++ headers
  in `scripts/lint.sh` or clangd.

### No USB serial output

Connect a data cable to the Pico module's micro-USB port and wait for
the application to start. On macOS, run
`python3 scripts/serial-console.py --watch 30` to watch diagnostic lines
for 30 seconds. BOOTSEL is a separate programming mode.
