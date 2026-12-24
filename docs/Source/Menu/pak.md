<!-- cakeunbake:generated, do not edit by hand -->

[Prev](optiontransition.md) | [Up](../../Home.md) | [Next](paktext.md)

# pak

Source: `Source/Menu/pak.c`

## Data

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

Finds the font that a text's style bits select in the current language.

Parameters:

- `text`: Text with its flags.

Returns: The font. Text without a known style uses the first one.

### Menu_MeasureMenuText

```c
void Menu_MeasureMenuText(TextBoundsText *text, CItemInfo *metrics);
```

Measures the size of a menu text.

Behavior:

- Sizes the text from its glyph advances and line breaks, and writes the width and height to the metrics.

Parameters:

- `text`: text whose lines are measured.
- `metrics`: receives the measured size.

### Menu_DrawStyledMenuText

```c
void Menu_DrawStyledMenuText(MenuBuildEntry *option, MenuBuildEntry *entry, s32 unusedDirection, StyledMenuTextPanel *menu, void *text, s32 forceTileMode);
```

Draws one line of styled menu text.

Behavior:

- Draws the text with its shadow in the colors of the entry, scaled by the panel fade.

Parameters:

- `option`: menu entry that sets color and position.
- `entry`: text entry that holds the style.
- `unusedDirection`: direction, not used.
- `menu`: panel that holds the fade and alpha.
- `text`: text pointer to draw.
- `forceTileMode`: nonzero to draw the text in tile mode.

### Menu_DrawMenuOptionSprite

```c
void Menu_DrawMenuOptionSprite(MenuOption *option, MenuOptionBox *box, s32 dir, MenuOptionFade *fadeState);
```

Draws the sprite of a menu option.

Behavior:

- Draws the option sprite inside its box with an alpha that follows the fade.

Parameters:

- `option`: option to draw.
- `box`: box that places the sprite.
- `dir`: draw direction.
- `fadeState`: fade state that scales the alpha.

### Menu_DrawLayeredMenuText

```c
void Menu_DrawLayeredMenuText(LayeredText *source, MenuOptionBox *position, MenuOptionBox *bounds, int flags);
```

Draws menu text in three stacked layers.

Behavior:

- Draws a shadow layer, a mid layer and a top layer of the text, each with its own metrics.

Parameters:

- `source`: layered text to draw.
- `position`: position box.
- `bounds`: bounds that the text is centered in.
- `flags`: draw flags.

### pakLoadModel_menuDrawmenumodel

```c
static inline PreviewWidget *pakLoadModel_menuDrawmenumodel(MenuBuildEntry *entry, s32 id, s32 variant);
```

Loads the model of a menu entry into the entry's preview state.

Behavior:

- Marks the preview inactive when the definition is missing. Otherwise it copies the definition, centers it and keeps its size.

Parameters:

- `entry`: model entry.
- `id`: actor definition id.
- `variant`: variant of the definition.

Returns: the preview model, or zero when the world has no such definition.

### Menu_DrawMenuModel

```c
void Menu_DrawMenuModel(MenuBuildEntry *entry, PakMenuCursor *cursor, void *bounds, MenuBuildState *context);
```

Draws a 3D model inside a menu entry.

Behavior:

- Places the previewed model at the entry position and draws it lit like the rest of the menu.

Parameters:

- `entry`: model entry.
- `cursor`: cursor that places the model.
- `bounds`: bounds of the entry.
- `context`: draw context.

### menuItemExtraSize_menuDrawmenumodel

```c
static inline s32 menuItemExtraSize_menuDrawmenumodel(MenuBuildItem *definition);
```

Finds the private block size of an item. This is the inline copy of Menu_GetMenuItemExtraSize.

Parameters:

- `definition`: Item to build.

Returns: 1152 bytes for type 3, otherwise 0.

### initializeMenuEntry_menuDrawmenumodel

