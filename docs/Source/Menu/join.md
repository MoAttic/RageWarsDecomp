<!-- cakeunbake:generated, do not edit by hand -->

[Prev](items.md) | [Up](../../Home.md) | [Next](level.md)

# join

Source: `Source/Menu/join.c`

## Data

None.

## Functions

### Menu_CreateEuxJoinOptions

```c
s32 Menu_CreateEuxJoinOptions(void *window);
```

Pointer hazard: The allocation and widget lookups are not checked.

Builds the join options screen of the extended European version.

Behavior:

- Allocates the 32 byte g_courseOptionsScreen state, creates an overlay node and shows widget 909 in its four slots, sets the alpha of widget 911 to 140 and hides it when the previous screen owner is 22. It records the three rows and the used join slot count, redraws the rows, activates controller handling and shows the cursor (widget 918) of the first row only.

Parameters:

- `window`: Root widget of the screen; MUST NOT be null and MUST contain widgets 911, 912, 921 and 922.

Returns: 0.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [Include/Frontend/frontend](../../Include/Frontend/frontend.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
