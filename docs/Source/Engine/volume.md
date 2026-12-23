<!-- cakeunbake:generated, do not edit by hand -->

[Prev](visdata_decoderegiongrid.md) | [Up](../../Home.md) | [Next](Anim/BitArray.md)

# volume

Source: `Include/Engine/volume.h`, `Source/Engine/volume.c`

## Data

### struct MusicPreviewOwnerView

```c
struct MusicPreviewOwnerView
```

No docblock yet.

## Functions

### Pak_AdjustModelField

```c
s32 Pak_AdjustModelField(OptionEditState *label, OptionEditState *menu, s32 third, s32 wrap, s32 fieldOffset, s32 step, s32 maximum, f32 displayDivisor);
```

No docblock yet.

### Pak_StopMusicAndResetMatch

```c
s32 Pak_StopMusicAndResetMatch(void);
```

No docblock yet.

### Pak_SetRecordTypeFour

```c
void Pak_SetRecordTypeFour(s16 *record);
```

No docblock yet.

### Pak_AdjustDebugRed

```c
void Pak_AdjustDebugRed(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustDebugGreen

```c
void Pak_AdjustDebugGreen(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustDebugBlue

```c
void Pak_AdjustDebugBlue(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustDebugThickness

```c
void Pak_AdjustDebugThickness(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustDebugFarClip

```c
void Pak_AdjustDebugFarClip(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustDebugFieldOfView

```c
void Pak_AdjustDebugFieldOfView(void *first, void *second, void *third);
```

No docblock yet.

### Pak_ResumeMenuAudio

```c
s32 Pak_ResumeMenuAudio(void);
```

No docblock yet.

### Pak_ReturnCallbackSuccess

```c
s32 Pak_ReturnCallbackSuccess(void);
```

No docblock yet.

### Pak_AllocateMenuFirst

```c
s32 Pak_AllocateMenuFirst(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AllocateMenuSecond

```c
s32 Pak_AllocateMenuSecond(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AllocateMenuThird

```c
s32 Pak_AllocateMenuThird(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AllocateMenuFourth

```c
s32 Pak_AllocateMenuFourth(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AllocateMenuFifth

```c
s32 Pak_AllocateMenuFifth(void *first, void *second, void *third);
```

No docblock yet.

### Pak_RestoreAudioAndCloseMenu

```c
s32 Pak_RestoreAudioAndCloseMenu(void *first, void *second, void *third);
```

No docblock yet.

### Pak_AdjustSpeechVolume

```c
s32 Pak_AdjustSpeechVolume(void *first, void *second);
```

No docblock yet.

### Pak_UpdateSpeechVolumeLabel

```c
s32 Pak_UpdateSpeechVolumeLabel(LayeredText *field);
```

No docblock yet.

### Pak_AdjustMusicVolume

```c
s32 Pak_AdjustMusicVolume(void *entry, void *menu);
```

No docblock yet.

### Pak_UpdateMusicVolumeLabel

```c
s32 Pak_UpdateMusicVolumeLabel(LayeredText *field);
```

No docblock yet.

### Pak_AdjustSoundEffectsVolume

```c
s32 Pak_AdjustSoundEffectsVolume(void *first, void *second);
```

No docblock yet.

### Pak_FormatSoundEffectsVolume

```c
s32 Pak_FormatSoundEffectsVolume(struct Field *field);
```

No docblock yet.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 unusedEvent, Shared_PakMenu *pThis);
```

No docblock yet.

### Pak_SelectMusicPreview

```c
s32 Pak_SelectMusicPreview(s32 entry, struct PakControllerRequestView *menu);
```

No docblock yet.

### Pak_FormatMusicPreview

```c
s32 Pak_FormatMusicPreview(LayeredText *field);
```

No docblock yet.

### Pak_OpenMusicPreviewMenu

```c
s32 Pak_OpenMusicPreviewMenu(void *first, void *second, void *third);
```

No docblock yet.

### Pak_ToggleOwnerMode

```c
s32 Pak_ToggleOwnerMode(void *entry, struct Holder *holder);
```

No docblock yet.

### Pak_UpdateOwnerModeText

```c
s32 Pak_UpdateOwnerModeText(struct PakActionLabelView *field, struct Holder *holder);
```

No docblock yet.

### Pak_AdjustOwnerNotificationOption

```c
s32 Pak_AdjustOwnerNotificationOption(void *first, void *second);
```

No docblock yet.

### Pak_UpdateScreenModeAvailability

```c
s32 Pak_UpdateScreenModeAvailability(struct MenuBuildEntry *record);
```

No docblock yet.

### Pak_StartScreenModeFade

```c
s32 Pak_StartScreenModeFade(void);
```

No docblock yet.

### Pak_ToggleTextureVariationBypass

```c
s32 Pak_ToggleTextureVariationBypass(void);
```

No docblock yet.

### Pak_UpdateTextureVariationBypassText

```c
s32 Pak_UpdateTextureVariationBypassText(struct PakActionLabelView *field);
```

No docblock yet.

### Pak_EnterPlayerOptions

```c
void Pak_EnterPlayerOptions(PlayerOptionsEntry *player);
```

No docblock yet.

### Pak_RestoreControllerSetup

```c
void Pak_RestoreControllerSetup(void);
```

No docblock yet.

### Pak_RenderMenuEntryCallback

```c
void Pak_RenderMenuEntryCallback(struct MenuStyle *menu, s8 *member);
```

No docblock yet.

### Volume_AllocateMenuOne_eu

```c
s32 Volume_AllocateMenuOne_eu(void *first, void *second, void *third);
```

No docblock yet.

### Volume_AllocateMenuTwo_eu

```c
s32 Volume_AllocateMenuTwo_eu(void *first, void *second, void *third);
```

No docblock yet.

### Volume_AllocateMenuThree_eu

```c
s32 Volume_AllocateMenuThree_eu(void *first, void *second, void *third);
```

No docblock yet.

### Volume_AllocateMenuFour_eu

```c
s32 Volume_AllocateMenuFour_eu(void *first, void *second, void *third);
```

No docblock yet.

### Volume_AllocateMenuFive_eu

```c
s32 Volume_AllocateMenuFive_eu(void *first, void *second, void *third);
```

No docblock yet.

### Volume_AllocateMenuSix_eu

```c
s32 Volume_AllocateMenuSix_eu(void *first, void *second, void *third);
```

No docblock yet.

### Pak_ToggleTextChoice

```c
s32 Pak_ToggleTextChoice(void);
```

No docblock yet.

### Pak_UpdateChoiceText

```c
s32 Pak_UpdateChoiceText(struct PakActionLabelView *field);
```

No docblock yet.

### Pak_SyncPrimaryByteOption

```c
s32 Pak_SyncPrimaryByteOption(struct Field *field, s32 index);
```

No docblock yet.

### Pak_SyncAmbientRed

```c
s32 Pak_SyncAmbientRed(struct Field *field);
```

No docblock yet.

### Pak_SyncAmbientGreen

```c
s32 Pak_SyncAmbientGreen(struct Field *field);
```

No docblock yet.

### Pak_SyncAmbientBlue

```c
s32 Pak_SyncAmbientBlue(struct Field *field);
```

No docblock yet.

### Pak_SyncSecondaryByteOption

```c
s32 Pak_SyncSecondaryByteOption(struct Field *field, s32 index);
```

No docblock yet.

### Pak_SyncDirectionalRed

```c
s32 Pak_SyncDirectionalRed(struct Field *field);
```

No docblock yet.

### Pak_SyncDirectionalGreen

```c
s32 Pak_SyncDirectionalGreen(struct Field *field);
```

No docblock yet.

### Pak_SyncDirectionalBlue

```c
s32 Pak_SyncDirectionalBlue(struct Field *field);
```

No docblock yet.

### Pak_UpdateOwnerNotificationOptionText

```c
s32 Pak_UpdateOwnerNotificationOptionText(struct PakActionLabelView *field);
```

No docblock yet.

### Pak_AdjustMenuChoice

```c
s32 Pak_AdjustMenuChoice(void *first, void *second);
```

No docblock yet.

### Pak_UpdateMenuChoiceText

```c
s32 Pak_UpdateMenuChoiceText(struct PakActionLabelView *field);
```

No docblock yet.

### Pak_OpenMenuChoiceFirstMenu

```c
s32 Pak_OpenMenuChoiceFirstMenu(void *first, void *second, void *third);
```

No docblock yet.

### Pak_OpenMenuChoiceSecondMenu

```c
s32 Pak_OpenMenuChoiceSecondMenu(void *first, void *second, void *third);
```

No docblock yet.

---

## Related

- Uses: [gameplay_sound_table](../../Include/Common/gameplay_sound_table.md), [pak_enter_player_options](../../Include/Common/pak_enter_player_options.md), [particle_lighting](../../Include/Common/particle_lighting.md), [shared_gameslot](../../Include/Common/shared_gameslot.md), [texture_request](../../Include/Common/texture_request.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [menu_event_handlers](../../Include/Menu/menu_event_handlers.md), [optioneditstate](../../Include/Menu/optioneditstate.md), [pak_preview_views](../../Include/Menu/pak_preview_views.md), [setup_setupnamespinner](../../Include/Multi/setup_setupnamespinner.md), [menu_handlesessionoptionpage](../../Include/Ovlgame/menu_handlesessionoptionpage.md), [rangenode](../../Include/Render/rangenode.md), [cteamselect](../Ai/cteamselect.md), [defs](defs.md), [Source/Engine/session](session.md)
- Used By: [runtime_declarations](../../Include/Common/runtime_declarations.md)
- Related Blobs: none
