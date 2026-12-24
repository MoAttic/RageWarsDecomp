<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_preview_views.md) | [Up](../../Home.md) | [Next](pak_prompt_lines.md)

# pak_profile_prompt_views

Source: `Include/Menu/pak_profile_prompt_views.h`

## Data

### struct PakPromptContext

```c
struct PakPromptContext
```

A live pak prompt menu, with its player, pak controller and follow up dialog.

Behavior:

- Gives pak prompt handlers the player, controller and dialog that they act on.

### struct PakNoteBrowserContext

```c
struct PakNoteBrowserContext
```

A live pak note browser menu, with its player and pak controller.

Behavior:

- Gives note browser handlers the player and controller whose notes they list.

### struct PakNoteTextEntry

```c
struct PakNoteTextEntry
```

A menu entry whose text is a table of per language strings.

Behavior:

- Maps an entry to the strings the pak note screens show for it.

### struct MenuPakBeginProfileLoad

```c
struct MenuPakBeginProfileLoad
```

A live pak menu from its first profile load prompt onwards.

Behavior:

- Gives the load handlers the player, controller and dialog of the profile being loaded.

### struct MenuPakConfirmProfileOrDeleteNote

```c
struct MenuPakConfirmProfileOrDeleteNote
```

A live confirm profile or delete note menu.

Behavior:

- Gives the confirmation handlers the player, controller and dialog they act on.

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

- Uses: [sharedplayer](../Common/sharedplayer.md), [vector4f](../Common/vector4f.md), [built_menu](built_menu.md), [types](../types.md)
- Used By: [runtime_declarations](../Common/runtime_declarations.md), [prompt](../../Source/Menu/Pak/prompt.md), [timer](../../Source/Menu/Pak/timer.md)
- Related Blobs: none
