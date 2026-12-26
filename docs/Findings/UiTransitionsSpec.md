<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsElements.md) | [Up](../Home.md) | [Next](UiTransitionsStationary.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Specification

This page states how each menu screen enters, leaves and rests. Three pages hold the details.

- [UiTransitionsElements](UiTransitionsElements.md): element appearance order and motion curves.
- [UiTransitionsStationary](UiTransitionsStationary.md): scanlines, refresh band, flicker and pulses.
- [UiTransitionsAlgorithms](UiTransitionsAlgorithms.md): C code for each motion.
- [ui-transitions.json](../Artifacts/ui-transitions.json): sample data.

## Sources and units

- **Measured**: one emulator capture of the original game at 60 pictures per second.
- **Source**: the decompiled menu code. Counts are exact in updates. Those screens were not filmed.

| Unit | Meaning |
|---|---|
| frame | one picture of the capture, 1/60 second |
| update | one call of the menu update handler |
| percent | share of the active picture, without the black border |
| line | one line of the active picture, 0.45 percent of its height |

The active picture is 284 by 222 pixels in screen mode 0.
An update lasts 2 frames in most pane and door motion. Holds of 1 and 3 frames also occur.
At rest the band speed gives about 1.7 frames per update. The match wipe gives the same rate.

## Motion rules

| Property | Finding | Evidence |
|---|---|---|
| Smear | none. Both frames of a pose are the same picture | measured |
| Squash and stretch | the pane and its rows scale in width, then in height | both |
| Overshoot | height reaches 1.2 for one update | both |
| Rotation and tilt | none. Side edges stay within 1.2 degrees of vertical | measured |
| Easing | none. Steps are equal in size | both |
| Blending | none. A pose holds for its whole update | measured |
| Pane fade | none. Glass opacity is constant during motion | measured |
| Scale centre | the picture centre, not the pane centre | measured |

## Per-screen State Table

The number is the screen index of the handler tables. `step_hz` is 30 on every row.

| screen_id | menu_type | entry_curve_id | exit_curve_id | stationary_fx | sweep_to_black_frames | evidence |
|---|---|---|---|---|---|---|
| title, 24 | page | fade_linear | cut | press_start | 0 | measured |
| main_menu, 3 | pane | main_in | main_out | scan, band, flicker | 0 | both |
| options, 4 | pane | spring_in | rows_out | scan, flicker | 0 | both |
| controller, 5 | pane | spring_in | rows_out | scan, flicker | 0 | both |
| volume, 6 | pane | spring_in | rows_out | scan, flicker | 0 | both |
| trials_menu, 9 | pane | pane_open | pane_close | band, flicker | 0 | source |
| player_count, 26 | pane | pane_open | pane_close | band, flicker | 0 | source |
| pak_root, 27 | pane | calm_in | rows_out | scan, band, flicker | 0 | both |
| extra_options, 28 | pane | pane_open | pane_close | flicker | 0 | source |
| trials_continue, 30 | pane | pane_open | pane_close | band, flicker | 0 | source |
| character, 7 | doors | door_in | door_out | scan, bay, cursor_slow | 0 | both |
| weapon, 8 | doors | door_in | door_out | scan, bay | 0 | both |
| trials_tree, 10 | doors | door_in | door_out, wipe | scan, bay, cursor_fast | 37 | both |
| two_player_trials, 15 | doors | door_in | door_out, wipe | cursor_fast | not filmed | source |
| statistics, 16 | doors | door_in | door_out | cursor_slow | 0 | source |
| pak_page, 19 | doors | door_in | door_out | scan, cursor_fast | 0 | both |
| arena, 20 | doors | door_in | door_out | scan, bay, cursor_slow | 0 | both |
| match_options, 21 | doors, held | cut | cut | scan | 0 | measured |
| rumble_notice, 25 | doors, held | cut | wipe | scan | 22 | both |
| pause, 1 | overlay | cut | dim_cut | none | 0 | measured |
| pause_options, 22 | doors | wipe, black_hold, cut | dim_cut | scan | 20 on entry | both |
| quit_confirm, 31 | overlay | cut | wipe | none | not filmed | source |
| next_match, 32 | overlay | cut | wipe | none | not filmed | source |
| leave_prompt, 33 | overlay | cut | cut | none | 0 | source |
| match_results, 17 | page | wipe, black_hold, cut | wipe | not filmed | not filmed | source |
| trial_results, 18 | page | wipe, black_hold, cut | wipe | reward_fade | not filmed | source |
| team_select, level_intro | overlay | fade_linear | fade_linear | none | 0 | measured |

Quit to menu was filmed as `dim_cut`, with one step to 8 percent brightness.
The code of screen 31 draws the wipe image on its exit. The two sources disagree on that change.

The code of screen 22 also slides its doors. The film shows the whole page at once after the black hold.

## Remaining footage

The motion of these screens is known from source, except where the table says otherwise.

| Screen or change | Not filmed |
|---|---|
| Match results, trial results | frame times of wipe and black hold, rest picture |
| Player awards grid | frame times, rest picture |
| Name entry, player create, copy, delete | frame times, rest picture |
| Trials New Game, trials continue, player count, extra options | pane rects, frame times |
| Next match in a cup, quit question | wipe frame times |
| Win and lose cards of a trial | motion and picture, with no source count |
| Three and four player pause layouts | panel positions |
| Band wrap | one pane at rest for more than 12 seconds |

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [UiTransitionsAlgorithms](UiTransitionsAlgorithms.md), [UiTransitionsElements](UiTransitionsElements.md), [UiTransitionsStationary](UiTransitionsStationary.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
