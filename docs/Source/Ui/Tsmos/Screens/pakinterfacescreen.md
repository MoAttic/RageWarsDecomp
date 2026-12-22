<!-- cakeunbake:generated, do not edit by hand -->

[Prev](match_reason.md) | [Up](../../../../Home.md) | [Next](scenariosetupscreen.md)

# pakinterfacescreen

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

- Uses: [pak_preview_selection](../../../../Include/Common/pak_preview_selection.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [rg](../../../../Include/Common/rg.md), [archivedata](../../../../Include/Frontend/archivedata.md), [Include/Frontend/frontend](../../../../Include/Frontend/frontend.md), [bound](../../../../Include/Menu/bound.md), [Include/Menu/menu](../../../../Include/Menu/menu.md), [menu_item_views](../../../../Include/Menu/menu_item_views.md), [pak_load](../../../../Include/Menu/pak_load.md), [material_color_and_fog_views](../../../../Include/Render/material_color_and_fog_views.md), [rangenode](../../../../Include/Render/rangenode.md), [data_overlay_sn_records](../../../../Include/data_overlay_sn_records.md), [types](../../../../Include/types.md)
- Used By: [alsequenceplayer](../../../../Include/Common/alsequenceplayer.md), [match_settings](../../../../Include/Common/match_settings.md), [pak_save_text](../../../../Include/Common/pak_save_text.md), [weapon_switch_actions](../../../../Include/Weapons/weapon_switch_actions.md), [playerai](../../../Ai/playerai.md), [list](../../../Engine/Cache/list.md), [pakinterface_updatestartgroup](../pakinterface_updatestartgroup.md), [screens](../screens.md)
- Related Blobs: none
