<!-- cakeunbake:generated, do not edit by hand -->

[Prev](virtual_pager.md) | [Up](../../Home.md) | [Next](weapon_unlock_presets.md)

# weapon_marker_and_profile_views

Source: `Include/Common/weapon_marker_and_profile_views.h`

## Data

### struct WeaponMarkerActorContext

```c
struct WeaponMarkerActorContext
```

A weapon actor as the per frame weapon update sees it.

Behavior:

- The update MUST reach the owner through the actor link.

### struct ObjectWeaponsNextAvailableWeapon

```c
struct ObjectWeaponsNextAvailableWeapon
```

A player as the replacement weapon search sees it.

Behavior:

- The search MUST compare the second byte of each action entry.

### struct WeaponAnimationState

```c
struct WeaponAnimationState
```

A player controller as the barrel spin updates see it.

Behavior:

- Spin updates MUST set the feedback rate.

### struct MarkerNode

```c
struct MarkerNode
```

A player as the red marker drawing sees it through the actor link.

Behavior:

- Drawing MUST only happen while the overlay state is nonzero.

### struct MarkerActor

```c
struct MarkerActor
```

An actor as the red marker drawing receives it.

Behavior:

- Its link MUST name the player that carries the marker.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [gameplay_camera](gameplay_camera.md), [level_actor](level_actor.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [weapon_initializechargeandstartupcues_data](../Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../Weapons/weapon_switch_actions.md), [camera](../../Source/Camera/camera.md), [gsky](../../Source/Camera/gsky.md), [sky](../../Source/Camera/sky.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md), [map](../../Source/Engine/map.md), [menu_image](../../Source/Frontend/menu_image.md), [Source/Menu/pak](../../Source/Menu/pak.md), [track](../../Source/Menu/track.md), [linked](../../Source/Ui/Tsmos/Smp/linked.md), [fx](../../Source/fx.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
