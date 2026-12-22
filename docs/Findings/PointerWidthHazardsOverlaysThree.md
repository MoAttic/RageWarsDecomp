<!-- cakeunbake:nav:begin -->
[Prev](PointerWidthHazardsOverlaysOne.md) | [Up](../Home.md) | [Next](PointerWidthHazardsOverlaysTwo.md)
<!-- cakeunbake:nav:end -->

# Fixed offsets and padded overlay views, part 3 of 5

This page lists 25 entries of the pattern group in [PointerWidthHazards](PointerWidthHazards).
Areas: Camera, Data, Engine.

## `code/game/src/CAMERA/SKY/SKY.c`

- Line 340. Symptom: Sky comparator fault. Pattern: four byte pointer sort. Cause: Comparator received an interior pointer. Fix: Use the native pointer stride for both halves.
- Line 446. Symptom: Incorrect sky draw order. Pattern: rotor speed read as layer depth. Cause: Unrelated record views drifted. Fix: Use the actual layer depth in both comparators.

## `code/game/src/DATA/NATIVE/runtime.c`

- Line 113. Symptom: Undersized player context. Pattern: void pointer used as backing object. Cause: List initialization wrote beyond a single word. Fix: Reserve aligned menu storage.

## `code/game/src/ENGINE/AUDIO/CHANNEL/CHANNEL_UPDATEVOICEVOLUME.c`

- Line 192. Symptom: Pan crash in `Audio_GetSpatialPanMode`. Pattern: fixed byte array before owner. Cause: Tracked source pointer grew and pan read a null context. Fix: Match native Voice offset and assert all four views.
- Line 204. Symptom: Invalid sound player and handle selection risk. Pattern: byte arrays for player and sample table. Cause: Player size changed inside audio context. Fix: Use `GameAudioContext` list handles and `listenerCamera` directly.

## `code/game/src/ENGINE/AUDIO/SEQUENCER/AUDIO_UPDATEMUSICFADE.c`

- Line 23. Symptom: Volume call received address 16. Pattern: Three incompatible player records. Cause: The mode word overlapped an address in the updater. Fix: Use one Track for allocation playback gain and fade.

## `code/game/src/ENGINE/CONTPAD/CONTPAD.c`

- Line 316. Symptom: Control sensitivity read from null. Pattern: unrelated Player overlay. Cause: Profile differed from the one set at round entry. Fix: Use shared actor controls.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GAMEOBJECT_GETACTORHEIGHT.c`

- Line 70. Symptom: Visibility dereferenced a null descriptor. Pattern: `InteractionActor` with descriptor at byte 24. Cause: Slot now holds the floor polygon. Fix: Use `LevelActor` definition for interactions and bounds.
- Line 111. Symptom: Player collision size diverged from movement. Pattern: `State_u1` height and active. Cause: Private padding missed shifted movement and mount fields. Fix: Share `heightDelta` and mount with the movement code.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GAMEOBJECT_MOVETOXZKEEPHEIGHT.c`

- Line 141. Symptom: Material currents replaced a model pointer with float bits. Pattern: vertical scalar at byte 32. Cause: A watchpoint showed a motion write landing in the widened definition pointer. Fix: Use `LevelActor` position, motion and yaw.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GASTATE_ADVANCEROOTMOTION_DATA.c`

- Line 129. Symptom: Root motion used the model directory as animation data. Pattern: `Actor36` overlay. Cause: Animation keys and motion fields used obsolete offsets. Fix: Read the shared actor clip key and tracks.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_BUILDACTORPOSE.c`

- Line 289. Symptom: Pose builder read unrelated callback and bones. Pattern: `Shared_PoseActor` padding. Cause: Model transform and callbacks drifted apart. Fix: Use `LevelActor` for pose input and rendering tests.
- Line 655. Symptom: Visible actor submissions read stale draw pointers. Pattern: `SceneObject` fixed offsets. Cause: Draw and update fields moved with tracks. Fix: Use shared actor and camera fields.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_BUILDACTORTRANSFORM.c`

- Line 83. Symptom: Animation restart altered unrelated data. Pattern: `ActorAnimationResetState`. Cause: Track offset moved. Fix: Reset named actor members.
- Line 166. Symptom: Pose buffer rotation overwrote transform. Pattern: byte offset 180. Cause: Two pose pointers no longer follow a fixed byte prefix. Fix: Rotate the named native matrix fields.

## `code/game/src/ENGINE/INSTANCE/GOBJINST/GOBJINST_REQUESTANIMATEDMODELVARIANT.c`

- Line 52. Symptom: Hopeless animated model rejected as pack table. Pattern: `MenuPanelRoot` overlay on actor. Cause: Model directory and size moved after native pointers. Fix: Read `animationKey` and `resourceAlignment` from `LevelActor`.

## `code/game/src/ENGINE/INSTANCE/INSTHDR/INSTHDR_GETACTORSHADOWRADIUS.c`

- Line 31. Symptom: Shadow and height queries dereferenced a polygon. Pattern: `Actor_u1` padded resource. Cause: Definition moved with native polygon slot. Fix: Read definition through `LevelActor`.
- Line 129. Symptom: Bot headroom sweep failed in reach. Pattern: `MeasureObject` definition at 24. Cause: Read a null polygon as a definition. Fix: Use `LevelActor` definition and native controller.
- Line 219. Symptom: Incorrect shadow elevation. Pattern: `Shared_CollisionActor` `groundY`. Cause: Partial collision view omitted native links. Fix: Use `LevelActor` `floorHeight`.

## `code/game/src/ENGINE/INSTANCE/STATINST/STATINST_ACQUIREGEOMETRY.c`

- Line 29. Symptom: World draw rejected pack table. Pattern: `ResourceOwner` key at byte 28. Cause: Segment and model pointers grew. Fix: Read the directory key from `PlacedProp`.

## `code/game/src/ENGINE/INSTANCE/STATINST/STATINST_DRAWGEOMETRYVARIANT.c`

- Line 148. Symptom: Lit model linked wrong source. Pattern: `ResourceBinding` overlay. Cause: Expanded segment and model shifted grid link and bounds. Fix: Use placed prop for lighting and transform.

## `code/game/src/ENGINE/SCENE/SCENE_BUILDCACHEDGEOMETRY.c`

- Line 208. Symptom: Wrong second prop and flags. Pattern: `ObjectSceneDrawCachedOpaqueGeometry` array. Cause: The private stride differed from the allocator. Fix: Walk the allocated record type.

## `code/game/src/ENGINE/SCENE/SCENE_DRAWTRANSPARENTOBJECTS.c`

- Line 70. Symptom: Camera view corruption. Pattern: status address as player array. Cause: Former alias no longer shares storage. Fix: Use session players and world.

## `code/game/src/ENGINE/SCENE/SCENE_LOADLEVELRESOURCES.c`

- Line 350. Symptom: Loader read profile flags from null. Pattern: padded profile view. Cause: Loader read the old controls offset. Fix: Use actual controls and owner.

## `code/game/src/ENGINE/TEXTLOAD/TEXTLOAD.c`

- Line 45. Symptom: Texture preview reset overran global storage. Pattern: subtract eight from selection address. Cause: Selection and viewer no longer shared an allocation. Fix: Initialize embedded buffers by member and `sizeof`.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [Index](Index.md), [PointerWidthHazards](PointerWidthHazards.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
