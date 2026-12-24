<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debug_value_labels.md) | [Up](../../Home.md) | [Next](geometry_layouts.md)

# events_layouts

Source: `Include/Engine/events_layouts.h`

## Data

### struct DamageDefinition

```c
struct DamageDefinition
```

Definition of an actor as the damage code reads it.

Behavior:

- Lets the damage rules choose by the kind of the actor definition.

### struct ActorAnimateState

```c
struct ActorAnimateState
```

Playback state of one actor animation, named after the original CGameAnimateState record.

Behavior:

- Holds what an actor needs to play or blend one animation.

### struct ActorIntelligence

```c
struct ActorIntelligence
```

Behaviour state of an actor, from offset 0x170 to 0x1D8, named after the original CAI record.

Behavior:

- Holds the health, mode and movement targets that the AI and hit code share.

### struct DamageActor

```c
struct DamageActor
```

Actor or effect as the damage and hit reaction code reads it.

Behavior:

- Views a level actor or particle through the fields that the damage rules and feedback code use.

Note: A particle shares only the header and flags; properties and owner are its own at those offsets.

### struct PushScale

```c
struct PushScale
```

Impulse scale of a radial push.

Behavior:

- Passes the signed impulse byte of a damage packet as one word.

## Functions

None.

---

## Related

- Uses: [model_instance](../Common/model_instance.md), [sharedplayer](../Common/sharedplayer.md), [vector](../Common/vector.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: [rangenode](../Render/rangenode.md), [events](../../Source/Engine/events.md)
- Related Blobs: none
