<!-- cakeunbake:generated, do not edit by hand -->

[Prev](heap_arena.md) | [Up](../../Home.md) | [Next](integerstate2c.md)

# hud_effects

Source: `Include/Common/hud_effects.h`

## Data

### struct MarkerItemMenuRestoreBootMemory

```c
struct MarkerItemMenuRestoreBootMemory
```

No docblock yet.

Behavior:

- Fifteen character text buffer holding the marker item menu text kept for the boot memory restore.

### struct EffectList

```c
struct EffectList
```

No docblock yet.

Behavior:

- Effect list header of 12 bytes holding head and tail pointers and an entry count, unlike the intrusive list.

### struct EffectPool

```c
struct EffectPool
```

No docblock yet.

Behavior:

- Effect pool made of a free list and a used list of effect entries.

### struct COverlay

```c
struct COverlay
```

No docblock yet.

Behavior:

- On screen overlay widget with a script, state, wait counter, position, target, velocity, acceleration, rate and alpha.

### struct Bar

```c
struct Bar
```

No docblock yet.

Behavior:

- HUD status bar built on a moving overlay, with a label, an enabled word and a target value.

### struct EffectTimer

```c
struct EffectTimer
```

No docblock yet.

Behavior:

- Linked timer entry holding the remaining time or countdown, repeat interval, remaining call count and the callback with its data.

### struct RibbonSegment

```c
struct RibbonSegment
```

No docblock yet.

Behavior:

- Ribbon trail segment of stride 0xB8, holding lifetime, position, scale, two double buffered matrices and the attached particle.

### struct RibbonActor

```c
struct RibbonActor
```

No docblock yet.

Behavior:

- Ribbon actor of 0x54 bytes from the HUD ribbon pool, holding its swoosh track, keys, time, layer, point count and segment tail.

### struct ProjectedMarkTransform

```c
struct ProjectedMarkTransform
```

No docblock yet.

Behavior:

- Fixed point matrix of a projected mark that also exposes the integer position stored in its translation part.

### struct ProjectedMark

```c
struct ProjectedMark
```

No docblock yet.

Behavior:

- Projected mark entry in a linked list, holding its transform and the owner actor of the projected effect.

### struct RibbonWorld

```c
struct RibbonWorld
```

No docblock yet.

Behavior:

- Storage for all HUD ribbon effects, holding the display list, vertex arena, segment and actor pools, timers and projected marks.

### struct Hud

```c
struct Hud
```

No docblock yet.

Behavior:

- HUD allocation shared by session and tutorial, holding two bars, environment and primary colors, glyph lookup tables and the ribbon world.

### struct CItem

```c
struct CItem
```

No docblock yet.

Behavior:

- Menu item slot holding its active flag, state, resource handles, transition progress, value with restore copies and callback addresses.

### struct CItemMenu_t

```c
struct CItemMenu_t
```

No docblock yet.

Behavior:

- Menu of four item slots with an active flag, mode position, last item position, item alpha fade and frame count.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [source](../Ai/source.md), [aiprofile](aiprofile.md), [effectcontribution](effectcontribution.md), [game_session](game_session.md), [gameplay_transition](gameplay_transition.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [timed_effect_and_item_menu_views](../System/timed_effect_and_item_menu_views.md), [Source/Engine/scene](../../Source/Engine/scene.md), [fx](../../Source/fx.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
