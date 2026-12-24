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

Starts the frontend so that menu screens can be opened.

Behavior:

- Waits for resource loads, compacts the resource cache, starts the frontend graphics services, frame heaps (0x3000) and screen manager, opens the resource archive and registers the widget classes. Resets the idle timer and timer state, marks the frontend and controller state active, clears the shutdown request and the menu model flag. The DE and EU-X builds also load language strings.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [widget_texture_retention](../../../Include/Common/widget_texture_retention.md), [teammenu](../../../Include/Menu/teammenu.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
