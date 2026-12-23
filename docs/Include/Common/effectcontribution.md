<!-- cakeunbake:generated, do not edit by hand -->

[Prev](effect_slot_pool.md) | [Up](../../Home.md) | [Next](format.md)

# effectcontribution

Source: `Include/Common/effectcontribution.h`

## Data

### struct EffectContribution

```c
struct EffectContribution
```

No docblock yet.

Behavior:

- Accumulates the scale, weight and displacement that one effect contributes, and is reset per effect id.

### struct Transform

```c
struct Transform
```

No docblock yet.

Behavior:

- Views an actor transform as a fixed point matrix, whose translation is the three position halfwords at offset 0x18.

### struct Shade

```c
struct Shade
```

No docblock yet.

Behavior:

- Packs one color as alpha, blue, green and red bytes.

### struct Blend

```c
struct Blend
```

No docblock yet.

Behavior:

- Describes one swoosh color blend from a start shade to an end shade, with two extra halfword parameters.

### struct CROMSwoosh_t

```c
struct CROMSwoosh_t
```

No docblock yet.

Behavior:

- Defines a swoosh trail with its lifetimes, attached bone matrix, texture, primitive and environment colors, playback mode and a table of color blends.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [hud_effects](hud_effects.md), [sharedplayer](sharedplayer.md), [small_records](small_records.md), [vector4f](vector4f.md), [types](../types.md)
- Used By: [animation_frame_and_ribbon_views](../Render/animation_frame_and_ribbon_views.md), [linktables](../../Source/Data/Overlays/Actor/linktables.md), [particle_quad_render_setup](../../Source/Data/particle_quad_render_setup.md), [tsmos_setmodeoneflag](../../Source/Data/tsmos_setmodeoneflag.md), [geometry](../../Source/Engine/geometry.md), [fx](../../Source/fx.md), [ovlgame](../../Source/ovlgame.md)
- Related Blobs: none
