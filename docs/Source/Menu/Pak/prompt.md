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

Pointer hazard: The player found for the controller is dereferenced without a null check.

Confirm handler that either applies the loaded profile to the player or deletes the note picked for overwrite.

Behavior:

- Checks the pak first and stops with g_pakMenuPromptAccepted set on a problem. With g_pakProfileLoaded set it finds the controller's player, stores it in menu->player, copies the profile globals into the player's profile, starts the preview animation and opens the character preview menu. Otherwise it deletes g_controllerPakOverwriteNoteIndex and opens the result dialog.

Parameters:

- `entry`: Menu entry; not used.
- `menu`: Prompt context; slot MUST be valid, and player and prompt are used when deleting.

Returns: Always 1.

### Pak_ClosePromptByKind

```c
s32 Pak_ClosePromptByKind(void *owner, PakPromptContext *menu);
```

Dismisses the active pak prompt and continues whatever its kind (g_controllerPakPromptKind) was waiting on.

Behavior:

- Kinds 9 and 5 reset the pak and set profile mode 1; kind 9 then disables the pak and sets the scene selection, or restarts the match. Kind 5 disables the pak and selects a scene, kind 6 in scan mode requests a recheck. Kinds 4 (snapshot load) and 3 (alternate prompt enabled) re-probe and open a dialog; all others open the follow-up dialog, if any.

Parameters:

- `owner`: Menu entry; not used.
- `menu`: Prompt context; slot MUST be valid, and prompt is the follow-up dialog, null, or the value 1 meaning pending.

Returns: 0 for kind 8, which stays open, otherwise 1.

Note: Kind 3 opens nothing when its pak condition fails.

### Pak_ConfirmPendingOperation

```c
s32 Pak_ConfirmPendingOperation(void *owner, PakPromptContext *menu, void *arg);
```

Carries out the confirmed pak operation selected by g_frontendResourceLoadStage.

Behavior:

- Stage 0 repairs the pak ID area, 4 deletes the selected note, 3 deletes the overwrite note and then saves the snapshot, each after a quiet status check that reopens menu->prompt on failure; results open success or failure dialogs. Stages 1 and 2 request a probe in scan mode and reopen menu->prompt. Other stages do nothing.

Parameters:

- `owner`: Menu entry, forwarded to the snapshot save.
- `menu`: Prompt context; slot, player and prompt MUST be valid.
- `arg`: Event value, forwarded to the snapshot save.

Returns: Always 1.

---

## Related

- Uses: [gameplay_camera](../../../Include/Common/gameplay_camera.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [player_message_menu](../../../Include/Common/player_message_menu.md), [pak_load](../../../Include/Menu/pak_load.md), [pak_profile_prompt_views](../../../Include/Menu/pak_profile_prompt_views.md), [scene_dispatchandrecyclequeuedtriggers](../../../Include/Ovlgame/scene_dispatchandrecyclequeuedtriggers.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
