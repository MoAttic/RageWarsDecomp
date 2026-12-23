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

Starts the European frontend: waits for resource loads, creates the frame heaps and screen manager, opens the resource archive, registers the widget classes and sets the timers and controller state.

Behavior:

- Brings the whole frontend menu system up in the European build so that screens can be opened afterwards.

---

## Related

- Uses: [resident_event_handler](../../../Include/Common/resident_event_handler.md), [runtime_declarations](../../../Include/Common/runtime_declarations.md), [teammenu](../../../Include/Menu/teammenu.md), [types](../../../Include/types.md), [N64_Eng](../Quag/N64_Eng.md), [TSMOS](TSMOS.md)
- Used By: none
- Related Blobs: none
