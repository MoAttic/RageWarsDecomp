<!-- cakeunbake:generated, do not edit by hand -->

[Prev](name.md) | [Up](../../Home.md) | [Next](navigation_graph.md)

# navigation_actor_search_views

Source: `Include/Common/navigation_actor_search_views.h`

## Data

### struct WeaponSelectionDefinition

```c
struct WeaponSelectionDefinition
```

A character definition as weapon selection reads it.

Behavior:

- Selection MUST take one of the three slot groups.

### struct PlayerWeaponsGetAmmoCapacity

```c
struct PlayerWeaponsGetAmmoCapacity
```

A player as the ammo capacity lookup sees it.

Behavior:

- The lookup MUST use the character definition unless a match uses profile bonuses.

### struct PlayerViewRenderListNode

```c
struct PlayerViewRenderListNode
```

A listed player as first person weapon drawing sees it.

Behavior:

- Drawing MUST match the player camera against the view.

### struct PlayerViewListNode

```c
struct PlayerViewListNode
```

A listed player as third person drawing sees it.

Behavior:

- Drawing MUST skip the player whose camera is the view.

### struct Node_Weapons_EndRound

```c
struct Node_Weapons_EndRound
```

A listed player as the round end sees it.

Behavior:

- The round end MUST flag every listed player.

### struct PlayerTimeScaleListNode

```c
struct PlayerTimeScaleListNode
```

A listed player as the time scale broadcast sees it.

Behavior:

- The broadcast MUST reach every listed player.

### struct PlayerPositionListNode

```c
struct PlayerPositionListNode
```

A listed player as the nearest player search sees it.

Behavior:

- The search MUST compare squared distances.

### struct StickInput

```c
struct StickInput
```

A controller profile as the stick readers see it.

Behavior:

- Readers MUST take the stick position from the previous sample bytes.

### struct StickPlayer

```c
struct StickPlayer
```

A player as the four way stick lookup sees it.

Behavior:

- The lookup MUST read the stick through the player controller.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [aiprofile](aiprofile.md), [albank_s](albank_s.md), [alparam_s](alparam_s.md), [archive_chunk_images](archive_chunk_images.md), [argb_color](argb_color.md), [audio_effect_chain](audio_effect_chain.md), [audio_loaddecodedsamples](audio_loaddecodedsamples.md), [cartridgereadworker](cartridgereadworker.md), [characterselectionroot](characterselectionroot.md), [cheatcode](cheatcode.md), [colorentry](colorentry.md), [ctx](ctx.md), [frontend_video_mode](frontend_video_mode.md), [geometry_blend_and_instance_views](geometry_blend_and_instance_views.md), [group](group.md), [hud_effects](hud_effects.md), [label](label.md), [level_actor](level_actor.md), [lightdata](lightdata.md), [loadout](loadout.md), [manager](manager.md), [match_settings](match_settings.md), [menu_model_preview](menu_model_preview.md), [menu_screen_elements](menu_screen_elements.md), [mtx](mtx.md), [multiplayeroptions](multiplayeroptions.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [note_state](note_state.md), [objb](objb.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [osviscale](osviscale.md), [player_item_inventory](player_item_inventory.md), [player_join_requests](player_join_requests.md), [Include/Common/results](results.md), [resultsoptionsscreen](resultsoptionsscreen.md), [round_session](round_session.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [soundvoicepool](soundvoicepool.md), [texture](texture.md), [vector4f](vector4f.md), [virtual_pager](virtual_pager.md), [weapon_unlock_presets](weapon_unlock_presets.md), [worldsortentry](worldsortentry.md), [types](../types.md), [control](../../Source/Engine/control.md)
- Used By: [cteamselect](../../Source/Ai/cteamselect.md)
- Related Blobs: none
