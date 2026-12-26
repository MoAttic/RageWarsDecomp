<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsSpec.md) | [Up](../Home.md) | Next
<!-- cakeunbake:nav:end -->

# UI Transitions Stationary

This page lists what moves on a menu screen at rest.
Units and screen names are in [UiTransitionsSpec](UiTransitionsSpec.md).

## Effects

- **scan**: 91.5 dark lines per picture height, contrast 22 to 26 percent RMS. Evidence: measured.
- **band**: rising refresh band, see below. Evidence: both.
- **flicker**: bursts of 1 to 5 flashes, see below. Evidence: both.
- **press_start**: triangle wave, period 72 frames. Evidence: measured.
- **cursor_slow**: alpha = base + swing x cos(ms / 300), period 1885 ms. Evidence: source.
- **cursor_fast**: alpha = 150 + 100 x cos(ms / 200), period 1257 ms. Evidence: source.
- **reward_fade**: alpha 10 to 150 by 2 per update, hold 150 updates, back by 2, next reward. Evidence: source.
- **bay**: fighter and skull change every 2 frames, arena and trials preview every 4. Evidence: measured.

The base and swing of `cursor_slow` are 170 and 70 on character, 150 and 100 on arena, 220 and 30 on statistics.
The cursor of a glass pane does not pulse. It moves in one frame, with no slide.
The rock backdrop is still.

## Rising refresh band

A faint yellow amber band climbs the glass of a resting pane.

- **Height**: Measured: 8.3 percent, 18 lines. Source: height of the image widget.
- **Edges**: Measured: linear ramp of 1.0 percent on each side. Source: image content.
- **Direction**: Measured: upward. Source: y decreases.
- **Speed**: Measured: 1 line per 4.9 to 5.2 frames, about 0.09 percent per frame. Source: 1 line per 3 updates.
- **Colour**: Measured: adds red 4, green 3, blue 0 of 255. Source: widget alpha 15 of 255.
- **Clip**: Measured: pane rect. Source: pane rect.
- **Wrap**: Measured: not filmed. Source: y returns to the pane height once y plus height is below 0.

One loop takes 3 x (pane height + band height + 1) updates.
The main menu pane is 127 lines high, so its loop takes 438 updates, about 12 seconds at the measured speed.

The band runs on the main menu, trials menu, player count, Controller Pak root and trials continue panes.
Options, volume, controller and extra options have no band.
It starts when the pane has finished opening. It stops when the pane starts to close.

## Glass flicker

- **Rest alpha**: 110 of 255.
- **Wait after a burst**: 50 updates.
- **Chance after the wait**: 2 percent per update.
- **Mean time between burst starts**: about 100 updates.
- **Flashes in a burst**: 1 to 5, equal chance.
- **Flash alpha**: rest alpha minus 30 to 69, drawn for each flash.
- **Flash length**: 1 update.
- **Time between flash starts**: 1 to 3 updates.

These bursts were filmed. Each entry starts with the first frame of the burst.

- **8892**: Flash centres, frames from the first centre: 0, 6. Lowest scanline contrast, share of rest: 0.53.
- **9043**: Flash centres, frames from the first centre: 0, 8. Lowest scanline contrast, share of rest: 0.55.
- **9134**: Flash centres, frames from the first centre: 0, 8. Lowest scanline contrast, share of rest: 0.52.
- **9465**: Flash centres, frames from the first centre: 0, 12. Lowest scanline contrast, share of rest: 0.48.
- **10510**: Flash centres, frames from the first centre: 0. Lowest scanline contrast, share of rest: 0.60.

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
