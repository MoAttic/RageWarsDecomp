<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Camera/fade_and_color_blend_views.md) | [Up](../../Home.md) | [Next](actor_header.md)

# actor_definition

Source: `Include/Common/actor_definition.h`

## Data

### struct ActorDefinitionHeader

```c
struct ActorDefinitionHeader
```

No docblock yet.

Behavior:

- Common header of an actor definition. Holds the kind, gate, character, selector bytes and flag word.

### struct EffectDefinitionBounds

```c
struct EffectDefinitionBounds
```

No docblock yet.

Behavior:

- Bounded variant of the effect definition. Extends the common actor definition header with two float bound values.

### struct SceneTriggerDefinition

```c
struct SceneTriggerDefinition
```

No docblock yet.

Behavior:

- Definition of a movement trigger. Extends the bounded definition with the radius to enter, to exit and to touch it.

### struct EffectAmount

```c
struct EffectAmount
```

No docblock yet.

Behavior:

- Tail of a powerup definition from its flag word on. Holds the flags, the two bounds and the amount the powerup grants.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [integerstate2c](integerstate2c.md), [level_actor](level_actor.md), [multiplayeroptions](multiplayeroptions.md), [navigation_actor_search_views](navigation_actor_search_views.md), [player_action_and_pose_views](player_action_and_pose_views.md), [probe](probe.md), [shared_particleinstance](shared_particleinstance.md), [sharedplayer](sharedplayer.md), [scene_dispatchandrecyclequeuedtriggers](../Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [player_controller_reset_views](../Render/player_controller_reset_views.md)
- Related Blobs: none
