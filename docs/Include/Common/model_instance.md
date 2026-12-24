<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menuselectionmessage.md) | [Up](../../Home.md) | [Next](model_preview_transform.md)

# model_instance

Source: `Include/Common/model_instance.h`

## Data

### struct ActorInstanceBody

```c
struct ActorInstanceBody
```

Motion, orientation and resource block of an actor instance, from offset 0x1C to 0xE4.

Behavior:

- Gives the views of an actor record one layout for the data between its definition and its type flag, named after the original debug records of CGameObjectInstance.

### struct ObjectSceneChangeInstanceModel

```c
struct ObjectSceneChangeInstanceModel
```

Actor record read when a scene switches its model.

Behavior:

- Views an actor or weapon instance so that its model number and type flag can change together.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [aiprofile](aiprofile.md), [scene_switch](scene_switch.md), [events_layouts](../Engine/events_layouts.md), [material_color_and_fog_views](../Render/material_color_and_fog_views.md)
- Related Blobs: none
