<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsNarrowingTwo.md) | [Up](../Home.md) | [Next](PointerWidthHazardsOverlaysFour.md)
<!-- cakeunbake:nav:end -->

# Fixed offsets and padded overlay views, part 5 of 5

This page lists 21 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Ovlgame, Session, Tests, Ui.

## `code/game/src/OVLGAME/PLAYER/OVLGAME_INITIALIZEPLAYERPOOL.c`

- Line 92. Symptom: Intrusive player links collided with native tail. Pattern: views16E0 link. Cause: Embedded records grew beyond private list offsets. Fix: Use the actual previous and next fields throughout the pool.

## `code/game/src/OVLGAME/PLAYER/PLAYER_RESETPLAYERFORROUND.c`

- Line 103. Symptom: Weapon model setup used a second actor stride. Pattern: padded twin actor view. Cause: Part one began in the first actor after native growth. Fix: Address embedded weapon and its behavior by member.
- Line 191. Symptom: Round camera assignment overwrote adjacent words. Pattern: pointer store at byte 1500. Cause: Four byte camera slot overlapped other state. Fix: Use the native message field and session camera pool.
- Line 200. Symptom: Unopened team wheel drew invalid icon coordinates. Pattern: `viewCCC` overlay. Cause: Reset and draw operated on separate offsets. Fix: Share wheel storage between input reset update and HUD.
- Line 252. Symptom: Round reset stored through null at `0x2c`. Pattern: control pointer read at byte 1496. Cause: Embedded weapon grew before player options. Fix: Use controls from the initialized actor.
- Line 383. Symptom: Damage tint tracked wrong health. Pattern: `FIELD` at 4404. Cause: Expanded movers shifted the previous health value. Fix: Initialize the same handle used by tint drawing.

## `code/game/src/OVLGAME/SCENE/SCENE_BUILDPLACEDACTORS.c`

- Line 265. Symptom: Actor spawn had no controls after first slot. Pattern: `SharedPlayer` array subscript. Cause: Typed indexing still used the smaller stride. Fix: Index the same native actor array as the allocator.

## `code/game/src/OVLGAME/SCENE/SCENE_UPDATEPENDINGOBJECTS.c`

- Line 16. Symptom: Selection 3010 started movement before level load. Pattern: fixed world offset after large arrays. Cause: Transition reader never saw pending selection. Fix: Write shared world selection state and frozen flag.

## `Session_ResetSceneForIntro`

- Line 76. Symptom: Intro reset could write before a detached counter. Pattern: Subtract 1496 from round counters. Cause: A separate global cannot recover neighboring settings or the camera pool. Fix: Use the game settings and session players directly.
- Line 82. Symptom: Intro camera retained monochrome state. Pattern: Pool offset `0x160`. Cause: Wider list links displaced the embedded camera. Fix: Reset the camera field on its owner.

## `tests/contact_effect_abi_guest64/test_contact_effect_abi_guest64.c`

- Line 115. Symptom: Contact callback jumped to address one. Pattern: numeric callback token. Cause: No token resolver exists after cutover. Fix: Use real function pointers.

## `tests/control_commit_unaligned64/test_control_commit_unaligned64.c`

- Line 27. Symptom: Controller alignment test overflow. Pattern: fixed assembler storage. Cause: Profile size and alignment grew. Fix: Reserve bounded backing space and assert capacity.

## `tests/flyover_idle_guest64/test_flyover_idle_guest64.c`

- Line 35. Symptom: Flyover test crashed during state switch. Pattern: padded test player. Cause: Fixture left the live action table unset. Fix: Initialize native action table and inspect shared action.

## `tests/main_menu_back_title/test_main_menu_back_title.c`

- Line 484. Symptom: Title voice retention failed. Pattern: old slot array overlay. Cause: Audio uses `GameAudioContext` through the table header. Fix: Seed and check the live context.

## `tests/trigger_range_guest64/test_trigger_range_guest64.c`

- Line 205. Symptom: Trigger dispatch jumped to address one. Pattern: numeric callback id. Cause: Native dispatch calls the stored address. Fix: Store the actual callback.

## `tests/weapon_viewmodel_guest64/test_weapon_viewmodel_guest64.c`

- Line 20. Symptom: Weapon lookup missed inventory. Pattern: byte offsets and simulated pointers. Cause: Raw fixture offsets disagreed with the actor record. Fix: Use native addresses and field offsets.

## `code/game/src/UI/SMOS/SMOS.c`

- Line 11. Symptom: Main Menu captions missing. Pattern: Widget kind at offset 14. Cause: Dispatch inspected the sibling pointer. Fix: Use Widget kind after three native links.

## `code/game/src/UI/TSMOS/SCREENS/PAKINTERFACESCREEN/PAKINTERFACE_RELABELSLOTROWS.c`

- Line 28. Symptom: Slot labels crashed on the first row. Pattern: Label after eight bytes. Cause: Two native links precede the label. Fix: Use the same item type as control rows.

## `code/game/src/UI/TSMOS/SMP/SMP_OVERLAY/SMP_OVERLAY.c`

- Line 708. Symptom: Standalone startup fault at slot pool initialization. Pattern: `GameSession` embedded world. Cause: Pak dialog requested an empty scene instead of the initialized world. Fix: Pass the loaded world to the level loader.

## `code/game/src/UI/TSMOS/TSMOS/TSMOS.c`

- Line 51. Symptom: Main menu timed out after one update. Pattern: third member of a struct over a scalar. Cause: Independent globals no longer followed ROM address order. Fix: Assign the separate active flag during startup and shutdown.

## `code/ui/ui_options.c`

- Line 46. Symptom: A opened Multiplayer instead of Trials. Pattern: five fixed words ahead of callback. Cause: Options root focus preceded the native focus field. Fix: Use four native links and a linked id then assert the focus offset.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
