<!-- cakeunbake:generated, do not edit by hand -->

[Prev](route_cursor.md) | [Up](../../Home.md) | [Next](scene_switch.md)

# runtime_declarations

Source: `Include/Common/runtime_declarations.h`

## Data

### struct PackedGameOptions

```c
struct PackedGameOptions
```

No docblock yet.

Behavior:

- Packed game option value readable as a big endian halfword or as two bytes, followed by its saturated HUD sprite mode.

### struct ALDelayAudioSetEffectParameter

```c
struct ALDelayAudioSetEffectParameter
```

No docblock yet.

Behavior:

- Delay effect state of the audio library that holds input and output offsets, feedforward and feedback coefficients, gain and resampler values.

### struct ALEnvMixer_s

```c
struct ALEnvMixer_s
```

No docblock yet.

Behavior:

- Envelope mixer filter of the audio library that holds pan, volume, dry and wet amounts and left and right volume ramps.

### struct ALSeqPlayer88

```c
struct ALSeqPlayer88
```

No docblock yet.

Behavior:

- Sequence player of the audio library that holds the target sequence, bank, tempo, playback state, channel mask, volume and event queue.

### struct ALSoundStatehandleEvent

```c
struct ALSoundStatehandleEvent
```

No docblock yet.

Behavior:

- Per-sound state of the sound player that holds the voice, sound, priority, pitch, state, volume, pan and effects mix.

### struct ALSndpEventhandleEvent

```c
struct ALSndpEventhandleEvent
```

No docblock yet.

Behavior:

- Sound player event message that is read as a generic event or as a typed event carrying a sound state and an optional value.

### struct Angles

```c
struct Angles
```

No docblock yet.

Behavior:

- Turning state that stores a heading, a pitch, a target angle and the number of steps left to reach it.

### struct VoicePitchAngles

```c
struct VoicePitchAngles
```

No docblock yet.

Behavior:

- Voice pitch turning state that stores a heading, a pitch, a target angle, the steps left and a start delay.

### struct Attachment

```c
struct Attachment
```

No docblock yet.

Behavior:

- Attachment record that stores a type, a position offset and the resource manager parameters of the attached item.

### struct Binding

```c
struct Binding
```

No docblock yet.

Behavior:

- Menu binding that holds a value type and the storage accessor function of the bound setting.

### struct ActorDamageHookView

```c
struct ActorDamageHookView
```

No docblock yet.

Behavior:

- Partial actor view that exposes the damage callback at offset 0x110.

### struct VoicePitchChannelContext

```c
struct VoicePitchChannelContext
```

No docblock yet.

Behavior:

- Audio context view for voice pitch updates that exposes the channel array, sixteen slot ids and the current frame.

### struct SoundDescriptor

```c
struct SoundDescriptor
```

No docblock yet.

Behavior:

- Description of one sound that holds its group, sample, priority, mode, flags, pitch preset and a yaw, X and Y position.

### struct Source110

```c
struct Source110
```

No docblock yet.

Behavior:

- Actor state source view that exposes velocity, flags, limit, current and previous state, counter and the state change markers.

### struct Dest

```c
struct Dest
```

No docblock yet.

Behavior:

- Runtime state of a spawned actor that holds health, level, state machine fields, positions, timers, callbacks and fire controls.

### struct StateEntry

```c
struct StateEntry
```

No docblock yet.

Behavior:

- Entry of an actor state table that holds the state id, enter and update callbacks, a scale, a threshold and flags.

### struct ActorStateTable

```c
struct ActorStateTable
```

No docblock yet.

Behavior:

- Linked table of actor StateEntry records that points at the next table in the chain.

### struct EffectTarget

```c
struct EffectTarget
```

No docblock yet.

Behavior:

- Target of an effect that holds the actor pointer, a position, a matrix index and the victim team.

### struct EffectEventsSpawnAttachedEffect

```c
struct EffectEventsSpawnAttachedEffect
```

No docblock yet.

Behavior:

- Partial actor view used when spawning an attached effect that exposes scale, target, offset and a child link.

### struct EntryOvlSceneDispatchAndRecycleQueuedTriggers

```c
struct EntryOvlSceneDispatchAndRecycleQueuedTriggers
```

No docblock yet.

Behavior:

