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

Pointer hazard: The widgets are not checked for null.

Pulses the two start prompt widgets of one user's panel.

Behavior:

- Asserts the user range and sets the alpha of widgets 704 and 705 to a cosine of the user index and m_UserBusy / 300, from 50 to 250.

Parameters:

- `anUser`: User index, MUST be 0 to 3.

---

## Related

- Uses: [pakinterfacescreen](Screens/pakinterfacescreen.md)
- Used By: none
- Related Blobs: none