```c
static inline void initializeMenuEntry_menuDrawmenumodel(MenuBuildEntry *entry, MenuBuildItem *definition, s32 index, MenuBuildState *menu, u8 **extra);
```

Fills one entry from its item and hands it the next private block (inline copy of Menu_InitMenuItemFromDescriptor).

Behavior:

- Copies the position, colour, resource and flags of the definition and gives type 3 items a private block with its flag set.

Parameters:

- `entry`: entry to fill.
- `definition`: item definition the entry copies.
- `index`: position of the entry in its menu.
- `menu`: menu that owns the entry.
- `extra`: cursor over the private blocks, advanced past the block the entry takes.

### Menu_InitializeMenu

```c
void Menu_InitializeMenu(MenuBuildState *menu, void **allocation, MenuBuildDefinition *definition, s32 openMode, s32 player, struct ControllerProfile *input, s32 extraArgument, MessageList *owner);
```

Builds a menu from its definition.

Behavior:

- Copies the position and kind, sets up one entry per definition row and selects the first usable entry.

Parameters:

- `menu`: menu state to fill.
- `allocation`: memory block that holds the entries.
- `definition`: menu definition.
- `openMode`: open mode stored on the menu.
- `player`: player the menu belongs to.
- `input`: controller state whose button words are cleared.
- `extraArgument`: extra argument stored on the menu.
- `owner`: list that owns the menu and supplies its context.

### Menu_MoveMenuCursor

```c
void Menu_MoveMenuCursor(MenuBuildState *menu, u8 dir);
```

Moves the menu cursor in a direction.

Behavior:

- Follows the links of the current entry and skips entries that cannot be selected.

Parameters:

- `menu`: menu state.
- `dir`: direction code.

### Menu_UpdateMenuEntries

```c
s32 Menu_UpdateMenuEntries(MenuBuildState *menu, void *context);
```

Updates every entry of a menu for one frame.

Behavior:

- Reads the controller, moves the cursor, runs the handler of the confirmed entry and refreshes the entry values.

Parameters:

- `menu`: menu state.
- `context`: update context.

Returns: nonzero when the menu asks to close.

### Menu_DrawMenuEntries

```c
void Menu_DrawMenuEntries(struct MenuStyle *menu, s8 *member);
```

Draws all entries of a menu.

Behavior:

- Centers the entries in the menu bounds and draws each visible entry with the menu alpha.

Parameters:

- `menu`: menu style.
- `member`: list member that the menu belongs to.

### textBoundsFont_pakMenuEntries

```c
static __inline__ TextBoundsFont *textBoundsFont_pakMenuEntries(TextBoundsText *text);
```

Finds the font that a text entry's style bits select, by the switch of Menu_DrawStyledMenuText.

Parameters:

- `text`: Text with its flags.

Returns: The font. Text without a known style uses the first one.

### Menu_DrawMenuPanel

```c
void Menu_DrawMenuPanel(StyledMenuTextPanel *menu, TextBoundsText *text, s32 relative);
```

Draws the background panel behind menu text.

Behavior:

- Sizes the panel from the text bounds and draws it centered.

Parameters:

- `menu`: panel to draw.
- `text`: text that the panel surrounds.
- `relative`: nonzero places the panel relative to the text.

### Menu_CreateMenuFromParameters

```c
void *Menu_CreateMenuFromParameters(struct MessageList *owner, struct MenuCreationParameters *params);
```

Creates a menu from creation parameters.

Behavior:

- Allocates a block sized for the entries of the list, builds the menu in it and adds it to the owner.

Parameters:

- `owner`: message list that owns the menu.
- `params`: creation parameters.

Returns: the new menu, or null when it cannot be created.

### Menu_CountLineChars

```c
int Menu_CountLineChars(LayeredText *item);
```

Counts the characters of a text line.

Behavior:

- Counts the dynamic text for mode 5 and the stored text otherwise, and stops at the terminator.

Parameters:

- `item`: layered text.

Returns: the number of characters before the end of the line.

### Menu_DrawMenuItemLabel