- Node of the queued scene trigger list that holds a link to the next node and a trigger handle.

### struct ParticleEffectRelocationSlot

```c
struct ParticleEffectRelocationSlot
```

No docblock yet.

Behavior:

- Slot of the particle effect relocation table that holds the item pointer to relocate.

### struct GameLocalizationState

```c
struct GameLocalizationState
```

No docblock yet.

Behavior:

- Partial game settings view that exposes the language byte at offset 0x581.

### struct GlobalsMenuSetOptionsSceneSelection

```c
struct GlobalsMenuSetOptionsSceneSelection
```

No docblock yet.

Behavior:

- Scene selection view that holds the gameplay camera used for particle matrices and the view width and height.

### struct Piece

```c
struct Piece
```

No docblock yet.

Behavior:

- Model piece record that holds a tag and the relocated offsets from 0x18 to 0x38.

### struct HudCue

```c
struct HudCue
```

No docblock yet.

Behavior:

- HUD sound cue state that holds a handle, an ambient id, two cue ids and a state word.

### struct Init

```c
struct Init
```

No docblock yet.

Behavior:

- Placement record that holds an id, a position, a radius, a kind, an index, flags, a model id and an angle.

### struct TrackOpacityKey

```c
struct TrackOpacityKey
```

No docblock yet.

Behavior:

- Keyframe of a track opacity curve that holds an opacity value and its time.

### struct ListScreenItem

```c
struct ListScreenItem
```

No docblock yet.

Behavior:

- Partial list screen widget view that exposes its alpha, X position and width.

### struct ListScreenModel

```c
struct ListScreenModel
```

No docblock yet.

Behavior:

- Opaque 192-byte model slot of the list screen.

### struct ListScreenScreen

```c
struct ListScreenScreen
```

No docblock yet.

Behavior:

- State of the list screen that holds five model slots, left and right item lists, a countdown, a category and the current selection.

### struct MatchRewardsRecord

```c
struct MatchRewardsRecord
```

No docblock yet.

Behavior:

- Profile reward record that holds the play counts and unlock flags of 36 entries and two running totals.

### struct Variable

```c
struct Variable
```

No docblock yet.

Behavior:

- Typed menu variable that holds a value type, a minimum, a maximum, a step and the accessor function.

### struct ModelPreviewRow

```c
struct ModelPreviewRow
```

No docblock yet.

Behavior:

- Row of the model preview that holds a model id, a state, a fade value, hold ticks and an image id.

### struct ModelPreviewScreen

```c
struct ModelPreviewScreen
```

No docblock yet.

Behavior:

- Model preview screen state that is read either as the cursor, window and stat text fields or as the model workspace at offset 0xC8.

### struct Motion

```c
struct Motion
```

No docblock yet.

Behavior:

- Partial actor motion view that exposes the heading and two rate values.

### struct VoicePitchMotion

```c
struct VoicePitchMotion
```

No docblock yet.

Behavior:

- Partial actor motion view for voice pitch updates that exposes the heading and a pitch factor.

### struct CacheEvictionNode

```c
struct CacheEvictionNode
```

No docblock yet.

Behavior:

- Node of the cache eviction list that holds a start and end address, flags, the last use tick and a next link.

### struct PickupGoalAvailabilityNode

```c
struct PickupGoalAvailabilityNode
```

No docblock yet.

Behavior:

- Pickup goal node that holds an id and a kind byte used to test availability.

### struct OptionsOpenItem

```c
struct OptionsOpenItem
```

No docblock yet.

Behavior:

- Partial options menu item view that exposes its color halfword at offset 0x1A.

### struct OptionsOpenScreen

```c
struct OptionsOpenScreen
```

No docblock yet.

Behavior:

- State of the options open screen that holds the title, list, window, four buttons, cursor item, mode and open and full flags.

### struct AudioOwnerView

```c
struct AudioOwnerView
```

No docblock yet.

Behavior:

- Partial audio owner view that exposes the sound block, twenty sample ids and the listener pointer.

### struct PakNotesMenu

```c
struct PakNotesMenu
```

No docblock yet.

Behavior:

- Controller Pak notes menu view that exposes the note item list and the owning Pak menu slot.

### struct PakStatusPakSaveMenu

```c
struct PakStatusPakSaveMenu
```

