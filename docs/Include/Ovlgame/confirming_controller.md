<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Multi/setup_setupnamespinner.md) | [Up](../../Home.md) | [Next](menu_controller_selection_view.md)

# confirming_controller

Source: `Include/Ovlgame/confirming_controller.h`

## Data

### struct ConfirmingControllerStatusView

```c
struct ConfirmingControllerStatusView
```

Player settings field that holds the confirmed flag.

Behavior:

- The confirming controller step reads and clears the confirmed flag through this layout.

### struct ConfirmingControllerSettingsView

```c
struct ConfirmingControllerSettingsView
```

Settings fields of the confirming controller.

Behavior:

- The confirming controller step writes the selected flag and the controller index through this layout.

## Functions

None.

---

## Related

- Uses: [resident_event_handler](../Common/resident_event_handler.md), [runtime_declarations](../Common/runtime_declarations.md), [menu_controller_selection_view](menu_controller_selection_view.md), [types](../types.md)
- Used By: [handle_unlocked_level_selection_body](../Menu/handle_unlocked_level_selection_body.md), [menu_handlesessionoptionpage](menu_handlesessionoptionpage.md), [Source/Menu/Items/session](../../Source/Menu/Items/session.md)
- Related Blobs: none
