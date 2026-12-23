<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sky_layers.md) | [Up](../../Home.md) | [Next](snapshot_actor.md)

# small_records

Source: `Include/Common/small_records.h`

## Data

### struct SpawnChoice

```c
struct SpawnChoice
```

No docblock yet.

Behavior:

- Weighted spawn table entry pairing a spawn id with its selection weight.

### struct ListLink

```c
struct ListLink
```

No docblock yet.

Behavior:

- Doubly linked list node holding next and previous pointers.

### struct ResourceManagerState

```c
struct ResourceManagerState
```

No docblock yet.

Behavior:

- Resource manager status with an active flag and an item count.

### struct ScalarPair

```c
struct ScalarPair
```

No docblock yet.

Behavior:

- Pair of floats named first and second.

### struct Polytrak2QuantizationRange

```c
struct Polytrak2QuantizationRange
```

No docblock yet.

Behavior:

- Quantization range for Polytrak2 data holding a raw value, a start float and a delta float.

### struct Vec3Words

```c
struct Vec3Words
```

No docblock yet.

Behavior:

- Three-component vector stored as raw 32-bit words.

### struct IntPair

```c
struct IntPair
```

No docblock yet.

Behavior:

- Pair of integers named first and second, a leaf record that larger records hold by value.

### struct ImageTableEntry

```c
struct ImageTableEntry
```

No docblock yet.

Behavior:

- Image table entry holding a data offset and a four byte tag.

### struct UnitMtx

```c
struct UnitMtx
```

No docblock yet.

Behavior:

- Sixteen-word matrix stored as signed integers.

### struct Block24

```c
struct Block24
```

No docblock yet.

Behavior:

- Opaque 24 byte block stored as six signed words.

### struct FixedPointMatrix

```c
struct FixedPointMatrix
```

No docblock yet.

Behavior:

- Fixed point matrix split into eight upper integer words and eight lower fraction words.

### struct ObjectLinks4_3

```c
struct ObjectLinks4_3
```

No docblock yet.

Behavior:

- Link slot read either as a generic pointer or as a byte pointer.

### struct WordOrFloat

```c
struct WordOrFloat
```

No docblock yet.

Behavior:

- Four byte value read either as a signed word or as a float.

### struct ALFilter_s14

```c
struct ALFilter_s14
```

No docblock yet.

Behavior:

- Audio filter node with a source filter link, command handler, parameter setter, input and output ids and a type.

### struct Triple

```c
struct Triple
```

No docblock yet.

Behavior:

- Integer triple with x, y and z components.

### struct ApproachLocation

```c
struct ApproachLocation
```

No docblock yet.

Behavior:

- Approach target holding a world position and the room it lies in.

### struct ScalarFloatView

```c
struct ScalarFloatView
```

No docblock yet.

Behavior:

- View of a record whose only field is a single float value.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [Include/Ai/Devices/Actionhit/actionhit](../Ai/Devices/Actionhit/actionhit.md), [Include/Ai/Devices/Movingai/movingai](../Ai/Devices/Movingai/movingai.md), [Include/Ai/Nav/Patrol/patrol](../Ai/Nav/Patrol/patrol.md), [farthest](../Ai/Nav/farthest.md), [roam](../Ai/Nav/roam.md), [searchnode](../Ai/Nav/searchnode.md), [player_updatefragtagselection_data_player_updatefragtagselection_data](../Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [playerai_entermovingsequencestate_data](../Ai/Player/playerai_entermovingsequencestate_data.md), [playerai_findtransientplayer](../Ai/Player/playerai_findtransientplayer.md), [playerai_playerai](../Ai/Playerai/playerai_playerai.md), [Include/Ai/Weapon/weapon](../Ai/Weapon/weapon.md), [player_updatefragtagselection](../Ai/player_updatefragtagselection.md), [playerai_updatedelayeddamage__player](../Ai/playerai_updatedelayeddamage__player.md), [synth_player_and_voice_records](../Audio/synth_player_and_voice_records.md), [approachlocation](approachlocation.md), [audio_effect_chain](audio_effect_chain.md), [effectcontribution](effectcontribution.md), [listnode](listnode.md), [model_preview_transform](model_preview_transform.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [runtime_declarations](runtime_declarations.md), [shared_particleinstance](shared_particleinstance.md), [sharedplayer](sharedplayer.md), [Include/Frontend/frontend](../Frontend/frontend.md), [Include/Game/soundinfo](../Game/soundinfo.md), [player_controller_reset_views](../Render/player_controller_reset_views.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [cteamselect](../../Source/Ai/cteamselect.md), [player_updateplayercamera](../../Source/Ai/player_updateplayercamera.md), [compressed_motion](../../Source/Engine/Anim/compressed_motion.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md), [events](../../Source/Engine/events.md), [Source/Engine/scene](../../Source/Engine/scene.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
