# Error messages

What the calculator says when something goes wrong, and what to do about it.
Grouped by what you were probably doing.

## Parsing

| Message | Means |
|---|---|
| `Syntax error` | The expression could not be parsed |
| `Expression too long` | Beyond the input length limit |
| `Expression too complex` | Too many terms or nesting for the evaluator |
| `Too deeply nested` | Nested more levels deep than the parser allows |
| `Bad variable` | Not a valid variable name |

`Syntax error` is by far the most common, and the causes are predictable:

- **Case.** Use lowercase for scalar variables, functions and lists. `SIN(0)`, `Pi`, `L1` are all errors.
- **Wrong argument count.** Check the
  [Function catalog](function-catalog.md) — `round` takes two arguments, `seq`
  takes five.
- **Unbalanced parentheses.**

`Too deeply nested` has a fixed limit rather than a memory-dependent one.
Assigning part of the expression to a variable and referring to that is the
usual way around it.

## Numbers and mode

| Message | Means |
|---|---|
| `Non-real result` | The answer is not a real number, and Number mode is REAL |
| `Undefined result` | No defined value — a division by zero, say |
| `Undefined at point` | The function has no value at the requested point |
| `Undefined in interval` | The function is undefined somewhere in the interval |
| `Undefined slope` | The derivative does not exist there |

A bare `i` in REAL mode gives **`Non-real result`**. `sqrt(-4)` is refused in
REAL mode and answers `2i` in `a+bi` mode. Switch on the MODE screen (`F3`),
Number row. See [Complex numbers](../guide/14-complex-numbers.md).

The `Undefined …` family comes from graph analysis. They mean the analysis
cannot proceed, usually because the interval you gave contains a point where the
function blows up. Narrow the bounds to exclude it.

## Storing

| Message | Means |
|---|---|
| `Variables are lowercase a-z` | Use `2->a` in place of `2->A` |
| `Bad store target` | The right side of `->` is not something you can store into |
| `Store target mismatch` | The value's type does not match the target |
| `e is reserved (Euler's e)` | `e` is Euler's number, not a variable |
| `i is reserved (imaginary unit)` | `i` is the imaginary unit |

Variables are lowercase `a`–`z` plus `theta`. `2->A` fails because input is
case-sensitive and `A` is not a variable.

## Lists

| Message | Means |
|---|---|
| `Expected a list` | A list argument got something else |
| `List length mismatch` | Two lists in one operation have different lengths |
| `List too long (max 10000)` | Beyond the per-list element limit |
| `Too many lists (20)` | All 20 named slots are in use in the list editor |
| `Too many named lists` | Beyond the named-list limit |
| `Out of list memory` | No room for another list of that size |
| `Non-real list` | A list holds complex values where reals were needed |
| `Too many list terms` | Too many terms in one list expression |

`List length mismatch` comes from element-wise arithmetic between lists of
different sizes. `length(l1)` and `length(l2)` will tell you which is which.

## Matrices

| Message | Means |
|---|---|
| `Expected a matrix` | A matrix argument got something else |
| `Dim mismatch` | The shapes do not allow that operation |
| `Singular matrix` | No inverse exists — the determinant is zero |
| `Matrix too large` | Beyond the size the calculator holds |
| `Matrix literal too large` | The typed literal exceeds that limit |
| `Expected (row, col)` | Element access needs two indices |
| `Matrix not allowed here` | A matrix appeared where a scalar was required |
| `Non-real matrix` | A matrix holds complex values where reals were needed |
| `Out of matrix memory` | No room for another matrix of that size |
| `Matrix division: use ^-1` | `[A]/[B]` is not defined — see below |

**On matrix division**: $AB^{-1}$ and $B^{-1}A$ are different matrices, so
"divide by a matrix" is ambiguous. Write `[A]*inverse([B])` or
`inverse([B])*[A]`, whichever you mean.

`Dim mismatch` on multiplication means the columns of the left do not match the
rows of the right. `dim([A])` reports the shape as a list.

## Sequences and solving

| Message | Means |
|---|---|
| `Bad seq range` | The step points away from the end of the range |
| `Bad seq step` | The step is zero or a parameter is undefined |
| `Syntax error in seq formula` | The formula inside `seq(...)` will not parse |
| `Bad solve bound` | A bound given to `solve` is not usable |
| `Bad bounds` | The interval is reversed or degenerate |

`seq(x,x,10,1,1)` reports `Bad seq range`. Use `seq(x,x,10,1,-1)` to count down.

## Other

| Message | Means |
|---|---|
| `Unknown unit` | `convert` does not recognise that unit name |
| `Unknown mode` | An invalid mode setting |
| `Bad value` | The value is not valid in that field |
| `Too long` | Input exceeds a field's length |
| `Too complex` | The expression exceeds an internal limit |

## Saving your work

- **`Flash write failed`** means an internal save failed. Keep the
  current session open and record important changes before restarting.
  Preferences always use flash, even in an SD session.
- **`SD card: OK (readable)`** in `diag` is a
  [read check](../guide/02-variables-and-storage.md#check-the-card).
  If an SD save fails, check free space and write protection. Graphite
  keeps using the storage selected at startup.

## If the device reboots by itself

If you see a `fault:` line in the serial log on the next boot, copy
the whole line, including the `pc` and `lr` addresses. Include the
board, the build ID from `diag`, whether an SD card was present at
startup and the expression or keys that preceded the reboot.
