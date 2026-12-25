<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ai_behaviour_types.md) | [Up](../../Home.md) | [Next](alauxbus_s.md)

# aiprofile

Source: `Include/Common/aiprofile.h`

## Data

### struct PlayerHudEffect

```c
struct PlayerHudEffect
```

No docblock yet.

Behavior:

- Reset record of the HUD effect block inside the player record. Holds slot, owner, state, scale, frame, angle, phase, mode, position, flags and count.

### struct AiProfile

```c
struct AiProfile
```

No docblock yet.

Behavior:

- Saved profile of one player. Holds round totals and counts, control settings, character, name, round flags, team and difficulty.

### struct ResourceLoadState

```c
struct ResourceLoadState
```

No docblock yet.

Behavior:

- Load state of a resource. Holds the handle and two bookkeeping words that are cleared together on release.

### struct Player

```c
struct Player
```

No docblock yet.

Behavior:

- Runtime record of one player. Holds actor parts, position, orientation, movement and weapon flags, controller state, profile links and HUD data.

### struct CCameraText_t

```c
struct CCameraText_t
```

No docblock yet.

Behavior:

- Camera text message node in a doubly linked pool. Holds timing, alpha, kind, text pointer, position and scale.

### struct ModelBlend

```c
struct ModelBlend
```

No docblock yet.

Behavior:

- Model blend record of an actor. Holds the kind, model index, blend target, effect offset, collision flags and options, material flags and height.

### struct AnimationEventHeader

```c
struct AnimationEventHeader
```

No docblock yet.

Behavior:

- Header of the event section of an animation resource. Holds the event count at offset 0x4, and the event entries start eight bytes in.

### struct CollisionQuery

```c
struct CollisionQuery
```

No docblock yet.

Behavior:

- Collision query record made of seven 32 bit words.

## Functions

None.

---

## Related

- Uses: [hud_effects](hud_effects.md), [level_actor](level_actor.md), [model_instance](model_instance.md), [player_score_table](player_score_table.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [vector4f](vector4f.md), [option_and_text_layer_views](../Menu/option_and_text_layer_views.md), [types](../types.md), [onscrn](../../Source/onscrn.md)
- Used By: [actorrec](actorrec.md), [ai_behaviour_types](ai_behaviour_types.md), [effectcontribution](effectcontribution.md), [gameplay_transition](gameplay_transition.md), [integerstate2c](integerstate2c.md), [label](label.md), [menu_screen_elements](menu_screen_elements.md), [multiplayeroptions](multiplayeroptions.md), [navigation_actor_search_views](navigation_actor_search_views.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [obj](obj.md), [pak_enter_player_options](pak_enter_player_options.md), [pickup_entry_tables](pickup_entry_tables.md), [player_action_and_pose_views](player_action_and_pose_views.md), [player_item_inventory](player_item_inventory.md), [Include/Common/results](results.md), [runtime_declarations](runtime_declarations.md), [self](self.md), [sky_layers](sky_layers.md), [textlayermetrics](textlayermetrics.md), [virtual_pager](virtual_pager.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [player_updatefragtagselection_data](../Gfx/player_updatefragtagselection_data.md), [cmenuprofile_opentimedplayerdialog](../Menu/Misc/cmenuprofile_opentimedplayerdialog.md), [setup_setupnamespinner](../Multi/setup_setupnamespinner.md), [ovlgame_initializeplayerpool](../Ovlgame/ovlgame_initializeplayerpool.md), [Include/Ovlgame/player_layouts](../Ovlgame/player_layouts.md), [rangenode](../Render/rangenode.md), [match_qualifies](../../Source/Achieve/match_qualifies.md), [playerai](../../Source/Ai/playerai.md), [channel](../../Source/Engine/Audio/channel.md), [graphics_math](../../Source/Engine/graphics_math.md), [sched](../../Source/Engine/sched.md), [optiontransition](../../Source/Menu/optiontransition.md), [initial](../../Source/Multi/initial.md)
- Related Blobs: none
