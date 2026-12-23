<!-- cakeunbake:generated, do not edit by hand -->

[Prev](vector.md) | [Up](../../Home.md) | [Next](virtual_pager.md)

# vector4f

Source: `Include/Common/vector4f.h`

## Data

### struct CQuatern_t

```c
struct CQuatern_t
```

No docblock yet.

Behavior:

- Quaternion with x, y, z and w float components.

### struct PlayerWeaponStateView

```c
struct PlayerWeaponStateView
```

No docblock yet.

Behavior:

- Partial view of a player exposing the current weapon action code at offset 0x650.

### struct CompactOptionsPageView

```c
struct CompactOptionsPageView
```

No docblock yet.

Behavior:

- Partial view of a compact options page exposing its flag word at offset 0xC.

### struct Hook

```c
struct Hook
```

No docblock yet.

Behavior:

- Hook record holding a callback function pointer that takes two opaque arguments, located at offset 0x8.

### struct WeaponGlobalRuntimeView

```c
struct WeaponGlobalRuntimeView
```

No docblock yet.

Behavior:

- View of the global weapon runtime state exposing its class mode value.

### struct SharedPlayer

```c
struct SharedPlayer
```

No docblock yet.

Behavior:

- Player record read through overlapping unions that expose team, position, model, track and next player links. Player arrays use a 0x16E8 byte stride.

### struct TurretRiderTargetView

```c
struct TurretRiderTargetView
```

No docblock yet.

Behavior:

- Turret rider view holding the targeted player, a heading angle and the aim or position vector.

### struct WeaponFireState

```c
struct WeaponFireState
```

No docblock yet.

Behavior:

- Weapon firing state with animation table, trigger mode, queued action, charge, spin, cooldown and remaining rounds.

### struct FloatOrWord

```c
struct FloatOrWord
```

No docblock yet.

Behavior:

- Four byte value read either as a float or as a signed word.

### struct SettingsE

```c
struct SettingsE
```

No docblock yet.

Behavior:

- Partial view of a settings block exposing the player count byte at offset 0xD.

### struct NavigationNodeCostView

```c
struct NavigationNodeCostView
```

No docblock yet.

Behavior:

- Partial view of a navigation node exposing its travel cost at offset 0x18.

### struct SliderStepRecord

```c
struct SliderStepRecord
```

No docblock yet.

Behavior:

- Partial view of a slider step record exposing its active state at offset 0x54.

### struct Info

```c
struct Info
```

No docblock yet.

Behavior:

- Twenty byte effect info record followed by a waypoint response scale at offset 0x14.

### struct Shared_Actor

```c
struct Shared_Actor
```

No docblock yet.

Behavior:

- Actor record with color, subtype, variant pointer, action, weapon flags, six effect infos and an entity pointer.

### struct PaddedFloatView

```c
struct PaddedFloatView
```

No docblock yet.

Behavior:

- View of a record whose float value sits at offset 0x4.

### struct WeaponActionRecord

```c
struct WeaponActionRecord
```

No docblock yet.

Behavior:

- Weapon action record holding a 16-bit action code and padding to 0x18 bytes.

### struct SoundPlayerStateTableView

```c
struct SoundPlayerStateTableView
```

No docblock yet.

Behavior:

- Partial view of a sound player exposing the selected sound index at 0x3C and the sound state table at 0x40.

### struct ActorEffectEventView

```c
struct ActorEffectEventView
```

No docblock yet.

Behavior:

- Actor effect event exposing an event index and the actor pointer it targets.

### struct PlayerStartupSoundView

```c
struct PlayerStartupSoundView
```

No docblock yet.

Behavior:

- Partial view of a player exposing its startup sound node at offset 0x11C0.

### struct SliderTransitionView

```c
struct SliderTransitionView
```

No docblock yet.

Behavior:

- Partial view of a slider exposing its transition mode state at offset 0x58.

### struct Owner

```c
struct Owner
```

No docblock yet.

Behavior:

- Owner transform record with position, track pointer, scale, orientation quaternion, heading and a transform matrix.

## Functions

None.

---

## Related

- Uses: [mtx](mtx.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [collision_ray](../Anim/collision_ray.md), [ai_behaviour_types](ai_behaviour_types.md), [aiprofile](aiprofile.md), [animationtriggerdefinition](animationtriggerdefinition.md), [breakable_hits](breakable_hits.md), [effectcontribution](effectcontribution.md), [frag_tag_scores](frag_tag_scores.md), [gameplay_camera](gameplay_camera.md), [gameplay_round_rules](gameplay_round_rules.md), [level_actor](level_actor.md), [material_tree](material_tree.md), [multiplayeroptions](multiplayeroptions.md), [music_track_volume](music_track_volume.md), [navigation_actor_search_views](navigation_actor_search_views.md), [obj](obj.md), [objb](objb.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [pickup_entry_tables](pickup_entry_tables.md), [rec](rec.md), [runtime_declarations](runtime_declarations.md), [scene_switch](scene_switch.md), [shared_particleinstance](shared_particleinstance.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [pak_profile_prompt_views](../Menu/pak_profile_prompt_views.md), [teammenu](../Menu/teammenu.md), [player_controller_reset_views](../Render/player_controller_reset_views.md), [aim_types](../Weapons/aim_types.md), [sequencer](../../Source/Engine/Audio/sequencer.md), [heap](../../Source/Engine/Cache/heap.md), [events](../../Source/Engine/events.md), [ghot](../../Source/Engine/ghot.md), [gregion](../../Source/Engine/gregion.md), [link](../../Source/Engine/link.md), [Source/Engine/session](../../Source/Engine/session.md)
- Related Blobs: none