No docblock yet.

Behavior:

- Controller Pak save menu view that exposes the status text, the player and the Pak menu slot.

### struct VoiceVolumeParameters

```c
struct VoiceVolumeParameters
```

No docblock yet.

Behavior:

- Partial voice parameter block that exposes the pan value at offset 0x18.

### struct PatrolBot

```c
struct PatrolBot
```

No docblock yet.

Behavior:

- Patrol view of a bot that exposes the current node, goal, route and position along the route.

### struct PatrolPlayer

```c
struct PatrolPlayer
```

No docblock yet.

Behavior:

- Patrol view of a player that reaches the controlling PatrolBot at offset 0x1454.

### struct PatrolActor

```c
struct PatrolActor
```

No docblock yet.

Behavior:

- Patrol view of an actor that reaches its PatrolPlayer at offset 0x1D8.

### struct PatrolRouteSet

```c
struct PatrolRouteSet
```

No docblock yet.

Behavior:

- Patrol route set view that exposes the pointer to the route count at offset 0x7C.

### struct PickupGoalControllerView

```c
struct PickupGoalControllerView
```

No docblock yet.

Behavior:

- Bot controller view for pickup goals that exposes the search key, selected node, node history, current goal and goal set.

### struct Plan

```c
struct Plan
```

No docblock yet.

Behavior:

- Bot plan record that holds the aim target flag, current and approach targets, collision mask, aim yaw and height, route cursor and position.

### struct PlayerList

```c
struct PlayerList
```

No docblock yet.

Behavior:

- List of players that holds a handle array, the player array pointer and the player count.

### struct PlayerRankInner

```c
struct PlayerRankInner
```

No docblock yet.

Behavior:

- Rank display record that exposes the text array pointer at offset 0x10.

### struct PlayerFlashView

```c
struct PlayerFlashView
```

No docblock yet.

Behavior:

- Partial player view that exposes the screen flash word at offset 0x544 and the level byte at offset 0x54D.

### struct SoundPlayerSlot

```c
struct SoundPlayerSlot
```

No docblock yet.

Behavior:

- Slot of the sound player that holds its owner, state, value, timer, amount and flags.

### struct SoundPlayerSlotPool

```c
struct SoundPlayerSlotPool
```

No docblock yet.

Behavior:

- Pool of sound player slots that exposes the slot array pointer and the slot count.

### struct SlotCC

```c
struct SlotCC
```

No docblock yet.

Behavior:

- Voice slot of the audio player that holds its index, state, serial, key, priority, id, mode and active state.

### struct RecordD90

```c
struct RecordD90
```

No docblock yet.

Behavior:

- Audio voice table that holds a header pointer and seventeen voice slots.

### struct ResultsHeadingName

```c
struct ResultsHeadingName
```

No docblock yet.

Behavior:

- Name record of the results heading that holds a pointer to the name text.

### struct ResultsHeadingCharacter

```c
struct ResultsHeadingCharacter
```

No docblock yet.

Behavior:

- Character record of the results heading that points at the ResultsHeadingName shown for it.

### struct ResultsHeadingRecord

```c
struct ResultsHeadingRecord
```

No docblock yet.

Behavior:

- Record of the results heading that exposes the array of best times starting at offset 0x94.

### struct ResultsHeadingStage

```c
struct ResultsHeadingStage
```

No docblock yet.

Behavior:

- Stage record of the results heading that exposes the time byte at offset 0x24.

### struct Selection

```c
struct Selection
```

No docblock yet.

Behavior:

- Partial menu state view that exposes the selected stage, the current selection and the match count.

### struct Shared_AnimState

```c
struct Shared_AnimState
```

No docblock yet.

Behavior:

- Animation state view that exposes the active flag byte at offset 0xB.

### struct Shared_GlobalFlowState

```c
struct Shared_GlobalFlowState
```

No docblock yet.

Behavior:

- Global flow state that holds the scene transition and reset words, an active flag and a count.

### struct Shared_GlobalRuntimeState

```c
struct Shared_GlobalRuntimeState
```

No docblock yet.

Behavior:

- Global runtime state that exposes the actor list, message context, localization, frozen flag and flow state.

### struct Shared_PosePartEntry

```c
struct Shared_PosePartEntry
```

No docblock yet.

