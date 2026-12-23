<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_voidcallback.md) | [Up](../../Home.md) | [Next](sky_layers.md)

# sharedplayer

Source: `Include/Common/sharedplayer.h`

## Data

### struct Box

```c
struct Box
```

No docblock yet.

Behavior:

- Axis-aligned bounding box stored as minimum and maximum corner vectors.

### struct MemoryUsageStats

```c
struct MemoryUsageStats
```

No docblock yet.

Behavior:

- Single integer counter reporting a memory usage value.

### struct Settings

```c
struct Settings
```

No docblock yet.

Behavior:

- Partial view of the settings block exposing the two option flags at offsets 0x78 and 0x80.

### struct Held

```c
struct Held
```

No docblock yet.

Behavior:

- Partial view of a held actor exposing its type byte, flag word at 0x100 and option word at 0x122C.

### struct Model

```c
struct Model
```

No docblock yet.

Behavior:

- Partial view of a model definition exposing its class, flag word, eight slot entries and weapon height.

### struct Shared_Quad

```c
struct Shared_Quad
```

No docblock yet.

Behavior:

- Four-word value read either as integer transport words or as quaternion float coefficients.

### struct Mount

```c
struct Mount
```

No docblock yet.

Behavior:

- Holds a mount's embedded animation record and its current animation selector.

### struct Rider

```c
struct Rider
```

No docblock yet.

Behavior:

- Rider state with facing direction, frame record, throttle, base position and change value.

### struct Profile

```c
struct Profile
```

No docblock yet.

Behavior:

- Saved player profile record holding name, progress, unlock and achievement flags, best times and per-slot level bits.

### struct Matrix

```c
struct Matrix
```

No docblock yet.

Behavior:

- Sixteen-float transform matrix stored as a flat array.

### struct Controls

```c
struct Controls
```

No docblock yet.

Behavior:

- Partial view of a player control record exposing the control mode, team and active flag.

### struct Shared_Emitter

```c
struct Shared_Emitter
```

No docblock yet.

Behavior:

- Emitter record with a world position, owning model pointer, quaternion rotation and yaw angle.

### struct Shared_Effect

```c
struct Shared_Effect
```

No docblock yet.

Behavior:

- Partial view of an effect record exposing its state word at offset 0xB4.

### struct Record

```c
struct Record
```

No docblock yet.

Behavior:

- Per-player match record exposing character id, frag tag enable, team, difficulty and display fields.

### struct View

```c
struct View
```

No docblock yet.

Behavior:

- Camera view state with key pointer, viewport rectangle, position, plane normal, blend values and colors.

### struct Shared_Body

```c
struct Shared_Body
```

No docblock yet.

Behavior:

- Partial view of a physics body exposing its kind code and ceiling height.

### struct Shared_Input

```c
struct Shared_Input
```

No docblock yet.

Behavior:

- Input record with transport words, a shadow pointer and the held and pressed button masks.

### struct Shared_Slot

```c
struct Shared_Slot
```

No docblock yet.

Behavior:

- Powerup slot with an owned flag and an action id where -1 marks the slot free.

### struct Body

```c
struct Body
```

No docblock yet.

Behavior:

- Partial view of a body record exposing its speed value at offset 0x24.

### struct Controller

```c
struct Controller
```

No docblock yet.

Behavior:

- Player controller state with raw buttons, current weapon, button mask, state code and owning actor.

### struct Ctrl

```c
struct Ctrl
```

No docblock yet.

Behavior:

- Partial view of a control record exposing one flag byte at offset 0x8F.

### struct PlayerActionPhysics

```c
struct PlayerActionPhysics
```

No docblock yet.

Behavior:

- Action-resource physics header carrying the player movement gravity, independent of allocated ribbon segments.

### struct Mode

```c
struct Mode
```

No docblock yet.

Behavior:

- Movement mode record that points to the action physics used by the player.

### struct StateInfo

```c
struct StateInfo
```

No docblock yet.

Behavior:

- State table entry with an enter callback, a timer and a state parameter.

### struct Character

```c
struct Character
```

No docblock yet.

Behavior:

- Partial view of a character definition exposing the per ammo type maximum counts at offset 0x108.

### struct PakStatusProfile

```c
struct PakStatusProfile
```

No docblock yet.

Behavior:

- Controller Pak status profile with four word values, a flag byte and an eight byte name.

### struct PlayerDamageFlagsView

```c
struct PlayerDamageFlagsView
```

No docblock yet.

Behavior:

- Partial view of a player exposing the damage flag word at offset 0x122C.

### struct ActorEmitterSource

```c
struct ActorEmitterSource
```

No docblock yet.

Behavior:

- Partial view of an actor used as an emitter source exposing its kind byte and flag word.

### struct LinkedWorldFlagsView

```c
struct LinkedWorldFlagsView
```

No docblock yet.

Behavior:

- Partial view of a linked world record exposing its flag word at offset 0x14.

### struct PakMenuSlot

```c
struct PakMenuSlot
```

No docblock yet.

Behavior:

- Controller Pak menu slot with its controller port and the input flags used for selection.

### struct NavigationNodeOwnerView

```c
struct NavigationNodeOwnerView
```

No docblock yet.

Behavior:

- Partial view of a navigation node owner exposing its active flag at offset 0x294.

### struct FragTagProfileFlagView

```c
struct FragTagProfileFlagView
```

No docblock yet.

Behavior:

- Partial view of a player profile exposing the frag tag enable byte at offset 0x8F.

### struct Saved

```c
struct Saved
```

No docblock yet.

Behavior:

- Saved status record with four word values, a flag, eight bytes and a checksum over the preceding 20 bytes.

### struct PlayerSavedProfileOwner

