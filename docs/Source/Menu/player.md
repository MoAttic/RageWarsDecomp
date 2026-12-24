<!-- cakeunbake:generated, do not edit by hand -->

[Prev](paktext.md) | [Up](../../Home.md) | [Next](sessionoptions.md)

# player

Source: `Source/Menu/player.c`

## Data

None.

## Functions

### Player_InitPlayerSettingsScreen

```c
s32 Player_InitPlayerSettingsScreen(s32 root);
```

Builds the player settings screen.

Behavior:

- Allocates the screen state and creates the fade, button, list and slider widgets for the player settings.

Parameters:

- `root`: root screen.

Returns: zero.

### Player_SelectPlayerSettingsEntry

```c
void Player_SelectPlayerSettingsEntry(s32 entryIndex);
```

Shows the stored settings of one player on the settings screen.

Behavior:

- Sets the lists and sliders to the saved values of the slot.

Parameters:

- `entryIndex`: player slot.

### Player_StorePlayerSettingsEntry

```c
void Player_StorePlayerSettingsEntry(s32 entryIndex);
```

Saves the settings screen values of one player.

Behavior:

- Reads the lists and sliders and stores their values for the slot.

Parameters:

- `entryIndex`: player slot.

### Player_OpenAlternatePlayerSettingsScreen

```c
s32 Player_OpenAlternatePlayerSettingsScreen(void *window);
```

Builds the alternate player settings screen.

Behavior:

- Allocates the screen state and creates the button, list and slider widgets for the alternate layout.

Parameters:

- `window`: window that hosts the screen.

Returns: zero.

### Player_SelectAlternatePlayerSettingsEntry

```c
void Player_SelectAlternatePlayerSettingsEntry(s32 entryIndex);
```

Shows the stored settings of one player on the alternate screen.

Behavior:

- Sets the lists and sliders to the saved values of the slot.

Parameters:

- `entryIndex`: player slot.

### Player_StoreAlternatePlayerSettingsEntry

```c
void Player_StoreAlternatePlayerSettingsEntry(s32 entryIndex);
```

Saves the alternate screen values of one player.

Behavior:

- Reads the lists and sliders and stores their values for the slot.

Parameters:

- `entryIndex`: player slot.

### Player_FreePlayerSettingsScreen

```c
s32 Player_FreePlayerSettingsScreen(void);
```

Frees the player settings screen.

Behavior:

- Releases the screen state so no state remains.

Returns: zero.

### Player_EmptySettingsEntryHook

```c
s32 Player_EmptySettingsEntryHook(void);
```

Placeholder settings entry hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_UpdatePlayerSettingsExit

```c
s32 Player_UpdatePlayerSettingsExit(void);
```

Updates the exit transition of the player settings screen.

Behavior:

- Waits for the transition to end and then switches to the chosen next screen.

Returns: zero.

### Player_EmptySettingsConfirmHook

```c
s32 Player_EmptySettingsConfirmHook(void);
```

Placeholder settings confirm hook.

Behavior:

- Always returns zero and changes nothing.

Returns: zero.

### Player_ConfirmPlayerSettingsEntry

```c
s32 Player_ConfirmPlayerSettingsEntry(void);
```

Handles the confirm button of the player settings screen.

Behavior:

- Marks the event handled, saves the entry when the confirm row is focused and starts the fade out.

Returns: zero.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [menu_advancefademeter](../../Include/Menu/menu_advancefademeter.md), [scroll](../../Include/Menu/scroll.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