```c
void Menu_DrawMenuItemLabel(struct Field *object, s32 second, s32 third, s32 fourth);
```

Draws the label of a menu item.

Behavior:

- Draws the label in the language of the player with the standard menu style.

Parameters:

- `object`: item with the label text.
- `second`: draw argument passed on.
- `third`: draw argument passed on.
- `fourth`: draw argument passed on.

### Menu_DrawLocalizedMenuItemText

```c
void Menu_DrawLocalizedMenuItemText(struct Field *object, s32 second, s32 third, s32 fourth);
```

Draws the localized text of a menu item.

Behavior:

- Draws the text in the selected language with the standard menu style.

Parameters:

- `object`: item with the text.
- `second`: draw argument passed on.
- `third`: draw argument passed on.
- `fourth`: draw argument passed on.

### Menu_DrawMenuCharacter

```c
void Menu_DrawMenuCharacter(struct ObjectPakDrawMenuCharacter *object, s32 second, s32 third, s32 fourth);
```

Draws a single menu character.

Behavior:

- Draws the one character as a text of length one in the standard menu style.

Parameters:

- `object`: item that holds the character.
- `second`: draw argument passed on.
- `third`: draw argument passed on.
- `fourth`: draw argument passed on.

### Menu_DrawDynamicMenuText

```c
void Menu_DrawDynamicMenuText(LayeredText *object, s32 second, s32 third, s32 fourth);
```

Draws a menu text that is built at run time.

Behavior:

- Draws the dynamic text of the item in the standard menu style.

Parameters:

- `object`: layered text.
- `second`: draw argument passed on.
- `third`: draw argument passed on.
- `fourth`: draw argument passed on.

### Menu_SelectPreviewModel

```c
PreviewWidget *Menu_SelectPreviewModel(MenuBuildEntry *widget,int selection,int kind);
```

Selects the model that a preview widget shows.

Behavior:

- Turns the preview off when no model matches and otherwise copies the model into the widget and turns it on.

Parameters:

- `widget`: preview widget.
- `selection`: model selection.
- `kind`: model kind.

Returns: the model, or null when none matches.

### Menu_GetObjectDetailData

```c
char *Menu_GetObjectDetailData(struct MenuBuildEntry *object);
```

Returns the detail data that follows a menu entry's profile.

Behavior:

- Points just past the profile block of the entry's extra data.

Parameters:

- `object`: menu entry.

Returns: the detail data, or null when the entry has none.

### Menu_GetGlyphAdvance

```c
f32 Menu_GetGlyphAdvance(s32 ch, u8 nextCh, f32 scale, f32 specialAdvance);
```

Gives the horizontal advance of a glyph.

Behavior:

- Scales the base advance and adjusts it for the pair of the glyph and its successor.

Parameters:

- `ch`: glyph character.
- `nextCh`: the character that follows.
- `scale`: text scale.
- `specialAdvance`: advance used for special glyphs.

Returns: the advance in pixels.

### Menu_MeasureLine

```c
f32 Menu_MeasureLine(u8 *p, f32 sx, f32 sy);
```

Measures the width of one text line.

Behavior:

- Adds up the glyph advances until the end of the text or a line break.

Parameters:

- `p`: text start.
- `sx`: horizontal scale.
- `sy`: special advance scale.

Returns: the line width in pixels.

### Menu_TryCreateMenu

```c
s32 Menu_TryCreateMenu(void *first, void *second, void *third);
```

Tries to create a menu from parameters.

Behavior:

- Reports whether the menu now exists.

Parameters:

- `first`: not used.
- `second`: creation parameters.
- `third`: message list that owns the menu.

Returns: nonzero when a menu was created.

### Menu_ReturnZeroTemplateHook

```c
s32 Menu_ReturnZeroTemplateHook(void);
```

Template hook that does nothing.

Behavior:

- Always returns zero.

Returns: zero.

### Menu_GetInnerMenuLock

```c
s32 Menu_GetInnerMenuLock(struct Outer *outer);
```

