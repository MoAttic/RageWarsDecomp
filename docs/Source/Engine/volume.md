<!-- cakeunbake:generated, do not edit by hand -->

[Prev](visdata_decoderegiongrid.md) | [Up](../../Home.md) | [Next](Anim/BitArray.md)

# volume

Source: `Include/Engine/volume.h`, `Source/Engine/volume.c`

## Data

### struct MusicPreviewOwnerView

```c
struct MusicPreviewOwnerView
```

View of the music preview menu owner.

Behavior:

- Exposes the owner's mode value at offset 0x5D0.

## Functions

### Pak_AdjustModelField

```c
s32 Pak_AdjustModelField(OptionEditState *label, OptionEditState *menu, s32 third, s32 wrap, s32 fieldOffset, s32 step, s32 maximum, f32 displayDivisor);
```

Adjusts one field of the selected model record from a menu control.

Behavior:

- Returns the result of Menu_TryCreateMenu when start is pressed. Otherwise it reads the field at the byte offset of the selected model's record as a byte, an int or a float by the wrap mode, adjusts it with the step up to the maximum, and writes it back. It then prints the value divided by the display divisor into the label, and copies it into every model record when the apply to all option is on.

Parameters:

- `label`: Label whose text shows the value.
- `menu`: Menu state with the controller and selected object.
- `third`: Menu argument for the start press path.
- `wrap`: Field type, 0 byte, 1 int, 2 float.
- `fieldOffset`: Byte offset of the field in the model record.
- `step`: Adjustment step.
- `maximum`: Largest value.
- `displayDivisor`: Divisor applied to the displayed value.

Returns: Zero normally, or the menu result when start was pressed.

### Pak_StopMusicAndResetMatch

```c
s32 Pak_StopMusicAndResetMatch(void);
```

Stops the music and resets the match state.

Behavior:

- Sets music playback to -1, turns off the gain override, stops the music and resets the match controller state of the session.

Returns: Success value.

### Pak_SetRecordTypeFour

```c
void Pak_SetRecordTypeFour(s16 *record);
```

Sets a record's type to four.

Behavior:

- Writes 4 into the first half word of the record.

Parameters:

- `record`: Record to change.

### Pak_AdjustDebugRed

```c
void Pak_AdjustDebugRed(void *first, void *second, void *third);
```

Adjusts the red debug color of the selected model.

Behavior:

- Calls Pak_AdjustModelField on byte field 0 with step 1 up to 255.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugGreen

```c
void Pak_AdjustDebugGreen(void *first, void *second, void *third);
```

Adjusts the green debug color of the selected model.

Behavior:

- Calls Pak_AdjustModelField on byte field 1 with step 1 up to 255.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugBlue

```c
void Pak_AdjustDebugBlue(void *first, void *second, void *third);
```

Adjusts the blue debug color of the selected model.

Behavior:

- Calls Pak_AdjustModelField on byte field 2 with step 1 up to 255.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugThickness

```c
void Pak_AdjustDebugThickness(void *first, void *second, void *third);
```

Adjusts the thickness of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the int field at offset 8 with step 10 up to 2000.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugFarClip

```c
void Pak_AdjustDebugFarClip(void *first, void *second, void *third);
```

Adjusts the far clip distance of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the float field at offset 16 with step 102 up to 0xA000 and a display divisor of 10.24.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugFieldOfView

```c
void Pak_AdjustDebugFieldOfView(void *first, void *second, void *third);
```

Adjusts the field of view of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the float field at offset 20 with step 1 up to 180.

Parameters:

- `first`: Label.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_ResumeMenuAudio

```c
s32 Pak_ResumeMenuAudio(void);
```

Restores the menu audio state.

Behavior:

- Resumes the paused voice pool, turns off the music gain override and enables periodic sounds.

Returns: Success value.

### Pak_ReturnCallbackSuccess

```c
s32 Pak_ReturnCallbackSuccess(void);
```

Menu callback that reports success.

Behavior:

- Returns a fixed success value.

Returns: The success value.

### Pak_AllocateMenuFirst

```c
s32 Pak_AllocateMenuFirst(void *first, void *second, void *third);
```

Opens the first pause menu page.

Behavior:

- Allocates the pause inventory menu resource on the menu state.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_AllocateMenuSecond

```c
s32 Pak_AllocateMenuSecond(void *first, void *second, void *third);
```

Opens the second pause menu page.

Behavior:

- Allocates the pause options menu for the EU builds, or the bottom row dialog resource for the others.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_AllocateMenuThird

```c
s32 Pak_AllocateMenuThird(void *first, void *second, void *third);
```

