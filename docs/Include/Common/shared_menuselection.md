<!-- cakeunbake:generated, do not edit by hand -->

[Prev](shared_gameslot.md) | [Up](../../Home.md) | [Next](shared_optionsscreen.md)

# shared_menuselection

Source: `Include/Common/shared_menuselection.h`

## Data

### struct Shared_MenuHandle

```c
struct Shared_MenuHandle
```

A live menu that links the owning player to the controller that selects.

Behavior:

- Gives menu handlers the player and the port of the selecting controller.

### struct Shared_MenuInput

```c
struct Shared_MenuInput
```

A live menu as input handlers read it.

Behavior:

- Exposes the controller of the menu to the input tests.

## Functions

None.

---

## Related

- Uses: [runtime_declarations](runtime_declarations.md), [built_menu](../Menu/built_menu.md), [types](../types.md)
- Used By: [shared_debugfield](shared_debugfield.md), [handle_unlocked_level_selection_body](../Menu/handle_unlocked_level_selection_body.md)
- Related Blobs: none