Behavior:

- Pose part table entry at offset 0x64 that packs the parent index, kind, phase, still and sway fields in one word.

### struct Shared_PosePartTable

```c
struct Shared_PosePartTable
```

No docblock yet.

Behavior:

- Variable length table of pose parts that stores an entry stride and count followed by the entry data.

### struct Shared_PoseModel

```c
struct Shared_PoseModel
```

No docblock yet.

Behavior:

- Pose model view that exposes the model kind and its vertical offset.

### struct Shared_PosePart

```c
struct Shared_PosePart
```

No docblock yet.

Behavior:

- Pose part state that holds the effect part mask, the twist step, four twist joints and the twist axis.

### struct Shared_PoseWorld

```c
struct Shared_PoseWorld
```

No docblock yet.

Behavior:

- Pose world view that exposes the impact twist pending flag and the world scale.

### struct Shared_PoseActor

```c
struct Shared_PoseActor
```

No docblock yet.

Behavior:

- Actor view used for posing that holds position, model, matrix, bone data, two animation states, pose part, world link and pose callback.

### struct Shared_PoseContext

```c
struct Shared_PoseContext
```

No docblock yet.

Behavior:

- Context passed to a pose callback that links the current part, actor, matrix, part table, model pack and both animation states.

### struct SlotDialog

```c
struct SlotDialog
```

No docblock yet.

Behavior:

- State of a slot dialog that holds its root and main widgets, prompt, elapsed time, state, ready flag and message text.

### struct StateMenuSetOptionsSceneSelection

```c
struct StateMenuSetOptionsSceneSelection
```

No docblock yet.

Behavior:

- Menu state view that exposes four option words starting at offset 0x108.

### struct PlayerCountScreenState

```c
struct PlayerCountScreenState
```

No docblock yet.

Behavior:

- State of the player count screen that holds the menu, button, window, delay, target, text and chosen value.

### struct StyleNextState

```c
struct StyleNextState
```

No docblock yet.

Behavior:

- Style menu state that holds an item, a label pointer and the label text that follows.

### struct TargetSelectionObj

```c
struct TargetSelectionObj
```

No docblock yet.

Behavior:

- Actor view used for target selection that exposes position, flags, owner, slot record, active flag and status.

### struct TextBoundsDescriptor

```c
struct TextBoundsDescriptor
```

No docblock yet.

Behavior:

- Text descriptor view that exposes the list context key pointer at offset 0x44.

### struct CItemInfo_t

```c
struct CItemInfo_t
```

No docblock yet.

Behavior:

- Layout info of a text item that holds the entry index, size, X and Y scale and the left, right, top and bottom bounds.

### struct TextBoundsHandlers

```c
struct TextBoundsHandlers
```

No docblock yet.

Behavior:

- Handler table of a text item that exposes the draw callback at offset 0x14.

### struct TextBoundsText

```c
struct TextBoundsText
```

No docblock yet.

Behavior:

- Text item whose value, mode, flags, screen position, string pointer, handlers, spacing and descriptor are used to measure its bounds.

### struct _Pft

```c
struct _Pft
```

No docblock yet.

Behavior:

- Printf formatting state of the C library that holds the value, string pointer, digit and zero counters, precision, width and flags.

### struct du

```c
struct du
```

No docblock yet.

Behavior:

- Overlay that reads a double as its high and low 32-bit words.

### struct fu

```c
struct fu
```

No docblock yet.

Behavior:

- Overlay that reads a float as its raw 32-bit integer bits.

### struct SelectedLevelLabelItem

```c
struct SelectedLevelLabelItem
```

No docblock yet.

Behavior:

