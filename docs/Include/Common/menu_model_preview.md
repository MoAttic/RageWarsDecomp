<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_match_globals.md) | [Up](../../Home.md) | [Next](menu_options_and_results.md)

# menu_model_preview

Source: `Include/Common/menu_model_preview.h`

## Data

### struct Pulse

```c
struct Pulse
```

Pulsing highlight state that refers to a light or menu widget and keeps the current animation phase.

Behavior:

- Lets a menu screen pulse one widget without a timer of its own.

### struct MenuModelItem

```c
struct MenuModelItem
```

A model shown in a menu preview, 0xBC bytes, with its placement, motion, model and draw matrices.

Behavior:

- Holds what a menu screen needs to place, spin and draw one model, and screens keep each one in a 0xC0 byte slot.

### struct MenuModelScreen

```c
struct MenuModelScreen
```

The camera record that menu model previews draw with, seen through the fields they read.

Behavior:

- Supplies the view rotation, viewport size and projection matrices that place preview models on screen.

## Functions

None.

---

## Related

- Uses: [model_preview_transform](model_preview_transform.md), [sharedplayer](sharedplayer.md), [types](../types.md)
- Used By: [label](label.md), [menu_screen_setup](menu_screen_setup.md), [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [frontend_address_symbols](../Frontend/frontend_address_symbols.md), [Source/Engine/session](../../Source/Engine/session.md), [nodepair](../../Source/Frontend/nodepair.md), [profilereset](../../Source/Frontend/profilereset.md)
- Related Blobs: none
