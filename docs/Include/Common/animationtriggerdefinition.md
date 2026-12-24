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

An actor definition that wraps an animation trigger.

Behavior:

- The trigger MUST follow the common definition words.

### struct ActionInfo

```c
struct ActionInfo
```

Action settings of an actor definition.

Behavior:

- Timed actions MUST start from these settings.

### struct Damage

```c
struct Damage
```

Damage stages of an actor definition.

Behavior:

- The lowest threshold above the health share MUST select the stage.

### struct Health

```c
struct Health
```

Health words of an actor motion state.

Behavior:

- Damage MUST NOT leave health below zero.

### struct Hit

```c
struct Hit
```

A hit delivered to an actor.

Behavior:

- Handlers MUST test the flags before applying damage.

### struct Action

```c
struct Action
```

The motion state as a timed action uses it.

Behavior:

- Setup MUST seed the delay, counter and duration.

### struct CallbackHolder

```c
struct CallbackHolder
```

The motion hooks as the state callback dispatch sees them.

Behavior:

- A null callback MUST be skipped.

### struct ActorLinkCallbackEvent

```c
struct ActorLinkCallbackEvent
```

The motion state as the state callback dispatch sees it.

Behavior:

- A null hook record MUST be skipped.

### struct Descriptor

```c
struct Descriptor
```

An actor definition as damage handling reads it.

Behavior:

- The damage settings MUST follow the common words.

### struct Damageable

```c
struct Damageable
```

A level actor that takes damage.

Behavior:

- Its team byte MUST receive the model stage.

### struct Cell

```c
struct Cell
```

The motion state as trigger range tests see it.

Behavior:

- The test MUST read the contact team and pending action.

### struct Access_s32_40

```c
struct Access_s32_40
```

An actor definition as its value word is read.

Behavior:

- The reader MUST NOT modify the definition.

### struct ActorActionDescriptor

```c
struct ActorActionDescriptor
```

An actor definition as timed action setup reads it.

Behavior:

- Settings MUST follow the common words.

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

Activation settings in the 0x5324 layout.

Behavior:

- Activation MUST follow these settings.

### struct Hold5324

```c
struct Hold5324
```

An actor definition that carries the 0x5324 settings.

Behavior:

- The settings MUST follow the common words.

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

A level actor as the 0x5324 activation reads it.

Behavior:

- Activation MUST update the actor flags.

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

Activation settings in the 0x54E0 layout.

Behavior:

- Activation MUST follow these settings.

### struct Hold54E0

```c
struct Hold54E0
```

An actor definition that carries the 0x54E0 settings.

Behavior:

- The settings MUST follow the common words.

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

A level actor as the 0x54E0 activation reads it.

Behavior:

- Activation MUST update the actor flags.

### struct SpawnDefinition

```c
struct SpawnDefinition
```

What a spawner creates.

Behavior:

- The kind MUST select the spawn path.

### struct SpawnDispatchDefinition

```c
struct SpawnDispatchDefinition
```

A spawner definition with its spawn settings.

Behavior:

- The settings MUST follow the header.

### struct SpawnDispatchActor

```c
struct SpawnDispatchActor
```

A spawned level actor and its list link.

Behavior:

- A new spawn MUST clear the state word.

### struct SpawnDispatchObject

```c
struct SpawnDispatchObject
```

A spawner level actor.

Behavior:

- Spawns MUST start at its position.

### struct SpawnDispatchOwner

```c
struct SpawnDispatchOwner
```

The motion state as spawners and damageable actors install their handlers.

Behavior:

- Installation MUST set every handler.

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

- Uses: [level_actor](level_actor.md), [rec](rec.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [devicecallback](../../Source/Ai/Devices/devicecallback.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [playermatrix](../../Source/Ai/Devices/playermatrix.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [turretai](../../Source/Ai/Enemies/turretai.md), [Source/Ai/player](../../Source/Ai/player.md), [playerai](../../Source/Ai/playerai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [events](../../Source/Engine/events.md), [ghot](../../Source/Engine/ghot.md), [particle](../../Source/Engine/particle.md), [Source/Engine/scene](../../Source/Engine/scene.md), [pickup](../../Source/pickup.md)
- Related Blobs: none
