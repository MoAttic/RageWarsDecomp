<!-- cakeunbake:generated, do not edit by hand -->

[Prev](name.md) | [Up](../../Home.md) | [Next](navigation_graph.md)

# navigation_actor_search_views

Source: `Include/Common/navigation_actor_search_views.h`

## Data

### struct NavigationActorSearchStateView

```c
struct NavigationActorSearchStateView
```

No docblock yet.

Behavior:

- Views the navigation actor search state and exposes the resource key record pointer at offset 0x1454.

### struct Actor1DC

```c
struct Actor1DC
```

No docblock yet.

Behavior:

- Views an actor record and exposes the info string table pointer at offset 0x1D8.

### struct NavigationRouteControllerView

```c
struct NavigationRouteControllerView
```

No docblock yet.

Behavior:

- Views a navigation route controller and exposes its current, requested and destination nodes, link slots, link state and release flags.

### struct NavigationActorListEntryView

```c
struct NavigationActorListEntryView
```

No docblock yet.

Behavior:

- Views one navigation actor list entry and exposes the actor pointer stored at offset 60.

### struct WeaponSelectionDefinition

```c
struct WeaponSelectionDefinition
```

No docblock yet.

Behavior:

- Views a weapon definition and exposes its three groups of eight ammo entries used when picking an armed weapon.

## Functions

None.

---

## Related

- Uses: [source](../Ai/source.md), [aiprofile](aiprofile.md), [albank_s](albank_s.md), [alparam_s](alparam_s.md), [archive_chunk_images](archive_chunk_images.md), [argb_color](argb_color.md), [audio_effect_chain](audio_effect_chain.md), [audio_loaddecodedsamples](audio_loaddecodedsamples.md), [audio_voice_slots](audio_voice_slots.md), [cartridgereadworker](cartridgereadworker.md), [characterselectionroot](characterselectionroot.md), [cheatcode](cheatcode.md), [colorentry](colorentry.md), [ctx](ctx.md), [frontend_video_mode](frontend_video_mode.md), [geometry_blend_and_instance_views](geometry_blend_and_instance_views.md), [group](group.md), [hud_effects](hud_effects.md), [label](label.md), [lightdata](lightdata.md), [loadout](loadout.md), [manager](manager.md), [match_settings](match_settings.md), [measured_storage](measured_storage.md), [menu_initializeoptionsscene](menu_initializeoptionsscene.md), [menu_model_preview](menu_model_preview.md), [menu_screen_elements](menu_screen_elements.md), [mtx](mtx.md), [multiplayeroptions](multiplayeroptions.md), [navigation_node_and_route_views](navigation_node_and_route_views.md), [note_state](note_state.md), [objb](objb.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [osviscale](osviscale.md), [player_item_inventory](player_item_inventory.md), [player_join_requests](player_join_requests.md), [Include/Common/results](results.md), [resultsoptionsscreen](resultsoptionsscreen.md), [round_session](round_session.md), [runtime_declarations](runtime_declarations.md), [sharedplayer](sharedplayer.md), [soundvoicepool](soundvoicepool.md), [texture](texture.md), [vector4f](vector4f.md), [virtual_pager](virtual_pager.md), [weapon_unlock_presets](weapon_unlock_presets.md), [worldsortentry](worldsortentry.md), [types](../types.md)
- Used By: [cteamselect](../../Source/Ai/cteamselect.md)
- Related Blobs: none
