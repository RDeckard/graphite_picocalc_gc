# Graphite — PicoCalc graphing calculator

Graphite turns a ClockworkPi PicoCalc into a TI-83/84-inspired calculator.
This guide covers the [RDeckard fork](https://github.com/RDeckard/graphite_picocalc_gc)
for Pico 1 and Pico 2 W. Start with [installation](getting-started/build-and-flash.md)
to choose the right UF2 for your board and bootloader.

![Seven functions plotted at once on the PicoCalc's screen, in different colours over a grid, with a GRAPH FUNC status bar and a softkey bar reading 1:Y= 2:WIN 3:MODE 4:TRC 5:TBL 6:CALC.](https://raw.githubusercontent.com/moodoki/graphite_picocalc_gc/main/homepage/screenshot-graph.jpg)

*Seven functions at once, on the real hardware.*

## What it does

- **Calculating** — natural math display with stacked fractions and raised
  exponents, and exact answers where they exist: `sqrt(8)` shows as $2\sqrt{2}$,
  `sin(pi/3)` in radians as $\sqrt{3}/2$.
- **Graphing** — function, parametric, polar and sequence modes, with trace,
  a full zoom family, shading, value tables and a split graph-and-table view.
- **Analysis** — zeros, extrema, intersections, numeric derivatives and
  integrals, cursor-driven on the curve.
- **Statistics** — six lists plus named lists, 1-var and 2-var statistics, ten
  regression models, seven distributions, hypothesis tests, confidence
  intervals, ANOVA, and five kinds of stat plot.
- **Linear algebra** — ten matrix variables with determinant, inverse, row
  reduction, rank, eigenvalues and eigenvectors.
- **Complex numbers** — throughout, including complex-valued lists and
  matrices.
- **Symbolic math** — simplify, expand, factor, differentiate, solve, and a
  bounded symbolic integrator.

Graphite keeps preferences in internal flash. For your work it uses the SD
card present at startup, or internal storage if you start without one.
See [Persistence](guide/02-variables-and-storage.md#persistence). Press
`F2` to save in Notepad and the Python editor.

## Where to start

| | |
|---|---|
| Not flashed yet | [Build and flash](getting-started/build-and-flash.md) |
| Just flashed it | [First steps](getting-started/first-steps.md) |
| Looking for a function | [Function catalog](reference/function-catalog.md) |
| Looking for a key | [Key reference](reference/key-reference.md) |
| Syntax question | [Syntax reference](reference/syntax-reference.md) |

The guide chapters work through each area in turn, starting with
[Basic calculations](guide/01-basic-calculations.md).

## On the device itself

Type **`help`** (or `?`) at Home to browse the catalog, per-screen key
reference and syntax notes for your installed build. The matching pages
here are generated from the source for this revision.

For Notepad, Files and the Python editor, see [chapter 15](guide/15-programming.md).
[Chapter 16](guide/16-micropython.md) shows how to write scripts.

## Reporting a problem

Include the board, firmware build ID, installation method, whether a card
was present at startup, and the exact keys or expression that reproduce
the problem. If the device reboots, look for a `fault:` line on the next
serial boot log. For a problem specific to this fork, report it to the
[fork's maintainer](https://github.com/RDeckard/graphite_picocalc_gc).

## Developer reading

This is the user guide. Developer material — phase contracts, the decision log,
architecture and hardware bring-up notes — lives in the repository's `docs/`
tree and is not republished here.

One exception, because it is written to be read rather than referred to:
[How it works](internals/index.md), a study guide to the algorithms behind the
calculator. Its first chapter,
[What went wrong](internals/13-what-went-wrong.md), walks through four real
bugs from symptom to cause.
