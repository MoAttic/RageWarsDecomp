<!-- cakeunbake:generated, do not edit by hand -->

[Prev](initial.md) | [Up](../../Home.md) | [Next](setup.md)

# item

Source: `Source/Multi/item.c`

## Data

None.

## Functions

### Multi_HasItemSlot

```c
static inline s32 Multi_HasItemSlot(struct Player *player, s32 type, s32 index);
```

Reports whether the player holds the item, checking type 4350 indices 0-2 against count64D, 3-5 against count64E and type 4500 by its flag.

Parameters:

- `player`: Player inventory view with the item counts and flags.
- `type`: Item type, 4350 or 4500.
- `index`: Item index within the type.

Returns: 1 when the player holds the item, otherwise 0.

### Multi_DrawPlayerItemAvailability

```c
void Multi_DrawPlayerItemAvailability(struct MenuBuildEntry *item, MenuOptionBox *box, s32 direction, struct HolderMultiIsPlayerItemAvailable *context);
```

Draws an item icon of the player item list, bright when held and dimmed when not.

Behavior:

- MUST take the fade and alpha from the menu. Types other than 4350 and 4500 draw dimmed. Appends display list commands and sets sprite mode once.

Parameters:

- `item`: entry with the sprite resource and availability definition
- `box`: icon position and scale
- `direction`: unused
- `context`: menu whose player word points to the player

### Multi_EmptyItemHook

```c
void Multi_EmptyItemHook(void);
```

Does nothing, an empty item hook.

Behavior:

- Calling it has no effect.

### Multi_IsPlayerItemAvailable

```c
s32 Multi_IsPlayerItemAvailable(struct MenuBuildEntry *item, struct HolderMultiIsPlayerItemAvailable *holder);
```

Tests whether the menu player holds an item.

Behavior:

- Type 4350 MUST compare indices 0 to 2 and 3 to 5 with the two item counts; type 4500 MUST read the item flag table. Changes no state.

Parameters:

- `item`: entry with the availability type and index
- `holder`: menu whose player word points to the player

Returns: 1 when held, otherwise 0.

### Multi_CreateMenuWithDefaultMusicGain

```c
s32 Multi_CreateMenuWithDefaultMusicGain(void *first, void *second, void *third);
```

Clears the music gain override and then creates the menu.

Behavior:

- The menu is created with the music gain at its default.

Parameters:

- `first`: First argument passed to Menu_TryCreateMenu.
- `second`: Second argument passed to Menu_TryCreateMenu.
- `third`: Third argument passed to Menu_TryCreateMenu.

Returns: The result of Menu_TryCreateMenu.

---

## Related

- Uses: [osviscale](../../Include/Common/osviscale.md), [initial](initial.md)
- Used By: none
- Related Blobs: none