Opens the third pause menu page.

Behavior:

- Allocates the bottom row dialog resource for the EU builds, or the top row one for the others.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_AllocateMenuFourth

```c
s32 Pak_AllocateMenuFourth(void *first, void *second, void *third);
```

Opens the fourth pause menu page.

Behavior:

- Allocates the top row dialog resource for the EU builds, or the middle row one for the others.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_AllocateMenuFifth

```c
s32 Pak_AllocateMenuFifth(void *first, void *second, void *third);
```

Opens the fifth pause menu page.

Behavior:

- Allocates the middle row dialog resource for the EU builds, or the volume settings menu for the others.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_RestoreAudioAndCloseMenu

```c
s32 Pak_RestoreAudioAndCloseMenu(void *first, void *second, void *third);
```

Leaves the music preview menu and restores the audio.

Behavior:

- Stops all audio, clears the voice mix value, turns the gain override on again when the preview was active, restores the saved music setting and the menu control flag, and creates the next menu.

Parameters:

- `first`: Menu callback argument.
- `second`: Menu state.
- `third`: Menu argument.

Returns: The result of Menu_TryCreateMenu.

### Pak_AdjustSpeechVolume

```c
s32 Pak_AdjustSpeechVolume(void *first, void *second);
```

Adjusts the speech volume option.

Behavior:

- Adjusts the volume byte by steps of 8 over 0 to 255 through the menu control and maps the value 247 to 248.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: Success value.

### Pak_UpdateSpeechVolumeLabel

```c
s32 Pak_UpdateSpeechVolumeLabel(LayeredText *field);
```

Updates the label text of the speech volume option.

Behavior:

- Computes the step from the volume byte. Neutral, maximum and minimum steps use fixed labels. Other steps format the signed step number into the value text.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_AdjustMusicVolume

```c
s32 Pak_AdjustMusicVolume(void *entry, void *menu);
```

Adjusts the music volume option.

Behavior:

- Adjusts the volume byte by steps of 8 over 0 to 255, maps 247 to 248, and turns music playback on when it was off.

Parameters:

- `entry`: Unused.
- `menu`: Menu state.

Returns: Success value.

### Pak_UpdateMusicVolumeLabel

```c
s32 Pak_UpdateMusicVolumeLabel(LayeredText *field);
```

Updates the label text of the music volume option.

Behavior:

- Computes the step from the volume byte. Neutral and maximum steps use fixed labels. Other steps format the signed step number into the value text.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_AdjustSoundEffectsVolume

```c
s32 Pak_AdjustSoundEffectsVolume(void *first, void *second);
```

Adjusts the sound effects volume option.

Behavior:

- Adjusts the volume byte by steps of 8 over 0 to 255 and maps the value 247 to 248.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: Success value.

### Pak_FormatSoundEffectsVolume

```c
s32 Pak_FormatSoundEffectsVolume(struct Field *field);
```

Formats the label text of the sound effects volume option.

Behavior:

- Computes the step from the volume byte. Neutral, maximum and minimum steps use fixed labels. Other steps format the signed step number into the value text.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 unusedEvent, Shared_PakMenu *pThis);
```

Changes the selected music preview track from the controller.

Behavior:

- Moves the selection back on the previous buttons and forward on the next buttons, wrapping between 0 and 22 and skipping the numbers 12 to 14. It stores the selection and starts that music.

Parameters:

- `unusedEvent`: Unused event.
- `pThis`: Menu owner with the buttons.

Returns: Success value.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 entry, struct PakControllerRequestView *menu);
```

Changes the selected music preview track from the controller.

Behavior:

- Moves the selection back on the previous buttons and forward on the next buttons, wrapping between 0 and 22 and skipping the numbers 12 to 14. It stores the selection and starts that music.

Parameters:

- `entry`: Unused event.
- `menu`: Menu owner with the buttons.

Returns: Success value.

### Pak_FormatMusicPreview

```c
s32 Pak_FormatMusicPreview(LayeredText *field);
```

Formats the label of the music preview selection.

Behavior:

- Selection 0 uses a fixed text. Others format the selection number into the value text.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_OpenMusicPreviewMenu

```c
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third);
```

Opens the music preview menu.

Behavior:

- Turns off periodic sounds, saves the music setting, starts the selected music, turns off the gain override, sets the voice mix value, marks the preview active and opens the preview menu.

Parameters:

- `first`: Menu callback argument.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_ToggleOwnerMode

```c
s32 Pak_ToggleOwnerMode(void *entry, struct Holder *holder);
```

Toggles the mode of the menu owner between 1 and 2.

Behavior:

