<!-- cakeunbake:generated, do not edit by hand -->

[Prev](virtual_pager.md) | [Up](../../Home.md) | [Next](weapon_unlock_presets.md)

# weapon_marker_and_profile_views

Source: `Include/Common/weapon_marker_and_profile_views.h`

## Data

### struct WeaponMarkerControllerView

```c
struct WeaponMarkerControllerView
```

No docblock yet.

Behavior:

- Partial view of a weapon marker controller with its callback owner and two remaining time counters.

### struct WeaponMarkerActorContext

```c
struct WeaponMarkerActorContext
```

No docblock yet.

Behavior:

- Partial view of an actor context exposing a state flag byte and the owner pointer at offset 0x1D8.

### struct WeaponMarkerCallbackView

```c
struct WeaponMarkerCallbackView
```

No docblock yet.

Behavior:

- Partial view of a weapon marker exposing its two argument callback pointer at offset 0x5C.

### struct ObjectWeaponsNextAvailableWeapon

```c
struct ObjectWeaponsNextAvailableWeapon
```

No docblock yet.

Behavior:

- Partial view of a player weapon inventory with 43 weapon values at offset 0x603 and the selected weapon index.

### struct WeaponHandOffsetView

```c
struct WeaponHandOffsetView
```

No docblock yet.

Behavior:

- Partial view of a weapon exposing its hand offset vector at offset 0x38.

### struct WeaponAnimationState

```c
struct WeaponAnimationState
```

No docblock yet.

Behavior:

- Partial view of a weapon animation exposing its playback speed at offset 0x168.

### struct PlayerProfileAttachmentView

```c
struct PlayerProfileAttachmentView
```

No docblock yet.

Behavior:

- Partial view of an attachment exposing its scale vector at offset 0x50 and its owner pointer at 0x1D8.

### struct MarkerNode

```c
struct MarkerNode
```

No docblock yet.

Behavior:

- Marker node with an active flag, an extra word and matrix sets used to draw weapon markers.

### struct MarkerActor

```c
struct MarkerActor
```

No docblock yet.

Behavior:

- Partial view of an actor exposing its marker node pointer at offset 0x1D8.

## Functions

None.

---

## Related

- Uses: [gameplay_camera](gameplay_camera.md), [resident_event_handler](resident_event_handler.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [weapon_initializechargeandstartupcues_data](../Render/weapon_initializechargeandstartupcues_data.md), [weapon_switch_actions](../Weapons/weapon_switch_actions.md), [weaponai](../../Source/Ai/weaponai.md), [camera](../../Source/Camera/camera.md), [sky](../../Source/Camera/sky.md), [Source/Engine/Cache/cache](../../Source/Engine/Cache/cache.md), [map](../../Source/Engine/map.md), [menu_image](../../Source/Frontend/menu_image.md), [Source/Menu/pak](../../Source/Menu/pak.md), [track](../../Source/Menu/track.md), [linked](../../Source/Ui/Tsmos/Smp/linked.md), [fx](../../Source/fx.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
