<!-- cakeunbake:generated, do not edit by hand -->

[Prev](visdata_decoderegiongrid.md) | [Up](../../Home.md) | [Next](Anim/BitArray.md)

# volume

Source: `Source/Engine/volume.c`

## Data

None.

## Functions

### Pak_AdjustModelField

```c
s32 Pak_AdjustModelField(MenuBuildEntry *label, MenuBuildState *menu, s32 third, s32 wrap, s32 fieldOffset, s32 step, s32 maximum, f32 displayDivisor);
```

Pointer hazard: The field is addressed by raw byte offset and is not checked against the type or record size.

Edits one field of the model record under the player's camera from a debug menu row and shows the new value.

Behavior:

- Start opens the next menu instead. Otherwise, for the model of the floor polygon under the camera, it reads the field, steps it by left or right input wrapping within 0 to maximum, stores it and prints it divided by displayDivisor into the last six label characters. With apply-to-all on, it copies the value into every model record.

Parameters:

- `label`: Menu row whose text shows the value.
- `menu`: Menu block with the controller and the player.
- `third`: Menu argument passed on to the start press path.
- `wrap`: Field type: 0 byte, 1 int, 2 float.
- `fieldOffset`: Byte offset of the field in the model record.
- `step`: Adjustment step.
- `maximum`: Largest value.
- `displayDivisor`: Divisor applied to the displayed value.

Returns: 0, or the result of Menu_TryCreateMenu when start was pressed.

### Pak_StopMusicAndResetMatch

```c
s32 Pak_StopMusicAndResetMatch(void);
```

Menu action that silences the music and tears the current match down to the front end.

Behavior:

- Requests music sequence -1, lifts the music ducking, stops the music and resets the match controllers: rumble and player controllers are freed, team modes cleared and the session retargeted.

Returns: 1 always.

### Pak_SetRecordTypeFour

```c
void Pak_SetRecordTypeFour(s16 *record);
```

Menu callback that stamps the value 4 into a record's leading half word.

Behavior:

- Writes 4 into record[0].

Parameters:

- `record`: Record to change.

### Pak_AdjustDebugRed

```c
void Pak_AdjustDebugRed(void *first, void *second, void *third);
```

Debug menu row for the red color byte of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the byte at offset 0 with step 1, range 0 to 255.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugGreen

```c
void Pak_AdjustDebugGreen(void *first, void *second, void *third);
```

Debug menu row for the green color byte of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the byte at offset 1 with step 1, range 0 to 255.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugBlue

```c
void Pak_AdjustDebugBlue(void *first, void *second, void *third);
```

Debug menu row for the blue color byte of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the byte at offset 2 with step 1, range 0 to 255.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugThickness

```c
void Pak_AdjustDebugThickness(void *first, void *second, void *third);
```

Debug menu row for the thickness of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the int field at offset 8 with step 10, range 0 to 2000.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugFarClip

```c
void Pak_AdjustDebugFarClip(void *first, void *second, void *third);
```

Debug menu row for the far clip distance of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the float field at offset 16 with step 102, range 0 to 0xA000, shown divided by 10.24.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_AdjustDebugFieldOfViewAngle

```c
void Pak_AdjustDebugFieldOfViewAngle(void *first, void *second, void *third);
```

Debug menu row for the field of view angle of the selected model.

Behavior:

- Calls Pak_AdjustModelField on the float field at offset 20 with step 1, range 0 to 180.

Parameters:

- `first`: Menu row whose text shows the value.
- `second`: Menu state.
- `third`: Menu argument.

### Pak_ResumeMenuAudio

```c
s32 Pak_ResumeMenuAudio(void);
```

Menu action that brings game audio back when leaving a paused menu.

Behavior:

- Restarts the looping sounds of the paused voice pool, lifts the music ducking and re-enables the periodic track sound.

Returns: 1 always.

### Pak_ReturnCallbackSuccess

```c
s32 Pak_ReturnCallbackSuccess(void);
```

Menu action that does nothing but accept the selection.

Behavior:

- No side effects.

Returns: 1 always.

### Pak_AllocateMenuFirst

```c
s32 Pak_AllocateMenuFirst(void *first, void *second, void *third);
```

Menu action that opens the pause inventory menu.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_AllocateMenuSecond

```c
s32 Pak_AllocateMenuSecond(void *first, void *second, void *third);
```

Menu action that opens the bottom row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_AllocateMenuThird

```c
s32 Pak_AllocateMenuThird(void *first, void *second, void *third);
```

Menu action that opens the top row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_AllocateMenuFourth

```c
s32 Pak_AllocateMenuFourth(void *first, void *second, void *third);
```

