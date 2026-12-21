<!-- cakeunbake:generated, do not edit by hand -->

[Prev](MatchReason) | [Up](Home) | [Next](Scenariosetupscreen)

# Pakinterfacescreen

Source: `Include/Ui/Tsmos/Screens/pakinterfacescreen.h`, `Source/Ui/Tsmos/Screens/pakinterfacescreen.c`

## Data

### struct PAKNameChar

```c
struct PAKNameChar
```

No docblock yet.

### struct PAKGlobalPlayer

```c
struct PAKGlobalPlayer
```

No docblock yet.

### struct PAKUserWidget

```c
struct PAKUserWidget
```

No docblock yet.

### struct PAKNoteRow

```c
struct PAKNoteRow
```

No docblock yet.

### struct PAKNameWidget

```c
struct PAKNameWidget
```

No docblock yet.

### struct PAKLabel

```c
struct PAKLabel
```

No docblock yet.

### struct PAKInterfacePlayer

```c
struct PAKInterfacePlayer
```

No docblock yet.

### struct PAKSlotState

```c
struct PAKSlotState
```

No docblock yet.

### struct PAKSaveBlock

```c
struct PAKSaveBlock
```

No docblock yet.

### struct PAKStepWord

```c
struct PAKStepWord
```

No docblock yet.

### struct PAKInterfaceScreen

```c
struct PAKInterfaceScreen
```

No docblock yet.

### struct PAKUpdateInfo

```c
struct PAKUpdateInfo
```

No docblock yet.

### struct PAKListItem

```c
struct PAKListItem
```

No docblock yet.

### struct PAKPlayerSetup

```c
struct PAKPlayerSetup
```

No docblock yet.

### struct EngineApp

```c
struct EngineApp
```

No docblock yet.

### struct PAKListTextItem

```c
struct PAKListTextItem
```

No docblock yet.

### struct PAKDialogMessage

```c
struct PAKDialogMessage
```

No docblock yet.

### struct PAKDialogHandler

```c
struct PAKDialogHandler
```

No docblock yet.

## Functions

### PAKInterface_MoveNameCursorBackward

```c
s32 PAKInterface_MoveNameCursorBackward(s32 element, s32 eventId, s32 playerEntryId, s32 selectionPressed);
```

No docblock yet.

### PAKInterface_HandleNextPanelSelection

```c
s32 PAKInterface_HandleNextPanelSelection(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifth);
```

No docblock yet.

### PAKInterface_HandlePakMenuConfirm

```c
s32 PAKInterface_HandlePakMenuConfirm(s32 element, s32 eventId, s32 packedPlayerEvent, s32 pressState, s32 fifth);
```

No docblock yet.

### PAKInterface_HandlePlayerPanelBack

```c
s32 PAKInterface_HandlePlayerPanelBack(void *element, void *eventId, u16 player);
```

No docblock yet.

### PAKInterface_ActivatePlayerPanelAction

```c
s32 PAKInterface_ActivatePlayerPanelAction(s32 element, s32 eventId, s32 playerEntryId);
```

No docblock yet.

---

## Related

- Uses: [Bound](Bound), [DataOverlaySnRecords](DataOverlaySnRecords), [FrontendFrontend](FrontendFrontend), [MaterialColorAndFogViews](MaterialColorAndFogViews), [MenuItemViews](MenuItemViews), [PakLoad](PakLoad), [PakPreviewSelection](PakPreviewSelection), [PakSaveText](PakSaveText), [Rg](Rg), [Types](Types)
- Used By: [Alsequenceplayer](Alsequenceplayer), [List](List), [MatchSettings](MatchSettings), [PakSaveText](PakSaveText), [PakinterfaceUpdatestartgroup](PakinterfaceUpdatestartgroup), [Playerai](Playerai), [Screens](Screens)
- Related Blobs: none
