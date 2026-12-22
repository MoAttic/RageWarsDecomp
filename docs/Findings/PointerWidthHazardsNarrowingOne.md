<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsDetached.md) | [Up](../Home.md) | [Next](PointerWidthHazardsNarrowingThree.md)
<!-- cakeunbake:nav:end -->

# Integer narrowing of pointers, part 1 of 3

This page lists 26 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Ai, Audio, Camera, Engine.

## `code/game/src/AI/BARREL/BARREL_SPAWNACTOREFFECT.c`

- Line 83. Symptom: Damage source loss. Pattern: `s32` source and shield. Cause: Damage packet layout differed across producer and consumer. Fix: Use pointer fields and matching scratch capacity.

## `code/game/src/AI/NAV/PICKUPGOAL/PICKUPGOAL.c`

- Line 45. Symptom: Portal search received null start node. Pattern: Four byte prefix before node. Cause: Start index came from upper half of player pointer. Fix: Read controller fields and set graph result by name.

## `code/game/src/AI/NAV/PICKUPSELECT/PICKUPSELECT.c`

- Line 24. Symptom: Pickup handler overwrote queue links. Pattern: `PickupGoalControllerView` `searchKey` at four. Cause: High half of player pointer replaced search key. Fix: Read controller current node mode queue and route state.
- Line 85. Symptom: Pickup chase lost its object. Pattern: `s32` goal as pointer. Cause: Search result stored a native object past the key. Fix: Take the node object directly.

## `code/game/src/AI/NAV/PLAYER/PLAYER.c`

- Line 38. Symptom: Navigation reset corrupted pointer fields. Pattern: state indexed as `s32` array. Cause: Second word became upper half of player and candidates grew. Fix: Reset named members and assert compatible brain layout.

## `code/game/src/AI/NAV/PLAYER/SCALED_UPDATETARGETPITCH.c`

- Line 92. Symptom: Navigation lost player high bits. Pattern: `int` parameter and `int` store. Cause: Player address narrowed at initialization. Fix: Pass and store native pointer.

## `code/game/src/AI/PLAYER/PLAYERAI_FINDTRANSIENTPLAYER.c`

- Line 404. Symptom: Visibility wrote through a low address. Pattern: world cast to `int` plus four per slot. Cause: Both array base and stride truncated. Fix: Use typed interactive and mover arrays.

## `code/game/src/AI/PLAYER/PLAYER_GETAMMOCAPACITY.c`

- Line 128. Symptom: Player index aliased low addresses. Pattern: `u32` subtraction and division by 5864. Cause: Both base and stride were stale. Fix: Subtract native element pointers.

## `code/game/src/AI/PLAYERPROFILE/PLAYERPROFILE.c`

- Line 71. Symptom: Profile initialization fault. Pattern: Profile pointer through `s32`. Cause: High half lost before bit indexing. Fix: Preserve the pointer width.
- Line 155. Symptom: Player Stats crashed formatting player name. Pattern: extern `s32` for a string pointer. Cause: Format pointer lost its upper half across translation units. Fix: Use the literal and indexed native settings.

## `code/audio/s_game_players.c`

- Line 298. Symptom: Song selection used a truncated index. Pattern: `u32` context fields. Cause: Native pack and ID pointers compared as words. Fix: Use `GameAudioContext` and direct pointer identity.

## `code/game/src/CAMERA/GSKY/GSKY_LOADPROJECTIONMATRIX.c`

- Line 10. Symptom: HUD projection lost high address bits. Pattern: `u32` `cameraAddress` plus 1096. Cause: Pointer and fixed array origin both changed. Fix: Pass camera pointer and index the named matrix array.

## `code/game/src/CAMERA/GSKY/GSKY_SETPLAYERVIEWINPUTS.c`

- Line 53. Symptom: Camera surface height lost polygon address. Pattern: `s32` parameter and local. Cause: Both handoff and readback truncated the polygon. Fix: Pass the actor model pointer directly.

## `code/game/src/CAMERA/SKY/SKY.c`

- Line 421. Symptom: Sky release treated addresses as words. Pattern: `s32` scene and node. Cause: Separate allocation view and release arguments assumed narrow links. Fix: Use one typed pool and pointer arguments.

## `code/game/src/ENGINE/ANIM/GASTATE/GASTATE.c`

- Line 32. Symptom: Animation clip table address truncated. Pattern: `s32` table. Cause: Clip lookup received a native cache payload. Fix: Carry `uintptr_t` throughout switch and load.

## `code/game/src/ENGINE/ANIMPOOL/ANIMPOOL_READSIGNEDBITS.c`

- Line 5. Symptom: Visibility stream could lose its upper address bits. Pattern: `s32` `value[2]` written through `BitReader`. Cause: Resetting the second word erased half the pointer. Fix: Assign native data and bit position separately.

## `code/game/src/ENGINE/AUDIO/SOUND/SOUND.c`

- Line 282. Symptom: Music bank lost high address bits. Pattern: `s32` control word. Cause: Sequencer requires the resident file address. Fix: Resolve file one through the native control tree.

## `code/game/src/ENGINE/AUDIO/VOICE/VOICE.c`

- Line 597. Symptom: Spatial envelope truncated listener. Pattern: `s32` listener address after fixed padding. Cause: Both the audio context and tracked voice expanded. Fix: Use the native camera pointer and playback field offsets.

## `code/game/src/ENGINE/CONTPAD/CONTPAD.c`

- Line 545. Symptom: Controller profile address truncated. Pattern: 32 bit resource handle. Cause: Host profile address narrowed at call and write. Fix: Pass pointer into native shadow field.

## `code/game/src/ENGINE/GEOMETRY/GEOMETRY_DRAWBLENDPARTS.c`

- Line 320. Symptom: Material cache truncated textures. Pattern: `s32` result. Cause: Texture variation handle lost high bits. Fix: Carry native pointers to the cache.

## `code/game/src/ENGINE/GEOMETRY/GEOMETRY_DRAWMATERIALGROUPS.c`

- Line 101. Symptom: Preview cache unlock sign extended an address. Pattern: `s32` assigned from `uintptr_t`. Cause: Casting through an integer still narrowed the handle on assignment. Fix: Keep `Cache_RequestWordCountedResource` result as void **.
- Line 149. Symptom: Decal submission dereferenced low address. Pattern: `s32` resource and `textureAddress`. Cause: Resource handle and vertex base crossed an integer ABI. Fix: Use native pointer parameters throughout.

## `code/game/src/ENGINE/GEOMETRY/GEOMETRY_EXPANDMODELCOMMANDS.c`

- Line 27. Symptom: Geometry lookup fault. Pattern: `s32` `packAddress` and `s32` return. Cause: Caller discarded address bits on both sides of the call. Fix: Use pointer arguments and pointer results.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_BUILDACTORPOSE.c`

- Line 624. Symptom: Ribbon ownership collisions. Pattern: `s32` actor key. Cause: Two actors could have identical low words. Fix: Compare full pointers.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_BUILDACTORTRANSFORM.c`

- Line 139. Symptom: Model payload address lost upper bits. Pattern: `s32` pointer dereference. Cause: Cache entry is a pointer slot. Fix: Read void pointer and pass a pointer for the model header.
- Line 166. Symptom: Actor pose history narrowed stored addresses. Pattern: `s32` temporal copy. Cause: Pointers truncated before assignment to previous pose. Fix: Preserve native width in fields and assignment.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
