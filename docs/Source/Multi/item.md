<!-- cakeunbake:generated, do not edit by hand -->

[Prev](initial.md) | [Up](../../Home.md) | [Next](setup.md)

# item

Source: `Source/Multi/item.c`

## Data

None.

## Functions

### Multi_HasItemSlot

```c
static inline s32 Multi_HasItemSlot(struct PlayerItemInventoryView *player, s32 type, s32 index);
```

Reports whether the player holds the item, checking type 4350 indices 0-2 against count64D, 3-5 against count64E and type 4500 by its flag.

Parameters:

- `player`: Player inventory view with the item counts and flags.
- `type`: Item type, 4350 or 4500.
- `index`: Item index within the type.

Returns: 1 when the player holds the item, otherwise 0.

### Multi_DrawPlayerItemAvailability

```c
void Multi_DrawPlayerItemAvailability(struct MultiplayerItemAvailabilityView *item, MenuOptionBox *box, s32 direction, struct HolderMultiIsPlayerItemAvailable *context);
```

Draws an item sprite in the player item list, full white when the player holds it and dimmed when not.

Behavior:

- The player's item list shows each item bright when the player holds it and dim when not.

Parameters:

- `item`: Item view carrying the definition and the sprite resource.
- `box`: Option box giving the sprite position and scale.
- `direction`: Draw direction, unused.
- `context`: Holder with the player and the fade and alpha scales.

### Multi_EmptyItemHook

```c
void Multi_EmptyItemHook(void);
```

Does nothing, an empty item hook.

Behavior:

- Calling it has no effect.

### Multi_IsPlayerItemAvailable

```c
s32 Multi_IsPlayerItemAvailable(struct MultiplayerItemAvailabilityView *item, struct HolderMultiIsPlayerItemAvailable *holder);
```

Reports whether an item is available to the player: type 4350 indices 0-5 against the player's two counts, type 4500 against its flag table.

Behavior:

- A caller learns whether the player holds an item of the two item kinds, by count or by flag.

Parameters:

- `item`: Item view carrying the definition to test.
- `holder`: Holder with the player whose inventory is read.

Returns: 1 when the item is available, otherwise 0.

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

- Uses: [initial](initial.md)
- Used By: none
- Related Blobs: none
