<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_directory_views.md) | [Up](../../Home.md) | [Next](pak_preview_views.md)

# pak_load

Source: `Include/Menu/pak_load.h`

## Data

### struct Dialog

```c
struct Dialog
```

A pak dialog with its entry table, entry count and value.

Behavior:

- Describes a dialog the pak menus show, such as the load error dialog, as a list of entries.

## Functions

### rw_pak_profile_name

```c
static __inline__ char *rw_pak_profile_name(struct Shared_Game *settings);
```

Returns the game name of the profile note, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The profile note game name.

### rw_pak_block_name

```c
static __inline__ char *rw_pak_block_name(struct Shared_Game *settings);
```

Returns the game name of the snapshot block note, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The block note game name.

### rw_pak_company

```c
static __inline__ char *rw_pak_company(struct Shared_Game *settings);
```

Returns the company code of the note, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The company code.

### rw_pak_game_code

```c
static __inline__ char *rw_pak_game_code(struct Shared_Game *settings);
```

Returns the game code of the note, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The game code.

### rw_pak_invalid_name

```c
static __inline__ char *rw_pak_invalid_name(struct Shared_Game *settings);
```

Returns the default note name used for an invalid note, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The default note name.

### rw_pak_note_text

```c
static __inline__ u8 *rw_pak_note_text(struct Shared_Game *settings);
```

Returns the note status heading text, per language in the PAL builds.

Parameters:

- `settings`: Game settings record whose language index picks the text.

Returns: The note status text.

### rw_pak_loaded_block_dialog

```c
static __inline__ struct Dialog *rw_pak_loaded_block_dialog(void);
```

Returns the dialog shown when a block was loaded.

Returns: Pointer to the dialog.

### rw_pak_selected_block_dialog

```c
static __inline__ struct Dialog *rw_pak_selected_block_dialog(void);
```

Returns the dialog shown when a block was selected.

Returns: Pointer to the dialog.

### rw_pak_loaded_profile_dialog

```c
static __inline__ struct Dialog *rw_pak_loaded_profile_dialog(void);
```

Returns the dialog shown when a profile was loaded.

Returns: Pointer to the dialog.

### rw_pak_selected_profile_dialog

```c
static __inline__ struct Dialog *rw_pak_selected_profile_dialog(void);
```

Returns the dialog shown when a profile was selected.

Returns: Pointer to the dialog.

### rw_pak_other_note_dialog

```c
static __inline__ struct Dialog *rw_pak_other_note_dialog(void);
```

Returns the dialog shown for a note of another game.

Returns: Pointer to the dialog.

### rw_pak_load_error_dialog

```c
static __inline__ struct Dialog *rw_pak_load_error_dialog(void);
```

Returns the dialog shown when loading failed.

Returns: Pointer to the dialog.

### rw_pak_loaded_profile

```c
static __inline__ struct Saved *rw_pak_loaded_profile(void);
```

Returns the loaded profile record.

Returns: Pointer to the loaded profile.

---

## Related

- Uses: [pak_menu](../Common/pak_menu.md), [pak_profile_load](../Common/pak_profile_load.md), [player_message_menu](../Common/player_message_menu.md), [shared_optionsscreen](../Common/shared_optionsscreen.md)
- Used By: [Source/Ai/Devices/movingai](../../Source/Ai/Devices/movingai.md), [cbarrel](../../Source/Ai/cbarrel.md), [Source/Ai/player](../../Source/Ai/player.md), [weaponai](../../Source/Ai/weaponai.md), [Source/Frontend/match](../../Source/Frontend/match.md), [profile](../../Source/Menu/Pak/profile.md), [prompt](../../Source/Menu/Pak/prompt.md), [snapshot](../../Source/Menu/Pak/snapshot.md), [timer](../../Source/Menu/Pak/timer.md), [items](../../Source/Menu/items.md), [Source/Menu/pak](../../Source/Menu/pak.md), [Source/Ovlgame/player](../../Source/Ovlgame/player.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Related Blobs: none
