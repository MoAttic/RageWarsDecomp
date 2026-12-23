<!-- cakeunbake:generated, do not edit by hand -->

[Prev](TSMOS.md) | [Up](../../../Home.md) | [Next](pakinterface_updatestartgroup.md)

# initfrontendmenus

Source: `Source/Ui/Tsmos/initfrontendmenus.c`

## Data

None.

## Functions

### InitFrontendMenus

```c
void InitFrontendMenus(void);
```

Starts the frontend: waits for resource loads, creates the frame heaps and screen manager, opens the resource archive, registers the widget classes and sets the timers and controller state.

Behavior:

- Brings the whole frontend menu system up so that screens can be opened afterwards.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [teammenu](../../../Include/Menu/teammenu.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
