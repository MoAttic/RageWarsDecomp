<!-- cakeunbake:generated, do not edit by hand -->

[Prev](level.md) | [Up](../../Home.md) | [Next](level_goal.md)

# level_actor

Source: `Include/Common/level_actor.h`

## Data

### struct CollisionInfo

```c
struct CollisionInfo
```

No docblock yet.

Behavior:

- Collision settings an actor moves with. Holds the collision parameter word that actor motion saves and restores.

### struct ActorCollisionResource

```c
struct ActorCollisionResource
```

No docblock yet.

Behavior:

- Collision resource of an actor. Holds the collision settings the actor moves with.

### struct LevelActor

```c
struct LevelActor
```

No docblock yet.

Behavior:

- Runtime record of one actor in the level, holding kind, team, position, rotation, model and resource keys, animation state, bounds, lighting, AI mode and update callbacks.

## Functions

None.

---

## Related

- Uses: [actor_definition](actor_definition.md), [particle_lighting](particle_lighting.md), [route_cursor](route_cursor.md), [sharedplayer](sharedplayer.md), [vector4f](vector4f.md)
- Used By: [cbarrel_layouts](../Ai/cbarrel_layouts.md), [player_updatefragtagselection](../Ai/player_updatefragtagselection.md), [collision_ray](../Anim/collision_ray.md), [aiprofile](aiprofile.md), [animation_pool](animation_pool.md), [animationtriggerdefinition](animationtriggerdefinition.md), [approachlocation](approachlocation.md), [box_contact](box_contact.md), [gameplay_movement](gameplay_movement.md), [gameplay_transition](gameplay_transition.md), [level_spawn](level_spawn.md), [navigation_actor_search_views](navigation_actor_search_views.md), [obj](obj.md), [object_instance_transform_and_render_views](object_instance_transform_and_render_views.md), [player_action_and_pose_views](player_action_and_pose_views.md), [Include/Common/results](results.md), [route_chase_records](route_chase_records.md), [runtime_declarations](runtime_declarations.md), [textlayermetrics](textlayermetrics.md), [weapon_marker_and_profile_views](weapon_marker_and_profile_views.md), [gobjinst_layouts](../Engine/Instance/gobjinst_layouts.md), [insthdr_layouts](../Engine/Instance/insthdr_layouts.md), [frontend_drawmodelpreview](../Frontend/frontend_drawmodelpreview.md), [player_menu_records](../Frontend/player_menu_records.md), [scene_resource_preview_and_collision_views](../Menu/scene_resource_preview_and_collision_views.md), [polytrak2_decodescalarsamples_data](../System/polytrak2_decodescalarsamples_data.md), [gobjinst](../../Source/Engine/Instance/gobjinst.md), [collide](../../Source/Engine/Unicol/collide.md), [instcol](../../Source/Engine/Unicol/instcol.md), [link](../../Source/Engine/link.md), [Source/Engine/scene](../../Source/Engine/scene.md)
- Related Blobs: none
