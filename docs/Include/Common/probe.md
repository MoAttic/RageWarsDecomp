<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_score_table.md) | [Up](../../Home.md) | [Next](propgeometry.md)

# probe

Source: `Include/Common/probe.h`

## Data

### struct SoundRequest

```c
struct SoundRequest
```

No docblock yet.

Behavior:

- Stack record of a model effect spawn: only position and owner are written and read.

Invariants:

- No code reads kind, pad or flags; their meaning is unknown.

### struct EnemyCollisionDefinition

```c
struct EnemyCollisionDefinition
```

Enemy definition as collision queries read it: the common header followed by the enemy settings.

Behavior:

- Definitions of kinds 1 and 4 MUST be read through this layout.

Invariants:

- pad18, pad38 and pad40 hold enemy words these queries do not read.

### struct CylinderCollisionDefinition

```c
struct CylinderCollisionDefinition
```

Definition with a collision cylinder right after the common header.

Behavior:

- Radius and height queries of kinds 0, 5, 6, 8, 10, 12, 13 and 14 MUST read this layout.

### struct DestructibleCollisionDefinition

```c
struct DestructibleCollisionDefinition
```

Destructible definition, named as in the retail CDestructibleIntelligence_t record.

Behavior:

- Kind 7 radius and height queries MUST read this layout.

### struct CollisionShapeResource

```c
struct CollisionShapeResource
```

No docblock yet.

Behavior:

- Describes a kind 2 collision resource with a collision mode halfword followed by the height, width and depth of its shape.

Invariants:

- pad24 holds a word no code reads.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [resident_event_handler](resident_event_handler.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [approachlocation](approachlocation.md), [propgeometry](propgeometry.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [insthdr](../../Source/Engine/Instance/insthdr.md)
- Related Blobs: none
