<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_inventory.md) | [Up](../../Home.md) | [Next](../World/actor_motion_event.md)

# weapon_switch_actions

Source: `Include/Weapons/weapon_switch_actions.h`

## Data

### struct WeaponSwitchActionView

```c
struct WeaponSwitchActionView
```

Player fields used by the weapon switch actions.

Behavior:

- The weapon switch reads and writes the single round flags and the reserved words and pointers of the player through this layout.

### struct SourceWeaponApplyScaledSideYaw

```c
struct SourceWeaponApplyScaledSideYaw
```

Source field of the side yaw.

Behavior:

- The side yaw reads the source speed through this layout.

### struct Event

```c
struct Event
```

Side yaw event.

Behavior:

- The side yaw reads the event's side and its source through this layout.

## Functions

None.

---

## Related

- Uses: [approachlocation](../Common/approachlocation.md), [lens_flare](../Common/lens_flare.md), [menu_ui_providers](../Common/menu_ui_providers.md), [shared_debugfield](../Common/shared_debugfield.md), [sharedplayer](../Common/sharedplayer.md), [weapon_marker_and_profile_views](../Common/weapon_marker_and_profile_views.md), [types](../types.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [Source/Ai/player](../../Source/Ai/player.md), [playerai](../../Source/Ai/playerai.md), [Source/Engine/session](../../Source/Engine/session.md)
- Related Blobs: none
