<!-- cakeunbake:generated, do not edit by hand -->

[Prev](optiontransition.md) | [Up](../../Home.md) | [Next](paktext.md)

# pak

Source: `Source/Menu/pak.c`

## Data

### struct PakModelDefinition

```c
struct PakModelDefinition
```

No docblock yet.

### struct PakModelEntry

```c
struct PakModelEntry
```

No docblock yet.

### struct PakModelContext

```c
struct PakModelContext
```

No docblock yet.

### struct PakMenuCursor

```c
struct PakMenuCursor
```

No docblock yet.

## Functions

### textBoundsFont_menuMeasuremenutext

```c
static __inline__ TextBoundsFont *textBoundsFont_menuMeasuremenutext(TextBoundsText *text);
```

No docblock yet.

### Menu_MeasureMenuText

```c
void Menu_MeasureMenuText(TextBoundsText *text, CItemInfo *metrics);
```

No docblock yet.

### Menu_DrawStyledMenuText

```c
void Menu_DrawStyledMenuText(MenuBuildEntry *option, StyledMenuTextEntryView *entry, s32 unusedDirection, StyledMenuTextPanel *menu, void *text, s32 forceTileMode);
```

No docblock yet.

### Menu_DrawMenuOptionSprite

```c
void Menu_DrawMenuOptionSprite(MenuOption *option, MenuOptionBox *box, s32 dir, MenuOptionFade *fadeState);
```

No docblock yet.

### Menu_DrawLayeredMenuText

```c
void Menu_DrawLayeredMenuText(LayeredText *source, MenuOptionBox *position, MenuOptionBox *bounds, int flags);
```

No docblock yet.

### pakLoadModel_menuDrawmenumodel

```c
static inline PreviewWidget *pakLoadModel_menuDrawmenumodel(PakModelEntry *entry, s32 id, s32 variant);
```

No docblock yet.

### Menu_DrawMenuModel

```c
void Menu_DrawMenuModel(PakModelEntry *entry, PakMenuCursor *cursor, void *bounds, PakModelContext *context);
```

No docblock yet.

### menuItemExtraSize_menuDrawmenumodel

```c
static inline s32 menuItemExtraSize_menuDrawmenumodel(MenuBuildItem *definition);
```

No docblock yet.

### initializeMenuEntry_menuDrawmenumodel

```c
static inline void initializeMenuEntry_menuDrawmenumodel(MenuBuildEntry *entry, MenuBuildItem *definition, s32 index, MenuBuildState *menu, u8 **extra);
```

No docblock yet.

### Menu_InitializeMenu

```c
void Menu_InitializeMenu(MenuBuildState *menu, void **allocation, MenuBuildDefinition *definition, s32 value18, s32 value1C, PakMenuInputStateView *input, s32 value24, MessageList *owner);
```

No docblock yet.

### Menu_MoveMenuCursor

```c
void Menu_MoveMenuCursor(MenuBuildState *menu, u8 dir);
```

No docblock yet.

### Menu_UpdateMenuEntries

```c
s32 Menu_UpdateMenuEntries(MenuBuildState *menu, void *context);
```

No docblock yet.

### Menu_DrawMenuEntries

```c
void Menu_DrawMenuEntries(struct MenuStyle *menu, s8 *member);
```

No docblock yet.

### textBoundsFont_pakMenuEntries

```c
static __inline__ TextBoundsFont *textBoundsFont_pakMenuEntries(TextBoundsText *text);
```

No docblock yet.

### Menu_DrawMenuPanel

```c
void Menu_DrawMenuPanel(StyledMenuTextPanel *menu, TextBoundsText *text, s32 relative);
```

No docblock yet.

### Menu_CreateMenuFromParameters

```c
void *Menu_CreateMenuFromParameters(struct MessageList *owner, struct MenuCreationParameters *params);
```

No docblock yet.

### Menu_CountLineChars

```c
int Menu_CountLineChars(LayeredText *item);
```

No docblock yet.

### Menu_DrawMenuItemLabel

