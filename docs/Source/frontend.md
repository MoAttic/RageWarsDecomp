<!-- cakeunbake:generated, do not edit by hand -->

[Prev](extra_options_menu.md) | [Up](../Home.md) | [Next](fx.md)

# frontend

Source: `Source/frontend.c`

## Data

### struct VideoInterval

```c
struct VideoInterval
```

No docblock yet.

### struct VideoHorizontal

```c
struct VideoHorizontal
```

No docblock yet.

### struct VideoViewList

```c
struct VideoViewList
```

No docblock yet.

## Functions

### slotRes

```c
static inline s32 slotRes(s32 id);
```

No docblock yet.

### Frontend_CreateSlotSelectionMenu

```c
s32 Frontend_CreateSlotSelectionMenu(void *menuTree);
```

No docblock yet.

### Frontend_AnimateSlotSelectionMenu

```c
s32 Frontend_AnimateSlotSelectionMenu(s32 element, s32 eventId, s32 animationStep);
```

No docblock yet.

### CScenarioSetup_OpenScenarioSetupScreen

```c
s32 CScenarioSetup_OpenScenarioSetupScreen(void *window);
```

No docblock yet.

### Frontend_DrawSetupResultPanels

```c
s32 Frontend_DrawSetupResultPanels(void *element, void *eventId, s32 event);
```

No docblock yet.

### Stage_StartConfiguredMatch

```c
void Stage_StartConfiguredMatch(void);
```

No docblock yet.

### Stage_PlaceStageOpponents

```c
void Stage_PlaceStageOpponents(void);
```

No docblock yet.

### Frontend_ApplyVideoConfig

```c
static inline void Frontend_ApplyVideoConfig(int a,int b,int c,int d,int e);
```

No docblock yet.

### Frontend_ApplyHudReferenceViewport

```c
static inline void Frontend_ApplyHudReferenceViewport(s32 *videoMode);
```

No docblock yet.

### Frontend_ApplyVideoMode

```c
void Frontend_ApplyVideoMode(void);
```

No docblock yet.

### Frontend_SetVideoViewport

```c
void Frontend_SetVideoViewport(s32 width, s32 height, s32 x, s32 y, s32 borderX, s32 borderY);
```

No docblock yet.

### Frontend_AdvanceVideoMode

```c
void Frontend_AdvanceVideoMode(void);
```

No docblock yet.

### Frontend_ApplyScreenModeValue

```c
void Frontend_ApplyScreenModeValue(s32 value);
```

No docblock yet.

### Frontend_StartScreenModeFade

```c
void Frontend_StartScreenModeFade(void);
```

No docblock yet.

### Frontend_UpdateScreenMode

```c
void Frontend_UpdateScreenMode(void);
```

No docblock yet.

### Frontend_GetScreenModePalette

```c
int *Frontend_GetScreenModePalette(void);
```

No docblock yet.

### Frontend_RequestScreenMode

```c
void Frontend_RequestScreenMode(s32 value);
```

No docblock yet.

### Frontend_GetScreenMode

```c
s32 Frontend_GetScreenMode(void);
```

No docblock yet.

### Frontend_SetVideoModeAndViewports

```c
void Frontend_SetVideoModeAndViewports(unsigned width, int viewportHeight, int offsetX, int offsetY, int borderX, int borderY);
```

No docblock yet.

### Frontend_HandleSliderMessage

```c
s32 Frontend_HandleSliderMessage(Slider *slider, s32 msg, s32 valueOrUpperBound, s32 notifyOrLowerBound);
```

No docblock yet.

### Frontend_ReturnWithoutAction

```c
void Frontend_ReturnWithoutAction(void);
```

Perform no work.

### Frontend_UpdateSliderGeometry

```c
void Frontend_UpdateSliderGeometry(Slider *slider);
```

No docblock yet.

### Key_FindKeyIndex

```c
s32 Key_FindKeyIndex(s32 key);
```

No docblock yet.

### Key_FindCharacterPreviewRow

```c
s32 Key_FindCharacterPreviewRow(s32 key);
```

No docblock yet.

### Key_GetCharacterPreviewModel

```c
s32 Key_GetCharacterPreviewModel(s32 key);
```

No docblock yet.

### Frontend_DispatchPakProfileEventUs

```c
s32 Frontend_DispatchPakProfileEventUs(ActorDefinitionHeader *actor, s32 event, s32 eventPayload, s32 eventValue, s32 eventExtra);
```

No docblock yet.

---

## Related

- Uses: [Include/Achieve/achieve](../Include/Achieve/achieve.md), [level_goal](../Include/Common/level_goal.md), [stagepreset](../Include/Common/stagepreset.md), [Include/Frontend/frontend](../Include/Frontend/frontend.md), [Include/Menu/menu](../Include/Menu/menu.md), [material_color_and_fog_views](../Include/Render/material_color_and_fog_views.md), [rangenode](../Include/Render/rangenode.md), [scenariosetupscreen](Ui/Tsmos/Screens/scenariosetupscreen.md), [TSMOS](Ui/Tsmos/TSMOS.md)
- Used By: none
- Related Blobs: none
