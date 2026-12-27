# Using the calculator

A tour of the screens and their keys.

Type **`help`** (or **`?`**) at Home and press **Enter** to see help for the
installed build. Use Left and Right for the [function catalog](docs-site/reference/function-catalog.md),
[key reference](docs-site/reference/key-reference.md) and
[syntax notes](docs-site/reference/syntax-reference.md).

Graphite starts in English by default. For French help, prompts and key hints,
copy [i18n.fr.txt](help/i18n.fr.txt) to `/Graphite/i18n.fr.txt` on the
SD card. Use the file from the same release as the firmware. In **HELP**,
press **L** to switch languages. **L FR** switches to French and **L EN**
to English. Menu names, commands, function names and keys stay in English.

Until you choose with **L**, a compatible boot menu can set the language
when you first install Graphite or switch back from another OS. Graphite
remembers the language across restarts and updates. Once you choose in
**HELP**, that choice takes priority even when you switch systems. If the
pack is missing, damaged or from an incompatible release, Graphite uses
English. Your language choice returns with the matching pack.

For capabilities, see [Features](FEATURES.md). For installation and
updates, see [Build and flash](docs-site/getting-started/build-and-flash.md).

## Storage

Graphite chooses where to read and save your work **at startup**.

| What | Where |
| --- | --- |
| Language, LCD brightness, standby timeout and the preferences in F3 MODE | Internal flash, with or without a card |
| History, variables, graph functions and window, lists, matrices, notes, scripts and other files | SD card if present at startup, otherwise a separate area in flash |
| Screenshots | Writable SD card only |

If a file seems to be missing, restart with the same card you used to save
it, or without the card for internal files. The two sets stay separate.
Inserting or removing a card during a session does not switch them. A failed
SD write does not redirect your work to flash. Check for **Saved** after
pressing `F2` in an editor.

