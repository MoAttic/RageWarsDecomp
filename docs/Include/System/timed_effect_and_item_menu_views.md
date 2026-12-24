<!-- cakeunbake:generated, do not edit by hand -->

[Prev](polytrak2_decodescalarsamples_data.md) | [Up](../../Home.md) | [Next](../Texture/archive_image_records.md)

# timed_effect_and_item_menu_views

Source: `Include/System/timed_effect_and_item_menu_views.h`

## Data

### struct EffectColorContribution

```c
struct EffectColorContribution
```

Color contribution of a timed effect.

Behavior:

- The effect code reads the alpha, auxiliary alpha and color channels through this layout.

### struct GameSprite

```c
struct GameSprite
```

Sprite of an image.

Behavior:

- The sprite code keeps the format, data pointers, size, extents and step of the sprite in this record.

## Functions

None.

---

## Related

- Uses: [hud_effects](../Common/hud_effects.md), [runtime_declarations](../Common/runtime_declarations.md), [animation_frame_and_ribbon_views](../Render/animation_frame_and_ribbon_views.md)
- Used By: [fx](../../Source/fx.md)
- Related Blobs: none
