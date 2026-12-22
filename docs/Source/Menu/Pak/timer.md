<!-- cakeunbake:generated, do not edit by hand -->

[Prev](status.md) | [Up](../../../Home.md) | [Next](../../Multi/initial.md)

# timer

Source: `Source/Menu/Pak/timer.c`

## Data

None.

## Functions

### pakShow_timerCancelpendingoperation

```c
static __inline__ void pakShow_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu);
```

No docblock yet.

### pakPrompt_timerCancelpendingoperation

```c
static __inline__ void *pakPrompt_timerCancelpendingoperation(s32 *channel);
```

No docblock yet.

### menuPrompt_timerCancelpendingoperation

```c
static __inline__ void *menuPrompt_timerCancelpendingoperation(MenuPakBeginProfileLoad *menu);
```

No docblock yet.

### Timer_CancelPendingOperation

```c
s32 Timer_CancelPendingOperation(void *menuOwner, MenuPakBeginProfileLoad *menu);
```

No docblock yet.

### Timer_SelectAvailableChannel

```c
void Timer_SelectAvailableChannel(void);
```

No docblock yet.

### Timer_HasSelectedChannel

```c
s32 Timer_HasSelectedChannel(void);
```

No docblock yet.

### Timer_ClearTimerFlag

```c
void Timer_ClearTimerFlag(void);
```

No docblock yet.

### Frontend_SelectPakActionLabel

```c
s32 Frontend_SelectPakActionLabel(struct PakActionLabelView *field);
```

No docblock yet.

### Timer_MatchesGameIdentity

```c
s32 Timer_MatchesGameIdentity(char *code, char *name);
```

No docblock yet.

### Timer_GetSaveBlockByteCount

```c
char *Timer_GetSaveBlockByteCount(s32 block);
```

No docblock yet.

### Timer_SetSaveTrailerValue

```c
void Timer_SetSaveTrailerValue(s32 offset, s32 value);
```

No docblock yet.

### Timer_GetSaveTrailerValue

```c
s32 Timer_GetSaveTrailerValue(s32 *block);
```

No docblock yet.

### Timer_AllocateSaveBlock

```c
void Timer_AllocateSaveBlock(void ***handle, void **data, s32 units);
```

No docblock yet.

### Timer_ReleaseSaveBlocks

```c
void Timer_ReleaseSaveBlocks(void);
```

No docblock yet.

### Timer_CapturePlayerProfile

```c
void Timer_CapturePlayerProfile(struct PlayerSavedProfileOwner *owner);
```

No docblock yet.

### Pak_ApplyStagedPlayerProfile

```c
void Pak_ApplyStagedPlayerProfile(struct PlayerSavedProfileOwner *owner);
```

No docblock yet.

### Pak_RestoreSavedSession

```c
void Pak_RestoreSavedSession(Player *player);
```

No docblock yet.

### Pak_GetMenuChannel

```c
s32 Pak_GetMenuChannel(struct Shared_PakMenu *record);
```

No docblock yet.

### Pak_GetMenuChannel_timerCheckmenupakchange

```c
static inline s32 Pak_GetMenuChannel_timerCheckmenupakchange(struct Shared_PakMenu *record);
```

No docblock yet.

### Timer_CheckMenuPakChange

```c
s32 Timer_CheckMenuPakChange(struct Shared_PakMenu *record);
```

No docblock yet.

### Pak_GetMenuChannel_timerGetprompttext

```c
static inline s32 Pak_GetMenuChannel_timerGetprompttext(struct Shared_PakMenu *record);
```

No docblock yet.

### Timer_CheckChangedMenuChannel

```c
s32 Timer_CheckChangedMenuChannel(struct Shared_PakMenu *record);
```

No docblock yet.

### Timer_LatchControllerRequest

```c
s32 Timer_LatchControllerRequest(struct PakControllerRequestView *record);
```

No docblock yet.

### Timer_UpdateManagerStatus

```c
s32 Timer_UpdateManagerStatus(void *menu);
```

No docblock yet.

### Timer_GetChannelAndResult

```c
s32 Timer_GetChannelAndResult(struct PakChannelResultView *record, s32 *out);
```

No docblock yet.

### Timer_ProbeMenuChannel

```c
void Timer_ProbeMenuChannel(struct Shared_PakMenu *record);
```

No docblock yet.

### Timer_ReturnToWorldMenu

