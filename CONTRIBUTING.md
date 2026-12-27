# Contributing

Graphite is a personal project, built in the open. Issues and pull requests are
welcome; so is forking it and going your own way. This file is the map for
anyone reading or changing the source.

Start with the [fork build and installation guide](docs-site/getting-started/build-and-flash.md)
and [toolchain notes](docs/dev-environment.md). The
[upstream issue tracker](https://github.com/moodoki/graphite_picocalc_gc/issues)
covers the original calculator. For a fork-specific change, include the
board, build ID, installation method, and whether a card was present at
startup in your report or pull request.

## Ground rules

- **Build both SD targets.** Use `pico` for Pico 1 and `pico2_w` for Pico 2 W.
  The original `pico2` build remains useful for upstream compatibility.
  Keep hardware differences in `src/platform/` and `src/config.hpp`.
- **`drivers/` is read-only by default.** Vendored third-party code. If
  behaviour must change, wrap it in `src/platform/`. When editing in place is
  genuinely unavoidable, record it under *Local modifications* in
  [drivers/README.md](drivers/README.md) so a re-vendor cannot silently drop
  the change.
- **Core 0 has a 4 KiB stack.** The display service runs on a separate
  stack on core 1. Recursion without a stated, measured depth cap has crashed
  this firmware more than once — see D45, D47, D48 and D76 in
  [decisions.md](docs/notes/decisions.md) before adding any. Anything called
  from a Python binding starts ~1.8 KB down and must be measured, not
  reasoned about: `-DPICOCALC_STACK_PROBE=ON` reports free stack at each
  binding.
- **Decisions get written down.** Anything non-obvious — a rejected
  alternative, a constraint discovered on hardware, a number that came from a
  measurement — goes in the decision log with its reasoning, not just its
  conclusion.

## Building

**First clone only:** this repo has one git submodule (MicroPython, Phase 6B).
The build fails with a pointed error if it is missing.

```bash
git submodule update --init --recursive
```

CMake generates MicroPython's embed package at configure time. Install
`make`, Python 3 and a host C compiler as well as the Arm toolchain.

Follow [Build and flash](docs-site/getting-started/build-and-flash.md) for
both SD targets. `./scripts/build-all.sh` builds the upstream pair
(`pico` and `pico2`). It skips `pico2_w` and the SD packaging step.
A direct USB write bypasses the menu's backup of internal storage.

## Testing

The math engine, layout builder, graph subsystem, CAS and the unified evaluator
all have host-side unit tests that run on your development machine — no Pico
hardware and no cross-toolchain needed. **This is the primary correctness check
between hardware sessions.**

```bash
./scripts/host-tests.sh   # build and run host tests
./scripts/test-flash.sh   # offline storage and failed writes (needs the MicroPython submodule)
./scripts/lint.sh         # clang-format check + clang-tidy (warnings are errors)
./scripts/format.sh       # apply formatting
```

Coverage spans expression evaluation and the unified evaluator, the function
catalog (the same table the parser registers from), angle modes, number
formatting, variables and store, viewport transforms, the
function/parametric/polar/sequence point sources, trace stepping, the
mode-aware table model, lists and statistics and regression, distributions and
inference, matrices and the numeric solver, graph analysis, complex arithmetic
and display, and the CAS passes, plus the `calc` Python module's C++ side — which is
covered by host tests in `tests/host/`. The host build can also run
[MicroPython scripts](docs/host-build.md).

### On-device testing

Phase 5.1 added **serial line injection**: the firmware accepts expressions
over USB serial and reports back the result and its type, so on-device checks
are scripted rather than typed by hand.

```bash
python3 scripts/serial-console.py 'sqrt(8)'  # submit an expression on macOS
python3 scripts/ab-measure.py --help       # options for the A/B timing harness
```

The serial console script looks for `/dev/cu.usbmodem*` on macOS and
asserts DTR. On other systems, select the appropriate port and assert
DTR in your serial client.

Two probes are compiled out of shipped builds and enabled per-configure:
`-DPICOCALC_EVAL_PROBE=ON` for per-expression timings, and
`-DPICOCALC_STACK_PROBE=ON` for free stack at each `calc` binding entry. The
second exists because `stack: peak` is a high-water mark since boot and so
cannot answer "how much was free at *this* call" — the question D76 turned
on.

## Repository layout

```
src/
├── platform/   # HAL — the only layer that touches hardware
├── gfx/        # Framebuffer, fonts, drawing primitives
├── ui/         # Screen manager, widgets
├── math/       # Evaluator, function catalog, lists/stats/distributions,
│               #   inference, matrices, complex numbers, cas/
├── render/     # Natural math layout-node renderer
├── scripting/  # MicroPython bindings and the calc module
├── graph/      # Viewport, plotter, modes, point sources, trace, GraphState
└── apps/       # Screen implementations (home, graph, table, help, …)

drivers/        # Vendored C drivers and fonts — read-only, see drivers/README.md
tests/host/     # Host-side unit tests
tools/          # SD packaging for UF2 Loader
scripts/        # build, format, lint, flash, serial, measurement
docs/           # Developer documentation — see below
```

The layer rules — what may include what, and why — are in
[docs/architecture.md](docs/architecture.md). They are enforced by review, not
by the build, so read them before adding a dependency edge.

## Developer documentation

**Start here**

- [docs/architecture.md](docs/architecture.md) — layers, ownership, the rules
- [docs/hardware.md](docs/hardware.md) — PicoCalc hardware reference: pinouts,
  the STM32 keyboard protocol, PSRAM, display
- [docs/dev-environment.md](docs/dev-environment.md) — toolchain setup
- [docs/host-build.md](docs/host-build.md) — the desktop build: run the
  calculator natively, take screenshots, and what it deliberately does not
  model
- [docs/dependencies.md](docs/dependencies.md) — what we link and why
- [AGENTS.md](AGENTS.md) — context file for AI coding agents; also the most
  compact statement of the project's conventions

**The record**

- [docs/notes/decisions.md](docs/notes/decisions.md) — the decision log (D1…),
  the single most useful file here. Every entry states the alternatives that
  were rejected and why
- [docs/notes/worklog.md](docs/notes/worklog.md) — dated session history
- [docs/notes/next-session.md](docs/notes/next-session.md) — handoff for
  whoever picks the work up next, including what is currently unverified
- [ROADMAP.md](ROADMAP.md) — phase status and the specs behind each

**Deeper**

- [docs/notes/unified-evaluator-changes.md](docs/notes/unified-evaluator-changes.md)
  — every behaviour change from the Phase 5.2 rewrite, classified
- [docs/notes/measurements/phase5.2/](docs/notes/measurements/phase5.2/) —
  on-device timing datasets, method included
- [docs/references/risch-algorithm.md](docs/references/risch-algorithm.md) —
  symbolic integration reading list, and why the integrator stops where it does
- [docs/notes/size-optimization-ideas.md](docs/notes/size-optimization-ideas.md)
  — flash/RAM levers, costed
- [docs/notes/pre-phase5-review.md](docs/notes/pre-phase5-review.md) — a
  stocktake taken before the CAS work, still the reference for RAM headroom
- [docs/notes/feasibility.md](docs/notes/feasibility.md) — the original
  feasibility analysis, kept because its estimates are worth checking against

## Conventions

- **C++17**, 4-space indent, 100-column rulers. `clang-format` and `clang-tidy`
  configs are in the repo root and CI enforces both.
- **Markdown** is validated by `scripts/validate_md.py` (math mode, links, code
  fences). Run it, or let CI tell you.
- **Commits** follow `type(scope): summary`, where scope is often a task or
  decision ID (`feat(5.2.10):`, `fix(tinyexpr):`, `docs(D53):`).
- **Branches**: `phase-N` for phase work, `fix/…`, `docs/…`, `chore/…`
  otherwise. `main` is protected by CI — build (both boards), lint, and docs
  validation must pass.

## Licensing your contribution

The project's own code is MIT; the combined firmware binary is GPL-2.0 because
of the vendored display and keyboard drivers. Contributions to `src/`, `tests/`,
`scripts/` and `docs/` are taken as MIT. See [NOTICE.md](NOTICE.md) for the
full component table — including the font headers in `src/gfx/fonts/`, which
carry their upstream fonts' licenses rather than MIT.
