# 15. Apps and programming

Use Notepad to write text, Files to browse folders and the Python editor
to write and run scripts. [Chapter 16](16-micropython.md) introduces
MicroPython and the calculator's `calc` module.

## The launcher

At Home, press **`Shift+F1`** (`F6`) or type `apps`.

Save an open note or program with **`F2`** before leaving. Use `ESC` to
go back one level and `HOME` to return to the calculator. Exit a running
script or its graphics display with `ESC` first.

| App | What it is |
|---|---|
| **Notepad** | Plain-text notes, stored under `/picocalc/notes/` |
| **Python** | Write and run MicroPython, stored under `/picocalc/programs/` |
| **Files** | Browse and manage the active storage |

The launcher can also list up to 16 apps from `/picocalc/apps/`. See
[Installing an app](#installing-an-app) below.

## The text editor

Notepad and the Python editor are the *same* editor, so the keys carry over.

| Key | Action |
|---|---|
| **`F2`** | Save |
| **`F3`** | Load |
| **`F4`** | New file |
| **`F1`** | Run (Python editor only) |

Press **`F2`** before loading another file or starting a new one. Give a
new file an unused name and confirm with `ENTER`. If you see **Loaded
(truncated)**, only part of the file fit in the editor. Leave without
saving or running it, since either can overwrite the original.

Both editors carry indentation onto the next line. In Python, a line
ending in `:` adds another indentation level.

## Files

The browser opens the [storage selected at startup](02-variables-and-storage.md#persistence).

| Key | Action |
|---|---|
| **`UP`/`DOWN`** | Select an entry |
| **`ENTER`** | Open a folder, or open a file in its app |
| **`LEFT`** or **`ESC`** | Up one folder; `ESC` at the top leaves |
| **`HOME`** | Leave from any depth |
| **`F2`** | CUT — mark for moving |
| **`F3`** | MOVE — move it here |
| **`F4`** | REN — rename |
| **`F5`** | MKDIR — new folder |
| **`DEL`** | Delete a file or empty folder with `Y` then `ENTER`. Cancel with `ESC` or `N` then `ENTER` |

Moving is a two-step: select a file, `F2` to mark it, navigate to where you
want it, `F3` to drop it there.

`ENTER` on a file opens it in the app that owns its type — a `.py` file opens
in the Python editor, a note in Notepad — so the browser doubles as the way to
reopen your own work.

## Running a script

In the Python editor, **`F1`** saves and runs a named file. For a new
file, enter a name and confirm with `ENTER` to save it, then press
`F1` again to run. The output pane shows what the script printed.

- **`ESC`** returns to the editor; `ESC` again leaves for the launcher.
- **`UP`/`DOWN`** scroll the output.
- An error shows its traceback with the failing line number, and the view
  scrolls to it.

If a script prints more than the pane holds, the **oldest** lines are dropped
and the header says `(trimmed)`. That is deliberate: it keeps the *end* of the
output, which is where a traceback is.

### Stopping a script

**`ESC` stops a running script.** It raises `KeyboardInterrupt`, so a loop that
never ends is not a reason to power-cycle the machine.

A script can ask to receive `ESC` as an ordinary key instead — see
[`calc.capture_esc`](16-micropython.md#taking-over-the-screen) — which is how
an app uses `ESC` for "back one level". Even then you are not locked out: **two
unread presses interrupt it regardless**, so a script that has stopped
responding is always killable.

### One-off lines

For a single statement you do not need the editor at all. On the home screen:

```
py print(2 + 2)
```

This prints `4`. A bare expression such as `py 2 + 2` runs without
printing its value and shows `ok`.

## Installing an app

For a first app, copy the repository's `examples/apps/hello/` directory
to `/picocalc/apps/` on the SD card. Keep these two files together.

```
/picocalc/apps/hello/app.txt
/picocalc/apps/hello/main.py
```

Start Graphite with that card inserted and open the launcher. Each
valid manifest creates a launcher entry. Read a script before running
it, especially if it changes files, variables or Y= slots.

## What the calculator still does without a script

Not everything that looks like a programming problem needs one:

- **`seq`** applies an expression across a range and collects the results into
  a list, which handles most "do this for every value of $x$" tasks:

  ```
  seq(x^2,x,1,10,1)->l1
  ```

- **Element-wise list arithmetic** applies a formula to a whole dataset at once
  — see [Lists](10-lists.md).
- **Sequence graph mode** evaluates recurrences, including ones that refer to
  their own earlier terms. See
  [Parametric, polar and sequence](08-parametric-polar-sequence.md).
- **Regression Store-to** writes a fitted model into a Y= slot as a working
  expression — see [Statistics](11-statistics.md).
- **The CAS** does symbolic manipulation directly.

Reach for a script when you need something these cannot express — a user
interface, a loop with state, a dataset read from a file — rather than as the
default way to do arithmetic.
