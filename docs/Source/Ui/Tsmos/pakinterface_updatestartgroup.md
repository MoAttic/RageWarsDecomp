<!-- cakeunbake:generated, do not edit by hand -->

[Prev](initfrontendmenus.md) | [Up](../../../Home.md) | [Next](screens.md)

# pakinterface_updatestartgroup

Source: `Source/Ui/Tsmos/pakinterface_updatestartgroup.c`

## Data

None.

## Functions

### PAKInterface_UpdateStartGroup

```c
void PAKInterface_UpdateStartGroup(s32 anUser);
```

Pulses the alpha of the two start-button widgets of one user with the screen clock.

Behavior:

- Makes the start prompt of one user pulse with the screen clock so it draws the eye.

Parameters:

- `anUser`: user index from 0 to 3.

---

## Related

- Uses: [pakinterfacescreen](Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
