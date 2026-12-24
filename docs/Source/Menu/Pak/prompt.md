<!-- cakeunbake:generated, do not edit by hand -->

[Prev](profile.md) | [Up](../../../Home.md) | [Next](snapshot.md)

# prompt

Source: `Source/Menu/Pak/prompt.c`

## Data

None.

## Functions

### Pak_ConfirmProfileOrDeleteNote

```c
s32 Pak_ConfirmProfileOrDeleteNote(void *entry, MenuPakConfirmProfileOrDeleteNote *menu);
```

Handles the confirm answer of the pak profile or note delete prompt.

Behavior:

- Checks the pak status for the chosen channel and either accepts the prompt at once or goes on to load the profile or delete the note.

Parameters:

- `entry`: menu entry, not used.
- `menu`: prompt context.

Returns: one when the prompt is handled.

### Pak_ClosePromptByKind

```c
s32 Pak_ClosePromptByKind(void *owner, PakPromptContext *menu);
```

Closes the active pak prompt according to its kind.

Behavior:

- Leaves kind 8 open. For the other kinds it resets the pak and continues a pending profile load or save.

Parameters:

- `owner`: prompt owner.
- `menu`: prompt context.

Returns: one when the prompt closes, zero when it stays open.

### Pak_ConfirmPendingOperation

```c
s32 Pak_ConfirmPendingOperation(void *owner, PakPromptContext *menu, void *arg);
```

Confirms the operation that waits behind a pak prompt.

Behavior:

- Acts on the current load stage. It checks the pak, opens the follow up dialog when the check passes and otherwise probes the pak status again.

Parameters:

- `owner`: prompt owner.
- `menu`: prompt context.
- `arg`: extra argument of the operation.

Returns: one when handled.

---

## Related

- Uses: [gameplay_camera](../../../Include/Common/gameplay_camera.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [player_message_menu](../../../Include/Common/player_message_menu.md), [pak_load](../../../Include/Menu/pak_load.md), [pak_profile_prompt_views](../../../Include/Menu/pak_profile_prompt_views.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
