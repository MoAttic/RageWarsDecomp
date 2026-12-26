<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsOverlaysTwo.md) | [Up](../Home.md) | [Next](UiTransitionsAlgorithms.md)
<!-- cakeunbake:nav:end -->

# Fixed strides and record sizes

This page lists 25 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Ai, Data, Engine, Frontend, Include, Ui.

## `code/game/src/AI/CTEAMSELECT/CTEAMSELECT.c`

- Line 293. Symptom: Wrong weapon wheel state. Pattern: padded view of weapon slots. Cause: Native weapon info pointers changed the stride. Fix: Use CBarrel fields.

## `code/game/src/AI/PLAYER/PLAYER_BUILDPLAYERVIEWTRANSFORM.c`

- Line 32. Symptom: World textures recolored by neighboring player. Pattern: `sizeof` `SharedPlayer`. Cause: The 5920 byte stride ended before the effect word at 6220 and the camera read 65535. Fix: Allocate the full player record and enforce the maximum overlay size.

## `code/game/src/AI/PLAYERAI/PLAYERAI.c`

- Line 807. Symptom: Bot input initialization used a different record. Pattern: embedded input plus constant stride. Cause: Movement and initialization addressed separate controller records. Fix: Share actor input and use `sizeof` `ControllerProfile`.

## `code/game/src/AI/PLAYER_UPDATEPLAYERCAMERA/PLAYER_UPDATEPLAYERCAMERA.c`

- Line 141. Symptom: HUD mover scripts wrote across each other. Pattern: 60 byte anonymous arrays. Cause: Script slot grew to a native pointer. Fix: Index the same COverlay array as initialization.
- Line 982. Symptom: Player state entry null table. Pattern: different owner views and record strides. Cause: Native update and flags pointers changed each action row from 24 to 40 bytes. Fix: Share action table definition and actor member across entry update and collision.

## `code/game/src/DATA/NATIVE/effects.c`

- Line 162. Symptom: Text batch overrun. Pattern: Array of twelve native batches. Cause: Flush occurs at sixteen. Fix: Size backing storage for sixteen.
- Line 172. Symptom: Draw mode clobbered nearby globals. Pattern: Five words stored into eight bytes. Cause: Detached globals invalidated shared layout. Fix: Reserve five aligned words and read primitive alpha from the same group.

## `code/game/src/ENGINE/GEOMETRY/GEOMETRY_GROUPMODELINSTANCES.c`

- Line 209. Symptom: Preview material lights pointer held only low bits. Pattern: queue overlay with integer slots. Cause: Queue producer stored three pointers but grouping read four integer fields at the wrong stride. Fix: Use the same typed queue and pointer members in grouped instances.

## `code/game/src/ENGINE/SCENE/SCENE_DRAWTRANSPARENTOBJECTS.c`

- Line 235. Symptom: Transparent sort crash. Pattern: eight byte sort stride. Cause: Entry containing a native pointer grew. Fix: Pass the size of the actual entry.

## `code/game/src/ENGINE/SCENE/SCENE_FINDACTORTRIGGERRANGE.c`

- Line 139. Symptom: Trigger lookup failed. Pattern: 744 byte actor stride. Cause: Actor and trigger records grew. Fix: Index with native record sizes.

## `code/game/src/ENGINE/UNICOL/INSTCOL/INSTCOL_PROCESSENTITYCONTACTS.c`

- Line 403. Symptom: Contact sorting crash. Pattern: fixed record width. Cause: Sort indexed partial contact records. Fix: Use `sizeof` `list[0]`.

## `code/game/src/FRONTEND/IMAGE/FRONTEND_CONFIGUREIMAGECONVERSION.c`

- Line 274. Symptom: Title image rejected as type zero. Pattern: strided index into single integer. Cause: Detached globals no longer alias format metadata. Fix: Use type bits and alpha mask on format records.

## `code/game/src/FRONTEND/MENU_CHOICE/FRONTEND_INITPLAYMODEMENU.c`

- Line 149. Symptom: Menu storage overrun. Pattern: 28 byte allocation. Cause: Music and widget members widened. Fix: Allocate the full record.

## `code/game/src/FRONTEND/PLAYERCOUNT/FRONTEND_UPDATEPLAYERCOUNTSCREEN.c`

- Line 144. Symptom: Player count wrote inactive settings. Pattern: detached slot array and fixed profile stride. Cause: Live game settings and profiles have their own native storage. Fix: Index typed settings and profile arrays.

## `code/game/include/COMMON/LEVEL_ACTOR.H`

- Line 77. Symptom: Actor callbacks crossed member boundaries. Pattern: four byte callback slots. Cause: Native callbacks require pointer alignment and space. Fix: Use typed callback fields in behavior.
- Line 148. Symptom: Secondary animation overwrote blend state. Pattern: 20 byte track. Cause: Retained resource needs a native slot. Fix: Embed two full animation tracks.

## `code/game/include/COMMON/OBJRECAT18V6.H`

- Line 121. Symptom: Impact mark owner overwrote next record. Pattern: 80 byte record. Cause: Two native links plus matrix and owner exceed old stride. Fix: Size records for two links and aligned payload.

## `code/game/include/COMMON/SCENE_EFFECT_POOL.H`

- Line 29. Symptom: Sky effects could overwrite adjacent nodes. Pattern: four fixed `0x228` slots. Cause: Wider links and descriptor shifted fields past each slot. Fix: Allocate four actual sky records.

## `code/game/include/RENDER/PLAYER_CONTROLLER_RESET_VIEWS.H`

- Line 38. Symptom: Player controller mode received null. Pattern: fixed stride start. Cause: Movement reset zeroed the pointer at byte 1808. Fix: Align movement fields to the actor.

## `code/game/src/UI/SMOS/MENU/MENU.c`

- Line 585. Symptom: Screen layout overwrote stack bounds. Pattern: Four word output buffer. Cause: Rectangle output contains a native union. Fix: Use the full return structure.
- Line 640. Symptom: Menu draw dereferenced address 24. Pattern: index times 28. Cause: Stack stride read a screen number as the root widget. Fix: Index `ScreenEntry` for both drawing and clipping.

## `code/game/src/UI/TSMOS/SCREENS/PAKINTERFACESCREEN/PAKINTERFACE_HANDLENEXTPANELSELECTION.c`

- Line 33. Symptom: Pak cursor failed to move. Pattern: 2920 byte panel stride. Cause: Name state read from another field. Fix: Use typed panel indexing.

## `code/game/src/UI/TSMOS/SMP/SMP_BUTTON/SMP_BUTTON.c`

- Line 117. Symptom: Button wrapper crash. Pattern: 44 byte header and 20 byte tail. Cause: Old id overwrote a sibling pointer with `0xffff00000000`. Fix: Copy native links up to the handler and allocate by size.
- Line 236. Symptom: Button output clipped or corrupted stack. Pattern: Four word bounds. Cause: Native rectangle grew to 24 bytes. Fix: Match the widget bounds ABI in each caller.

## `code/game/src/UI/TSMOS/SMP/SMP_OVERLAY/SMP_OVERLAY.c`

- Line 71. Symptom: Overlay allocation overrun risk. Pattern: 112 byte constant allocation. Cause: Shown slots and owner widened. Fix: Allocate and clear full node.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
