<!-- cakeunbake:generated, do not edit by hand -->

[Prev](brain.md) | [Up](../../Home.md) | [Next](callback.md)

# breakable_hits

Source: `Include/Common/breakable_hits.h`

## Data

### struct BreakableHitContext

```c
struct BreakableHitContext
```

The level actor as hit handling reads it, with its team ids and hit counters.

Behavior:

- Hit handling MUST destroy the actor once a hit limit is passed.

### struct IntelligenceHead

```c
struct IntelligenceHead
```

The leading words of an intelligence record, ahead of its type settings.

Behavior:

- The type settings MUST follow at the next word boundary.

### struct BreakableDefinition

```c
struct BreakableDefinition
```

Definition of an action actor: the intelligence record head and its action settings.

Behavior:

- Setup MUST take the flags and the idle and go animations from it.

## Functions

None.

---

## Related

- Uses: [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [animationtriggerdefinition](animationtriggerdefinition.md), [actionai](../../Source/Ai/Devices/actionai.md), [damageai](../../Source/Ai/Devices/damageai.md), [devicecallback](../../Source/Ai/Devices/devicecallback.md), [spawnai](../../Source/Ai/Devices/spawnai.md), [turretai](../../Source/Ai/Enemies/turretai.md)
- Related Blobs: none
