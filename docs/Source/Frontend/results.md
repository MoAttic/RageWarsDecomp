<!-- cakeunbake:generated, do not edit by hand -->

[Prev](resident.md) | [Up](../../Home.md) | [Next](stats.md)

# results

Source: `Source/Frontend/results.c`

## Data

### struct GameOptions

```c
struct GameOptions
```

No docblock yet.

### struct PreviewRecord

```c
struct PreviewRecord
```

No docblock yet.

## Functions

### Results_AnimateResultsOptionsScreen

```c
s32 Results_AnimateResultsOptionsScreen(void *element, void *eventId, s32 delta);
```

No docblock yet.

### Results_RenderResultsOptionsPreview

```c
s32 Results_RenderResultsOptionsPreview(void *element, void *eventId, s32 event);
```

No docblock yet.

### Results_LoadTrialCompletionFlags

```c
void Results_LoadTrialCompletionFlags(void);
```

No docblock yet.

### Results_FindUnlockPath

```c
s32 Results_FindUnlockPath(u8 *remaining, s32 *path);
```

No docblock yet.

### Results_SetTrialWeaponRow

```c
void Results_SetTrialWeaponRow(u32 row, s32 weaponId, s32 amount);
```

No docblock yet.

### Results_GetWeaponIconValue

```c
int Results_GetWeaponIconValue(int id);
```

No docblock yet.

### CTrialCatalogue_ShowTrialOptionChildren

```c
void CTrialCatalogue_ShowTrialOptionChildren(void);
```

No docblock yet.

### CTrialCatalogue_CloseTrialOptionsScreen

```c
s32 CTrialCatalogue_CloseTrialOptionsScreen(void);
```

No docblock yet.

### CTrialCatalogue_HandleTrialOptionRelease

```c
s32 CTrialCatalogue_HandleTrialOptionRelease(void *first, void *second, u32 event, s32 value);
```

No docblock yet.

### CTrialCatalogue_SelectNeighborAbove

```c
s32 CTrialCatalogue_SelectNeighborAbove(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

No docblock yet.

### CTrialCatalogue_SelectNeighborBelow

```c
s32 CTrialCatalogue_SelectNeighborBelow(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

No docblock yet.

### CTrialCatalogue_SelectNeighborLeft

```c
s32 CTrialCatalogue_SelectNeighborLeft(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

No docblock yet.

### CTrialCatalogue_SelectNeighborRight

```c
s32 CTrialCatalogue_SelectNeighborRight(void *parent, s32 eventId, s32 eventPayload, s32 event);
```

No docblock yet.

### CTrialCatalogue_ExitTrialCatalogue

```c
s32 CTrialCatalogue_ExitTrialCatalogue(void);
```

No docblock yet.

### CTrialCatalogue_ConfirmTrialStage

```c
s32 CTrialCatalogue_ConfirmTrialStage(void);
```

No docblock yet.

### CTrialCatalogue_DispatchCatalogueEvent

```c
s32 CTrialCatalogue_DispatchCatalogueEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

No docblock yet.

### CTrialCatalogue_DispatchOptionsEvent

```c
s32 CTrialCatalogue_DispatchOptionsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

No docblock yet.

### resultsRes

```c
static inline s32 resultsRes(s32 id);
```

No docblock yet.

### Results_CreateResultsOptionsScreen

```c
s32 Results_CreateResultsOptionsScreen(MenuWidget *rootWidget);
```

No docblock yet.

### Results_ShowResultsPlayerModels

```c
s32 Results_ShowResultsPlayerModels(void);
```

No docblock yet.

### Results_HideTrialCatalogueWidgets

```c
void Results_HideTrialCatalogueWidgets(void);
```

No docblock yet.

### Results_FindTrialCatalogueStageIndex

```c
static inline s32 Results_FindTrialCatalogueStageIndex(s32 resourceKey);
```

No docblock yet.

### Results_RefreshTrialCatalogueWidgets

```c
void Results_RefreshTrialCatalogueWidgets(void);
```

No docblock yet.

### Results_RefreshTrialCharacterPreview

```c
void Results_RefreshTrialCharacterPreview(void);
```

No docblock yet.

### Results_UpdateResultsHeading

```c
void Results_UpdateResultsHeading(void);
```

No docblock yet.

### Results_MarkLinkedTrialsAvailable

```c
void Results_MarkLinkedTrialsAvailable(void *trialBits);
```

No docblock yet.

### Results_SelectSuggestedTrial

```c
void Results_SelectSuggestedTrial(void);
```

No docblock yet.

### Results_RefreshTrialSelectionLabel

```c
void Results_RefreshTrialSelectionLabel(void);
```

No docblock yet.

### Results_FindTrialValueIndex

```c
s32 Results_FindTrialValueIndex(s32 id);
```

No docblock yet.

### Results_IsUnlockLinked

```c
s32 Results_IsUnlockLinked(s32 a, s32 b);
```

No docblock yet.

### Results_ShowTrialPreviewBanner

```c
void Results_ShowTrialPreviewBanner(void);
```

No docblock yet.

### Results_FillTwoPlayerWeaponRows

```c
void Results_FillTwoPlayerWeaponRows(void);
```

No docblock yet.

### Results_FillProfileWeaponRows

```c
void Results_FillProfileWeaponRows(void);
```

No docblock yet.

### Results_FillSelectedPlayerWeaponRows

```c
void Results_FillSelectedPlayerWeaponRows(void);
```

No docblock yet.

### Results_FillTrialPresetWeaponRows

```c
void Results_FillTrialPresetWeaponRows(s32 key);
```

No docblock yet.

### Frontend_ActivateResultsAction

```c
s32 Frontend_ActivateResultsAction(void);
```

No docblock yet.

### Frontend_ConsumeResultsEvent

```c
s32 Frontend_ConsumeResultsEvent(void);
```

No docblock yet.

### Frontend_ScrollResultsBackward

```c
s32 Frontend_ScrollResultsBackward(void *first, void *second, void *third, s32 fourth);
```

No docblock yet.

### Frontend_ScrollResultsForward

```c
s32 Frontend_ScrollResultsForward(void *first, void *second, void *third, s32 fourth);
```

No docblock yet.

### Frontend_DispatchResultsEvent

```c
s32 Frontend_DispatchResultsEvent(void *eventObject, s32 eventId, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../../Include/Achieve/achieve.md), [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [archivedata](../../Include/Frontend/archivedata.md), [Include/Menu/menu](../../Include/Menu/menu.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [material_color_and_fog_views](../../Include/Render/material_color_and_fog_views.md), [rangenode](../../Include/Render/rangenode.md), [types](../../Include/types.md), [menuimage](menuimage.md)
- Used By: none
- Related Blobs: none