Reads the locked flag of an inner menu.

Behavior:

- Reads the flag only.

Parameters:

- `outer`: outer record that points at the inner menu.

Returns: the locked flag.

### Menu_AdjustValue

```c
s32 Menu_AdjustValue(MenuBuildState *menu,s32 value,s32 step,s32 minimum,s32 maximum,s32 wrap);
```

Adjusts a value from controller input.

Behavior:

- Left lowers the value, and right or confirm raises it. Past either end it wraps to the other end or stops, as asked.

Parameters:

- `menu`: menu that carries the controller flags.
- `value`: current value.
- `step`: amount to move by.
- `minimum`: lowest value.
- `maximum`: highest value.
- `wrap`: nonzero wraps past the ends, zero clamps.

Returns: the new value.

### Menu_StepValue

```c
s32 Menu_StepValue(MenuBuildState *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap);
```

Steps a value from controller input and reports the result.

Behavior:

- Left lowers the value and right raises it, wrapping or clamping at the ends.

Parameters:

- `menu`: menu that carries the controller flags.
- `value`: current value.
- `step`: amount to move by.
- `minimum`: lowest value.
- `maximum`: highest value.
- `wrap`: nonzero wraps past the ends, zero clamps.

Returns: the new value.

### Menu_InitMenuMessageList

```c
void Menu_InitMenuMessageList(void *object);
```

Prepares an empty menu message list.

Behavior:

- Leaves the list empty and its rotation at zero.

Parameters:

- `object`: message list.

### Menu_OpenDialog

```c
MenuBuildState *Menu_OpenDialog(void *parent, MenuBuildDefinition *list, s32 player, s32 controller, s32 d);
```

Opens a dialog menu.

Behavior:

- Allocates and builds the dialog from the definition, and adds it to the message list of the screen.

Parameters:

- `parent`: screen that owns the dialog.
- `list`: dialog definition.
- `player`: player the dialog belongs to.
- `controller`: controller that drives it.
- `d`: extra argument.

Returns: the new menu.

### Menu_CreateMenuFromTemplate

```c
MenuBuildState *Menu_CreateMenuFromTemplate(struct MessageList *owner, struct MenuTemplateParameters *params, MenuBuildDefinition *list);
```

Creates a menu from a template.

Behavior:

- Allocates a block sized for the entries, builds the menu from the template values and adds it to the owner.

Parameters:

- `owner`: message list that owns the menu.
- `params`: template parameters.
- `list`: menu definition.

Returns: the new menu.

### Menu_AllocateMenu

```c
MenuBuildState *Menu_AllocateMenu(struct MessageList *owner, struct ParamsPakAllocateMenu *params, MenuBuildDefinition *list);
```

Allocates and builds a menu.

Behavior:

- Allocates a block sized for the entries, builds the menu and adds it to the owner.

Parameters:

- `owner`: message list that owns the menu.
- `params`: allocation parameters.
- `list`: menu definition.

Returns: the new menu.

### Menu_UpdateDialogList

```c
void Menu_UpdateDialogList(MessageList *list);
```

Updates every dialog in a list.

Behavior:

- Updates each dialog in turn and removes the ones that have finished closing.

Parameters:

- `list`: message list of dialogs.

### Menu_DispatchMenuListCallback

```c
void Menu_DispatchMenuListCallback(struct MenuCallbackListOwner *owner);
```

Calls the callback of every menu in a list.

Behavior:

- Calls one handler of each node in list order.

Parameters:

- `owner`: list owner.

### Menu_CountLiveNodes

```c
int Menu_CountLiveNodes(struct CMenu_t **head);
```

Counts the menus that are still alive.

Behavior:

- Skips menus in state 4, which are closed.

Parameters:

- `head`: list head.

Returns: the number of menus that are not closed.

### Menu_GetListContext

```c
void *Menu_GetListContext(void *member);
```

Finds the camera that owns a menu list member.

Behavior:

- Steps back from the member to its owner by a fixed offset.