- Returns 0 without an owner. Otherwise it swaps the owner's mode value between 1 and 2.

Parameters:

- `entry`: Unused.
- `holder`: Holder of the owner.

Returns: Success value.

### Pak_UpdateOwnerModeText

```c
s32 Pak_UpdateOwnerModeText(struct PakActionLabelView *field, struct Holder *holder);
```

Updates the label of the owner mode option.

Behavior:

- Returns 0 without an owner. Mode 1 shows the person view label and other modes the other label.

Parameters:

- `field`: Label field to update.
- `holder`: Holder of the owner.

Returns: Success value.

### Pak_AdjustOwnerNotificationOption

```c
s32 Pak_AdjustOwnerNotificationOption(void *first, void *second);
```

Adjusts the owner notification option.

Behavior:

- Toggles the player view rendering flag between 0 and 1 through the menu control.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: Success value.

### Pak_UpdateScreenModeAvailability

```c
s32 Pak_UpdateScreenModeAvailability(struct MenuBuildEntry *record);
```

Updates the availability of the screen mode menu entry.

Behavior:

- Marks the entry unavailable with flag 0x800000 unless the console has exactly 4 MiB. It sets the entry's palette.

Parameters:

- `record`: Menu entry.

Returns: Success value.

### Pak_StartScreenModeFade

```c
s32 Pak_StartScreenModeFade(void);
```

Starts the screen mode fade.

Behavior:

- Calls Frontend_StartScreenModeFade.

Returns: Success value.

### Pak_ToggleTextureVariationBypass

```c
s32 Pak_ToggleTextureVariationBypass(void);
```

Toggles the texture variation bypass.

Behavior:

- Flips the bypass flag.

Returns: Success value.

### Pak_UpdateTextureVariationBypassText

```c
s32 Pak_UpdateTextureVariationBypassText(struct PakActionLabelView *field);
```

Updates the label of the texture variation bypass option.

Behavior:

- Selects the enabled or disabled label.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_EnterPlayerOptions

```c
void Pak_EnterPlayerOptions(PlayerOptionsEntry *player);
```

Enters the player options menu.

Behavior:

- Sets the state to 2, saves the controller setup, sets the actor mask bits by the local flag and pauses the voice pool.

Parameters:

- `player`: Player options entry.

### Pak_RestoreControllerSetup

```c
void Pak_RestoreControllerSetup(void);
```

Restores the saved controller setup.

Behavior:

- Calls Control_RestoreControllerSetup.

### Pak_RenderMenuEntryCallback

```c
void Pak_RenderMenuEntryCallback(struct MenuStyle *menu, s8 *member);
```

Draws the entries of a menu.

Behavior:

- Calls Menu_DrawMenuEntries.

Parameters:

- `menu`: Menu style.
- `member`: Menu member.

### Volume_AllocateMenuOne_eu

```c
s32 Volume_AllocateMenuOne_eu(void *first, void *second, void *third);
```

Opens the first volume menu page on the EU build.

Behavior:

- Allocates the pause inventory menu list.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Volume_AllocateMenuTwo_eu

```c
s32 Volume_AllocateMenuTwo_eu(void *first, void *second, void *third);
```

Opens the second volume menu page on the EU build.

Behavior:

- Allocates the pause options menu resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Volume_AllocateMenuThree_eu

```c
s32 Volume_AllocateMenuThree_eu(void *first, void *second, void *third);
```

Opens the third volume menu page on the EU build.

Behavior:

- Allocates the bottom row dialog resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Volume_AllocateMenuFour_eu

```c
s32 Volume_AllocateMenuFour_eu(void *first, void *second, void *third);
```

Opens the fourth volume menu page on the EU build.

Behavior:

- Allocates the top row dialog resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Volume_AllocateMenuFive_eu

```c
s32 Volume_AllocateMenuFive_eu(void *first, void *second, void *third);
```

Opens the fifth volume menu page on the EU build.

Behavior:

- Allocates the middle row dialog resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Volume_AllocateMenuSix_eu

```c
s32 Volume_AllocateMenuSix_eu(void *first, void *second, void *third);
```

Opens the sixth volume menu page on the EU build.

Behavior:

- Allocates the volume settings menu list.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_ToggleTextChoice

```c
s32 Pak_ToggleTextChoice(void);
```

Toggles the apply to all records option.

Behavior:

- Flips the model editor apply to all flag.

Returns: Success value.

### Pak_UpdateChoiceText

```c
s32 Pak_UpdateChoiceText(struct PakActionLabelView *field);
```

Updates the label of the apply to all option.

Behavior:

- Selects the enabled or disabled label.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_SyncPrimaryByteOption

