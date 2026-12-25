<!-- cakeunbake:generated, do not edit by hand -->

[Prev](propgeometry.md) | [Up](../../Home.md) | [Next](record.md)

# rec

Source: `Include/Common/rec.h`

## Data

### struct TriggeredPathActorPositionWords

```c
struct TriggeredPathActorPositionWords
```

No docblock yet.

Behavior:

- Reads the same position word of a triggered path actor either as a leading byte or as a float coordinate.

### struct WaypointFlags

```c
struct WaypointFlags
```

No docblock yet.

Behavior:

- Reads the flag value of a path waypoint either as a halfword or as a full word.

### struct InteractionModeInfo

```c
struct InteractionModeInfo
```

Entry of an AI mode.

Behavior:

- The entry and update callbacks and the collision settings MUST describe the mode.

### struct CPlatformIntelligence

```c
struct CPlatformIntelligence
```

Platform intelligence settings, the type settings of a platform or door definition.

Behavior:

- Motion, events and sounds of a moving device MUST be read from these settings.

### struct ActorMotionResource

```c
struct ActorMotionResource
```

Intelligence record of a moving device.

Behavior:

- The platform settings MUST follow the common intelligence head.

### struct ActorMotionState

```c
struct ActorMotionState
```

AI state of a moving device: the actor AI state followed by the device words.

Behavior:

- Setup MUST clear the device words before the first update.

### struct WeaponFireState

```c
struct WeaponFireState
```

AI state of a weapon actor: the common actor AI state followed by the weapon words.

Behavior:

- Weapon modes, timers and handlers MUST live in ai; a weapon switch MUST reset the weapon words.

Invariants:

- pad140 holds a word no weapon code reads.

## Functions

None.

---

## Related

- Uses: [actorresourceheader](actorresourceheader.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai_layouts](../Ai/Devices/actionai_layouts.md), [movingai_layouts](../Ai/Devices/movingai_layouts.md), [cbarrel_layouts](../Ai/cbarrel_layouts.md), [animationtriggerdefinition](animationtriggerdefinition.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [gobjinst_layouts](../Engine/Instance/gobjinst_layouts.md), [Include/Render/movingai](../Render/movingai.md), [actionhit](../../Source/Ai/Devices/actionhit.md), [damageai](../../Source/Ai/Devices/damageai.md), [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [turretai](../../Source/Ai/Enemies/turretai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [weaponai](../../Source/Ai/weaponai.md), [trigger_links](../../Source/Engine/trigger_links.md)
- Related Blobs: none
