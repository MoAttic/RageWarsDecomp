<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsElements.md) | [Up](../Home.md) | [Next](UiTransitionsStationary.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Specification

This page states how each menu screen enters, leaves and rests. Four pages hold the details.

- [UiTransitionsElements](UiTransitionsElements.md): element appearance order.
- [UiTransitionsCurves](UiTransitionsCurves.md): motion curves and transitions known from source.
- [UiTransitionsStationary](UiTransitionsStationary.md): scanlines, refresh band, flicker and pulses.
- [UiTransitionsAlgorithms](UiTransitionsAlgorithms.md): C code for each motion.
- [ui-transitions.json](../Artifacts/ui-transitions.json): sample data and the full tables.

## Sources and units

- **Measured**: one emulator capture of the original game at 60 pictures per second.
- **Source**: the decompiled menu code. Counts are exact in updates. Those screens were not filmed.

- **frame**: one picture of the capture, 1/60 second.
- **update**: one call of the menu update handler.
- **percent**: share of the active picture, without the black border.
- **line**: one line of the active picture, 0.45 percent of its height.

The active picture is 284 by 222 pixels in screen mode 0.
An update lasts 2 frames in most pane and door motion. Holds of 1 and 3 frames also occur.
At rest the band speed gives about 1.7 frames per update. The match wipe gives the same rate.

## Motion rules

- **Smear**: none. Both frames of a pose are the same picture. Evidence: measured.
- **Squash and stretch**: the pane and its rows scale in width, then in height. Evidence: both.
- **Overshoot**: height reaches 1.2 for one update. Evidence: both.
- **Rotation and tilt**: none. Side edges stay within 1.2 degrees of vertical. Evidence: measured.
- **Easing**: none. Steps are equal in size. Evidence: both.
- **Blending**: none. A pose holds for its whole update. Evidence: measured.
- **Pane fade**: none. Glass opacity is constant during motion. Evidence: measured.
- **Scale centre**: the picture centre, not the pane centre. Evidence: measured.

## Per-screen states

The number is the screen index of the handler tables. The step rate is 30 Hz on every screen.
An entry without a rest effect or a sweep has none.

- **title, 24**: Type: page. Entry: fade_linear. Exit: cut. Rest: press_start. Evidence: measured.
- **main_menu, 3**: Type: pane. Entry: main_in. Exit: main_out. Rest: scan, band, flicker. Evidence: both.
- **options, 4**: Type: pane. Entry: spring_in. Exit: rows_out. Rest: scan, flicker. Evidence: both.
- **controller, 5**: Type: pane. Entry: spring_in. Exit: rows_out. Rest: scan, flicker. Evidence: both.
- **volume, 6**: Type: pane. Entry: spring_in. Exit: rows_out. Rest: scan, flicker. Evidence: both.
- **trials_menu, 9**: Type: pane. Entry: pane_open. Exit: pane_close. Rest: band, flicker. Evidence: source.
- **player_count, 26**: Type: pane. Entry: pane_open. Exit: pane_close. Rest: band, flicker. Evidence: source.
- **pak_root, 27**: Type: pane. Entry: calm_in. Exit: rows_out. Rest: scan, band, flicker. Evidence: both.
- **extra_options, 28**: Type: pane. Entry: pane_open. Exit: pane_close. Rest: flicker. Evidence: source.
- **trials_continue, 30**: Type: pane. Entry: pane_open. Exit: pane_close. Rest: band, flicker. Evidence: source.
- **character, 7**: Type: doors. Entry: door_in. Exit: door_out. Rest: scan, bay, cursor_slow. Evidence: both.
- **weapon, 8**: Type: doors. Entry: door_in. Exit: door_out. Rest: scan, bay. Evidence: both.
- **trials_tree, 10**: Type: doors. Entry: door_in. Exit: door_out, wipe. Rest: scan, bay, cursor_fast. Sweep to black: 37 frames. Evidence: both.
- **two_player_trials, 15**: Type: doors. Entry: door_in. Exit: door_out, wipe. Rest: cursor_fast. Sweep to black: not filmed. Evidence: source.
- **statistics, 16**: Type: doors. Entry: door_in. Exit: door_out. Rest: cursor_slow. Evidence: source.
- **pak_page, 19**: Type: doors. Entry: door_in. Exit: door_out. Rest: scan, cursor_fast. Evidence: both.
- **arena, 20**: Type: doors. Entry: door_in. Exit: door_out. Rest: scan, bay, cursor_slow. Evidence: both.
- **match_options, 21**: Type: doors, held. Entry: cut. Exit: cut. Rest: scan. Evidence: measured.
- **rumble_notice, 25**: Type: doors, held. Entry: cut. Exit: wipe. Rest: scan. Sweep to black: 22 frames. Evidence: both.
- **pause, 1**: Type: overlay. Entry: cut. Exit: dim_cut. Evidence: measured.
- **pause_options, 22**: Type: doors. Entry: wipe, black_hold, cut. Exit: dim_cut. Rest: scan. Sweep to black: 20 frames on entry. Evidence: both.
- **quit_confirm, 31**: Type: overlay. Entry: cut. Exit: wipe. Sweep to black: not filmed. Evidence: source.
- **next_match, 32**: Type: overlay. Entry: cut. Exit: wipe. Sweep to black: not filmed. Evidence: source.
- **leave_prompt, 33**: Type: overlay. Entry: cut. Exit: cut. Evidence: source.
- **match_results, 17**: Type: page. Entry: wipe, black_hold, cut. Exit: wipe. Rest: not filmed. Sweep to black: not filmed. Evidence: source.
- **trial_results, 18**: Type: page. Entry: wipe, black_hold, cut. Exit: wipe. Rest: reward_fade. Sweep to black: not filmed. Evidence: source.
- **team_select, level_intro**: Type: overlay. Entry: fade_linear. Exit: fade_linear. Evidence: measured.

Quit to menu was filmed as `dim_cut`, with one step to 8 percent brightness.
The code of screen 31 draws the wipe image on its exit. The two sources disagree on that change.

The code of screen 22 also slides its doors. The film shows the whole page at once after the black hold.

## Remaining footage

The motion of these screens is known from source, except where an entry says otherwise.

- **Match results, trial results**: frame times of wipe and black hold, rest picture.
- **Player awards grid**: frame times, rest picture.
- **Name entry, player create, copy, delete**: frame times, rest picture.
- **Trials New Game, trials continue, player count, extra options**: pane rects, frame times.
- **Next match in a cup, quit question**: wipe frame times.
- **Win and lose cards of a trial**: motion and picture, with no source count.
- **Three and four player pause layouts**: panel positions.
- **Band wrap**: one pane at rest for more than 12 seconds.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [UiTransitionsAlgorithms](UiTransitionsAlgorithms.md), [UiTransitionsCurves](UiTransitionsCurves.md), [UiTransitionsElements](UiTransitionsElements.md), [UiTransitionsStationary](UiTransitionsStationary.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
