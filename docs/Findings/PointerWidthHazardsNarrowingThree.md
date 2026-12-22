<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsNarrowingOne.md) | [Up](../Home.md) | [Next](PointerWidthHazardsNarrowingTwo.md)
<!-- cakeunbake:nav:end -->

# Integer narrowing of pointers, part 3 of 3

This page lists 13 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Include, Menu, Onscrn, Tests, Ui.

## `code/game/include/FRONTEND/JOIN_PLAYER_NAMES.H`

- Line 34. Symptom: Demo string copy read `0x4f525554`. Pattern: dereferenced `u32` at string start. Cause: Table already held direct string pointers. Fix: Return native name directly.

## `code/game/src/MENU/PAK/MENU/MENU_CREATEMENUFROMTEMPLATE.c`

- Line 171. Symptom: Pak dialog arguments wrong. Pattern: `int` player and controller. Cause: Pointer payloads narrowed by multiple prototypes. Fix: Use `intptr_t` through call and initialization.

## `code/game/src/MENU/TRACK_ANGLES/MENU_PROCESSTRACKITEMEVENTS.c`

- Line 49. Symptom: Track events read pack address 32767. Pattern: `s32` at byte four. Cause: Offset fell inside the owning pointer. Fix: Use shared cinema context for data, time and pending flags.

## `code/game/src/ONSCRN/ONSCREEN_DRAWSCALEDMASKEDTILEGRID.c`

- Line 58. Symptom: Status bar setup lost label pointer. Pattern: `s32` target and padded bar view. Cause: World setup and native panel renderer used different storage. Fix: Pass native labels to the session HUD and index typed bars.
- Line 111. Symptom: HUD glyph crash at sign extended address. Pattern: `s32` base plus byte stride. Cause: Pointer upper half discarded. Fix: Index the image entry array.

## `tests/hud_anchor/test_camera_border.c`

- Line 69. Symptom: Border assertion used wrong bounds. Pattern: View viewport array cast. Cause: Fixture wrote an obsolete camera record. Fix: Set the live camera rectangle.

## `tests/sky_host_view_guest64/test_sky_host_view_guest64.c`

- Line 128. Symptom: Sky lookup missed layers. Pattern: narrow standalone descriptor global. Cause: Scene reads the owned layer array. Fix: Populate the owning world record.

## `tests/test_mobile_render.c`

- Line 74. Symptom: Pose packing fault. Pattern: `s32` reservation handle. Cause: Fixture truncated the matrix storage. Fix: Return native storage from the real signature.

## `code/game/src/UI/TSMOS/SCREENS/PAKINTERFACESCREEN/PAKINTERFACE_READRECORDSNOTE.c`

- Line 15. Symptom: Controller note copy crash. Pattern: `s32` destination. Cause: Save packet address truncated by caller. Fix: Share pointer signature.

## `code/game/src/UI/TSMOS/SMP/SMP_FADE.c`

- Line 32. Symptom: Fade lookup crash. Pattern: screen through `s32`. Cause: Address sign extended to `0xffffffffc3eef2c0`. Fix: Keep the screen pointer.

## `code/game/src/UI/TSMOS/SMP/SMP_OVERLAY/SMP_OVERLAY.c`

- Line 206. Symptom: Slot overlay shared mode corrupted root. Pattern: fixed `0x6C` member offset. Cause: The field now overlaps the upper half of the root pointer. Fix: Use native overlay for shared mode shown slots and locks.
- Line 685. Symptom: Pak dialog could overwrite the heap and lose widget pointers. Pattern: 44 byte allocation and five `s32` links. Cause: Dialog includes 128 bytes of text plus host widgets. Fix: Allocate the full structure with native links.

## `code/ui/ui_options_rows.h`

- Line 15. Symptom: Pause tab visibility wrong. Pattern: `u32` node links. Cause: Visibility read at the wrong offset. Fix: Use native node pointers.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
