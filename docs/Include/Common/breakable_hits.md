<!-- cakeunbake:generated, do not edit by hand -->

[Prev](brain.md) | [Up](../../Home.md) | [Next](callback.md)

# breakable_hits

Source: `Include/Common/breakable_hits.h`

## Data

### struct BreakableHitContext

```c
struct BreakableHitContext
```

No docblock yet.

Behavior:

- Views the fields of a breakable actor that hit handling reads, including its position, descriptor, flags, team ids and hit counters and limits.

### struct BreakableHitStateView

```c
struct BreakableHitStateView
```

No docblock yet.

Behavior:

- Views the team and active byte of a breakable actor so hit handling can test ownership and liveness.

### struct TurretTargetVisibilityView

```c
struct TurretTargetVisibilityView
```

No docblock yet.

Behavior:

- Views the aim vector of a turret target so visibility checks can read where the target is aimed.

### struct BreakableDefinition

```c
struct BreakableDefinition
```

No docblock yet.

Behavior:

- Holds the definition fields that breakable actor flag setup reads, namely flags, a state callback trigger value and health.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [damageai](../../Source/Ai/Devices/damageai.md), [devicecallback](../../Source/Ai/Devices/devicecallback.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [turretai](../../Source/Ai/Enemies/turretai.md)
- Related Blobs: none
