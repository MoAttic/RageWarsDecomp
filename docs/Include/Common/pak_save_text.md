<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_profile_load.md) | [Up](../../Home.md) | [Next](pakqueuestate.md)

# pak_save_text

Source: `Include/Common/pak_save_text.h`

## Data

### struct PakNoteHeader

```c
struct PakNoteHeader
```

No docblock yet.

Behavior:

- Holds the Controller Pak note header strings as four pointers in a row: record title, snapshot title, company code and game code. The titles are read as members of this view so each read is a plain register plus offset load.

## Functions

### rw_pak_save_name

```c
static __inline__ char *rw_pak_save_name(void);
```

Returns the game name of the profile note, per language in the PAL builds.

Returns: The note game name.

### rw_pak_settings

```c
static __inline__ struct Shared_Game *rw_pak_settings(void);
```

Returns the game settings record used to index the note titles.

Returns: Pointer to the global game settings.

### rw_pak_no_space_dialog

```c
static __inline__ struct MenuBuildDefinition *rw_pak_no_space_dialog(void);
```

Returns the dialog text shown when the Controller Pak has no space.

Returns: The dialog text.

### rw_pak_save_success_dialog

```c
static __inline__ struct MenuBuildDefinition *rw_pak_save_success_dialog(void);
```

Returns the dialog text shown after a successful save.

Returns: The dialog text.

### rw_pak_save_error_dialog

```c
static __inline__ struct MenuBuildDefinition *rw_pak_save_error_dialog(void);
```

Returns the dialog text shown after a failed save.

Returns: The dialog text.

### rw_pak_note_header

```c
static __inline__ struct PakNoteHeader *rw_pak_note_header(void);
```

Views the note header strings as one record of four pointers: record title, snapshot title, company code and game code.

Returns: Pointer to the note header view.

---

## Related

- Uses: [note_state](note_state.md), [runtime_declarations](runtime_declarations.md), [shared_gameslot](shared_gameslot.md), [built_menu](../Menu/built_menu.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Used By: [snapshot](../../Source/Menu/Pak/snapshot.md), [timer](../../Source/Menu/Pak/timer.md), [pakinterfacescreen](../../Source/Ui/Tsmos/Screens/pakinterfacescreen.md)
- Related Blobs: none
