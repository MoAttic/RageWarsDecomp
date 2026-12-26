<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsAlgorithms.md) | [Up](../Home.md) | [Next](UiTransitionsElements.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Curves

This page lists the curve of each motion of [UiTransitionsSpec](UiTransitionsSpec.md).

## Curves

Width and height are shares of the rest size.

- **rows_in, spring_in**: Samples: .667/.063, 1/.063, 1/.385, 1/.714, 1/1.2, 1/1. Ticks: 6. Hold: 2 frames. Evidence: measured.
- **rows_out**: Samples: 1/.667, 1/.333, 1/.046, .667/.046, .333/.046, then 2 bare. Ticks: 5 and 2. Hold: 2 frames. Evidence: measured.
- **calm_in**: Samples: rows_in with height capped at 1. Ticks: 6. Hold: 2 frames. Evidence: measured.
- **main_in, main_out**: Samples: rects in the JSON file. Ticks: 6 and 5. Hold: 2 frames. Evidence: measured.
- **pane_open**: Samples: width +1/3 from 0 to 1, then height +1/3 from .05 to 1.2, then 1. Ticks: 7. Hold: 1 update. Evidence: source.
- **pane_close**: Samples: height -1/3 from 1 to .05, then width -1/3 to 0. Ticks: 6. Hold: 1 update. Evidence: source.
- **door_in**: Samples: outward offset 19.1, 9.6, 0 percent of width. Ticks: 3 drawn of 4. Hold: 2 frames. Evidence: both.
- **door_out**: Samples: 9.6, 19.1, 28.7, gone. Ticks: 4. Hold: 2 frames. Evidence: both.
- **wipe**: Samples: 13 images of one sprite. Ticks: 13. Hold: 1 update. Evidence: source.
- **wipe, trials**: Samples: brightness x frames: 98x3 94x4 82x4 54x4 51x4 35x5 24x4 13x7 9 3. Length: 37 frames. Evidence: measured.
- **wipe, match**: Samples: 97 93x2 82x3 49x3 35x2 24x2 15x7 10 5. Length: 22 frames. Evidence: measured.
- **black_hold**: Samples: black for 20 updates when the screen mode changes, plus load time. Ticks: 20. Hold: 1 update. Evidence: source.
- **dim_cut**: Samples: one step to 14 (resume) or 8 (quit), hold, black, next screen whole. Ticks: varies. Hold: loading. Evidence: measured.
- **fade_linear**: Samples: linear, 36 to 44 frames in, 27 to 37 frames out. Ticks: 18 to 22. Hold: 2 frames. Evidence: measured.
- **fade4**: Samples: four equal alpha steps. Ticks: 4. Hold: 1 update. Evidence: both.
- **fade3**: Samples: alpha doubles on entry and halves on exit. Ticks: 3. Hold: 1 update. Evidence: source.

The first drawn pose of a pane or door equals the source value after two updates.
The film therefore starts at width .667 and at door offset 19.1.
A door moves one quarter of its own width per update, which is 9.57 percent of the picture.

The wipe is a ragged dark shape that rises from the lower left. It is not a flat fade.
Its brightness grid per step is in the JSON file.

## Screens closed from source

- **Match results**: wipe over the finished match, black hold, whole page. Continue plays the wipe again.
- **Trial results**: the same entry and exit. The reward model then fades in and out.
- **Player awards grid**: door screen. Title burst, then grid in 4 alpha steps, then cursor.
- **Name entry**: panel of the Controller Pak page. A held direction repeats after 6 updates.
- **Player create, copy, delete**: panel states of the same page. Panels swap in one update and doors do not move.
- **Trials continue, Trials New Game**: glass panes with band and flicker.
- **Three and four player setup**: the same state machines, with four fixed columns.
- **Next match in a cup**: the wipe, then the match loads. With no stage left, the arena screen opens.

## Source units

- [smp_fade](../Source/Ui/Tsmos/Smp/smp_fade.md) and [smp_slider](../Source/Ui/Tsmos/Smp/smp_slider.md): pane open and close.
- [menuimage](../Source/Frontend/menuimage.md): wipe counter.
- [character](../Source/Menu/character.md): door slide and portrait fade.
- [results](../Source/Achieve/results.md): trial results.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [Source/Achieve/results](../Source/Achieve/results.md), [menuimage](../Source/Frontend/menuimage.md), [Source/Menu/character](../Source/Menu/character.md), [smp_fade](../Source/Ui/Tsmos/Smp/smp_fade.md), [smp_slider](../Source/Ui/Tsmos/Smp/smp_slider.md)
- Used By: [Index](Index.md), [UiTransitionsElements](UiTransitionsElements.md), [UiTransitionsSpec](UiTransitionsSpec.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