Parameters:

- `member`: message list member.

Returns: the owning gameplay camera.

### Menu_ClearMenuItemList

```c
void Menu_ClearMenuItemList(struct ListPakClearMenuItemList *list);
```

Empties a menu item list.

Behavior:

- Removes each item in turn and frees its resources, leaving the list empty.

Parameters:

- `list`: item list.

### Menu_MeasureMenuItemText

```c
void Menu_MeasureMenuItemText(MenuBuildEntry *object, f32 scale);
```

Measures the text of a menu item.

Behavior:

- Measures the dynamic text for kind 5 and the stored text otherwise, and stores the size on the item.

Parameters:

- `object`: item to measure.
- `scale`: text scale.

### Menu_StopMenuPulse

```c
void Menu_StopMenuPulse(MenuBuildState *object);
```

Stops the pulse animation of a menu.

Behavior:

- Clears the pulse flag and frame.

Parameters:

- `object`: menu state.

### Menu_StartMenuPulse

```c
void Menu_StartMenuPulse(MenuBuildState *object);
```

Starts a one shot pulse animation of a menu.

Behavior:

- Starts the pulse at its first frame, and does nothing when one is already running.

Parameters:

- `object`: menu state.

### Menu_StepSpriteFrame

```c
void Menu_StepSpriteFrame(MenuBuildState *object);
```

Advances the pulse animation by one frame.

Behavior:

- Steps the frame while the pulse runs and ends the pulse after 48 frames.

Parameters:

- `object`: menu state.

### Menu_GetMirroredMenuFrame

```c
s32 Menu_GetMirroredMenuFrame(MenuBuildState *object);
```

Gives the pulse frame as a mirrored ramp.

Behavior:

- Counts up through the first 24 frames and back down through the last 24, so the pulse grows and shrinks.

Parameters:

- `object`: menu state.

Returns: a frame number from 0 up to 23 and back down.

### Menu_DrawAnimatedMenuSprite

```c
void Menu_DrawAnimatedMenuSprite(MenuBuildState *e);
```

Draws the animated sprite of a menu while it pulses.

Behavior:

- Draws nothing unless the pulse is running, and scales the sprite with the mirrored pulse frame.

Parameters:

- `e`: menu state.

### Menu_GetMenuItemExtraSize

```c
s32 Menu_GetMenuItemExtraSize(s16 *record);
```

Gives the extra memory that a menu item type needs.

Behavior:

- Depends only on the item type.

Parameters:

- `record`: item type.

Returns: 1152 bytes for type 3, otherwise zero.

### Menu_EnableMenuItemExtra

```c
void Menu_EnableMenuItemExtra(s16 *record, struct MenuCharacterPreviewState *object);
```

Turns on the extra state of a menu item.

Behavior:

- Sets the flag only for type 3 items.

Parameters:

- `record`: item type.
- `object`: item whose flag is set.

### Menu_InitMenuItemFromDescriptor

```c
void Menu_InitMenuItemFromDescriptor(CMenuItem *w, WidgetDescriptor *d, char **arena, int id, int arg);
```

Initializes a menu item from its descriptor.

Behavior:

- Copies position, color, value and flags from the descriptor, and reserves extra state from the arena for type 3 items.

Parameters:

- `w`: item to fill.
- `d`: descriptor.
- `arena`: memory arena for extra state.
- `id`: item id.
- `arg`: owning menu.

### Menu_GetWidgetStyle

```c
struct CMenuFontInfo_t *Menu_GetWidgetStyle(MenuBuildEntry *widget, s32 unused);
```

Picks the style record of a menu item.

Behavior:

- Maps each style flag value to a fixed style slot.

Parameters:

- `widget`: item with style flags.
- `unused`: argument, not used.

Returns: the style that matches the item's style flags.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../Include/Menu/bound.md), [menu_box](../../Include/Menu/menu_box.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [types](../../Include/types.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md)
- Used By: none
- Related Blobs: none
