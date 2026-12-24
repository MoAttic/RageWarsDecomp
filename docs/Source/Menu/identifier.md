<!-- cakeunbake:generated, do not edit by hand -->

[Prev](gfx.md) | [Up](../../Home.md) | [Next](items.md)

# identifier

Source: `Source/Menu/identifier.c`

## Data

None.

## Functions

### Menu_EmptyResourceRangeHookEuX

```c
void Menu_EmptyResourceRangeHookEuX(void);
```

Resource range hook that does nothing.

Behavior:

- Returns at once and changes nothing.

### Menu_EmptyResourceRangeHookUs

```c
void Menu_EmptyResourceRangeHookUs(void);
```

Resource range hook that does nothing.

Behavior:

- Returns at once and changes nothing.

### Menu_ClassifyResourceRange

```c
s32 Menu_ClassifyResourceRange(s32 resourceId);
```

Classifies a resource id into a range.

Behavior:

- Groups ids by thousand and gives the block end ids their own answer.

Parameters:

- `resourceId`: resource id.

Returns: zero for the last id of a thousand block, otherwise the range index of the id.

---

## Related

- Uses: [navigation_graph](../../Include/Common/navigation_graph.md), [particle_lighting](../../Include/Common/particle_lighting.md), [sharedplayer](../../Include/Common/sharedplayer.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
