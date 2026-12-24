<!-- cakeunbake:generated, do not edit by hand -->

[Prev](polytrak2_decodescalarsamples_data.md) | [Up](../../Home.md) | [Next](../Texture/archive_image_records.md)

# timed_effect_and_item_menu_views

Source: `Include/System/timed_effect_and_item_menu_views.h`

## Data

### struct EffectColorContribution

```c
struct EffectColorContribution
```

Animator read as a menu model color contribution.

Behavior:

- The color channels MUST count only while the animator alpha is nonzero; the scalar value always counts.

### struct GameSprite

```c
struct GameSprite
```

Loaded sprite image.

Behavior:

- Sprite drawing MUST use the format and data pointers that match the stored size.

## Functions

None.

---

## Related

- Uses: [hud_effects](../Common/hud_effects.md), [runtime_declarations](../Common/runtime_declarations.md), [animation_frame_and_ribbon_views](../Render/animation_frame_and_ribbon_views.md)
- Used By: [fx](../../Source/fx.md)
- Related Blobs: none
