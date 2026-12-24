<!-- cakeunbake:generated, do not edit by hand -->

[Prev](fx.md) | [Up](../Home.md) | [Next](linkdata.md)

# itemmenu

Source: `Source/itemmenu.c`

## Data

None.

## Functions

### toggle

```c
static inline void toggle(CItemMenu *menu, CItem *item);
```

Switches a menu item on or off. An item that turns on starts its transition now and gets its restore values back.

Parameters:

- `menu`: Item menu with the frame counter.
- `item`: Item to switch.

### ItemMenu_UpdateToggleMenu

```c
void ItemMenu_UpdateToggleMenu(CItemMenu *menu, Player *input);
```

Runs one frame of the toggle item menu.

Behavior:

- Holding the toggle button opens the menu, releasing it applies the toggle of the selected entry, and entry fades step each frame.

Parameters:

- `menu`: Item menu to update.
- `input`: Player whose input drives the menu.

### clearEntry

```c
static inline void clearEntry(CItem *e);
```

Clears one menu item: its state, active mark, generation and transition.

Parameters:

- `e`: Item to clear.

### isRestorable

```c
static inline s32 isRestorable(u32 address);
```

Decides whether a soft reset may clear an address. The boot marker always survives, and a warm boot also keeps the settings, snapshots and other session records.

Parameters:

- `address`: Address of the word.

Returns: 1 when it may be cleared, otherwise 0.

### ItemMenu_DrawEntries

```c
void ItemMenu_DrawEntries(CItemMenu *panel, Player *player);
```

Draw active toggle-menu items in activation order, then draw the open menu with a pulsing highlight on its selected item.

Behavior:

- Active items draw in the order they were activated, and an open menu shows a pulsing highlight on the selected item.

Parameters:

- `panel`: Item menu to draw.
- `player`: Player the menu belongs to.

### ItemMenu_ResetEntries

```c
void ItemMenu_ResetEntries(CItemMenu *rec);
```

Clears all entries of an item menu.

Behavior:

- All four entries are cleared and the menu is closed with its counters reset.

Parameters:

- `rec`: Item menu to reset.

### ItemMenu_SetEntry

```c
s32 ItemMenu_SetEntry(char *menu, s32 entryValue, s32 entryKey, s32 imageResource, s32 imageFrame, f32 restoreValue, s32 restoreExtra, s32 selectCallbackAddress, s32 updateCallbackAddress);
```

Finds or allocates one of four records and updates its parameters.

Behavior:

- The entry with this key, or a free one, takes the new parameters and becomes the selected one.

Parameters:

- `menu`: Item menu.
- `entryValue`: Value stored in the entry.
- `entryKey`: Key that identifies the entry.
- `imageResource`: Image resource of the entry.
- `imageFrame`: Frame of the image.
- `restoreValue`: Value restored when the entry is enabled.
- `restoreExtra`: Extra word restored when the entry is enabled.
- `selectCallbackAddress`: Callback run when the entry is selected.
- `updateCallbackAddress`: Callback run every frame the entry updates.

Returns: 0 when all four entries are taken by other keys, otherwise the entry was set.

### ItemMenu_IsSelectedEntryActive

```c
s32 ItemMenu_IsSelectedEntryActive(void *menu);
```

Tells whether the menu holds an active entry.

Behavior:

- The result says whether the menu has anything to show.

Parameters:

- `menu`: Item menu to test.

Returns: 1 when an entry of the menu is active, else 0.

### ItemMenu_AdvanceSelection

```c
s32 ItemMenu_AdvanceSelection(CItemMenu *menu, s32 backward);
```

Moves a menu's cursor at 0xE4 over its four 0x38-byte entries, forward when backward is zero and backward otherwise, wrapping around and skipping entries whose word at 0x4 is zero; returns the entry landed on.

Behavior:

- The cursor wraps through the four entries and stops on the next active one.

Parameters:

- `menu`: Item menu whose cursor moves.
- `backward`: 0 to move forward, otherwise backward.

Returns: The entry landed on.

### ItemMenu_ClearEntry

```c
void ItemMenu_ClearEntry(CItem *entry);
```

Clears one item entry.

Behavior:

- The entry is switched off and loses its state and transition.

Parameters:

- `entry`: Entry to clear.

### ItemMenu_ToggleEntry

```c
void ItemMenu_ToggleEntry(void *entryAddress, void *menuAddress);
```

Flips an entry between enabled and disabled. Enabling starts a fade-in from the menu's current count and restores the saved value and extra; disabling starts the fade-out.

Behavior:

- A disabled entry fades in with its saved values restored, and an enabled one starts fading out.

Parameters:

- `entryAddress`: Entry to flip.
- `menuAddress`: Menu that owns it.

### ItemMenu_RestoreBootMemory

```c
s32 ItemMenu_RestoreBootMemory(void);
```

Restores the memory kept across a warm boot.

Behavior:

- When the boot marker already matches, restorable memory is copied back from cartridge space, and otherwise the marker is written.

Returns: Result of the restore pass.

### ItemMenu_RestoreBootMemoryNoOp

```c
void ItemMenu_RestoreBootMemoryNoOp(void);
```

Does nothing.

Behavior:

- Calling it has no effect.

### ItemMenu_IsRestorableAddress

```c
s32 ItemMenu_IsRestorableAddress(u32 address);
```

Tells whether an address may be restored on a warm boot.

Behavior:

- The boot marker words are never restored, and on a fresh boot everything else is. On a marked boot the controller snapshot, game settings, world snapshot and collision regions are kept too.

Parameters:

- `address`: Address to test.

Returns: 1 when the address may be restored, else 0.

### ItemMenu_IsRestorableAddressNoOp

```c
void ItemMenu_IsRestorableAddressNoOp(void);
```

Does nothing.

Behavior:

- Calling it has no effect.

---

## Related

- Uses: [rangenode](../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
