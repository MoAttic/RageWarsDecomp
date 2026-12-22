<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsNarrowingThree.md) | [Up](../Home.md) | [Next](PointerWidthHazardsOverlaysFive.md)
<!-- cakeunbake:nav:end -->

# Integer narrowing of pointers, part 2 of 3

This page lists 26 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Engine, Frontend, Fx, Include.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_FINDNEARESTBONEBOUNDS.c`

- Line 195. Symptom: Model bounds could use a truncated box. Pattern: `int` model argument for pack section. Cause: Damage and tag updates narrowed a resource address. Fix: Carry the section as a pointer through each caller.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_GETACTOROFFSETPOSITIONANDMODEL.c`

- Line 45. Symptom: Shadow draw lost matrices. Pattern: `s32` matrices plus 480 and 896. Cause: The camera pointer was narrowed and both projection offsets moved. Fix: Read the camera and second resource through `ActorRenderSettings`.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/PLAYER_DRAWTINTEDPLAYER_DATA.c`

- Line 136. Symptom: Tinted mesh lost lighting pointer. Pattern: pointer cast to `s32`. Cause: Lighting and pose inputs crossed integer interfaces. Fix: Use pointer parameters on geometry passes.

## `code/game/src/ENGINE/INSTANCE/INSTHDR/INSTHDR_GETACTORSHADOWRADIUS.c`

- Line 188. Symptom: Ground projection truncated polygon. Pattern: `s32` `groundNode`. Cause: Native room pointer narrowed in scratch. Fix: Pass the actual model pointer directly.
- Line 275. Symptom: Movement sign extended the polygon address. Pattern: integer argument temporary and return. Cause: Model reference and result both narrowed. Fix: Use pointers for lookup and across all five consumers.

## `code/game/src/ENGINE/INSTANCE/STATINST/STATINST_DRAWGEOMETRYVARIANT.c`

- Line 117. Symptom: Geometry cache invalid handles. Pattern: `s32` `resourceCursor` elements. Cause: Geometry and paired handle truncated. Fix: Use a pointer array and pointer stride.

## `code/game/src/ENGINE/SCENE/SCENE_DRAWOPAQUEACTORS.c`

- Line 128. Symptom: Character change loaded a truncated model directory. Pattern: `s32` `modelDirectory`. Cause: World and actor views diverged. Fix: Read the indexed bank and actor type directly.

## `code/game/src/ENGINE/SCENE/SCENE_DRAWTRANSPARENTOBJECTS.c`

- Line 49. Symptom: World draw fault. Pattern: `state->resource` cast to pointer. Cause: Old scene view supplied an integer instead of the active matrix resource. Fix: Use the owning resource field.

## `code/game/src/ENGINE/SCENE/SCENE_FINDTRACKEDACTORS.c`

- Line 168. Symptom: Level reload crash. Pattern: `s32` loaded in a second world view. Cause: Field offset resolved to unrelated data. Fix: Release the handle stored by the builder.
- Line 169. Symptom: Geometry unlock fault. Pattern: `s32` array of addresses. Cause: Next read consumed half a pointer. Fix: Iterate native entries.
- Line 526. Symptom: Trigger counter lookup returned a truncated address. Pattern: `s32` return of section plus index. Cause: An address was treated as a numeric value. Fix: Use a byte pointer and indexed byte arithmetic.

## `code/game/src/ENGINE/UNICOL/UNICOL/CCINEMA_UPDATESEQUENCE.c`

- Line 107. Symptom: Cinema entry dereferenced a low address. Pattern: `s32` pointer argument and detached group. Cause: A session member was addressed through a separate scalar plus byte padding. Fix: Pass the native camera owner and lead player from the session.

## `code/game/src/FRONTEND/NODE/NODE_CONFIGURESCROLLEDTABLECELL.c`

- Line 230. Symptom: Texture release pointer loss. Pattern: integer base plus index times eight. Cause: Timer table address narrowed to signed word. Fix: Use archive timer indexing.

## `code/game/src/FRONTEND/PLAYERCOUNT/FRONTEND_CREATEPLAYERCOUNTSCREEN.c`

- Line 20. Symptom: Create Match widget lookup fault. Pattern: `s32` callback argument. Cause: Screen address was sign extended from its low word. Fix: Use pointer parameter.

## `code/game/src/FRONTEND/RESULTS/RESULTS_REFRESHTRIALCATALOGUEWIDGETS.c`

- Line 145. Symptom: Trial refresh fault. Pattern: stack address cast through `s32`. Cause: High stack address truncated. Fix: Pass the array directly.

## `code/game/src/FRONTEND/WIDGET/WIDGET_DRAWTEXTWIDGET.c`

- Line 584. Symptom: Widget texture crash. Pattern: pixel buffer via `u32`. Cause: Cap draw dereferenced a truncated frame heap address. Fix: Use a native pixel pointer.

## `code/game/src/FX/FX_DRAWBOUNDEDPARTICLEQUADS.c`

- Line 151. Symptom: Marker prism matrix lost high bits. Pattern: `u32` `matrixAddress`. Cause: Actor matrices live above four `GiB`. Fix: Use a pointer at both draw sites and the callee.

## `code/game/include/COMMON/GAMEPLAY_TRANSITION.H`

- Line 194. Symptom: HUD name storage too narrow. Pattern: `s32` slots. Cause: Shared player name links need full address width. Fix: Store eight native pointers and their widths.

## `code/game/include/COMMON/ITEMRECAT20V1.H`

- Line 2671. Symptom: Animation release narrowed the resource. Pattern: `s32` `resourceHandle`. Cause: Release disagreed with retain about pointer width. Fix: Use a native handle at offset 16.

## `code/game/include/COMMON/NAME.H`

- Line 109. Symptom: Pak profile menu lost focus. Pattern: `s32` root union member. Cause: Reading the narrow alias discarded the upper half. Fix: Use a pointer in both views.

## `code/game/include/COMMON/OBJECT_INSTANCE_TRANSFORM_AND_RENDER_VIEWS.H`

- Line 325. Symptom: Actor draw lost model address. Pattern: `s32` view. Cause: Caller passed native slots in a separate layout. Fix: Share `ActorRenderSettings` between submit and draw.

## `code/game/include/COMMON/OWNERRECAT8V1.H`

- Line 39. Symptom: Overlay traversal truncation risk. Pattern: integer sibling array. Cause: 32 bit link words lost pointer high bits. Fix: Use native link array and shared offsets.
- Line 154. Symptom: Button id misalignment. Pattern: `s32` `words_00[3]`. Cause: Header still had three short links. Fix: Use three pointers and native focus links.

## `code/game/include/COMMON/REQUESTRECAT10.H`

- Line 51. Symptom: Join options overlay loss risk. Pattern: `s32` mode receiving pointer. Cause: Factory return and storage narrowed overlay. Fix: Use pointer return and pointer field with typed allocation.

## `code/game/include/COMMON/SELECTIONSCREENSTATE.H`

- Line 108. Symptom: Stats focus and pulse disagreed. Pattern: integer node handle. Cause: Focus was truncated and clock sharing was untested. Fix: Store pointer and assert transition field offsets.

## `code/game/include/COMMON/TRIPLE.H`

- Line 618. Symptom: Result heading crash. Pattern: extern `int` for a string address. Cause: Calling unit read four bytes of a pointer. Fix: Declare pointer for text and translation tables.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
