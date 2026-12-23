<!-- cakeunbake:generated, do not edit by hand -->

[Prev](setup.md) | [Up](../../Home.md) | [Next](../Ovlgame/confirming.md)

# variable

Source: `Source/Multi/variable.c`

## Data

None.

## Functions

### Multi_FormatTypedMenuVariable

```c
char *Multi_FormatTypedMenuVariable(Shared_DebugWidget *widget);
```

Reads the variable's value by its runtime type, scales it and formats it with the optional name.

Behavior:

- The label of a debug variable shows its current value, scaled, with its name when it has one.

Parameters:

- `widget`: Debug widget whose field supplies the getter, type, scale and name.

Returns: The shared label buffer holding the formatted text.

### Multi_AdjustTypedMenuVariable

```c
s32 Multi_AdjustTypedMenuVariable(struct MenuBuildEntry *widget, Shared_MenuInput *menuInput);
```

Steps the variable by its step on left or right input, clamps it to its range and stores it back by type.

Behavior:

- Left and right presses change the debug variable by its step within its limits.

Parameters:

- `widget`: Menu variable view holding the variable descriptor.
- `menuInput`: Menu input whose buttons select the direction.

Returns: Always 0.

---

## Related

- Uses: [initial](initial.md)
- Used By: none
- Related Blobs: none
