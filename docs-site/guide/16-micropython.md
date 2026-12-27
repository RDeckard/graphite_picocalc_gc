# 16. Writing MicroPython scripts

## When to use the calculator

Use Python for control flow, input and drawing. The `calc` module gives
your script access to Graphite's variables, graphing, statistics, matrices
and symbolic math. Start each script below with `import calc`.

## Angles in Python and Graphite

```python
import calc, math

# With Graphite in DEG mode
print(calc.eval("sin(90)"))   # 1.0
print(math.sin(90))           # about 0.894
```

`math.sin` takes radians. `calc.eval` evaluates an expression using the
calculator's mode and shared variables. In RAD mode those two calls agree.

### `calc.eval` is not a cheap function call

Graphite parses the expression each time. Use Python operators or
`math` for repeated calculations with known units. This example sums
sines of whole degrees regardless of the calculator's current angle mode.

```python
import calc, math

step = calc.eval("pi/180")
total = 0
for i in range(90):
    total += math.sin(i * step)
print(total)
```

## What is actually available

Verified on hardware, `v0.5.0`:

| Module | Available | Notes |
|---|---|---|
| `calc` | **yes** | The calculator interface |
| `math` | yes | Radians-only, calculator-unaware. See above |
| `json` | yes | Useful for app config and saved state |
| `gc` | yes | `gc.mem_free()`, `gc.collect()` |
| `array` | yes | |
| `sys` | **no** | Compiled out |
| `os`, `time`, `random`, `cmath` | **no** | Not built at this feature level |

There is **no `time` module**, so there is no `time.sleep()`. A script that
wants to wait should wait on input with `calc.wait_key()` rather than spin.

Floats are **doubles**, not single-precision.

### Files, and the missing `open()`

