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

### struct DamageActor

```c
struct DamageActor
```

Actor or effect as the damage code reads it.

Behavior:

- Views a level actor or particle through the fields that the damage rules test.

### struct ReactionPlayer

```c
struct ReactionPlayer
```

Player as the hit reaction reads it.

Behavior:

- Gives the reaction the camera to shake and the sound base of the hit player.

### struct ReactionActor

```c
struct ReactionActor
```

Actor as the hit reaction reads it.

Behavior:

- Views a level actor through the fields that the knockback and feedback code uses.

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

- Uses: [gameplay_camera](../Common/gameplay_camera.md), [sharedplayer](../Common/sharedplayer.md), [vector](../Common/vector.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: [events](../../Source/Engine/events.md)
- Related Blobs: none
