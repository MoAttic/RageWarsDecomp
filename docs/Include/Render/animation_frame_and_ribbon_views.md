<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Placeplayerlight/placeplayerlight.md) | [Up](../../Home.md) | [Next](material_color_and_fog_views.md)

# animation_frame_and_ribbon_views

Source: `Include/Render/animation_frame_and_ribbon_views.h`

## Data

### struct Morph

```c
struct Morph
```

Morph state of a ribbon.

Behavior:

- Ribbon drawing MUST blend between the two keys by the step.

### struct Animator

```c
struct Animator
```

State of a script driven animator.

Behavior:

- An update MUST run script commands until one has to wait, then keep interpolating toward its targets.

## Functions

None.

---

## Related

- Uses: [effectcontribution](../Common/effectcontribution.md), [sharedplayer](../Common/sharedplayer.md), [types](../types.md)
- Used By: [timed_effect_and_item_menu_views](../System/timed_effect_and_item_menu_views.md), [linked](../../Source/Ui/Tsmos/Smp/linked.md), [fx](../../Source/fx.md)
- Related Blobs: none