`open()` exists but raises `NotImplementedError: no filesystem; use calc file
I/O`. That is on purpose — it tells you why, instead of failing as a
`NameError`. Use `calc` for files on the
[storage selected at startup](02-variables-and-storage.md#persistence).
Choose an unused path for the example. `write_file` replaces its contents.

```python
import calc
calc.write_file("/picocalc/data.txt", "hello")
calc.append_file("/picocalc/data.txt", " again")
calc.read_file("/picocalc/data.txt")      # 'hello again'
calc.file_exists("/picocalc/data.txt")    # True
calc.list_files("/picocalc")              # list of entries
```

You also cannot yet `import` your own modules. A script is one file.

## The `calc` module

### Evaluating, and the calculator's own variables

```python
import calc

calc.eval("2 + 3 * sin(pi/4)")   # about 4.12132 in RAD mode
calc.store("a", 42)              # stores in the calculator variable a
calc.recall("a")                 # 42.0
```

`calc.eval` returns **a float, a Python complex, or a string, depending on what
kind of answer it is**:

```python
calc.eval("2+2")           # 4.0          — a float
calc.eval("2+3i")          # (2+3j)       — a complex, in a+bi mode
calc.eval("{1,2,3}+1")     # '{2,3,4}'    — a list comes back as text
```

Check the type when the input is not under your control.

### The CAS

Pass expressions as strings. A symbolic result comes back as text,
a definite integral as a number and `solve` as a list of solutions.

```python
calc.simplify("x+x")               # '2*x'
calc.expand("(x+1)^2")             # 'x^2 + 2*x + 1'
calc.factor("x^2-4")               # '(x - 2)*(x + 2)'
calc.diff("x^3-2*x", "x")          # '3*x^2 - 2'
calc.integ("sin(x)", "x")          # '-1*cos(x)'
calc.integ("sin(x)", "x", 0, "pi") # 2.0 — bounds make it a number
calc.solve("x^2-4=0", "x")         # ['2', '-2']
```

### Graphing

> **Copy your Y= functions before running this example.** The first
> `calc.plot` in a script clears all seven slots, switches to FUNC and
> writes `Y1`. Subsequent calls in the same run fill the next slots.
> Graphite saves these changes.

```python
calc.plot("x^2-4")            # writes a Y= slot, returns its number
calc.window(-10, 10, -10, 10)
calc.show_graph()             # displayed when the script finishes

calc.graph_zero("Y1", 0, 5)     # (2.0, 0.0)
calc.graph_min("Y1", -5, 5)
calc.graph_max("Y1", -5, 5)
calc.graph_integral("Y1", 0, 3)
calc.graph_deriv("Y1", 2)       # about 4.0
calc.graph_value("Y1", 2)
```

### Lists, statistics, matrices

This example replaces the contents of `l1` and `[A]`. Copy them first if needed.

```python
calc.set_list(1, [1, 2, 3])
calc.get_list(1)                 # [1.0, 2.0, 3.0]
calc.list_append(1, 4)

calc.stat_mean(1), calc.stat_sum(1), calc.stat_stddev(1)
calc.stat_min(1), calc.stat_max(1)

calc.set_matrix("A", [[1, 2], [3, 4]])
m = calc.get_matrix("A")
calc.det(m), calc.inverse(m), calc.transpose(m)
calc.rref(m), calc.eigenvalues(m), calc.matmul(m, "A")
```

The matrix operations above take a nested list as their first argument.
`calc.matmul` takes the name of the second matrix. For large datasets,
keep values in the calculator and use `calc.list_append` to avoid building
a second copy on the Python heap.

### Drawing, keys, and input

```python
import calc
calc.clear_screen()
calc.draw_pixel(5, 5)
calc.draw_line(5, 10, 50, 10)
calc.draw_rect(5, 20, 100, 30)
calc.draw_text(10, 25, "hello")
calc.text_size("hello")        # (width, height) in pixels

calc.key_pressed()             # None if nothing is waiting
calc.wait_key()                # blocks
calc.key_held("left")
calc.input("Name?")            # a prompt, returns what was typed
```

Most drawing calls take an optional trailing colour argument.

### Taking over the screen

`calc.clear_screen()` takes over the panel and keeps the drawing visible
after the script finishes. Press **`ESC`** to return. Drawing primitives
alone allow the output pane to reappear when the script ends.

**Your script's graphics cannot be saved with `Alt+P`.** A
[screenshot](../getting-started/first-steps.md#save-a-screenshot) works by
drawing the screen a second time into a file, and only the calculator's own
screens can be drawn again; what a script draws goes straight to the display.
While the script runs, `Alt+P` reaches it as an ordinary key.

By default **`ESC` stops the script**. An app that wants `ESC` for "back one
level" asks for it:

```python
calc.capture_esc(True)
```

Now `ESC` arrives as an ordinary key from `wait_key()`, and it is your job to
act on it. **You cannot lock the user out**: two unread presses interrupt the
script regardless of this setting. Design for that rather than against it —
it means a hung script is always recoverable, including yours.

## Memory

The Python heap is **40 KiB on the Pico 1** and **96 KiB on the Pico 2 W**. It is a
fixed, statically reserved region — not "whatever is left".

```python
import gc
gc.mem_free()      # 39872 on a Pico 1, on a freshly started interpreter
```

Two things worth knowing:

- **An absolute `mem_free()` reading only means something on a clean
  interpreter.** If you have been experimenting, your own leftover globals are
  still live and the number is pessimistic. To measure what something costs,
  take the *difference* across it, not the absolute value after it.
- **Keep bulk data in the calculator, not in Python** — see the
  `list_append` example above. This is what the 40 KB is for: your code and
  its working state, not your dataset.

## A first script

```python
import calc

calc.clear_screen()
calc.draw_text(10, 10, "Roots of x^2 - 4")

roots = calc.solve("x^2-4=0", "x")
y = 40
for r in roots:
    calc.draw_text(10, y, "x = " + r)
    y += 20

calc.draw_text(10, y + 20, "Press any key")
calc.wait_key()
```

Note what each half is doing. The CAS solved the equation; Python decided where
the answers go on the screen and when to wait. That is the division this
chapter opened with, and it is the shape most scripts here should take.

## Where to go next

- [Chapter 15](15-programming.md) — the editor, running scripts, and installing
  an app under `/picocalc/apps/`
- [Key reference](../reference/key-reference.md) — generated from the firmware source
