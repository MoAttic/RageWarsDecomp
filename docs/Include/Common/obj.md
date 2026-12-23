<!-- cakeunbake:generated, do not edit by hand -->

[Prev](numberpadscreen.md) | [Up](../../Home.md) | [Next](objb.md)

# obj

Source: `Include/Common/obj.h`

## Data

### struct TurretSetupState

```c
struct TurretSetupState
```

No docblock yet.

Behavior:

- Views a turret during setup and exposes its state byte, threshold, speed, rate, range and the table and event pointers.

### struct Obj

```c
struct Obj
```

No docblock yet.

Behavior:

- Views a game object and exposes its hook pointer, count and timer.

### struct TurretPlayerRelation

```c
struct TurretPlayerRelation
```

No docblock yet.

Behavior:

- Views a turret's link to a player and exposes the linked relation, the info record and an active flag.

### struct Segment

```c
struct Segment
```

No docblock yet.

Behavior:

- Views a turret segment and exposes its rise, radius, angle and length.

### struct Result

```c
struct Result
```

No docblock yet.

Behavior:

- Holds a turret target search result with the target player and its distance.

### struct CTurretIntelligence_t

```c
struct CTurretIntelligence_t
```

No docblock yet.

Behavior:

- Holds turret intelligence settings: gun and rotation nodes, turn rate, sight radius, fire angle and target motion types.

### struct NavigationTrack

```c
struct NavigationTrack
```

No docblock yet.

Behavior:

- Holds a navigation track record with a prefix, flags and an embedded turret intelligence segment.

### struct TurretAimOwnerView

```c
struct TurretAimOwnerView
```

No docblock yet.

Behavior:

- Views the owner of a turret aim and exposes its definition pointer, heading, target heading and pitch.

### struct NavActor

```c
struct NavActor
```

No docblock yet.

Behavior:

- Overlays a navigation actor as a shared player, a level actor or an owner record.

### struct NavVec

```c
struct NavVec
```

No docblock yet.

Behavior:

- Holds a navigation vector as a three component vector plus a fourth float.

### struct RotationObject

```c
struct RotationObject
```

No docblock yet.

Behavior:

- Views the shared object layout that rotation code uses and exposes its X, Y and Z angles at offset 0x130.

### struct WeaponEventSource

```c
struct WeaponEventSource
```

No docblock yet.

Behavior:

- Views the shared object layout that weapon event code uses and exposes its event enabled flag at offset 0xCB.

## Functions

None.

---

## Related

- Uses: [level_actor](level_actor.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [actionai](../../Source/Ai/Devices/actionai.md), [camera](../../Source/Camera/camera.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [PLTFMCOL](../../Source/Engine/Unicol/PLTFMCOL.md), [gregion](../../Source/Engine/gregion.md)
- Related Blobs: none
