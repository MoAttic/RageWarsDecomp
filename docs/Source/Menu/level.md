<!-- cakeunbake:generated, do not edit by hand -->

[Prev](join.md) | [Up](../../Home.md) | [Next](option.md)

# level

Source: `Source/Menu/level.c`

## Data

None.

## Functions

### Level_ToggleGameFlagOne

```c
s32 Level_ToggleGameFlagOne(void);
```

Menu callback that flips the first game option flag.

Behavior:

- XORs bit 0 of g_gameSettingsOptionFlags.

Returns: 0.

---

## Related

- Uses: [Include/Common/level](../../Include/Common/level.md), [world](../../Include/Common/world.md)
- Used By: none
- Related Blobs: none