When upgrading from a version that stored preferences on SD, set them again.
The old `/picocalc/settings.dat` file stays on the card and is ignored.
For OS changes, keep the same card and use [Bootloader (SD)](#mode-f3).
The storage-aware menu backs up Graphite's internal volume when you switch.

### Check SD access

Type `diag` at Home. **`SD card: OK (readable)`** means Graphite could
read the card's root directory. During an SD session the check also
creates `/picocalc/` if missing. It never writes a test file. If you
started without a card, **`no card`** is expected. Inserting a card
later lets Graphite check it without changing where it saves your files.

A readable card may still be full or write-protected. Check for **Saved**
after `F2` and keep the original open if saving fails.

## Standby and power-off

Tap ON/OFF to pause and tap it again to resume. Other keys cannot wake
the calculator. The screen may stay faintly lit with the stock controller.

Type `settings` on the home screen and press ENTER. Select **Auto standby**
and use LEFT or RIGHT to set the idle timeout or choose **OFF**.
Use the same arrows for **LCD brightness** and **Kbd backlight**.
Press `Alt+,` to dim the LCD, `Alt+.` to brighten it and `Alt+Space` to
cycle the keyboard light. On supported controllers, `Alt+,` can turn the
LCD backlight off temporarily. Press `Alt+.` to see the screen again.
Settings and the stock BIOS keep a minimum level of 16.

Give a brightness or timeout change a few seconds to settle before
resetting the Pico. Leaving Settings or entering standby saves sooner.
Graphite starts with the last saved visible LCD level (16 by default)
and the keyboard light off. Waking from standby restores the last
visible LCD level and the current session's keyboard light.

Save notes and scripts with `F2` before holding ON/OFF to shut down.
With a compatible BIOS (RD4 or later), Graphite can cancel shutdown while a note or script has unsaved
changes. Return to that editor, save with `F2` or press ESC twice to discard,
then try again. Older controllers can cut power immediately.
The home commands `standby`, `poweroff` and `bootloader` require the keypad.

## A note on modifier keys

The PicoCalc's keyboard is an STM32 co-processor that translates Shift chords
into their own scan codes rather than passing Shift through to the host — and
it swallows shifted arrows entirely (`Shift+Enter` arrives as `INS`). So every
binding in this firmware uses **Alt** or **Ctrl**, never Shift. Function keys
past `F5` are Shift chords the keyboard reports directly: `F6` = `Shift+F1`,
`F7` = `Shift+F2`, `F8` = `Shift+F3`.

## Calculator keys

These are the shortcuts from Home. Check the labels at the bottom of other
screens. In the [editors](#apps-f6-or-apps), for example, `F2` saves a file.

| Key | Goes to |
|-----|---------|
| `F1` EDIT | The active graph mode's editor (Y= / PAR / POLAR / SEQ) |
| `F2` WIN | Window settings |
| `F3` MODE | Mode settings, SD boot menu and USB flashing |
| `F4` TRC | Trace — opens the graph if you are not already there |
| `F5` GRPH | Graph, and graph ↔ table from there |
| `HOME` | Back to the home screen |
| `ESC` | Back, or cancel an edit |
| `Alt+P` | Save a screenshot — see [Screenshots](#screenshots) |

Press **`F6`** (`Shift+F1`) at Home for the app launcher. On a continuous
graph the same key opens the CALC menu. In the Python editor, exit any
running script and dismiss its output or drawing before navigating away.

## Screenshots

`Alt+P` saves the current screen, graphs included, as a PNG under
`/picocalc/screenshots/` on the SD card. The status bar names the file for a
couple of seconds, in red if it could not be saved. The message is not in the
picture.

**Graphics drawn by a Python script cannot be captured.** A script draws
straight onto the display, so the calculator has no copy of its picture to
save. `Alt+P` does nothing while a script's drawing is on screen, and while a
script is running it goes to the script like any other key. A script's printed
output can be captured as usual once it finishes.

## Typed commands

Several screens have no key of their own and are opened by typing their name on
the home screen:

| Command | Opens |
|---------|-------|
| `help`, `?` | The built-in help browser |
| `lists`, `list` | Data list editor |
| `stats`, `stat` | Statistics |
| `dist` | Distribution helper |
| `test`, `infer` | Inference (tests, intervals, ANOVA) |
| `plot`, `plots` | Stat plot setup |
| `calc`, `analyze` | Graph analysis menu |
| `mat`, `matrix` | Matrix editor |
| `cas` | CAS menu |
| `apps`, `app` | App launcher (also `F6`) |
| `solve`, `solver` | Numeric equation solver |
| `const`, `constants` | Scientific constants |
| `settings`, `setup` | Standby and brightness settings |
| `standby` | Pause the session until you tap ON/OFF |
| `poweroff` | Shut down completely. Save your work first |
| `bootloader` | Open the OS menu on the SD card once. Keep the card inserted |
| `diag` | Hardware diagnostics |
| `files` | Browse the files for this session |
| `py <statement>` | Runs one line of Python and shows what it printed. State persists between calls, so `py a=6*7` then `py print(a)` works |
| `mode`, `mode <setting>` | Show or change angle, number and display settings |
| `cls` | Clear the screen, keeping input history |
| `clrhist` | Erase all history |

Type `mode` to check your settings. Try `mode deg`, `mode rect` or `mode fix2` to change them.

## Home

Type an expression, `ENTER` to evaluate.

| Key | Action |
|-----|--------|
| `UP` | Recall the last entry |
| `UP` / `DOWN` | Walk the input history |
| `Alt+UP` / `Alt+DOWN` (or `Ctrl+`) | Scroll the history *view* |
| `Alt+ENTER` | Decimal result; on an empty line, redo the last exact result as a decimal |
| `F6` (`Shift+F1`) | App launcher |

Store with `2->a`. **Input is case-sensitive, and variables are lowercase** —
`a`–`z` plus `theta`, with `ans` holding the last result. `e` and `i` are
reserved (Euler's number and the imaginary unit); storing to either is refused
with a message saying so. In a number literal, `e` or `E` is exponent notation:
`1e10`.

Results with a clean closed form appear in amber rather than as a decimal —
`sqrt(8)` as `2√2`, `pi*2` as `2π`, `1/3` as a stacked fraction, `sin(pi/3)` in radians as
`√3/2`. A trailing `>dec` also forces the decimal, and `>frac` asks for a
fraction (denominators up to 10000).

## Mode (`F3`)

Angle (RADIAN / DEGREE), display format (FLOAT / FIX / SCI / ENG) and fix
digits, **graph mode** (FUNC / PARAM / POLAR / SEQ), **number mode**
(REAL / `a+bi` / `r∠θ`) and sequence plot style. Change a value with
`LEFT`, `RIGHT` or `ENTER`. Use `settings` at home for brightness.

To switch systems, save notes and scripts with `F2`, select **Bootloader (SD)**
and press `ENTER`, or type `bootloader` at home. Graphite saves pending
settings and restarts the Pico once into the OS menu. Keep the card inserted.
This needs UF2 Loader and the matching menu at the root of the card
(`BOOT2040.UF2` on Pico 1 or `BOOT2350.UF2` on Pico 2 W). If the menu is
missing or invalid, or saving fails, Graphite stays open and shows an error.

For direct USB flashing, select **USB BOOTSEL** and press `ENTER`. Save
first. Programming a UF2 over USB bypasses the SD menu and its backups.

## Editors (`F1`)

`F1` opens whichever editor matches the active graph mode.

| Key | Action |
|-----|--------|
| `ENTER` | Edit the selected field |
| `SPACE` | Toggle the slot on or off |
| `DEL` | Clear the field |
| `F5` | Graph |

A field that will not parse is drawn in red.

The parametric editor shows six $X_{nT}/Y_{nT}$ pairs — committing an X
expression auto-focuses its empty partner. The polar editor shows
$r_1 \ldots r_6$ with `theta` typed out.

## Window (`F2`)

Mode-aware: adds `Tmin`/`Tmax`/`Tstep` in parametric mode and
`THmin`/`THmax`/`THstep` in polar mode, ahead of the shared x/y fields.
`ENTER` edits a value; `DEL` clears it and starts an empty edit.

## Graph (`F5`)

| Key | Action |
|-----|--------|
| `F4` TRC | Toggle trace |
| `LEFT` / `RIGHT` | Move the trace cursor |
| `UP` / `DOWN` | Next curve, while tracing |
| `-` / `=` | Zoom out / in |
| `S` / `T` | ZStandard / ZTrig |
| `D` / `Q` | ZDecimal / ZSquare |
| `B` | ZBox — pick two corners |
| `F` | ZoomFit — fit y to the curves |
| `Z` | ZoomStat — fit to stat plots |
| `H` | Shade between two expressions |
| `L` | Toggle axis labels |
| `F5` TBL | Value table |
| `Alt+F5` | Split graph \| table |
| `F6` CALC | Analysis menu |

The trace readout changes with the graph mode. **CALC** (`F6`) offers
value, zero, minimum, maximum, intersect, `dy/dx` and numeric integral
in FUNC, PARAM and POLAR. Use `ENTER` at each prompt and `ESC` to cancel.
A zero goes into `ans` and the mode's independent variable (`x`, `t` or
`theta`). See [Tracing and the CALC menu](docs-site/guide/06-tracing-and-calc-menu.md).

## Table (`F5` from the graph)

The first column is `x` in FUNC, `T` in PARAM, `θ` in POLAR and `n` in SEQ.

| Key | Action |
|-----|--------|
| `UP` / `DOWN` | Scroll rows |
| `LEFT` / `RIGHT` | Scroll columns |
| `ENTER` | Add a value (ASK mode) |
| `DEL` | Delete a row (ASK mode) |
| `F2` SETP | Table setup — start, step, AUTO/ASK |
| `Alt+F5` | Split graph \| table |

AUTO mode scrolls infinitely in both directions; ASK mode accumulates the
values you type.

## Split screen (`Alt+F5`)

Graph pane above, table below.

| Key | Action |
|-----|--------|
| `F5` | Switch the focused pane |
| `F4` | Trace, in the graph pane |
| `Alt+F5` or `ESC` | Back to full screen |

Each pane tracks the nearest available sample in the other.

## List editor (`lists`)

| Key | Action |
|-----|--------|
| Arrows | Move between cells |
| `ENTER` or typing | Edit, or append a new row |
| `DEL` | Delete a row |
| `F6` / `F7` (`Shift+F1`/`F2`) | Sort ascending / descending |
| `F8` (`Shift+F3`) | Clear the list |

Six built-in lists $L_1 \ldots L_6$, plus up to 20 named lists. See
[Lists](docs-site/guide/10-lists.md#limits) for size limits.

## Statistics (`stats`)

`UP`/`DOWN` select a row, `LEFT`/`RIGHT` change a value, `ENTER` on the last
row calculates. Scroll results with `UP`/`DOWN`.

## Distributions (`dist`)

`LEFT`/`RIGHT` choose a distribution and function. Continuous distributions
have a PDF, CDF and inverse. Discrete ones have a PMF and CDF.
`ENTER` edits a parameter and `DEL` clears it. `ENTER` on the last row
calculates; the result goes to `ans` and the equivalent function call is shown,
so you can type it directly next time.

## Inference (`test`)

`LEFT`/`RIGHT` cycle the test and its options, `ENTER` edits a field or runs
the test. Where it applies, you choose a **Data** or **Stats** source.

## Stat plots (`plot`)

Three slots: scatter, xy-line, histogram, box, and normal probability. They
draw on the graph screen alongside your functions; `Z` there is ZoomStat.

## Matrices

Type `[A]` … `[J]` directly into an expression, or open `mat` at Home.
Use `TAB` to change slots, `F7` to set dimensions and `ENTER` to edit.
`F8` clears the matrix. See [Matrices](docs-site/guide/13-matrices.md)
for calculations.

## Complex numbers

Expressions like `3+2i` or `sqrt(-4)` evaluate according to the MODE screen's
Number row. In REAL mode a non-real result reports "Non-real result" rather
than `NaN`; `a+bi` and `r∠θ` display the complex value in that form.

## CAS (`cas` from home)

`simplify`, `expand`, `factor`, `diff`, `integ` and `solve` are also ordinary
functions you can call inline — `diff(x^2, x)` works without opening a menu.

## Apps (`F6`, or `apps`)

`F6` at Home opens the launcher. Use `ESC` to go back one level. Leave
a running script or its graphics display with `ESC` before returning Home.

| App | What it does |
|-----|--------------|
| **Notepad** | Plain-text notes under `/picocalc/notes/`. `F2` saves, `F3` loads, `F4` starts a new file |
| **Python** | Write and run MicroPython. Same editor keys as Notepad, plus `F1` RUN. Files live under `/picocalc/programs/` |
| **Files** | Browse files for this session. `ENTER` opens a directory, `F4` renames, `F5` makes a folder, `DEL` asks before deleting |

To delete a file or an empty folder in **Files**, press `DEL`, type `Y`
and press `ENTER`. The same keys work in French. Press `ESC` to cancel,
or type `N` and press `ENTER`.

A star before the filename marks unsaved edits. Save with `F2` **before**
loading another file, pressing `F4` or switching editors. These actions can
replace the buffer without a warning. Choose an unused filename when saving
a new document. If **Loaded (truncated)** appears, keep the original safe
by leaving without saving or running the partial copy.

You can also install scripts with a manifest. See
[your own apps on the SD card](#your-own-apps-on-the-sd-card).

### Python

For a new script, press `F2`, enter an unused name and press `ENTER`.
Once the script has a name, `F1` saves it, runs it and shows what it printed. `ESC` returns to
the editor, `ESC` again leaves for the launcher; `UP`/`DOWN` scroll the output.
An error shows its traceback with the failing line number, and the view scrolls
to it.

`ENTER` after a line ending in `:` indents the next line, as you would expect.

**`ESC` stops a running script** — it raises `KeyboardInterrupt`, so a loop that
never ends is not a reason to power-cycle the machine.

If a script prints more than the output pane holds, the **oldest** lines are
dropped and the header says `(trimmed)`. That keeps the end of the output, which
is where a traceback is.

There is no `import` of your own modules yet, and `open()` raises — files
are reached through `calc.read_file`/`write_file` instead (below). `json` is
available.

For one-off expressions, `py <statement>` on the home screen runs a single line
without leaving the calculator.

### The `calc` module

`import calc` gives a script access to the calculator. Before running
these examples, keep a copy of `a`, `l1`, `[A]` and your graph settings.
The first `calc.plot` clears all seven Y= slots. Set RAD and `a+bi` in
MODE to reproduce the examples.

```python
import calc

calc.eval("2 + 3 * sin(pi/4)")   # 4.121320343559642 in RADIAN mode
calc.eval("2+3i")                 # (2+3j), in a+bi mode
calc.eval("{1,2,3}+1")            # "{2,3,4}" — a list comes back as text

calc.store("a", 42)               # same lowercase variables as at Home
calc.recall("a")                  # 42.0

calc.diff("x^3-2*x", "x")         # "3*x^2 - 2"
calc.integ("sin(x)", "x")         # "-1*cos(x)"
calc.integ("sin(x)", "x", 0, "pi")# 2.0 — bounds make it a number
calc.factor("x^2-4")              # "(x - 2)*(x + 2)"
calc.solve("x^2-4=0", "x")        # ['2', '-2']

calc.c_abs(complex(3, 4))         # 5.0
calc.c_arg(complex(0, 1))         # 1.5707... — always radians

calc.plot("x^2-4")                # writes Y1, returns 1
calc.window(-10, 10, -10, 10)
calc.show_graph()                 # shown when the script finishes

calc.graph_zero("Y1", 0, 5)       # (2.0, 0.0)
calc.graph_max("Y1", -5, 5)       # (x, y) of the maximum
calc.graph_integral("Y1", 0, 3)   # -3.0
calc.graph_deriv("Y1", 2)         # about 4.0
calc.graph_value("Y1", 3)         # (3.0, 5.0)
```

### Lists and matrices

```python
import calc
calc.set_list(1, [2, 4, 4, 4, 5, 5, 7, 9])
calc.get_list(1)                  # [2.0, 4.0, ...]
calc.stat_mean(1)                 # 5.0 — also stat_sum/min/max/stddev
calc.list_append(1, 12.5)         # grows l1 by one

calc.det([[1, 2], [3, 4]])        # -2.0
calc.inverse([[1, 2], [3, 4]])    # [[-2.0, 1.0], [1.5, -0.5]]
m = [[1, 2], [3, 4]]
calc.transpose(m)
calc.rref(m)
calc.eigenvalues([[2, 1], [1, 2]])# [3.0, 1.0] — a flat list
calc.set_matrix("A", [[1, 2], [3, 4]])
calc.get_matrix("A")
```

Lists are the six real `l1`–`l6`, so anything a script writes shows up in the
list editor and in `stats`. Matrices are ordinary nested Python lists, except
for `set_matrix`/`get_matrix`, which read and write the calculator's own
`[A]`–`[J]`.

Use `calc.list_append` for repeated readings. Keeping the data in the
calculator's list storage avoids a growing copy on the Python heap.

**Lists and matrices are saved when the script finishes**, not on every call —
that is what keeps a logging loop fast. The trade is that a script you stop
with `ESC`, or one that fails, loses whatever it had not saved yet.

`calc.eigenvalues` on a large matrix needs more stack than most things, so
call it from the top level of your script rather than from inside a function.

**`calc.plot()` replaces your Y= functions.** The first `plot()` a script runs
clears all seven slots, and later calls fill Y2, Y3 and so on; an eighth is an
error. This is deliberate — it means a script draws what it asks for and not
whatever was left over — but it is **permanent**: graph state is saved, so
your own functions do not come back after a power cycle. Keep anything you
care about in a note before running someone else's plotting script.

Each `py` line at the home screen counts as its own script, so two separate
`py calc.plot(...)` lines leave one curve, not two. Put them on one line, or
in a real script, to get both.

A plot's colour is its slot's colour — Y1 blue, Y2 red, and so on, the same as
the Y= editor shows. `plot()` returns the slot it used.

`calc.eval` takes anything you could type on the home screen, and gives back a
number when the answer is one, a string when it is a list, a matrix or an
algebraic expression.

Keep these limits in mind.

- **Variable names are strict.** One lowercase letter, or `"theta"` or
  `"ans"`. `calc.store("A", 1)` is an error rather than quietly writing
  somewhere else.
- **Some answers depend on the mode.** `calc.solve("x^2+1=0","x")` finds no
  solution in REAL mode and returns `['i', '-1*i']` in a+bi. Angle mode
  applies to `calc.eval` the same way it applies to typing.
- **Keep calculation calls near the top level.** A nested call can fail
  with `Not enough stack for eval` or `Not enough stack for solve()`.
  Calculate first and pass the result down.
- **Avoid building a new expression on every loop iteration.** Repeated
  string construction and parsing can exhaust the Python heap. Use
  ordinary Python operators for loop arithmetic.

### Drawing, keys and files

Choose an unused path for the file example. `write_file` replaces its contents.

```python
import calc
calc.clear_screen("blue")            # the script now owns the screen
calc.draw_rect(30, 50, 260, 140, "white", True)
calc.draw_rect(30, 50, 260, 140, "red")        # outline
calc.draw_line(30, 190, 290, 50, "green")
calc.draw_pixel(160, 160, (255, 140, 0))       # names or (r, g, b)
calc.draw_text(45, 70, "Hello", "black", "white")
calc.text_size("Hello")              # (40, 16)

k = calc.wait_key()                  # blocks; k["name"], k["ch"], k["shift"]…
calc.key_pressed()                   # None if nothing is waiting
calc.key_held("left")                # True while the key is down
name = calc.input("Your name? ")

calc.write_file("/picocalc/data.txt", "hello")
calc.append_file("/picocalc/data.txt", " again")
calc.read_file("/picocalc/data.txt")
calc.file_exists("/picocalc/data.txt")
```

**`clear_screen()` takes over the display.** The drawing stays visible
when the script finishes. Other drawing calls alone still allow the output
pane to appear. **`ESC` gives the screen back** to the editor — and `ESC` also stops
a running script, so a drawing loop that never ends is not a reason to
power-cycle.

**`draw_text` needs a background colour** (it defaults to black). The screen
cannot be read back, so text is drawn as filled character cells rather than
letters floating over whatever was there.

**`k["name"]` is how you read a key that is not a character.** The arrows
are `"up"`, `"down"`, `"left"`, `"right"`; then `"enter"`, `"space"`, `"tab"`,
`"back"`, `"del"`, `"home"`, and `"f1"`–`"f6"`. It is `""` for anything else,
never `None`, so you can compare it without checking first — and it is the
same set of names `calc.key_held()` takes.

**`k["ch"]` covers the control keys too**: `ENTER` is `"\r"`, `BACKSPACE` is
`"\b"`, `TAB` is `"\t"` and `DEL` is `chr(127)`. Everything else printable is
itself, and `None` for keys with no character.

Colours are either a name — `black`, `white`, `blue`, `red`, `green`,
`yellow`, `cyan`, `magenta`, `orange`, `gray` — or an `(r, g, b)` triple.

`calc.read_file` reads the whole file into memory, so it is limited by the
Python heap; a few kilobytes is comfortable, a very large data file is not.

### Your own apps on the SD card

A directory under `/picocalc/apps/` with an `app.txt` in it becomes its own
tile in the launcher, next to Notepad and Python:

```
/picocalc/apps/hello/app.txt
/picocalc/apps/hello/main.py
```

Write one `key=value` pair per line in `app.txt`. Lines starting with `#`
are comments. Spaces around `=` and key capitalization are optional.

```
name=Hello
icon=H
entry=main.py
```

All three have defaults, so **an empty `app.txt` next to a `main.py` is a
working app**: `name` falls back to the directory's name, `entry` to
`main.py`. An `entry` may also be an absolute path, to share one script
between tiles.

Copy a folder from [`examples/apps/`](examples/apps/) into `/picocalc/apps/` on the SD card. `hello`
draws and keeps the screen. `quadratic` writes `a`, `b`, `c` and replaces
all Y= functions with the new plot. `periodic` uses an accompanying CSV.

An app is the same interpreter the `RUN` key uses, on the same calculator —
variables it stores are still there on the home screen afterwards. Two things
differ:

- **`ESC` returns to the launcher**, not to the program editor. An app never
  touches the editor's buffer, so whatever you were writing there is safe.
- **Restart with the SD card inserted** to pick up a newly installed app.

An app that will not start is skipped rather than breaking the launcher, and
says why over USB serial — usually an `entry` naming a file that is not there.
The `Files` app (`F5` makes a folder) can create the directories on-device if
you would rather not take the card out.
