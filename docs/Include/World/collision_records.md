<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Weapons/weapon_switch_actions.md) | [Up](../../Home.md) | [Next](../../Source/achieve.md)

# collision_records

Source: `Include/World/collision_records.h`

## Data

### struct Block70

```c
struct Block70
```

A 112 byte block of words.

Behavior:

- Snapshot code MUST copy it as a whole.

### struct CollisionSegmentLimit

```c
struct CollisionSegmentLimit
```

Limit record of a collision segment.

Behavior:

- The projection MUST fade the segment by one minus the limit.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [output](../Common/output.md), [snapshot_actor](../Common/snapshot_actor.md), [sky_postscreenmessage](../Sched/sky_postscreenmessage.md)
- Related Blobs: none
