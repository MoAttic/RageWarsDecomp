<!-- cakeunbake:generated, do not edit by hand -->

[Prev](tsmos_activatecontrollerstate.md) | [Up](../../../Home.md) | [Next](tsmos_scalewidgettree.md)

# tsmos_initializeeuropeanfrontend

Source: `Source/Ui/Tsmos/tsmos_initializeeuropeanfrontend.c`

## Data

None.

## Functions

### Tsmos_InitializeEuropeanFrontend

```c
void Tsmos_InitializeEuropeanFrontend(void);
```

Starts the frontend in the EU build so that menu screens can be opened.

Behavior:

- Waits for resource loads, compacts the resource cache, starts the frontend graphics services, frame heaps (0x3000) and screen manager, opens the resource archive and registers the widget classes. Resets the idle timer and timer state, marks the frontend and controller state active, clears the shutdown request and the menu model flag.

---

## Related

- Uses: [record](../../../Include/Common/record.md), [resident_event_handler](../../../Include/Common/resident_event_handler.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [teammenu](../../../Include/Menu/teammenu.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
