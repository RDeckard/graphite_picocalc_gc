# 9. Split screen

Split screen shows the graph above and the value table below, with the two kept
in sync.

Open it with **`Alt+F5`** from either the graph or the table.

| Key | Action |
|-----|--------|
| `F5` | Switch which pane has focus |
| `F4` | Trace, in the graph pane |
| `Alt+F5` or `ESC` | Back to full screen |

## Matching the cursor and the table

Moving the cursor selects a nearby table row, and selecting a row moves
the cursor to a nearby graph sample. Check the displayed coordinates.
The table step and graph sampling interval can differ.

## Working in it

Only one pane takes arrow keys at a time; `F5` moves focus between them. The
focused pane is indicated on screen.

- **Graph pane focused**: arrows move the trace cursor, and the table follows.
- **Table pane focused**: arrows scroll rows and columns, and the cursor
  follows.

Both panes are smaller than the full-screen versions, so the graph shows less
detail and the table fewer rows. For close work on one or the other, go back to
full screen — the split is for relating them, not for replacing either.

## Find a crossing

To find where a continuous function reaches 3, graph `f(x)-3`,
substituting your expression for `f(x)`. For example, enter `x^2-3`.

1. Open split screen with `Alt+F5`.
2. Trace with `F4` and move near a crossing of the horizontal axis.
3. Look for nearby table values of opposite signs.
4. Return to the full graph. Use CALC's **zero** with those bounds and
   a guess near the crossing. See [Tracing and the CALC menu](06-tracing-and-calc-menu.md).
