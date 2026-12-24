<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_controller_reset_views.md) | [Up](../../Home.md) | [Next](resident_texture_menu_views.md)

# rangenode

Source: `Include/Render/rangenode.h`

## Data

### struct Blast

```c
struct Blast
```

Parameters of a contact handler that carries a position and two words.

Behavior:

- Passes the event position, radius and damage to the blast handlers by value.

### struct ParamsEventsStartActorEmitter

```c
struct ParamsEventsStartActorEmitter
```

Parameters of the actor emitter start event.

Behavior:

- The emitter start reads the clip group, angle and scale from this record.

### struct EventCounterParameters

```c
struct EventCounterParameters
```

Parameters of the team clip event.

Behavior:

- Passes the sound id and team number to Events_PlayTeamClip by value.

### struct Filter

```c
struct Filter
```

Actor whose category and model flags filter an effect.

Behavior:

- Events_SpawnFilteredActorEffect chooses its team test from it.

### struct ContextEventsStartActorEmitter

```c
struct ContextEventsStartActorEmitter
```

Context of the actor emitter start event.

Behavior:

- The emitter start reaches the player of the context actor through it.

## Functions

None.

---

## Related

- Uses: [aiprofile](../Common/aiprofile.md), [animation_pool](../Common/animation_pool.md), [audio_voice_allocation](../Common/audio_voice_allocation.md), [geometry_blend_and_instance_views](../Common/geometry_blend_and_instance_views.md), [resident_event_handler](../Common/resident_event_handler.md), [Include/Common/results](../Common/results.md), [sharedplayer](../Common/sharedplayer.md), [events_layouts](../Engine/events_layouts.md), [types](../types.md)
- Used By: [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [portal](../../Source/Ai/Nav/portal.md), [cteamselect](../../Source/Ai/cteamselect.md), [nav](../../Source/Ai/nav.md), [playerai](../../Source/Ai/playerai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [camera](../../Source/Camera/camera.md), [BitArray](../../Source/Engine/Anim/BitArray.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [instcol](../../Source/Engine/Unicol/instcol.md), [events](../../Source/Engine/events.md), [gdynlight](../../Source/Engine/gdynlight.md), [geometry](../../Source/Engine/geometry.md), [link](../../Source/Engine/link.md), [mattable](../../Source/Engine/mattable.md), [particle](../../Source/Engine/particle.md), [visdata_decoderegiongrid](../../Source/Engine/visdata_decoderegiongrid.md), [volume](../../Source/Engine/volume.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/menu](../../Source/Frontend/menu.md), [menu_image](../../Source/Frontend/menu_image.md), [menuimage](../../Source/Frontend/menuimage.md), [pakprofile](../../Source/Frontend/pakprofile.md), [Source/Frontend/player](../../Source/Frontend/player.md), [playercount](../../Source/Frontend/playercount.md), [Source/Frontend/results](../../Source/Frontend/results.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [Source/Menu/character](../../Source/Menu/character.md), [encoded](../../Source/Menu/encoded.md), [Source/Menu/player](../../Source/Menu/player.md), [sound](../../Source/Menu/sound.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md), [smp_button](../../Source/Ui/Tsmos/Smp/smp_button.md), [smp_flicker](../../Source/Ui/Tsmos/Smp/smp_flicker.md), [smp_list](../../Source/Ui/Tsmos/Smp/smp_list.md), [smp_slider](../../Source/Ui/Tsmos/Smp/smp_slider.md), [Source/frontend](../../Source/frontend.md), [itemmenu](../../Source/itemmenu.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
