# 6. Tracing and the CALC menu

## Trace

Press **`F4`** on the graph to toggle trace. At Home, `F4` opens the
graph and starts tracing.

| Key | Action |
|-----|--------|
| `LEFT` / `RIGHT` | Move the cursor along the curve |
| `UP` / `DOWN` | Switch to the next curve |
| `F4` | Leave trace |

A cursor sits on the curve with a vertical line marking its position, drawn in
that slot's colour, and the coordinates appear as a readout.

The readout adapts to the graph mode:

| Mode | Shows |
|---|---|
| Function | `x` and `y` |
| Parametric | `t`, with the x/y it maps to |
| Polar | `θ`, with the r it maps to |

The cursor follows the curve rather than the pixel grid, so the values you read
are the function's, not an approximation from where a pixel happened to land.

## The CALC menu

Press **`F6`** on a graph, or type `calc` at Home. CALC works on
function, parametric and polar curves. For a sequence, use trace or the
table instead.

## Using the cursor

Move along a curve with `LEFT` and `RIGHT`. Switch curves with `UP` and
`DOWN` before confirming your selection. Press `ENTER` at each prompt.
`ESC` cancels.

| Item | What to select |
|---|---|
| **value** | A point on the curve |
| **zero** | Left bound, right bound and a guess near the root |
| **minimum**, **maximum** | Left bound, right bound and a guess |
| **intersect** | First curve, a different second curve and a guess near the crossing |
| **dy/dx** | The point at which to estimate the slope |
| **integral** | Lower and upper limits |

For example, to find the positive root of `x^2-4`, choose **zero**, mark
a point near 1 and a point near 3, then move near 2 and confirm. Use
bounds that isolate one feature on a continuous part of the curve. A
sign change across a discontinuity need not indicate a root.

For zero and extrema, parametric mode uses the y component at `t` and
polar mode uses the radius at `theta`. Intersect compares the two y
components or radii at the **same parameter**. Two parametric curves can
have equal y coordinates at a given `t` even if their x coordinates differ.

Trace follows sampled points. CALC estimates the result numerically.
For an extremum the bounds control the search, even though the screen
also prompts for a guess.

## Results go into variables

On success the calculator writes the location to **`x`**, **`t`** or
**`theta`** depending on the graph mode. **`ans`** receives that same
location for zero and intersect, the derivative or integral for those
operations, or the y coordinate for value and extrema.

See [Variables and storage](02-variables-and-storage.md) before using a
graph variable to keep a result.
