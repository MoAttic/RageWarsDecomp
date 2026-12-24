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

Empty function compiled into the EU-X and US rev 1 builds.

Behavior:

- Has no side effects.

### Menu_EmptyResourceRangeHookUs

```c
void Menu_EmptyResourceRangeHookUs(void);
```

Empty function compiled into the US build.

Behavior:

- Has no side effects.

### Menu_ClassifyResourceRange

```c
s32 Menu_ClassifyResourceRange(s32 resourceId);
```

Maps a resource id to its thousands block, treating a few block-end ids as a separate class.

Behavior:

- Pure calculation with no side effects.

Parameters:

- `resourceId`: Resource id to classify.

Returns: 0 for 99, 1999, 2999, 3999, 4999, 5999 and 6999; otherwise 1 to 6 for ids in the matching thousand from 1000 to 6999; -1 for every other value.

---

## Related

- Uses: [navigation_graph](../../Include/Common/navigation_graph.md), [particle_lighting](../../Include/Common/particle_lighting.md), [sharedplayer](../../Include/Common/sharedplayer.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
