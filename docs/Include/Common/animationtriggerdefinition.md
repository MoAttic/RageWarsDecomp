<!-- cakeunbake:generated, do not edit by hand -->

[Prev](animation_pool.md) | [Up](../../Home.md) | [Next](approachlocation.md)

# animationtriggerdefinition

Source: `Include/Common/animationtriggerdefinition.h`

## Data

### struct AnimationTriggerDefinition

```c
struct AnimationTriggerDefinition
```

No docblock yet.

Behavior:

- Animation trigger definition. Holds flags, an enabled word, animation ids and minimum and maximum delay bounds, where movement definitions carry event masks instead.

### struct AnimationTriggerResource

```c
struct AnimationTriggerResource
```

No docblock yet.

Behavior:

- Resource record wrapping an animation trigger definition. Holds the resource kind followed by the embedded trigger.

### struct ActionInfo

```c
struct ActionInfo
```

No docblock yet.

Behavior:

- Action information block. Holds a flag word and the action duration as a 16 bit value.

### struct Damage

```c
struct Damage
```

No docblock yet.

Behavior:

- Damage settings of an actor. Holds flags plus the model, time and threshold byte quads.

### struct Health

```c
struct Health
```

No docblock yet.

Behavior:

- Health state of an actor. Holds the current and maximum health plus the model and time values.

### struct Hit

```c
struct Hit
```

No docblock yet.

Behavior:

- Hit record holding the damage amount at offset 0x4 and the hit flags at offset 0xC.

### struct ActorTriggerRangeView

```c
struct ActorTriggerRangeView
```

No docblock yet.

Behavior:

- View of a trigger actor for range checks. Exposes the always flag, flags, range, x and y coordinates, level values and the alternate range.

### struct Action

```c
struct Action
```

No docblock yet.

Behavior:

- Timed action state. Holds the start delay at offset 0x64, plus the timer and duration counters.

### struct CallbackHolder

```c
struct CallbackHolder
```

No docblock yet.

Behavior:

- Holder of an actor link callback. Stores the callback function pointer at offset 0x8.

### struct ActorLinkCallbackEvent

```c
struct ActorLinkCallbackEvent
```

No docblock yet.

Behavior:

- Event passed to an actor link callback. Exposes the callback holder pointer at offset 0x30.

### struct Descriptor

```c
struct Descriptor
```

No docblock yet.

Behavior:

- Actor descriptor view exposing the embedded damage settings at offset 0x14.

### struct Damageable

```c
struct Damageable
```

No docblock yet.

Behavior:

- View of a damageable actor. Exposes the damage stage byte and the descriptor pointer at offset 0x18.

### struct Cell

```c
struct Cell
```

No docblock yet.

Behavior:

- View of a map cell. Exposes the position byte at offset 0xCA and the signed open flag after it.

### struct Access_s32_40

```c
struct Access_s32_40
```

No docblock yet.

Behavior:

- Accessor view of a 32 bit integer field located at offset 0x40.

### struct ActorActionDescriptor

```c
struct ActorActionDescriptor
```

No docblock yet.

Behavior:

- Actor descriptor view exposing the embedded action information at offset 0x14.

### struct ActorTriggerDescriptorView

```c
struct ActorTriggerDescriptorView
```

No docblock yet.

Behavior:

- View of a trigger actor. Exposes the action descriptor pointer, the model index and the flag word at offset 0x100.

### struct Half5324

```c
struct Half5324
```

No docblock yet.

Behavior:

- Pair of 16 bit values holding a high half and a sound id for the 0x5324 spawn effect layout.

### struct Word5324

```c
struct Word5324
```

No docblock yet.

Behavior:

- Overlays a whole 32 bit word on its high and sound id halves for the 0x5324 spawn effect layout.

### struct Rec5324

```c
struct Rec5324
```

No docblock yet.

Behavior:

- Spawn effect record of the 0x5324 layout. Holds the sound, activation mode, spawn effect kind, sound id word and two effect masks.

### struct Hold5324

```c
struct Hold5324
```

No docblock yet.

Behavior:

- Holder of the 0x5324 spawn effect record, which sits at offset 0x14.

### struct Pos5324

```c
struct Pos5324
```

No docblock yet.

Behavior:

- Position of the 0x5324 spawn object, readable as a vector or as a triple.

### struct Obj5324

```c
struct Obj5324
```

No docblock yet.

Behavior:

- Spawn object of the 0x5324 layout. Holds the position, the holder pointer at offset 0x18 and the flag word at offset 0x108.

### struct Half54E0

```c
struct Half54E0
```

No docblock yet.

Behavior:

- Pair of 16 bit values holding a high half and a sound id for the 0x54E0 spawn effect layout.

### struct Word54E0

```c
struct Word54E0
```

No docblock yet.

Behavior:

- Overlays a whole 32 bit word on its high and sound id halves for the 0x54E0 spawn effect layout.

### struct Rec54E0

```c
struct Rec54E0
```

No docblock yet.

Behavior:

- Spawn effect record of the 0x54E0 layout. Holds the activation mode, spawn effect kind, sound id word and two effect masks.

### struct Hold54E0

```c
struct Hold54E0
```

No docblock yet.

Behavior:

- Holder of the 0x54E0 spawn effect record, which sits at offset 0x14.

### struct Pos54E0

```c
struct Pos54E0
```

No docblock yet.

Behavior:

- Position of the 0x54E0 spawn object, readable as a vector or as a triple.

### struct Obj54E0

```c
struct Obj54E0
```

No docblock yet.

Behavior:

- Spawn object of the 0x54E0 layout. Holds the position, the holder pointer at offset 0x18 and the flag word at offset 0x108.

### struct SpawnDefinition

```c
struct SpawnDefinition
```

No docblock yet.

Behavior:

- Definition of a spawned object. Holds flags, kind, id, selector, initial velocity and spawn count.

### struct SpawnDispatchDefinition

```c
struct SpawnDispatchDefinition
```

No docblock yet.

Behavior:

- Dispatch wrapper of a spawn definition, which sits at offset 0x14 after a header.

### struct SpawnDispatchActor

```c
struct SpawnDispatchActor
```

No docblock yet.

Behavior:

- Actor that dispatches spawns. Holds the position, world and definition pointers, the state word and the link to the next actor.

### struct SpawnDispatchObject

```c
struct SpawnDispatchObject
```

No docblock yet.

Behavior:

- Object created by a spawn dispatch. Holds the position, world, dispatch definition, rotation, motion quaternion and scale.

### struct SpawnDispatchOwner

```c
struct SpawnDispatchOwner
```

No docblock yet.

Behavior:

- Owner of a spawn dispatch. Holds the callback table, update, draw and hit handlers, the spawn id and the remaining spawn count.

### struct SpawnDispatchConfig

```c
struct SpawnDispatchConfig
```

No docblock yet.

Behavior:

- Configuration of a spawn dispatch. Exposes the enabled byte at offset 0x1D.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [Source/Ai/Devices/actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [devicecallback](../../Source/Ai/Devices/devicecallback.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [playermatrix](../../Source/Ai/Devices/playermatrix.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [turretai](../../Source/Ai/Enemies/turretai.md), [Source/Ai/player](../../Source/Ai/player.md), [playerai](../../Source/Ai/playerai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [events](../../Source/Engine/events.md), [ghot](../../Source/Engine/ghot.md), [particle](../../Source/Engine/particle.md), [Source/Engine/scene](../../Source/Engine/scene.md), [pickup](../../Source/pickup.md)
- Related Blobs: none
