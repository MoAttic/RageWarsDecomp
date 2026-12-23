<!-- cakeunbake:generated, do not edit by hand -->

[Prev](event.md) | [Up](../../../Home.md) | [Next](../Misc/playerstate.md)

# select

Source: `Source/Menu/Level/select.c`

## Data

None.

## Functions

### Level_GetSelectedResourceId

```c
s32 Level_GetSelectedResourceId(void);
```

Returns the resource id of the level chosen on the level select screen.

Behavior:

- Maps the selected level index to its resource id in steps of 1000 and falls back to 1000 for index 0 or an unknown index.

Returns: the resource id for the selected level index.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