```c
s32 Pak_SyncPrimaryByteOption(struct Field *field, s32 index);
```

Syncs one ambient light byte with a menu field.

Behavior:

- A field value of -1 loads the byte from the first player model lighting. Otherwise it stores the field value there. It saves the byte in the saved copy and prints the value into the label.

Parameters:

- `field`: Menu field.
- `index`: Byte index.

Returns: Success value.

### Pak_SyncAmbientRed

```c
s32 Pak_SyncAmbientRed(struct Field *field);
```

Syncs the ambient red byte with a menu field.

Behavior:

- A field value of -1 loads the ambient red from the player model lighting. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_SyncAmbientGreen

```c
s32 Pak_SyncAmbientGreen(struct Field *field);
```

Syncs the ambient green byte with a menu field.

Behavior:

- A field value of -1 loads the ambient green from the player model lighting. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_SyncAmbientBlue

```c
s32 Pak_SyncAmbientBlue(struct Field *field);
```

Syncs the ambient blue byte with a menu field.

Behavior:

- A field value of -1 loads the ambient blue from the player model lighting. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_SyncSecondaryByteOption

```c
s32 Pak_SyncSecondaryByteOption(struct Field *field, s32 index);
```

Syncs one directional light byte with a menu field.

Behavior:

- A field value of -1 loads the byte from the secondary options. Otherwise it stores the field value there. It saves the byte in the saved copy and prints the value into the label.

Parameters:

- `field`: Menu field.
- `index`: Byte index.

Returns: Success value.

### Pak_SyncDirectionalRed

```c
s32 Pak_SyncDirectionalRed(struct Field *field);
```

Syncs the directional red byte with a menu field.

Behavior:

- A field value of -1 loads the byte from the secondary options. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_SyncDirectionalGreen

```c
s32 Pak_SyncDirectionalGreen(struct Field *field);
```

Syncs the directional green byte with a menu field.

Behavior:

- A field value of -1 loads the byte from the secondary options. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_SyncDirectionalBlue

```c
s32 Pak_SyncDirectionalBlue(struct Field *field);
```

Syncs the directional blue byte with a menu field.

Behavior:

- A field value of -1 loads the byte from the secondary options. Otherwise it stores the value there. It saves the byte and prints the value into the label.

Parameters:

- `field`: Menu field.

Returns: Success value.

### Pak_UpdateOwnerNotificationOptionText

```c
s32 Pak_UpdateOwnerNotificationOptionText(struct PakActionLabelView *field);
```

Updates the label of the owner notification option.

Behavior:

- Selects the enabled or disabled label by the player view rendering flag.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_AdjustMenuChoice

```c
s32 Pak_AdjustMenuChoice(void *first, void *second);
```

Adjusts the binary menu choice.

Behavior:

- Toggles the choice between 0 and 1 through the menu control.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: Success value.

### Pak_UpdateMenuChoiceText

```c
s32 Pak_UpdateMenuChoiceText(struct PakActionLabelView *field);
```

Updates the label of the binary menu choice.

Behavior:

- Selects the enabled or disabled label.

Parameters:

- `field`: Label field to update.

Returns: Success value.

### Pak_OpenMenuChoiceFirstMenu

```c
s32 Pak_OpenMenuChoiceFirstMenu(void *first, void *second, void *third);
```

Opens the first menu of the choice pair.

Behavior:

- Allocates the first adjust menu resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

### Pak_OpenMenuChoiceSecondMenu

```c
s32 Pak_OpenMenuChoiceSecondMenu(void *first, void *second, void *third);
```

Opens the second menu of the choice pair.

Behavior:

- Allocates the second adjust menu resource.

Parameters:

- `first`: Unused.
- `second`: Menu state.
- `third`: Menu argument.

Returns: Success value.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [pak_enter_player_options](../../Include/Common/pak_enter_player_options.md), [particle_lighting](../../Include/Common/particle_lighting.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [texture_request](../../Include/Common/texture_request.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../Include/Menu/menu_event_handlers.md), [optioneditstate](../../Include/Menu/optioneditstate.md), [pak_preview_views](../../Include/Menu/pak_preview_views.md), [setup_setupnamespinner](../../Include/Multi/setup_setupnamespinner.md), [menu_handlesessionoptionpage](../../Include/Ovlgame/menu_handlesessionoptionpage.md), [rangenode](../../Include/Render/rangenode.md), [cteamselect](../Ai/cteamselect.md), [defs](defs.md), [Source/Engine/session](session.md)
- Used By: [runtime_declarations](../../Include/Common/runtime_declarations.md)
- Related Blobs: none
