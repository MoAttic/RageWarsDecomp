<!-- cakeunbake:generated, do not edit by hand -->

[Prev](player_controller_reset_views.md) | [Up](../../Home.md) | [Next](resident_texture_menu_views.md)

# rangenode

Source: `Include/Render/rangenode.h`

## Data

### struct EventCounterPlayerView

```c
struct EventCounterPlayerView
```

Player fields used by the event counter.

Behavior:

- The event counter reads the player's position and alive flag through this layout.

### struct EventCounterActorView

```c
struct EventCounterActorView
```

Actor fields used by the event counter.

Behavior:

- The event counter reads the actor's kind, flags and owner through this layout.

### struct Blast

```c
struct Blast
```

Blast radius and damage.

Behavior:

- Blast code reads the radius and the damage through this layout.

### struct ParamsEventsStartActorEmitter

```c
struct ParamsEventsStartActorEmitter
```

Parameters of the actor emitter start event.

Behavior:

- The emitter start reads the value, angle and scale from this record.

### struct EventCounterParameters

```c
struct EventCounterParameters
```

Parameters of the event counter.

Behavior:

- The event counter reads the half value, the value and the team from this record.

### struct Kind

```c
struct Kind
```

Kind value and team.

Behavior:

- Event code reads the value and the team of a kind through this layout.

### struct EventMaskActorView

```c
struct EventMaskActorView
```

Actor fields used by the event mask.

Behavior:

- The event mask reads the actor's type, kind, value and mask through this layout.

### struct Filter

```c
struct Filter
```

Filter with a type and a mask.

Behavior:

- Event code reads the type and the mask of the filter through this layout.

### struct Inner

```c
struct Inner
```

Inner object that holds a resource.

Behavior:

- The emitter start reaches the resource of the inner object through this layout.

### struct ContextEventsStartActorEmitter

```c
struct ContextEventsStartActorEmitter
```

Context of the actor emitter start event.

Behavior:

- The emitter start reaches the inner object through this layout.

## Functions

None.

---

## Related

- Uses: [aiprofile](../Common/aiprofile.md), [animation_pool](../Common/animation_pool.md), [audio_voice_allocation](../Common/audio_voice_allocation.md), [geometry_blend_and_instance_views](../Common/geometry_blend_and_instance_views.md), [resident_event_handler](../Common/resident_event_handler.md), [Include/Common/results](../Common/results.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [polycol_tracegeometry](../Engine/Unicol/Polycol/polycol_tracegeometry.md), [portal](../../Source/Ai/Nav/portal.md), [cteamselect](../../Source/Ai/cteamselect.md), [nav](../../Source/Ai/nav.md), [playerai](../../Source/Ai/playerai.md), [Source/Ai/weapon](../../Source/Ai/weapon.md), [camera](../../Source/Camera/camera.md), [BitArray](../../Source/Engine/Anim/BitArray.md), [RAXPlayer](../../Source/Engine/Audio/RAXPlayer.md), [instcol](../../Source/Engine/Unicol/instcol.md), [events](../../Source/Engine/events.md), [gdynlight](../../Source/Engine/gdynlight.md), [geometry](../../Source/Engine/geometry.md), [link](../../Source/Engine/link.md), [mattable](../../Source/Engine/mattable.md), [particle](../../Source/Engine/particle.md), [visdata_decoderegiongrid](../../Source/Engine/visdata_decoderegiongrid.md), [volume](../../Source/Engine/volume.md), [Source/Frontend/join](../../Source/Frontend/join.md), [Source/Frontend/menu](../../Source/Frontend/menu.md), [menu_image](../../Source/Frontend/menu_image.md), [menuimage](../../Source/Frontend/menuimage.md), [pakprofile](../../Source/Frontend/pakprofile.md), [Source/Frontend/player](../../Source/Frontend/player.md), [playercount](../../Source/Frontend/playercount.md), [Source/Frontend/results](../../Source/Frontend/results.md), [playerstate](../../Source/Menu/Misc/playerstate.md), [Source/Menu/character](../../Source/Menu/character.md), [encoded](../../Source/Menu/encoded.md), [Source/Menu/player](../../Source/Menu/player.md), [sound](../../Source/Menu/sound.md), [Source/Ovlgame/scene](../../Source/Ovlgame/scene.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md), [scenariosetupscreen](../../Source/Ui/Tsmos/Screens/scenariosetupscreen.md), [smp_button](../../Source/Ui/Tsmos/Smp/smp_button.md), [smp_flicker](../../Source/Ui/Tsmos/Smp/smp_flicker.md), [smp_list](../../Source/Ui/Tsmos/Smp/smp_list.md), [smp_slider](../../Source/Ui/Tsmos/Smp/smp_slider.md), [Source/frontend](../../Source/frontend.md), [itemmenu](../../Source/itemmenu.md), [Source/menu](../../Source/menu.md)
- Related Blobs: none