Menu action that opens the middle row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_AllocateMenuFifth

```c
s32 Pak_AllocateMenuFifth(void *first, void *second, void *third);
```

Menu action that opens the volume settings menu.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_RestoreAudioAndCloseMenu

```c
s32 Pak_RestoreAudioAndCloseMenu(void *first, void *second, void *third);
```

Leaves the music preview menu and restores the earlier audio state.

Behavior:

- Stops all audio, sets the voice mix value to 0, ducks the music again when the preview was active, requests the saved music sequence, sets the menu control flag and creates the next menu.

Parameters:

- `first`: Menu callback argument.
- `second`: Menu state.
- `third`: Menu argument.

Returns: The result of Menu_TryCreateMenu.

### Pak_AdjustSpeechVolume

```c
s32 Pak_AdjustSpeechVolume(void *first, void *second);
```

Menu row handler for the speech volume option.

Behavior:

- Steps the saved speech volume byte by 8 with left or right input, clamped to 0 to 255, and turns 247 into 248.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: 0 always.

Note: Clamping at 255 then stepping down gives 247; the 248 fixup keeps the value on a whole step.

### Pak_UpdateSpeechVolumeLabel

```c
s32 Pak_UpdateSpeechVolumeLabel(LayeredText *field);
```

Shows the speech volume as a step relative to the middle setting.

Behavior:

- The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum labels; others format the signed step into the last four characters of the value text.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_AdjustMusicVolume

```c
s32 Pak_AdjustMusicVolume(void *entry, void *menu);
```

Menu row handler for the music volume option.

Behavior:

- Steps the saved music volume byte by 8, clamped to 0 to 255, turns 247 into 248, and requests music sequence 1 when none is requested.

Parameters:

- `entry`: Unused.
- `menu`: Menu state.

Returns: 0 always.

### Pak_UpdateMusicVolumeLabel

```c
s32 Pak_UpdateMusicVolumeLabel(LayeredText *field);
```

Shows the music volume as a step relative to the middle setting.

Behavior:

- The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum labels; others format the signed step into the last four characters of the value text.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_AdjustSoundEffectsVolume

```c
s32 Pak_AdjustSoundEffectsVolume(void *first, void *second);
```

Menu row handler for the sound effects volume option.

Behavior:

- Steps the saved effects volume byte by 8 with left or right input, clamped to 0 to 255, and turns 247 into 248.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: 0 always.

### Pak_FormatSoundEffectsVolume

```c
s32 Pak_FormatSoundEffectsVolume(struct Field *field);
```

Shows the sound effects volume as a step relative to the middle setting.

Behavior:

- The step is (volume byte - 128) / 8. Steps 0, 15 and -16 select fixed neutral, maximum and minimum labels; others format the signed step into the last four characters of the value text.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 unusedEvent, Shared_PakMenu *pThis);
```

Menu row handler that steps through the music tracks and plays the one selected.

Behavior:

- Previous-direction buttons (mask 0x20202) step down and next-direction or confirm buttons (mask 0x4D101) step up through 0 to 22, wrapping and skipping 12 to 14. It stores the choice and requests that music sequence.

Parameters:

- `unusedEvent`: Unused.
- `pThis`: Menu entry whose owner supplies the pressed buttons.

Returns: 0 always.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 entry, struct MenuBuildEntry *menu);
```

Menu row handler that steps through the music tracks and plays the one selected.

Behavior:

- Previous-direction buttons (mask 0x20202) step down and next-direction or confirm buttons (mask 0x4D101) step up through 0 to 22, wrapping and skipping 12 to 14. It stores the choice and requests that music sequence.

Parameters:

- `entry`: Unused.
- `menu`: Menu entry whose owner supplies the pressed buttons.

Returns: 0 always.

### Pak_FormatMusicPreview

```c
s32 Pak_FormatMusicPreview(LayeredText *field);
```

Shows which music track is selected for preview.

Behavior:

- Selection 0 uses a fixed text. Others select the value text and format the number into its last two characters.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_OpenMusicPreviewMenu

```c
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third);
```

Menu action that enters the music preview menu.

Behavior:

- Turns off the periodic sound, saves the requested music sequence, requests the selected preview one, lifts the ducking, sets the voice mix value to 1, marks the preview active, clears the menu control flag and builds the preview menu.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_ToggleOwnerMode

```c
s32 Pak_ToggleOwnerMode(void *entry, struct Holder *holder);
```

Debug menu row that flips the owner between actor states 1 and 2.

Behavior:

- Does nothing without an owner. It swaps state 1 and 2 and leaves any other state alone.

Parameters:

- `entry`: Unused.
- `holder`: Holder of the owning player.

