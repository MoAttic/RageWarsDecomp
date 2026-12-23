<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../Decode/decode.md) | [Up](../../../Home.md) | [Next](numeric_widget_event_table.md)

# event_handler_record

Source: `Include/Data/Ui/event_handler_record.h`

## Data

### struct EventHandlerRecord

```c
struct EventHandlerRecord
```

One entry of a screen's event handler table: the event id, the id of the screen it is addressed to, and the handler (a text address inside the screen's overlay, 0 when the event is only acknowledged).

Behavior:

- A screen finds the handler of an event by walking its table of these rows.

## Functions

None.

---

## Related

- Uses: [types](../../types.md)
- Used By: [numeric_widget_event_table](numeric_widget_event_table.md), [type_text_event_table](type_text_event_table.md), [rest_source_records](../rest_source_records.md)
- Related Blobs: none
