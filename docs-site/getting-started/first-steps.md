# First steps

You have flashed the firmware and you are looking at the home screen. This page
gets you oriented in about five minutes.

## Do a calculation

Type an expression and press `ENTER`.

```
2+3*4                      14
```

Precedence works as you would expect: `*` and `/` before `+` and `-`, and `^`
before both. `^` is right-associative, so `2^3^2` is $2^{(3^2)} = 512$.

Use lowercase for functions, scalar variables and commands. Input is
case-sensitive. Type `sin(0)` for 0. Matrix names such as `[A]` use capitals.

## Exact answers

Try `sqrt(8)`. You get $2\sqrt{2}$ in amber, not a decimal — when a result has a
clean closed form, the calculator shows that form.

Press **`Alt+ENTER`** for the decimal, or add `>dec` to the expression.

## Store a value

```
2->a
a*10
```

The first line stores 2 in `a`. The second gives 20.

Variables are the lowercase letters `a`–`z`, plus `theta`, with `ans` holding
the last result. `e` and `i` are reserved — Euler's number and the imaginary
unit.

## Recall what you typed

`UP` on an empty line brings back the last entry; `UP` and `DOWN` walk through
the history. `Alt+UP` and `Alt+DOWN` scroll the *view* without changing the
input line.

History, variables and graphs are saved automatically in the
[storage selected at startup](../guide/02-variables-and-storage.md#persistence).

## Home screen keys

The function keys depend on the screen. At Home they work as follows.

| Key | Goes to |
|-----|---------|
| `F1` | Editor for the active graph mode (Y= / PAR / POLAR / SEQ) |
| `F2` | Window settings |
| `F3` | Mode settings |
| `F4` | Open the graph and start tracing |
| `F5` | Graph, and graph ↔ table from there |

Plus `HOME` to come back here, and `ESC` to go back or cancel an edit.

On the home screen, `F6` (`Shift+F1`) opens the app launcher.

## Save a screenshot

`Alt+P` saves the screen you are looking at as a PNG, in
`/picocalc/screenshots/` on the SD card. It works on every calculator screen,
graphs included, and the status bar shows the file's name for a moment.

It cannot capture graphics drawn by a
[Python script](../guide/16-micropython.md#taking-over-the-screen).

## Screens you reach by typing

Several screens have no key of their own — type their name on the home screen:

| Type | Get |
|---|---|
| `help` or `?` | The built-in help browser |
| `lists` | The list editor |
| `stats` | Statistics |
| `mat` | The matrix editor |
| `cas` | The CAS menu |
| `diag` | Build ID and hardware diagnostics, including the [SD read check](../guide/02-variables-and-storage.md#check-the-card) |

`help` is the one to remember. It carries the full function catalog, a
per-screen key reference and syntax notes — generated from the same table the
expression parser uses, so it always matches the firmware you are running.

## Graph something

1. At Home, set graph mode to FUNC in `F3` MODE, then return Home.
2. Press `F1` to open Y=. Select an empty slot and press `ENTER`.
3. Type `x^2`, press `ENTER` to accept, then `F5` to graph it.
4. Press `F4` to trace along the curve with `LEFT` and `RIGHT`.
5. Press `S` to reset the window if you get lost.

## Return to UF2 Loader

With the resident loader installed and the matching menu on the SD card,
save any open note or script with **`F2`**. Go Home and type `bootloader`
or choose **`F3` MODE → Bootloader (SD) → Enter**. This opens the menu
once. **USB BOOTSEL** instead opens the Pico's USB programming mode.

## Where next

- [Basic calculations](../guide/01-basic-calculations.md) — the home screen in
  full
- [Graphing](../guide/04-graphing.md) — the Y= editor, colours, shading
- [Function catalog](../reference/function-catalog.md) — built-in functions