Returns: 0 always.

### Pak_UpdateOwnerModeText

```c
s32 Pak_UpdateOwnerModeText(struct MenuBuildEntry *field, struct Holder *holder);
```

Labels the owner view mode row with the current mode.

Behavior:

- Does nothing without an owner. State 1 selects the person view label, any other state the other label.

Parameters:

- `field`: Label field to update.
- `holder`: Holder of the owning player.

Returns: 0 always.

### Pak_AdjustOwnerNotificationOption

```c
s32 Pak_AdjustOwnerNotificationOption(void *first, void *second);
```

Menu row handler that switches the player view rendering option on or off.

Behavior:

- Steps g_playerViewRenderingEnabled between 0 and 1, wrapping.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: 0 always.

### Pak_UpdateScreenModeAvailability

```c
s32 Pak_UpdateScreenModeAvailability(struct MenuBuildEntry *record);
```

Grays out the screen mode row unless the console has the base 4 MiB of memory, and labels it.

Behavior:

- Sets the entry's unavailable flag 0x800000 when memory is not exactly 4 MiB, otherwise clears it, and stores the label of the current video mode in the entry.

Parameters:

- `record`: Menu entry.

Returns: 0 always.

### Pak_StartScreenModeFade

```c
s32 Pak_StartScreenModeFade(void);
```

Menu action that begins the screen mode change countdown.

Behavior:

- Calls Frontend_StartScreenModeFade, which does nothing when a countdown is already running.

Returns: 0 always.

### Pak_ToggleTextureVariationBypass

```c
s32 Pak_ToggleTextureVariationBypass(void);
```

Debug menu row that turns the texture variation bypass on or off.

Behavior:

- Flips g_textureVariationBypassEnabled between 0 and 1.

Returns: 0 always.

### Pak_UpdateTextureVariationBypassText

```c
s32 Pak_UpdateTextureVariationBypassText(struct MenuBuildEntry *field);
```

Labels the texture variation bypass row with its current setting.

Behavior:

- Selects the enabled or disabled label.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_EnterPlayerOptions

```c
void Pak_EnterPlayerOptions(PlayerOptionsEntry *player);
```

Opens the in-game player options menu and freezes what it covers.

Behavior:

- Sets the menu state to 2, saves the controller setup, clears (when g_gameSettings.local is set) or sets bit 0x800000 in both actor masks, and pauses the looping sound pool.

Parameters:

- `player`: Player options menu entry.

### Pak_RestoreControllerSetup

```c
void Pak_RestoreControllerSetup(void);
```

Closing hook of the player options menu that gives the controllers back their saved modes.

Behavior:

- Calls Control_RestoreControllerSetup, which does nothing unless a setup was saved.

### Pak_RenderMenuEntryCallback

```c
void Pak_RenderMenuEntryCallback(struct MenuStyle *menu, s8 *member);
```

Draw hook that renders a menu's rows.

Behavior:

- Forwards to Menu_DrawMenuEntries.

Parameters:

- `menu`: Menu style.
- `member`: List member that the menu belongs to.

### Volume_AllocateMenuOne_eu

```c
s32 Volume_AllocateMenuOne_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the pause inventory menu list.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Volume_AllocateMenuTwo_eu

```c
s32 Volume_AllocateMenuTwo_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the pause options menu.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Volume_AllocateMenuThree_eu

```c
s32 Volume_AllocateMenuThree_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the bottom row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Volume_AllocateMenuFour_eu

```c
s32 Volume_AllocateMenuFour_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the top row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Volume_AllocateMenuFive_eu

