<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsOverlaysThree.md) | [Up](../Home.md) | [Next](PointerWidthHazardsStrides.md)
<!-- cakeunbake:nav:end -->

# Fixed offsets and padded overlay views, part 2 of 5

This page lists 29 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Ai, Camera.

## `code/game/src/AI/PLAYER/PLAYERAI_FINDTRANSIENTPLAYER.c`

- Line 86. Symptom: Player drawing followed old links. Pattern: fixed `0x16E0` next field. Cause: Pool initialized a different link offset. Fix: Follow the pool member used by the intrusive list.
- Line 508. Symptom: Player cleanup crash. Pattern: Context head at byte 40. Cause: Offset pair 5896 and 5904 read as pointer `0x171000001708`. Fix: Read the player pool list head.

## `code/game/src/AI/PLAYER/PLAYERAI_UPDATEAIMANDLOCKMARKER.c`

- Line 55. Symptom: Crosshair read wrong icon. Pattern: 14 byte prefix. Cause: Weapon name became a pointer. Fix: Use native pointer followed by five shorts.
- Line 69. Symptom: Aim update could use stale view and selected weapon. Pattern: padded `AimPlayer` control fields. Cause: Native weapon storage moved the view handle and slot. Fix: Read shared controls, weapon and camera.
- Line 73. Symptom: Incorrect aim ray origin. Pattern: `AimView` padded to `0x160`. Cause: Camera links shifted the matrix and origin. Fix: Use `GameplayCamera` position and `viewOrient`.
- Line 280. Symptom: Aim sweep floating point trap. Pattern: `AimPlayer` overlay. Cause: Icon sentinel wrote `NaN` into the eye transform after embedded weapon expansion. Fix: Store lock state and smoothing on `Shared_ActorView`.

## `code/game/src/AI/PLAYER/PLAYER_BUILDPLAYERVIEWTRANSFORM.c`

- Line 50. Symptom: Bot setup null owner. Pattern: inconsistent views of player record. Cause: Controller written and read at different offsets. Fix: Share actor owner with camera and initializer.
- Line 99. Symptom: Pad update used the wrong input object. Pattern: old embedded buffer. Cause: Movement initialization moved the controller. Fix: Share input and controller with the simulation.
- Line 150. Symptom: Bot hand pose used stale angles. Pattern: Player overlay after embedded actor. Cause: Expanded weapon moved camera fields. Fix: Use the shared actor and body types for orientation and sway.

## `code/game/src/AI/PLAYER/PLAYER_DEATH.c`

- Line 581. Symptom: Damage could write into the weapon. Pattern: `FIELD` at byte 1508. Cause: Expanded actor moved player health and embedded weapon status. Fix: Use native health and both body status fields.
- Line 664. Symptom: Low health warning addressed the wrong camera. Pattern: raw pointer at 1500. Cause: Controller and camera moved past embedded weapon. Fix: Use the message pointer and shared camera declaration.

## `code/game/src/AI/PLAYER/PLAYER_GETAMMOCAPACITY.c`

- Line 474. Symptom: Bot behavior crashed evaluating max health. Pattern: `PlayerHealthDefinitionView`. Cause: Definition and options were read at the old offsets. Fix: Use body definition shared controls mode and bot flag.

## `code/game/src/AI/PLAYER/PLAYER_UPDATEPLAYEREFFECTLIGHTS.c`

- Line 200. Symptom: Light release used address `0x3f80000000000000`. Pattern: Player `rangeNodes` private overlay. Cause: Node slots overlapped floating point state. Fix: Use three native links on the shared actor.

## `code/game/src/AI/PLAYERAI/PLAYERAI.c`

- Line 902. Symptom: Movement setup wrote address 141. Pattern: fixed profile offset `0x5D8`. Cause: Old reset view did not read controls assigned during initialization. Fix: Use the actor controls mode and bot flag.
- Line 1049. Symptom: Reset wrote ammo to the wrong slots. Pattern: distinct padded player types. Cause: Reset and selection used different offsets. Fix: Use shared weapon indices and ammunition.

## `code/game/src/AI/PLAYERPROFILE/PLAYERPROFILE.c`

- Line 428. Symptom: Hand transform null owner. Pattern: `PlayerProfileAttachmentView`. Cause: Native actor now owns the controller link. Fix: Use owner and camera from actual records.

## `code/game/src/AI/PLAYER_UPDATEPLAYERCAMERA/PLAYER_UPDATEPLAYERCAMERA.c`

- Line 243. Symptom: World HUD score dereferenced null profile. Pattern: `Shared_HudPlayer` owner. Cause: Profile link moved after the weapon. Fix: Read native controls from `Shared_ActorView`.
- Line 591. Symptom: Camera eye and pitch drift. Pattern: `PlayerWeaponsUpdatePlayerCamera` offset padding. Cause: Eye sway and angles shifted with embedded weapon. Fix: Use shared native player fields for view inputs.
- Line 897. Symptom: Movement state timers corrupted nearby data. Pattern: views5E8 union variants. Cause: Fixed offsets missed the embedded weapon and control links. Fix: Use the shared action timers and speed fields.
- Line 1113. Symptom: Powerup light never expired. Pattern: view678 countdown. Cause: Pickup and motion used independent timer offsets. Fix: Use the shared range timer for countdown and light activation.
- Line 1330. Symptom: Weapon pose corrupted during movement. Pattern: views1C emitter overlay. Cause: Weapon body grew and moved. Fix: Copy position floor model and orientation through `LevelActor`.
- Line 1354. Symptom: Zero height viewport on assigned camera. Pattern: `Shared_Hud` score at `0x120`. Cause: Watchpoint caught effect word overwriting camera scale after wider list and polygon links. Fix: Copy effect and timer through `GameplayCamera`.
- Line 1428. Symptom: Held model bank read from invalid address. Pattern: Padded voice overlay. Cause: Offset `0x490` held packed field values. Fix: Read the weapon definition state array and native slot four.
- Line 1630. Symptom: Second movement tick null speed descriptor. Pattern: definition at `0x18`. Cause: That slot now holds the floor polygon. Fix: Follow `LevelActor` definition.
- Line 1685. Symptom: Ammo check read wrong mode. Pattern: Player gear and ammo. Cause: Embedded weapon stride differed from overlay. Fix: Read shared weapon gear and native ammo slots.
- Line 1880. Symptom: Wrong body motion and vertical speed. Pattern: `PlayerBodyMotionView` `verticalSpeed`. Cause: Model and definition shifted velocity and flags. Fix: Use body `motionState` and position1.

## `code/game/src/AI/WEAPONAI/WEAPONAI_DRAWREDMARKERQUAD.c`

- Line 309. Symptom: Weapon switch read null owner. Pattern: player self on embedded `LevelActor`. Cause: Different padding before the controller. Fix: Use `LevelActor` controller throughout weapon callbacks.

## `code/game/src/CAMERA/CAMERA/CAMERA.c`

- Line 193. Symptom: HUD camera ownership missing. Pattern: views5DC entity. Cause: Stale global list and slot hid the active owner. Fix: Walk the session pool and compare native camera links.
- Line 1837. Symptom: World borders exceeded a million pixels. Pattern: View viewport array. Cause: Prior padding landed on frustum vectors. Fix: Read the active camera rectangle for borders and overlay.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