```c
struct PlayerSavedProfileOwner
```

No docblock yet.

Behavior:

- Partial view of a player owning a saved Controller Pak status profile pointer at offset 0x5D8.

## Functions

None.

---

## Related

- Uses: [cache_allocresourceblock](../Cache/cache_allocresourceblock.md), [small_records](small_records.md), [vector](vector.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [collision_ray](../Anim/collision_ray.md), [voice_and_spatial_source_views](../Audio/voice_and_spatial_source_views.md), [collision_sweep_views](../Camera/collision_sweep_views.md), [fade_and_color_blend_views](../Camera/fade_and_color_blend_views.md), [actorrec](actorrec.md), [actorresourceheader](actorresourceheader.md), [ai_behaviour_types](ai_behaviour_types.md), [aiprofile](aiprofile.md), [animation](animation.md), [animation_pool](animation_pool.md), [animationtriggerdefinition](animationtriggerdefinition.md), [approachlocation](approachlocation.md), [audio_loaddecodedsamples](audio_loaddecodedsamples.md), [audio_voice_slots](audio_voice_slots.md), [box_contact](box_contact.md), [breakable_hits](breakable_hits.md), [colorentry](colorentry.md), [effectcontribution](effectcontribution.md), [frag_tag_scores](frag_tag_scores.md), [frontend_video_mode](frontend_video_mode.md), [gameplay_camera](gameplay_camera.md), [gameplay_movement](gameplay_movement.md), [gameplay_round_rules](gameplay_round_rules.md), [gameplay_transition](gameplay_transition.md), [group](group.md), [integerstate2c](integerstate2c.md), [label](label.md), [level_actor](level_actor.md), [level_input](level_input.md), [level_placement](level_placement.md), [listheader](listheader.md), [listnode](listnode.md), [lldivresult](lldivresult.md), [loadout](loadout.md), [localdecoderange](localdecoderange.md), [material_tree](material_tree.md), [menu_model_preview](menu_model_preview.md), [menu_screen_setup](menu_screen_setup.md), [model_tree_region_operations](model_tree_region_operations.md), [motion_step](motion_step.md), [mtx](mtx.md), [multiplayeroptions](multiplayeroptions.md), [music_track_volume](music_track_volume.md), [name](name.md), [navigation_actor_search_views](navigation_actor_search_views.md), [navigation_graph](navigation_graph.md), [numberpadscreen](numberpadscreen.md), [obj](obj.md), [objb](objb.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [output](output.md), [packedmeshmaterial](packedmeshmaterial.md), [pak_menu](pak_menu.md), [pak_player_panel](pak_player_panel.md), [pak_preview_selection](pak_preview_selection.md), [pak_profile_load](pak_profile_load.md), [pickup_entry_tables](pickup_entry_tables.md), [player_action_and_pose_views](player_action_and_pose_views.md), [player_message_menu](player_message_menu.md), [player_pool_and_inode_cache_views](player_pool_and_inode_cache_views.md), [player_score_table](player_score_table.md), [player_sequence_state](player_sequence_state.md), [probe](probe.md), [propgeometry](propgeometry.md), [rec](rec.md), [rendersettings](rendersettings.md), [rendersortrecord](rendersortrecord.md), [respawn_menu_actor](respawn_menu_actor.md), [Include/Common/results](results.md), [resultsoptionsscreen](resultsoptionsscreen.md), [route_chase_records](route_chase_records.md), [runtime_declarations](runtime_declarations.md), [scene_switch](scene_switch.md), [selectionscreenstate](selectionscreenstate.md), [self](self.md), [shared_optionsscreen](shared_optionsscreen.md), [shared_particleinstance](shared_particleinstance.md), [shared_scratch](shared_scratch.md), [sky_layers](sky_layers.md), [snapshot_actor](snapshot_actor.md), [soundvoicepool](soundvoicepool.md), [track_spline](track_spline.md), [vector4f](vector4f.md), [virtual_pager](virtual_pager.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [widget_tree](widget_tree.md), [world](world.md), [worldsortentry](worldsortentry.md), [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [gobjinst_layouts](../Engine/Instance/gobjinst_layouts.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [attack_selectweightedattackbehavior](../Game/attack_selectweightedattackbehavior.md), [doublebits](../Math/doublebits.md), [optioneditstate](../Menu/optioneditstate.md), [pak_profile_prompt_views](../Menu/pak_profile_prompt_views.md), [playersettings](../Menu/playersettings.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [teammenu](../Menu/teammenu.md), [track_types](../Menu/track_types.md), [animation_frame_and_ribbon_views](../Render/animation_frame_and_ribbon_views.md), [Include/Render/movingai](../Render/movingai.md), [particle_spawninterpolatedtrail](../Render/particle_spawninterpolatedtrail.md), [player_controller_reset_views](../Render/player_controller_reset_views.md), [rangenode](../Render/rangenode.md), [simple_instance_record](../Scene/simple_instance_record.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [aim_types](../Weapons/aim_types.md), [weapon_switch_actions](../Weapons/weapon_switch_actions.md), [cbarrel](../../Source/Ai/cbarrel.md), [audioworld](../../Source/Engine/Audio/audioworld.md), [channel](../../Source/Engine/Audio/channel.md), [sequencer](../../Source/Engine/Audio/sequencer.md), [heap](../../Source/Engine/Cache/heap.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [instcol](../../Source/Engine/Unicol/instcol.md), [control](../../Source/Engine/control.md), [events](../../Source/Engine/events.md), [ghot](../../Source/Engine/ghot.md), [lighting](../../Source/Engine/lighting.md), [particle](../../Source/Engine/particle.md), [rumble](../../Source/Engine/rumble.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