```c
void Timer_ReturnToWorldMenu(void *owner, void *object);
```

No docblock yet.

### Timer_FindNoteByGameName

```c
s32 Timer_FindNoteByGameName(void *callerContext, void *rightString, s32 index, s32 *noteIndexOut);
```

No docblock yet.

### Timer_GetPromptByKind

```c
char *Timer_GetPromptByKind(int promptOwner, int kind);
```

No docblock yet.

### Pak_GetPromptChannel_timerGetprompttext

```c
static inline void Pak_GetPromptChannel_timerGetprompttext(struct Shared_PakMenu *menu, s32 *channel);
```

No docblock yet.

### Pak_GetChannelPrompt_timerGetprompttext

```c
static inline char *Pak_GetChannelPrompt_timerGetprompttext(s32 channel);
```

No docblock yet.

### Timer_GetPromptText

```c
char *Timer_GetPromptText(struct Shared_PakMenu *menu);
```

No docblock yet.

### Timer_FindNextAvailableChannel

```c
s32 Timer_FindNextAvailableChannel(s32 currentChannel);
```

No docblock yet.

### Timer_UpdateManagerChannelLabel

```c
s32 Timer_UpdateManagerChannelLabel(struct Field *field);
```

No docblock yet.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(struct Field *field, Shared_PakMenu *pThis);
```

No docblock yet.

### Timer_UpdateOwnerChannelLabel

```c
s32 Timer_UpdateOwnerChannelLabel(LayeredText *field, struct Shared_PakMenu *holder);
```

No docblock yet.

### Timer_UpdateOperationChoiceLabel

```c
s32 Timer_UpdateOperationChoiceLabel(struct Field *field, s16 *optionPtr);
```

No docblock yet.

### Timer_SetManagerHeading

```c
s32 Timer_SetManagerHeading(struct MenuBuildEntry *record);
```

No docblock yet.

### Timer_EnableAlternatePrompt

```c
void Timer_EnableAlternatePrompt(void);
```

No docblock yet.

### Timer_DisableAlternatePrompt

```c
void Timer_DisableAlternatePrompt(void);
```

No docblock yet.

### Timer_UpdateAlternatePromptLabel

```c
s32 Timer_UpdateAlternatePromptLabel(struct PakActionLabelView *field);
```

No docblock yet.

### Timer_UpdatePreviewDepthLabel

```c
int Timer_UpdatePreviewDepthLabel(MenuBuildEntry *out);
```

No docblock yet.

### Timer_FormatPreviewPageCount

```c
s32 Timer_FormatPreviewPageCount(struct Field *field);
```

No docblock yet.

### Timer_FormatPreviewValue

```c
s32 Timer_FormatPreviewValue(struct Field *field);
```

No docblock yet.

### Timer_DispatchPreviewHandle

```c
s32 Timer_DispatchPreviewHandle(void);
```

No docblock yet.

### Timer_FormatPreviewDottedTriple

```c
s32 Timer_FormatPreviewDottedTriple(struct Field *field);
```

No docblock yet.

### Timer_UpdateAlternateActionLabel

```c
s32 Timer_UpdateAlternateActionLabel(struct PakActionLabelView *field);
```

No docblock yet.

### Timer_OpenSelectedPrompt

```c
s32 Timer_OpenSelectedPrompt(void *owner, struct PakSelectedPromptView *record);
```

No docblock yet.

### Timer_EnableProfilePreview

```c
void Timer_EnableProfilePreview(void);
```

No docblock yet.

### Timer_ClearProfilePreview

```c
void Timer_ClearProfilePreview(void);
```

No docblock yet.

### Timer_DisablePreviewSelection

```c
void Timer_DisablePreviewSelection(struct PakPreviewSelectionView *record);
```

No docblock yet.

### Timer_UpdatePreviewKindLabel

```c
s32 Timer_UpdatePreviewKindLabel(struct PakActionLabelView *field);
```

No docblock yet.

---

## Related

- Uses: [game_session](../../../Include/Common/game_session.md), [pak_save_text](../../../Include/Common/pak_save_text.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [snapshot_payload](../../../Include/Menu/Pak/snapshot_payload.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [menu_event_handlers](../../../Include/Menu/menu_event_handlers.md), [pak_load](../../../Include/Menu/pak_load.md), [pak_profile_prompt_views](../../../Include/Menu/pak_profile_prompt_views.md), [cteamselect](../../Ai/cteamselect.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
