<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_preview_views.md) | [Up](../../Home.md) | [Next](pak_prompt_lines.md)

# pak_profile_prompt_views

Source: `Include/Menu/pak_profile_prompt_views.h`

## Data

### struct PakPromptContext

```c
struct PakPromptContext
```

Partial view of a pak prompt with its player at offset 0x1C, its pak slot and its prompt text.

Behavior:

- Gives pak prompt handlers the player, slot and text that they act on.

### struct PakNoteBrowserContext

```c
struct PakNoteBrowserContext
```

Partial view of the pak note browser with its player at offset 0x1C and its pak slot.

Behavior:

- Gives note browser handlers the player and slot whose notes they list.

### struct PlayerPakTimerView

```c
struct PlayerPakTimerView
```

Partial view of a player whose trailing value sits at offset 0x60C.

Behavior:

- Lets pak code read the timer value that follows a player's data.

### struct PakNoteTextEntry

```c
struct PakNoteTextEntry
```

A pak note text entry with an id and a text list at offset 0x14.

Behavior:

- Maps a note id to the strings the pak note screens show for it.

### struct MenuPakBeginProfileLoad

```c
struct MenuPakBeginProfileLoad
```

Partial view of the begin profile load menu with its state, owner, dialog data, player, slot and prompt dialog.

Behavior:

- Tracks a profile load from its first prompt and gives the handlers the player and slot being loaded.

### struct MenuPakConfirmProfileOrDeleteNote

```c
struct MenuPakConfirmProfileOrDeleteNote
```

Partial view of the confirm profile or delete note menu with its player at offset 0x1C, pak slot and prompt text.

Behavior:

- Gives the confirmation handlers the player, slot and prompt they act on.

### struct Digits

```c
struct Digits
```

Four decimal digit characters.

Behavior:

- Holds the digits that the pak screens print for a count.

## Functions

None.

---

## Related

- Uses: [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [types](../types.md)
- Used By: [player_message_menu](../Common/player_message_menu.md), [runtime_declarations](../Common/runtime_declarations.md), [timer](../../Source/Menu/Pak/timer.md)
- Related Blobs: none
