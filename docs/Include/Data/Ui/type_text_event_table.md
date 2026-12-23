<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ribbon_blend_resource_data.md) | [Up](../../../Home.md) | [Next](../WeaponCallbacks/weapon_fire_state_table.md)

# type_text_event_table

Source: `Include/Data/Ui/type_text_event_table.h`

## Data

### struct TypeTextEventTable

```c
struct TypeTextEventTable
```

Node_DispatchTypedWidgetEvent advances by 12 bytes and tests the handler at +8 for the sentinel. The six rows are followed by the retained tag.

Behavior:

- A typed text widget finds its event handler in six rows, ended by a sentinel.

## Functions

None.

---

## Related

- Uses: [event_handler_record](event_handler_record.md)
- Used By: [node](../../../Source/Frontend/node.md)
- Related Blobs: none
