<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Linkdata) | [Up](Home) | [Next](Multi)

# Menu

Source: `Include/menu.h`, `Source/menu.c`

## Data

### struct MenuDrawEventArgs

```c
struct MenuDrawEventArgs
```

No docblock yet.

### struct NumericWidgetChildView

```c
struct NumericWidgetChildView
```

No docblock yet.

### struct PakOperationLabelItem

```c
struct PakOperationLabelItem
```

No docblock yet.

### struct GameOptionsScreen

```c
struct GameOptionsScreen
```

No docblock yet.

## Functions

### Menu_SelectPakOperationActionLabel

```c
s32 Menu_SelectPakOperationActionLabel(PakOperationLabelItem *labelItem);
```

No docblock yet.

### Menu_CreateEuJoinOptions

```c
s32 Menu_CreateEuJoinOptions(void *handle);
```

No docblock yet.

### tabRes_menuAnimatetaboptionsmenu

```c
static inline s32 tabRes_menuAnimatetaboptionsmenu(s32 id);
```

No docblock yet.

### Menu_AnimateTabOptionsMenu

```c
s32 Menu_AnimateTabOptionsMenu(void);
```

No docblock yet.

### Menu_ReturnZeroEuropean

```c
int Menu_ReturnZeroEuropean(void);
```

No docblock yet.

### Menu_ReturnZeroGerman

```c
int Menu_ReturnZeroGerman(void);
```

No docblock yet.

### Menu_DrawClippedWidgetSiblings

```c
void Menu_DrawClippedWidgetSiblings(void *widget, sm_dldc args);
```

No docblock yet.

### Menu_DispatchGermanJoinOptionsEvent

```c
s32 Menu_DispatchGermanJoinOptionsEvent(MenuWidget *pThis, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

No docblock yet.

### Menu_CreateEuropeanSettingsPage

```c
s32 Menu_CreateEuropeanSettingsPage(void);
```

No docblock yet.

### Menu_CreateSessionSettingsControls

```c
s32 Menu_CreateSessionSettingsControls(void);
```

No docblock yet.

### Menu_OpenLocalizedGameOptions

```c
s32 Menu_OpenLocalizedGameOptions(void *node);
```

No docblock yet.

### Selection_DestroyUsCharacterSelectionMenu

```c
s32 Selection_DestroyUsCharacterSelectionMenu(void);
```

No docblock yet.

### Selection_ActivateCharacterSelectionMode

```c
s32 Selection_ActivateCharacterSelectionMode(void);
```

No docblock yet.

### Selection_DestroyCharacterSelectionMenu

```c
s32 Selection_DestroyCharacterSelectionMenu(void);
```

No docblock yet.

### Selection_HandleCharacterVariantCycle

```c
int Selection_HandleCharacterVariantCycle(int element, int eventId, unsigned int message, int extra);
```

No docblock yet.

### Selection_ReturnCharacterEventZeroA

```c
s32 Selection_ReturnCharacterEventZeroA(void);
```

No docblock yet.

### Selection_ReturnCharacterEventZeroB

```c
s32 Selection_ReturnCharacterEventZeroB(void);
```

No docblock yet.

### Selection_ReturnCharacterEventZeroC

```c
s32 Selection_ReturnCharacterEventZeroC(void);
```

No docblock yet.

### Selection_ReturnCharacterEventZeroD

```c
s32 Selection_ReturnCharacterEventZeroD(void);
```

No docblock yet.

### Selection_CancelCharacterConfirmation

```c
s32 Selection_CancelCharacterConfirmation(s32 element, s32 eventId, s32 entryId);
```

No docblock yet.

### Selection_ReadSelectionSlot

```c
s32 Selection_ReadSelectionSlot(s32 unusedFirst, s32 unusedSecond, s32 packedPlayer);
```

No docblock yet.

### Selection_DispatchCharacterSelectionEvent

```c
s32 Selection_DispatchCharacterSelectionEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### Menu_FinishTabOptionsTransition

```c
s32 Menu_FinishTabOptionsTransition(void *item, s32 eventId, s32 event);
```

No docblock yet.

### Menu_SwitchToOptionsScreen

```c
void Menu_SwitchToOptionsScreen(void);
```

No docblock yet.

### Menu_CommitOptionsPage

```c
void Menu_CommitOptionsPage(void);
```

No docblock yet.

### Menu_CommitCompactOptionsPage

```c
void Menu_CommitCompactOptionsPage(void);
```

No docblock yet.

### Menu_CommitTabOptionsPage

```c
void Menu_CommitTabOptionsPage(void);
```

No docblock yet.

### Menu_CreateSettingsPage

```c
s32 Menu_CreateSettingsPage(void);
```

No docblock yet.

### Menu_DestroyOptionsPage

```c
s32 Menu_DestroyOptionsPage(void);
```

No docblock yet.

---

## Related

- Uses: [Callback](Callback), [Defs](Defs), [FrontendDrawmodelpreview](FrontendDrawmodelpreview), [GameOptionsLabels](GameOptionsLabels), [GameSession](GameSession), [Menuimage](Menuimage), [PlayerJoinRequests](PlayerJoinRequests), [Scroll](Scroll), [Statepair](Statepair), [Tsmos](Tsmos), [Types](Types), [UiQuagN64Eng](UiQuagN64Eng)
- Used By: [Frontend](Frontend), [MathControllerEvents](MathControllerEvents), [MenuEventWidget](MenuEventWidget), [Slider](Slider), [SmSMngr](SmSMngr), [SmosScreenEvents](SmosScreenEvents), [SmpOverlay](SmpOverlay), [TsmosUpdatefrontend](TsmosUpdatefrontend), [UiSmosMenu](UiSmosMenu)
- Related Blobs: none
