<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menu_options_and_results.md) | [Up](../../Home.md) | [Next](menu_screen_setup.md)

# menu_screen_elements

Source: `Include/Common/menu_screen_elements.h`

## Data

### struct Element

```c
struct Element
```

A widget of a screen tree with the screen its select action opens and its event handler.

Behavior:

- Menu element with left and right event tree links, an id, kind, flags, a linked id and an event handler.

### struct MenuHandlerEntry

```c
struct MenuHandlerEntry
```

Handlers registered for one widget kind.

Behavior:

- Handler registration for one menu kind, holding its id, default and override event handlers, draw handler and flags.

### struct MenuObjectContextEntry

```c
struct MenuObjectContextEntry
```

One remembered element lookup.

Behavior:

- Cache entry associating a menu object id with its element pointer and event context.

### struct Widget

```c
struct Widget
```

A node of a screen tree as drawing and focus code uses it.

Behavior:

- Menu widget linked to its parent, next sibling and first child, with id, kind, flags, position, size, scale and four links.

### struct EntrySmosSetFocusedElement

```c
struct EntrySmosSetFocusedElement
```

One level of the screen stack.

Behavior:

- Screen stack entry holding its primary element, owner, focused element and a stream buffer of data.

### struct ScreenManager

```c
struct ScreenManager
```

State of the menu system.

Behavior:

- Manager of the menu screen stack with its screen entries, 64 kind handlers, focus, paging state and object context cache.

## Functions

None.

---

## Related

- Uses: [aiprofile](aiprofile.md), [callback](callback.md), [resident_event_handler](resident_event_handler.md), [types](../types.md)
- Used By: [navigation_actor_search_views](navigation_actor_search_views.md), [runtime_declarations](runtime_declarations.md), [statepair](statepair.md), [widget_tree](widget_tree.md), [archivedata](../Frontend/archivedata.md), [shared_widgetide](../Math/shared_widgetide.md), [menu_advancefademeter](../Menu/menu_advancefademeter.md), [SM_Xlate_layouts](../Ui/Smos/SM_Xlate_layouts.md), [N64_Eng](../../Source/Ui/Quag/N64_Eng.md), [math_controller_events](../../Source/Ui/Smos/Controller/math_controller_events.md), [SM_SMngr](../../Source/Ui/Smos/SM_SMngr.md), [smp_list](../../Source/Ui/Tsmos/Smp/smp_list.md), [screens](../../Source/Ui/Tsmos/screens.md), [tsmos_activatecontrollerstate](../../Source/Ui/Tsmos/tsmos_activatecontrollerstate.md), [tsmos_settimerstate](../../Source/Ui/Tsmos/tsmos_settimerstate.md), [smos_screen_events](../../Source/Ui/smos_screen_events.md)
- Related Blobs: none