```c
void Menu_DrawMenuItemLabel(struct Field *object, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Menu_DrawLocalizedMenuItemText

```c
void Menu_DrawLocalizedMenuItemText(struct Field *object, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Menu_DrawMenuCharacter

```c
void Menu_DrawMenuCharacter(struct ObjectPakDrawMenuCharacter *object, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Menu_DrawDynamicMenuText

```c
void Menu_DrawDynamicMenuText(LayeredText *object, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Menu_SelectPreviewModel

```c
PreviewWidget *Menu_SelectPreviewModel(MenuPreviewSelectionView *widget,int selection,int kind);
```

No docblock yet.

### Menu_GetObjectDetailData

```c
char *Menu_GetObjectDetailData(struct MenuBuildEntry *object);
```

No docblock yet.

### Menu_GetGlyphAdvance

```c
f32 Menu_GetGlyphAdvance(s32 ch, u8 nextCh, f32 scale, f32 specialAdvance);
```

No docblock yet.

### Menu_MeasureLine

```c
f32 Menu_MeasureLine(u8 *p, f32 sx, f32 sy);
```

No docblock yet.

### Menu_TryCreateMenu

```c
s32 Menu_TryCreateMenu(void *first, void *second, void *third);
```

No docblock yet.

### Menu_ReturnZeroTemplateHook

```c
s32 Menu_ReturnZeroTemplateHook(void);
```

No docblock yet.

### Menu_GetInnerMenuLock

```c
s32 Menu_GetInnerMenuLock(struct Outer *outer);
```

No docblock yet.

### Menu_AdjustValue

```c
s32 Menu_AdjustValue(MenuValueStepView *menu,s32 value,s32 step,s32 minimum,s32 maximum,s32 wrap);
```

No docblock yet.

### Menu_StepValue

```c
s32 Menu_StepValue(MenuValueStepView *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap);
```

No docblock yet.

### Menu_InitMenuMessageList

```c
void Menu_InitMenuMessageList(void *object);
```

No docblock yet.

### Menu_OpenDialog

```c
MenuBuildState *Menu_OpenDialog(void *parent, MenuBuildDefinition *list, s32 player, s32 controller, s32 d);
```

No docblock yet.

### Menu_CreateMenuFromTemplate

```c
MenuBuildState *Menu_CreateMenuFromTemplate(struct MessageList *owner, struct MenuTemplateParameters *params, MenuBuildDefinition *list);
```

No docblock yet.

### Menu_AllocateMenu

```c
MenuBuildState *Menu_AllocateMenu(struct MessageList *owner, struct ParamsPakAllocateMenu *params, MenuBuildDefinition *list);
```

No docblock yet.

### Menu_UpdateDialogList

```c
void Menu_UpdateDialogList(MessageList *list);
```

No docblock yet.

### Menu_DispatchMenuListCallback

```c
void Menu_DispatchMenuListCallback(struct MenuCallbackListOwner *owner);
```

No docblock yet.

### Menu_CountLiveNodes

```c
int Menu_CountLiveNodes(struct CMenu_t **head);
```

No docblock yet.

### Menu_GetListContext

```c
void *Menu_GetListContext(void *member);
```

No docblock yet.

### Menu_ClearMenuItemList

```c
void Menu_ClearMenuItemList(struct ListPakClearMenuItemList *list);
```

No docblock yet.

### Menu_MeasureMenuItemText

```c
void Menu_MeasureMenuItemText(struct MenuItemTargetView *object, f32 scale);
```

No docblock yet.

### Menu_StopMenuPulse

```c
void Menu_StopMenuPulse(MenuBuildState *object);
```

No docblock yet.

### Menu_StartMenuPulse

```c
void Menu_StartMenuPulse(MenuBuildState *object);
```

No docblock yet.

### Menu_StepSpriteFrame

```c
void Menu_StepSpriteFrame(MenuBuildState *object);
```

No docblock yet.

### Menu_GetMirroredMenuFrame

```c
s32 Menu_GetMirroredMenuFrame(MenuBuildState *object);
```

No docblock yet.

### Menu_DrawAnimatedMenuSprite

```c
void Menu_DrawAnimatedMenuSprite(MenuBuildState *e);
```

No docblock yet.

### Menu_GetMenuItemExtraSize

```c
s32 Menu_GetMenuItemExtraSize(s16 *record);
```

No docblock yet.

### Menu_EnableMenuItemExtra

```c
void Menu_EnableMenuItemExtra(s16 *record, struct MenuItemVisibilityFlagView *object);
```

No docblock yet.

### Menu_InitMenuItemFromDescriptor

```c
void Menu_InitMenuItemFromDescriptor(CMenuItem *w, WidgetDescriptor *d, char **arena, int id, int arg);
```

No docblock yet.

### Menu_GetWidgetStyle

```c
void *Menu_GetWidgetStyle(MenuItemFlagsView *widget, s32 unused);
```

No docblock yet.

---

## Related

- Uses: [player_updatefragtagselection_data_player_updatefragtagselection_data](../../Include/Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.md), [game_session](../../Include/Common/game_session.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../Include/Menu/bound.md), [Include/Menu/menu](../../Include/Menu/menu.md), [menu_box](../../Include/Menu/menu_box.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [types](../../Include/types.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md), [defs](../Engine/defs.md)
- Used By: none
- Related Blobs: none