- Label item view that exposes the pointer to the selected level value at offset 0x14.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [albank_s](albank_s.md), [alparam_s](alparam_s.md), [archive_chunk_images](archive_chunk_images.md), [audio_context](audio_context.md), [audio_effect_chain](audio_effect_chain.md), [audio_initialize](audio_initialize.md), [audio_loaddecodedsamples](audio_loaddecodedsamples.md), [audio_voice_slots](audio_voice_slots.md), [cartridgereadworker](cartridgereadworker.md), [ccollisioninfo2_t](ccollisioninfo2_t.md), [characterselectionroot](characterselectionroot.md), [cheatcode](cheatcode.md), [colorentry](colorentry.md), [ctx](ctx.md), [frontend_video_mode](frontend_video_mode.md), [gameplay_camera](gameplay_camera.md), [geometry_blend_and_instance_views](geometry_blend_and_instance_views.md), [group](group.md), [hud_effects](hud_effects.md), [label](label.md), [legacy_collision_actor](legacy_collision_actor.md), [level_actor](level_actor.md), [lightdata](lightdata.md), [loadout](loadout.md), [manager](manager.md), [match_settings](match_settings.md), [memory_stream_buffer](memory_stream_buffer.md), [menu_initializeoptionsscene](menu_initializeoptionsscene.md), [menu_model_preview](menu_model_preview.md), [menu_screen_elements](menu_screen_elements.md), [mtx](mtx.md), [multiplayeroptions](multiplayeroptions.md), [note_state](note_state.md), [objb](objb.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [osviscale](osviscale.md), [pak_menu](pak_menu.md), [particle_lighting](particle_lighting.md), [player_item_inventory](player_item_inventory.md), [player_message_menu](player_message_menu.md), [resident_event_handler](resident_event_handler.md), [Include/Common/results](results.md), [resultsoptionsscreen](resultsoptionsscreen.md), [round_session](round_session.md), [session_state](session_state.md), [shared_particleinstance](shared_particleinstance.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [soundvoicepool](soundvoicepool.md), [texture](texture.md), [vector4f](vector4f.md), [virtual_pager](virtual_pager.md), [weapon_unlock_presets](weapon_unlock_presets.md), [widget_tree](widget_tree.md), [worldsortentry](worldsortentry.md), [weapon_fire_state_table](../Data/WeaponCallbacks/weapon_fire_state_table.md), [rom_callback_word](../Data/rom_callback_word.md), [scene_emac_text](../Engine/scene_emac_text.md), [Include/Frontend/frontend](../Frontend/frontend.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [player_menu_records](../Frontend/player_menu_records.md), [screen](../Frontend/screen.md), [bound](../Menu/bound.md), [frame_sequence](../Menu/frame_sequence.md), [option_and_text_layer_views](../Menu/option_and_text_layer_views.md), [option_text_type](../Menu/option_text_type.md), [pak_profile_prompt_views](../Menu/pak_profile_prompt_views.md), [pak_prompt_lines](../Menu/pak_prompt_lines.md), [playersettings](../Menu/playersettings.md), [material_color_and_fog_views](../Render/material_color_and_fog_views.md), [archive_image_records](../Texture/archive_image_records.md), [types](../types.md), [volume](../../Source/Engine/volume.md), [onscrn](../../Source/onscrn.md)
- Used By: [shared_pickupgoalnode](../Ai/shared_pickupgoalnode.md), [externs](../Audio/externs.md), [list_and_channel_views](../Audio/list_and_channel_views.md), [voice_and_spatial_source_views](../Audio/voice_and_spatial_source_views.md), [actorresourceheader](actorresourceheader.md), [alauxbus_s](alauxbus_s.md), [albank_s](albank_s.md), [alsequenceplayer](alsequenceplayer.md), [animation](animation.md), [animation_pool](animation_pool.md), [approachlocation](approachlocation.md), [archive_chunk_images](archive_chunk_images.md), [audio_initialize](audio_initialize.md), [audio_loaddecodedsamples](audio_loaddecodedsamples.md), [audio_voice_allocation](audio_voice_allocation.md), [cartridgereadworker](cartridgereadworker.md), [compressed_sequence_and_event_views](compressed_sequence_and_event_views.md), [contreadformat](contreadformat.md), [ctx](ctx.md), [display](display.md), [gameplay_reactions](gameplay_reactions.md), [geometry_blend_and_instance_views](geometry_blend_and_instance_views.md), [group](group.md), [listheader](listheader.md), [listnode](listnode.md), [lldivresult](lldivresult.md), [loadout](loadout.md), [localdecoderange](localdecoderange.md), [manager](manager.md), [match_settings](match_settings.md), [menu_options_and_results](menu_options_and_results.md), [menu_ui_providers](menu_ui_providers.md), [menulistscreen](menulistscreen.md), [name](name.md), [navigation_actor_search_views](navigation_actor_search_views.md), [note_state](note_state.md), [numberpadscreen](numberpadscreen.md), [obj](obj.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [output](output.md), [pak_menu](pak_menu.md), [pak_player_panel](pak_player_panel.md), [pak_save_text](pak_save_text.md), [pakqueuestate](pakqueuestate.md), [player_action_and_pose_views](player_action_and_pose_views.md), [player_join_requests](player_join_requests.md), [player_pool_and_inode_cache_views](player_pool_and_inode_cache_views.md), [player_score_table](player_score_table.md), [propgeometry](propgeometry.md), [rec](rec.md), [rectangle_draw](rectangle_draw.md), [residentstate](residentstate.md), [resultsoptionsscreen](resultsoptionsscreen.md), [round_session](round_session.md), [scene_switch](scene_switch.md), [shared_menuselection](shared_menuselection.md), [shared_optionsscreen](shared_optionsscreen.md), [snapshot_actor](snapshot_actor.md), [sound_player_parameter_events](sound_player_parameter_events.md), [soundvoicepool](soundvoicepool.md), [Include/Common/stream](stream.md), [texture](texture.md), [texture_request](texture_request.md), [track_spline](track_spline.md), [trigger_and_float_value_operations](trigger_and_float_value_operations.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [widget_texture_retention](widget_texture_retention.md), [Include/Engine/Instance/Statinst/statinst](../Engine/Instance/Statinst/statinst.md), [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [archivedata](../Frontend/archivedata.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [game_options_labels](../Frontend/game_options_labels.md), [layout](../Frontend/layout.md), [attack_selectweightedattackbehavior](../Game/attack_selectweightedattackbehavior.md), [player_updatefragtagselection_data](../Gfx/player_updatefragtagselection_data.md), [controller_request](../Io/controller_request.md), [shared_widgetide](../Math/shared_widgetide.md), [handle_unlocked_level_selection_body](../Menu/handle_unlocked_level_selection_body.md), [image_and_display_command_views](../Menu/image_and_display_command_views.md), [menu_item_views](../Menu/menu_item_views.md), [scroll](../Menu/scroll.md), [teammenu](../Menu/teammenu.md), [confirming_controller](../Ovlgame/confirming_controller.md), [scene_dispatchandrecyclequeuedtriggers](../Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [engine_data_source](../System/engine_data_source.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [timed_effect_and_item_menu_views](../System/timed_effect_and_item_menu_views.md), [cache_recycleloadrequest](../Texture/cache_recycleloadrequest.md), [cartridge_dma_and_audio_timing_views](../Texture/cartridge_dma_and_audio_timing_views.md), [stdarg](../stdarg.md), [cbarrel](../../Source/Ai/cbarrel.md), [cteamselect](../../Source/Ai/cteamselect.md), [common](../../Source/Data/common.md), [sequencer](../../Source/Engine/Audio/sequencer.md), [heap](../../Source/Engine/Cache/heap.md), [simpinst](../../Source/Engine/Instance/simpinst.md), [PLTFMCOL](../../Source/Engine/Unicol/PLTFMCOL.md), [polycol](../../Source/Engine/Unicol/polycol.md), [bit_reader](../../Source/Engine/bit_reader.md), [control](../../Source/Engine/control.md), [events](../../Source/Engine/events.md), [geometry](../../Source/Engine/geometry.md), [lighting](../../Source/Engine/lighting.md), [link](../../Source/Engine/link.md), [particle](../../Source/Engine/particle.md), [rumble](../../Source/Engine/rumble.md), [Source/Engine/scene](../../Source/Engine/scene.md), [trigger_links](../../Source/Engine/trigger_links.md), [focus](../../Source/Frontend/focus.md), [playercount](../../Source/Frontend/playercount.md), [batch](../../Source/Menu/Items/batch.md), [items_preparemenureturneux](../../Source/Menu/Items/items_preparemenureturneux.md), [button](../../Source/Menu/Pak/button.md), [unlocklist](../../Source/Menu/unlocklist.md), [E_SMem](../../Source/Ui/Quag/E_SMem.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md), [initfrontendmenus](../../Source/Ui/Tsmos/initfrontendmenus.md), [tsmos_initializeeuropeanfrontend](../../Source/Ui/Tsmos/tsmos_initializeeuropeanfrontend.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
