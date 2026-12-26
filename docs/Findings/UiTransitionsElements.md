<!-- cakeunbake:nav:begin -->
[Prev](UiTransitionsAlgorithms.md) | [Up](../Home.md) | [Next](UiTransitionsSpec.md)
<!-- cakeunbake:nav:end -->

# UI Transitions Elements

This page lists the order in which elements appear, and the curve of each motion.
Units and screen names are in [UiTransitionsSpec](UiTransitionsSpec.md).

## Per-element Appearance Order Table

`first_visible_tick` counts updates from the first drawn pose. Alpha is in percent unless a row says otherwise.

| screen_id | element_group | first_visible_tick | alpha_steps | curve_id | overshoot_factor | scissor_or_clip_rule |
|---|---|---|---|---|---|---|
| panes, entry | glass, scanlines, rows, cursor | 0 | 100 | rows_in | 1.2 | scale about picture centre |
| main_menu, pak_root, entry | glass | 0 | 100 | main_in, calm_in | 1.0 | own rect |
| panes, rest | band | 6 | 100 | band | 1.0 | pane rect |
| panes, exit | glass, rows, cursor | 0 | 100 | rows_out | 1.0 | gone after tick 4 |
| panes, exit | bare backdrop | 5 | 100 | none | 1.0 | whole picture |
| door screens, entry | doors | 0 | 100 | door_in | 1.0 | screen edge |
| door screens, entry | glass between doors | 2 | 100 | none | 1.0 | between doors |
| door screens, entry | title | 3 | burst of 4 flashes | flicker | 1.0 | title rect |
| door screens, exit | title, cursor | hidden before tick 0 | 0 | none | 1.0 | none |
| door screens, exit | doors | 0 | 100 | door_out | 1.0 | screen edge |
| character | portraits, cursor | 9.5, 10.5, 12, 13 | 25, 50, 75, 100 | fade4 | 1.0 | grid cells |
| character | fighter bay | 13 | 100 | none | 1.0 | bay |
| statistics | award grid cells | after the title burst | 27, 54, 81, 110 of 255 | fade4 | 1.0 | grid cells |
| statistics | award grid backing | after the title burst | 25, 50, 75, 100 of 255 | fade4 | 1.0 | grid rect |
| statistics | cursor frame | after the grid | 220 of 255 | cursor_slow | 1.0 | 2 pixels outside the cell |
| trials_tree | tree art | 2 | 100 | none | 1.0 | between doors |
| trials_tree | portrait | 14 | 100 | none | 1.0 | bay |
| arena, entry | catalogue | after the title burst | 22, 46, 65 of 255 | fade3 | 1.0 | catalogue rect |
| arena to match_options | catalogue | 0 | 32, 16, 8 of 255 | fade3 | 1.0 | catalogue rect |
| pak_page | side parts | 0 | 100 | door_in | 1.0 | screen edge |
| pak_page | player panels | after the title burst | 150 of 255 | none | 1.0 | own column |
| match_results, trial_results | page | after wipe and black_hold | 100 | cut | 1.0 | none |
| trial_results | reward model | first rest update | 10 to 150 of 255 | reward_fade | 1.0 | preview rect |
| pause_options | page | 0 | 100 | cut | 1.0 | none |
| pause_options | arena bay | 2 | 100 | cut | 1.0 | bay |

The title burst of a door screen lasts 4 to 10 updates, because each hold is random.
The portrait delay of the character screen therefore varies between visits. The table shows one filmed visit.

## Curve Parameter Table

Width and height are shares of the rest size.

| curve_id | samples or closed form | duration_ticks | hold_frames | evidence |
|---|---|---|---|---|
| rows_in, spring_in | .667/.063, 1/.063, 1/.385, 1/.714, 1/1.2, 1/1 | 6 | 2 | measured |
| rows_out | 1/.667, 1/.333, 1/.046, .667/.046, .333/.046, then 2 bare | 5 and 2 | 2 | measured |
| calm_in | rows_in with height capped at 1 | 6 | 2 | measured |
| main_in, main_out | rects in the JSON file | 6 and 5 | 2 | measured |
| pane_open | width +1/3 from 0 to 1, then height +1/3 from .05 to 1.2, then 1 | 7 | 1 update | source |
| pane_close | height -1/3 from 1 to .05, then width -1/3 to 0 | 6 | 1 update | source |
| door_in | outward offset 19.1, 9.6, 0 percent of width | 3 drawn of 4 | 2 | both |
| door_out | 9.6, 19.1, 28.7, gone | 4 | 2 | both |
| wipe | 13 images of one sprite | 13 | 1 update | source |
| wipe, trials | brightness x frames: 98x3 94x4 82x4 54x4 51x4 35x5 24x4 13x7 9 3 | 37 frames | listed | measured |
| wipe, match | 97 93x2 82x3 49x3 35x2 24x2 15x7 10 5 | 22 frames | listed | measured |
| black_hold | black for 20 updates when the screen mode changes, plus load time | 20 | 1 update | source |
| dim_cut | one step to 14 (resume) or 8 (quit), hold, black, next screen whole | varies | loading | measured |
| fade_linear | linear, 36 to 44 frames in, 27 to 37 frames out | 18 to 22 | 2 | measured |
| fade4 | four equal alpha steps | 4 | 1 update | both |
| fade3 | alpha doubles on entry and halves on exit | 3 | 1 update | source |

The first drawn pose of a pane or door equals the source value after two updates.
The film therefore starts at width .667 and at door offset 19.1.
A door moves one quarter of its own width per update, which is 9.57 percent of the picture.

The wipe is a ragged dark shape that rises from the lower left. It is not a flat fade.
Its brightness grid per step is in the JSON file.

## Screens closed from source

| Screen or change | Behaviour |
|---|---|
| Match results | wipe over the finished match, black hold, whole page. Continue plays the wipe again |
| Trial results | the same entry and exit. The reward model then fades in and out |
| Player awards grid | door screen. Title burst, then grid in 4 alpha steps, then cursor |
| Name entry | panel of the Controller Pak page. A held direction repeats after 6 updates |
| Player create, copy, delete | panel states of the same page. Panels swap in one update and doors do not move |
| Trials continue, Trials New Game | glass panes with band and flicker |
| Three and four player setup | the same state machines, with four fixed columns |
| Next match in a cup | the wipe, then the match loads. With no stage left, the arena screen opens |

## Source units

- [smp_fade](../Source/Ui/Tsmos/Smp/smp_fade.md) and [smp_slider](../Source/Ui/Tsmos/Smp/smp_slider.md): pane open and close.
- [menuimage](../Source/Frontend/menuimage.md): wipe counter.
- [character](../Source/Menu/character.md): door slide and portrait fade.
- [results](../Source/Achieve/results.md): trial results.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: [Source/Achieve/results](../Source/Achieve/results.md), [menuimage](../Source/Frontend/menuimage.md), [Source/Menu/character](../Source/Menu/character.md), [smp_fade](../Source/Ui/Tsmos/Smp/smp_fade.md), [smp_slider](../Source/Ui/Tsmos/Smp/smp_slider.md)
- Used By: [Index](Index.md), [UiTransitionsSpec](UiTransitionsSpec.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
