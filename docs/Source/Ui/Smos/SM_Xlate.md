<!-- cakeunbake:generated, do not edit by hand -->

[Prev](SM_SMngr.md) | [Up](../../../Home.md) | [Next](menu.md)

# SM_Xlate

Source: `Source/Ui/Smos/SM_Xlate.c`

## Data

None.

## Functions

### SmXlate_SwitchScreen

```c
void SmXlate_SwitchScreen(s32 index);
```

Pointer hazard: The push paths do not check current against the size of the screen stack.

Makes a screen current: returns to it when it is already stacked, otherwise opens it on top.

Behavior:

- For a stacked screen, pops the screens above it, reloading it (and, for an overlay, the screens beneath) when it had been released; an already loaded one only gets event 3591. A new overlay screen (flag bit 12) sends focus lost, is pushed and gets events 3590 and 3591. Any other new screen first sends 3585 (save) and 3587 (leave), releases the loaded screens beneath and clears all kind override handlers. Records the old owner in ScreenManager.focus, sets screenChangePending, then sends focus gained (15) and event 3592.

Parameters:

- `index`: screen number; it MUST exist in the open archive.

---

## Related

- Uses: [SM_Xlate_layouts](../../../Include/Ui/Smos/SM_Xlate_layouts.md), [N64_Eng](../Quag/N64_Eng.md), [SM_SMngr](SM_SMngr.md)
- Used By: none
- Related Blobs: none
