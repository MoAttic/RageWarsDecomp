<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsCurves.md) | [Up](../Home.md) | [Next](UiTransitionsSpec.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Elements

This page lists the order in which elements appear.
Units and screen names are in [UiTransitionsSpec](UiTransitionsSpec.md).

## Appearance order

`first_visible_tick` counts updates from the first drawn pose. Alpha is in percent unless an entry says otherwise.
Defaults are alpha 100, overshoot 1.0, no curve and no clip. Curves are in [UiTransitionsCurves](UiTransitionsCurves.md).

- **panes, entry: glass, scanlines, rows, cursor**: First tick: 0. Curve: rows_in. Overshoot: 1.2. Clip: scale about picture centre.
- **main_menu, pak_root, entry: glass**: First tick: 0. Curve: main_in, calm_in. Clip: own rect.
- **panes, rest: band**: First tick: 6. Curve: band. Clip: pane rect.
- **panes, exit: glass, rows, cursor**: First tick: 0. Curve: rows_out. Clip: gone after tick 4.
- **panes, exit: bare backdrop**: First tick: 5. Clip: whole picture.
- **door screens, entry: doors**: First tick: 0. Curve: door_in. Clip: screen edge.
- **door screens, entry: glass between doors**: First tick: 2. Clip: between doors.
- **door screens, entry: title**: First tick: 3. Alpha: burst of 4 flashes. Curve: flicker. Clip: title rect.
- **door screens, exit: title, cursor**: First tick: hidden before tick 0. Alpha: 0.
- **door screens, exit: doors**: First tick: 0. Curve: door_out. Clip: screen edge.
- **character: portraits, cursor**: First tick: 9.5, 10.5, 12, 13. Alpha: 25, 50, 75, 100. Curve: fade4. Clip: grid cells.
- **character: fighter bay**: First tick: 13. Clip: bay.
- **statistics: award grid cells**: First tick: after the title burst. Alpha: 27, 54, 81, 110 of 255. Curve: fade4. Clip: grid cells.
- **statistics: award grid backing**: First tick: after the title burst. Alpha: 25, 50, 75, 100 of 255. Curve: fade4. Clip: grid rect.
- **statistics: cursor frame**: First tick: after the grid. Alpha: 220 of 255. Curve: cursor_slow. Clip: 2 pixels outside the cell.
- **trials_tree: tree art**: First tick: 2. Clip: between doors.
- **trials_tree: portrait**: First tick: 14. Clip: bay.
- **arena, entry: catalogue**: First tick: after the title burst. Alpha: 22, 46, 65 of 255. Curve: fade3. Clip: catalogue rect.
- **arena to match_options: catalogue**: First tick: 0. Alpha: 32, 16, 8 of 255. Curve: fade3. Clip: catalogue rect.
- **pak_page: side parts**: First tick: 0. Curve: door_in. Clip: screen edge.
- **pak_page: player panels**: First tick: after the title burst. Alpha: 150 of 255. Clip: own column.
- **match_results, trial_results: page**: First tick: after wipe and black_hold. Curve: cut.
- **trial_results: reward model**: First tick: first rest update. Alpha: 10 to 150 of 255. Curve: reward_fade. Clip: preview rect.
- **pause_options: page**: First tick: 0. Curve: cut.
- **pause_options: arena bay**: First tick: 2. Curve: cut. Clip: bay.

The title burst of a door screen lasts 4 to 10 updates, because each hold is random.
The portrait delay of the character screen therefore varies between visits. The entry shows one filmed visit.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [UiTransitionsSpec](UiTransitionsSpec.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
