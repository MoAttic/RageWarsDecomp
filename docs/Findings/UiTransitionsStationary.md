<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsSpec.md) | [Up](../Home.md) | Next
<!-- cakeunbake:nav:end -->

# UI Transitions Stationary

This page lists what moves on a menu screen at rest.
Units and screen names are in [UiTransitionsSpec](UiTransitionsSpec.md).

## Stationary FX Parameter Table

| fx_id | parameters | evidence |
|---|---|---|
| scan | 91.5 dark lines per picture height, contrast 22 to 26 percent RMS | measured |
| band | rising refresh band, see below | both |
| flicker | bursts of 1 to 5 flashes, see below | both |
| press_start | triangle wave, period 72 frames | measured |
| cursor_slow | alpha = base + swing x cos(ms / 300), period 1885 ms | source |
| cursor_fast | alpha = 150 + 100 x cos(ms / 200), period 1257 ms | source |
| reward_fade | alpha 10 to 150 by 2 per update, hold 150 updates, back by 2, next reward | source |
| bay | fighter and skull change every 2 frames, arena and trials preview every 4 | measured |

The base and swing of `cursor_slow` are 170 and 70 on character, 150 and 100 on arena, 220 and 30 on statistics.
The cursor of a glass pane does not pulse. It moves in one frame, with no slide.
The rock backdrop is still.

## Rising refresh band

A faint yellow amber band climbs the glass of a resting pane.

| Property | Measured | Source |
|---|---|---|
| Height | 8.3 percent, 18 lines | height of the image widget |
| Edges | linear ramp of 1.0 percent on each side | image content |
| Direction | upward | y decreases |
| Speed | 1 line per 4.9 to 5.2 frames, about 0.09 percent per frame | 1 line per 3 updates |
| Colour | adds red 4, green 3, blue 0 of 255 | widget alpha 15 of 255 |
| Clip | pane rect | pane rect |
| Wrap | not filmed | y returns to the pane height once y plus height is below 0 |

One loop takes 3 x (pane height + band height + 1) updates.
The main menu pane is 127 lines high, so its loop takes 438 updates, about 12 seconds at the measured speed.

The band runs on the main menu, trials menu, player count, Controller Pak root and trials continue panes.
Options, volume, controller and extra options have no band.
It starts when the pane has finished opening. It stops when the pane starts to close.

## Glass flicker

| Property | Source value |
|---|---|
| Rest alpha | 110 of 255 |
| Wait after a burst | 50 updates |
| Chance after the wait | 2 percent per update |
| Mean time between burst starts | about 100 updates |
| Flashes in a burst | 1 to 5, equal chance |
| Flash alpha | rest alpha minus 30 to 69, drawn for each flash |
| Flash length | 1 update |
| Time between flash starts | 1 to 3 updates |

| Measured burst, first frame | Flash centres, frames from the first centre | Lowest scanline contrast, share of rest |
|---|---|---|
| 8892 | 0, 6 | 0.53 |
| 9043 | 0, 8 | 0.55 |
| 9134 | 0, 8 | 0.52 |
| 9465 | 0, 12 | 0.48 |
| 10510 | 0 | 0.60 |

The film shows softer flashes than the code. A dip has shoulders of up to 4 frames, and near dips merge.
Flash centres are 6 to 12 frames apart on film. The code allows 1 to 3 updates. This difference is open.

## Source units

- [smp_flicker](../Source/Ui/Tsmos/Smp/smp_flicker.md): glass and title flicker.
- [title](../Source/Menu/title.md): refresh band on the trials continue pane.
- [menu_choice](../Source/Frontend/menu_choice.md): refresh band on the main menu.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [menu_choice](../Source/Frontend/menu_choice.md), [title](../Source/Menu/title.md), [smp_flicker](../Source/Ui/Tsmos/Smp/smp_flicker.md)
- Used By: [Index](Index.md), [UiTransitionsSpec](UiTransitionsSpec.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
