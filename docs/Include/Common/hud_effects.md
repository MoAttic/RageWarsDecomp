<!-- cakeunbake:generated, do not edit by hand -->

[Prev](heap_arena.md) | [Up](../../Home.md) | [Next](integerstate2c.md)

# hud_effects

Source: `Include/Common/hud_effects.h`

## Data

### struct MarkerItemMenuRestoreBootMemory

```c
struct MarkerItemMenuRestoreBootMemory
```

Text of the warm boot marker.

Behavior:

- The boot memory restore MUST compare this text to tell a warm boot from a cold one.

### struct EffectList

```c
struct EffectList
```

Short effect list without the relative link offsets of an intrusive list.

Behavior:

- Effect code MUST keep the head, tail and count consistent with the linked entries.

### struct EffectPool

```c
struct EffectPool
```

Fixed set of effect entries split by use.

Behavior:

- Every entry of a pool MUST sit on exactly one of the two lists.

### struct COverlay

```c
struct COverlay
```

On screen overlay widget that moves toward a target under a script.

Behavior:

- The mover update MUST advance the script, position and alpha once per frame while the widget is active.

### struct Bar

```c
struct Bar
```

HUD status bar built on a moving overlay.

Behavior:

- The displayed fill SHOULD approach the target value while the bar is enabled.

### struct EffectTimer

```c
struct EffectTimer
```

Linked entry that calls a function at a fixed interval.

Behavior:

- The effect update MUST call the callback when the countdown expires, until no calls remain.

### struct RibbonSegment

```c
struct RibbonSegment
```

One segment of a ribbon trail, stride 0xB8.

Behavior:

- A segment MUST be drawn only while its remaining lifetime is positive.

### struct RibbonActor

```c
struct RibbonActor
```

Ribbon trail of 0x54 bytes from the HUD ribbon pool.

Behavior:

- A ribbon MUST be drawn only with at least two points, ordered by the sign of its layer.

### struct ProjectedMarkTransform

```c
struct ProjectedMarkTransform
```

Fixed point matrix of a projected mark.

Behavior:

- Code MAY read the integer translation from row three to cull the mark without converting the matrix.

### struct ProjectedMark

```c
struct ProjectedMark
```

Projected impact mark kept in a surface cell list.

Behavior:

- A mark MUST stay on one cell list or the free record list.

### struct RibbonWorld

```c
struct RibbonWorld
```

Storage for every HUD ribbon effect, timer and projected mark.

Behavior:

- The pools MUST be initialized before any ribbon, timer or mark is requested.

### struct Hud

```c
struct Hud
```

HUD allocation shared by the session and the tutorial.

Behavior:

- The character tables and ribbon pools MUST be reset before the HUD draws.

### struct CItem

```c
struct CItem
```

One slot of the toggle item menu.

Behavior:

- A slot MUST be drawn only while active and either switched on or still in transition.

### struct CItemMenu_t

```c
struct CItemMenu_t
```

Four slot toggle menu of a player.

Behavior:

- The menu MUST step from closed through opening, open and closing as the toggle button is held and released.

## Functions

None.

---

## Related

- Uses: [vector](vector.md), [types](../types.md)
- Used By: [aiprofile](aiprofile.md), [effectcontribution](effectcontribution.md), [game_session](game_session.md), [gameplay_transition](gameplay_transition.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [timed_effect_and_item_menu_views](../System/timed_effect_and_item_menu_views.md), [Source/Engine/scene](../../Source/Engine/scene.md), [fx](../../Source/fx.md), [onscrn](../../Source/onscrn.md)
- Related Blobs: none
