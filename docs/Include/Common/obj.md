<!-- cakeunbake:generated, do not edit by hand -->

[Prev](numberpadscreen.md) | [Up](../../Home.md) | [Next](objb.md)

# obj

Source: `Include/Common/obj.h`

## Data

### struct TurretSetupState

```c
struct TurretSetupState
```

Runtime state of a turret actor, from the start of its AI state.

Behavior:

- Installation MUST set the handlers, and the sentry turret MUST retire when its count or timer runs out.

### struct CTurretIntelligence_t

```c
struct CTurretIntelligence_t
```

Turret intelligence settings, the turret part of an actor definition.

Behavior:

- Targeting, turning and track movement MUST be read from these settings.

### struct NavigationTrack

```c
struct NavigationTrack
```

An actor definition as turrets and moving devices read it: the intelligence record head and its type settings.

Behavior:

- The type settings MUST follow the common intelligence words.

### struct NavActor

```c
struct NavActor
```

A navigation actor seen as a player, a level actor or an owner record.

Behavior:

- All members MUST describe the same actor.

### struct NavVec

```c
struct NavVec
```

A navigation vector with a fourth word.

Behavior:

- Vector math MUST use only the three components.

### struct RotationObject

```c
struct RotationObject
```

A turret state as its mounting direction is read.

Behavior:

- The direction MUST tilt world up onto the mount.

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

- Uses: [actorresourceheader](actorresourceheader.md), [aiprofile](aiprofile.md), [level_actor](level_actor.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [actionai](../../Source/Ai/Devices/actionai.md), [camera](../../Source/Camera/camera.md), [insthdr](../../Source/Engine/Instance/insthdr.md), [PLTFMCOL](../../Source/Engine/Unicol/PLTFMCOL.md), [gregion](../../Source/Engine/gregion.md)
- Related Blobs: none