```c
s32 Volume_AllocateMenuFive_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the middle row dialog.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Volume_AllocateMenuSix_eu

```c
s32 Volume_AllocateMenuSix_eu(void *first, void *second, void *third);
```

Menu action of the EU builds that opens the volume settings menu list.

Behavior:

- Builds the menu from its definition with the layout of the current menu and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_ToggleTextChoice

```c
s32 Pak_ToggleTextChoice(void);
```

Debug menu row that turns editing of all model records at once on or off.

Behavior:

- Flips g_modelEditorApplyToAllRecords.

Returns: 0 always.

### Pak_UpdateChoiceText

```c
s32 Pak_UpdateChoiceText(struct MenuBuildEntry *field);
```

Labels the edit-all-records row with its current setting.

Behavior:

- Selects the enabled or disabled label.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_SyncPrimaryByteOption

```c
s32 Pak_SyncPrimaryByteOption(struct Field *field, s32 index);
```

Keeps one ambient light channel and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_playerModelLighting[0].ambient[index]; otherwise the field value is stored there. The byte is mirrored to g_savedPlayerModelLighting[index] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.
- `index`: Color channel index.

Returns: 0 always.

### Pak_SyncAmbientRed

```c
s32 Pak_SyncAmbientRed(struct Field *field);
```

Keeps the ambient light red byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_playerModelLighting[0].ambient[0]; otherwise the field value is stored there. The byte is mirrored to g_savedPlayerModelLighting[0] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_SyncAmbientGreen

```c
s32 Pak_SyncAmbientGreen(struct Field *field);
```

Keeps the ambient light green byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_playerModelLighting[0].ambient[1]; otherwise the field value is stored there. The byte is mirrored to g_savedPlayerModelLighting[1] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_SyncAmbientBlue

```c
s32 Pak_SyncAmbientBlue(struct Field *field);
```

Keeps the ambient light blue byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_playerModelLighting[0].ambient[2]; otherwise the field value is stored there. The byte is mirrored to g_savedPlayerModelLighting[2] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_SyncSecondaryByteOption

```c
s32 Pak_SyncSecondaryByteOption(struct Field *field, s32 index);
```

Keeps one directional light channel and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_secondaryMenuByteOptions[index]; otherwise the field value is stored there. The byte is mirrored to g_savedSecondaryMenuByteOptions[index] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.
- `index`: Color channel index.

Returns: 0 always.

### Pak_SyncDirectionalRed

```c
s32 Pak_SyncDirectionalRed(struct Field *field);
```

Keeps the directional light red byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_secondaryMenuByteOptions[0]; otherwise the field value is stored there. The byte is mirrored to g_savedSecondaryMenuByteOptions[0] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_SyncDirectionalGreen

```c
s32 Pak_SyncDirectionalGreen(struct Field *field);
```

Keeps the directional light green byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_secondaryMenuByteOptions[1]; otherwise the field value is stored there. The byte is mirrored to g_savedSecondaryMenuByteOptions[1] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_SyncDirectionalBlue

```c
s32 Pak_SyncDirectionalBlue(struct Field *field);
```

Keeps the directional light blue byte and its debug menu row in step.

Behavior:

- A field value of -1 loads the byte from g_secondaryMenuByteOptions[2]; otherwise the field value is stored there. The byte is mirrored to g_savedSecondaryMenuByteOptions[2] and the value printed into the last three label characters.

Parameters:

- `field`: Menu field whose value is -1 until first loaded.

Returns: 0 always.

### Pak_UpdateOwnerNotificationOptionText

```c
s32 Pak_UpdateOwnerNotificationOptionText(struct MenuBuildEntry *field);
```

Labels the player view rendering row with its current setting.

Behavior:

- Selects the enabled or disabled label from g_playerViewRenderingEnabled.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_AdjustMenuChoice

```c
s32 Pak_AdjustMenuChoice(void *first, void *second);
```

Menu row handler for the on/off choice held in g_menuBinaryChoice.

Behavior:

- Steps the choice between 0 and 1, wrapping.

Parameters:

- `first`: Unused.
- `second`: Menu state.

Returns: 0 always.

### Pak_UpdateMenuChoiceText

```c
s32 Pak_UpdateMenuChoiceText(struct MenuBuildEntry *field);
```

Labels the binary choice row with its current setting.

Behavior:

- Selects the enabled or disabled label from g_menuBinaryChoice.

Parameters:

- `field`: Label field to update.

Returns: 0 always.

### Pak_OpenMenuChoiceFirstMenu

```c
s32 Pak_OpenMenuChoiceFirstMenu(void *first, void *second, void *third);
```

Menu action that opens the first submenu of the debug choice pair.

Behavior:

- Builds the menu from g_pakAdjustMenuChoiceResourceA and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

### Pak_OpenMenuChoiceSecondMenu

```c
s32 Pak_OpenMenuChoiceSecondMenu(void *first, void *second, void *third);
```

Menu action that opens the second submenu of the debug choice pair.

Behavior:

- Builds the menu from g_pakAdjustMenuChoiceResourceB and adds it to the owner.

Parameters:

- `first`: Unused.
- `second`: Current menu, whose layout parameters the new menu takes.
- `third`: Owner list that receives the new menu.

Returns: 1 always.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [osviscale](../../Include/Common/osviscale.md), [texture_request](../../Include/Common/texture_request.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [built_menu](../../Include/Menu/built_menu.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [pak_preview_views](../../Include/Menu/pak_preview_views.md), [menu_handlesessionoptionpage](../../Include/Ovlgame/menu_handlesessionoptionpage.md), [rangenode](../../Include/Render/rangenode.md), [cteamselect](../Ai/cteamselect.md), [Source/Engine/session](session.md)
- Used By: none
- Related Blobs: none
