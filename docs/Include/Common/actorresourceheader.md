<!-- cakeunbake:generated, do not edit by hand -->

[Prev](actorrec.md) | [Up](../../Home.md) | [Next](ai_behaviour_types.md)

# actorresourceheader

Source: `Include/Common/actorresourceheader.h`

## Data

### struct ActorResourceHeader

```c
struct ActorResourceHeader
```

No docblock yet.

Behavior:

- Section zero of the resource selected by an actor's resource key. Holds a 30 byte prefix and the particle scale as a float in its high sixteen bits.

### struct ModelBoneRecord

```c
struct ModelBoneRecord
```

No docblock yet.

Behavior:

- Variable stride record of model section 5. Holds the parent bone, render flags and event mask read by Gastate.

### struct ActorBoneTwistState

```c
struct ActorBoneTwistState
```

No docblock yet.

Behavior:

- Bone twist state used by the impact twist solver. Holds the ancestor count, the ancestor bone chain at 0x14 and the solver state.

### struct ResourceLookupPointerView

```c
struct ResourceLookupPointerView
```

No docblock yet.

Behavior:

- View of a resource lookup entry. Exposes the pointer to the resolved value at offset 0xC.

### struct BodyGobjinstApplyBoneTwistImpulse

```c
struct BodyGobjinstApplyBoneTwistImpulse
```

No docblock yet.

Behavior:

- View of a body object used when applying a bone twist impulse. Exposes the velocity vector at offset 0x30.

### struct ActorMatrixPackFlagsView

```c
struct ActorMatrixPackFlagsView
```

No docblock yet.

Behavior:

- View of an actor exposing the matrix pack flag word at offset 0x17C.

### struct ObjectList

```c
struct ObjectList
```

No docblock yet.

Behavior:

- Counted list of objects. Holds a pointer to the object storage and the number of entries.

### struct ActorEffectFlagsView

```c
struct ActorEffectFlagsView
```

No docblock yet.

Behavior:

- View of an actor exposing the effect flag word at offset 0x2E0.

### struct Scratch

```c
struct Scratch
```

No docblock yet.

Behavior:

- Scratch buffer for matrix and vector math. Holds four float quads, a position with padding and a 64 byte matrix.

### struct BoneTwistSourceView

```c
struct BoneTwistSourceView
```

No docblock yet.

Behavior:

- View of the source of a bone twist. Exposes the remaining charges, the owner index and the world position.

### struct Camera

```c
struct Camera
```

No docblock yet.

Behavior:

- Minimal camera view. Exposes the matrices value at offset 0x8 and the style value at offset 0x10.

### struct ActorAnimationResourceView

```c
struct ActorAnimationResourceView
```

No docblock yet.

Behavior:

- View of an actor for animation playback. Exposes position, resource and flags, the animation time and the owner pointer.

### struct AnimInfo

```c
struct AnimInfo
```

No docblock yet.

Behavior:

- Animation data of a model. Holds bone index pairs, initial orientations, rotation and translation frame streams and the frame blend factor.

### struct ActorFrameMetadata

```c
struct ActorFrameMetadata
```

No docblock yet.

Behavior:

- Section five of an actor frame resource. Holds the render mode byte at offset 0x6E.

### struct CROMInitialOrientation_t

```c
struct CROMInitialOrientation_t
```

No docblock yet.

Behavior:

- Initial pose of one bone. Holds a position and rotation components stored as 16 bit values.

### struct CROMEventEntry_t

```c
struct CROMEventEntry_t (typedef CROMEventEntry)
```

No docblock yet.

Behavior:

- Animation event entry. Holds the trigger frame, effect id, bone index, local offset and an integer pair of parameters.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [gobjinst](../../Source/Engine/Instance/gobjinst.md)
- Related Blobs: none
