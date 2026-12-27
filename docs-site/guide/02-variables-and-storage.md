# 2. Variables and storage

## Storing a value

The store operator is `->`:

```
2->a
a*10
```

The first line stores 2 in `a`. The second gives 20.

## Which names you can use

Variables are the **lowercase** letters `a` through `z`, plus `theta`. Input is
case-sensitive, so `2->A` reports `Variables are lowercase a-z`.

Two letters are reserved and cannot be stored into:

| Name | Why |
|---|---|
| `e` | Euler's number, $2.718\ldots$ |
| `i` | The imaginary unit |

Storing to either is refused with a message saying so — `e is reserved
(Euler's e)` — rather than failing silently. That leaves 24 free letters plus
`theta`.

`theta` is spelled out in full. It exists because polar graphing uses it as the
independent variable, but you can store to it like any other variable.

## `ans`

`ans` always holds the most recent result. It updates on every evaluation, so
it is a convenience rather than storage — if you want to keep a value, put it
in a letter.

```
5*4                        20
ans+2                      22
ans->b
```

## Variables and graphs

Drawing a curve temporarily changes its independent variable and restores it
after sampling. A successful CALC operation stores the location in `x`, `t`
or `theta`, depending on the mode. For example, finding a zero in function
mode writes the root to both `x` and `ans`. Copy a value you want to keep
to another letter first.

## Persistence

Graphite chooses where to save your work **at startup**.

| Start with | Where Graphite reads and saves your work |
|---|---|
| An SD card | The card |
| No card | The Pico's internal flash |

This includes variables, history, graph data, lists, matrices, notes,
programs and files. Calculator data saves automatically. In Notepad and
the Python editor, press **`F2`** to save. Watch for storage errors before
turning the device off.

Restart to switch between the two sets of files. They stay separate, with
no automatic copying or merging. Inserting a card during an internal
session still lets you take screenshots and return to UF2 Loader once
the card mounts. Removing a card or encountering an SD error during an
SD session will not redirect a save to flash. Keep the card inserted.

- **Preferences** always use internal flash. These include the LCD level,
  standby delay, angle and number modes, display format, digits, graph
  mode and sequence style. On first use of this format, preferences start
  at their defaults. An old `settings.dat` on the card is left untouched
  and ignored.
- **Screenshots** always require an SD card. Press `Alt+P` to save a PNG
  under `/picocalc/screenshots/`.
- **Changing firmware** can overwrite internal data. Use the
  [current storage-aware UF2 Loader](../getting-started/build-and-flash.md#install-with-uf2-loader)
  and keep the same card and its `UF2Loader/` folder for backups and restores.

### Check the card

At Home, type `diag`. **`SD card: OK (readable)`** confirms that Graphite
can read the root directory. During an SD session the check creates
`/picocalc/` if needed. No test file is written. A full or write-protected
card may still pass the read check. Confirm that the editor shows
**Saved** when you press **`F2`**.

## Lists and matrices are stored differently

`l1` through `l6`, named lists, and the matrices `[A]` through `[J]` are not
letter variables and do not compete with them for names. They have their own
storage and their own editors:

```
{1,2,3}->l1
{1,2}->costs
```

See [Lists](10-lists.md) and [Matrices](13-matrices.md).

## Constants

`pi` and `e` are built in. Scientific and unit constants are available through
`convert` and the constants catalog — see
[Functions and the catalog](03-functions-and-catalog.md).

Remember that `e` alone is Euler's number, but `e` inside a numeric literal is
exponent notation: `1e10` is $10^{10}$, a single number, not `1 * e * 10`.
