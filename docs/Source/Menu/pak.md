<!-- cakeunbake:generated, do not edit by hand -->

[Prev](optiontransition.md) | [Up](../../Home.md) | [Next](paktext.md)

# pak

Source: `Source/Menu/pak.c`

## Data

### struct PakMenuCursor

```c
struct PakMenuCursor
```

Head of the placed rectangle of a menu entry.

Behavior:

- Preview drawing MUST highlight the entry whose index is selected.

## Functions

### textBoundsFont_menuMeasuremenutext

```c
static __inline__ TextBoundsFont *textBoundsFont_menuMeasuremenutext(TextBoundsText *text);
```

Selects the font record used to measure a text item, from its style bits and the current language.

Behavior:

- Reads only the item flags and MENU_LANGUAGE.

Parameters:

- `text`: Text item whose flags bits 0x3FE0 pick the style; MUST NOT be null.

Returns: Pointer into g_menuFontStyles at style 0 to 8 plus MENU_LANGUAGE * 9. No bit or more than one style bit set selects style 0.

### Menu_MeasureMenuText

```c
void Menu_MeasureMenuText(TextBoundsText *text, CItemInfo *metrics);
```

Pointer hazard: If an image resource cannot be loaded, the image width and height keep whatever the metrics held on entry.

Computes the size, scale and screen rectangle of one menu item according to its kind.

Behavior:

- Kind 0 and 5 measure the first line of the language or run-time text with the style font. Kind 4 uses the font cell, kind 1 an image resource, kind 2 the union of a text and two images, kind 3 a box sized against the camera view; other kinds measure 1 x 1. The position is then scaled from a 284 x 222 reference screen, with flags 0x4000 and 0x10000 offsetting from the previous edges and 0x8000 and 0x20000 keeping the old left or top. It recurses for kind 2 and writes only the metrics.

Parameters:

- `text`: Item to measure. It MUST NOT be null and its descriptor MUST point at a menu whose list context key lies in a camera.
- `metrics`: In and out. On entry right and m_Bottom hold the previous item's edges, and left or m_Top hold values to keep when the item flags pin that axis; on return it holds the size, scales and rectangle. MUST NOT be null.

Note: The default branch of the image kind uses the reference viewport scale; flag 0x10000000 instead fits the image to the camera view, and in video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with the local setting on) the image is 284 x 222.

### Menu_DrawStyledMenuText

```c
void Menu_DrawStyledMenuText(MenuBuildEntry *option, MenuBuildEntry *entry, s32 unusedDirection, StyledMenuTextPanel *menu, void *text, s32 forceTileMode);
```

Draws one line of menu text in the style its flags select, brightened when selected and faded with its menu.

Behavior:

- Clears menu->shadowEnabled in video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with the local setting on), and draws both backing panels for flag 0x08000000 without a shadow. Sets up the text pipeline when g_multiplayerItemRenderState differs, and may set g_creditsTextDrawingEnabled. Colours are scaled by 1.25 if selected, else 0.9 with flag 0x01000000 or 0.25 without, then clamped to 255. Writes the text colours, the HUD shadow offsets and text scale, and queues the text with alpha menu->alpha * menu->fade * 255.

Parameters:

- `option`: Text item that supplies the style and behaviour flags. MUST NOT be null.
- `entry`: Placed rectangle of the item: its entry index picks the highlight and its left and top (read through the resource and selection fields) give the position.
- `unusedDirection`: Not read.
- `menu`: Menu block that supplies the selected index, alpha, fade and shadow switches. MUST NOT be null.
- `text`: Text to draw.
- `forceTileMode`: Nonzero uses render mode 6 whatever the font kind.

### Menu_DrawMenuOptionSprite

```c
void Menu_DrawMenuOptionSprite(MenuOption *option, MenuOptionBox *box, s32 dir, MenuOptionFade *fadeState);
```

Draws the image of a menu item, or a plain translucent box where images are suppressed.

Behavior:

- In video mode 13 (flag 0x40000000) or on a 4 MB console (negative flags with the local setting on) it sets fadeState->highlighted, which makes later panel text drop its shadow, switches to fill mode and draws a black box of alpha 128, 192 or 255. Otherwise it sets up sprite drawing when the render state changes and draws image 0 of the resource at the box position with the box scale. Writes g_multiplayerItemRenderState and the display list.

Parameters:

- `option`: Item that supplies the flags and the image resource id. MUST NOT be null.
- `box`: Placed rectangle of the item (position, size and scale).
- `dir`: Not read.
- `fadeState`: Menu block that supplies fade and alpha and receives the highlight flag. MUST NOT be null.

Note: The sprite alpha (fade * alpha * g_menuSpriteAlphaScale) is applied only when the render state changes to 3, so consecutive sprites reuse the first item's alpha.

### Menu_DrawLayeredMenuText

```c
void Menu_DrawLayeredMenuText(LayeredText *source, MenuOptionBox *position, MenuOptionBox *bounds, int flags);
```

Draws a slider item: its label, then two copies of image resource 0, the second offset by the slider value.

Behavior:

- Measures the label and the two images, draws the first image below the label at half an image width in, draws the second on the same line at value / 256 of the image width from the start, then draws the label text (the current language on European builds). Writes the display list and moves position.

Parameters:

- `source`: Slider item; spacing is its value in 0 to 255 and flag 1 centres it in the bounds. MUST NOT be null.
- `position`: Placed rectangle of the item. MUST NOT be null and is modified.
- `bounds`: Bounds of the whole menu, used for the horizontal centre. MUST NOT be null.
- `flags`: Menu block, passed on as the fade and style panel despite its integer type.

### pakLoadModel_menuDrawmenumodel

```c
static inline PreviewWidget *pakLoadModel_menuDrawmenumodel(MenuBuildEntry *entry, s32 id, s32 variant);
```

Looks up an actor definition and stores a centred copy of it as the preview model of a menu entry.

Behavior:

- Searches g_world. On failure clears the preview active flag. On success records the kind, sets the flag, copies the definition, zeroes its position and direction, sets its depth to 10240 and saves its size.

Parameters:

- `entry`: Menu entry whose extra block is a MenuCharacterPreviewState; MUST have one.
- `id`: Actor definition kind to find, or -1 for any.
- `variant`: Definition character to match, or -1 for any.

Returns: Pointer to the preview model inside the entry's block, or null when no definition matches.

### Menu_DrawMenuModel

```c
void Menu_DrawMenuModel(MenuBuildEntry *entry, PakMenuCursor *cursor, void *bounds, MenuBuildState *context);
```

Pointer hazard: A failed first load leaves the flag clear, so the lookup is retried on every frame while the preview stays active.

Draws the spinning 3D preview model of a menu entry, creating its actor on first use.

Behavior:

- Loads the projection matrix and scales the model to the camera view. Until entry flag 0x2000000 is set it loads the model and initializes the actor, then sets the flag. Writes g_menuTintAlpha (pulsing, scaled by openA * openB), selects the red or lit update routine by selection, may set the resource activity state, swaps the model for preview kind 11, sets up the render mode, advances the yaw and draws the actor into the display list.

Parameters:

- `entry`: Menu entry with a preview block in extra and a MenuModelDefinition in table. Without an extra block or an active preview nothing is drawn.
- `cursor`: Placed rectangle of the entry; only its entry index is read.
- `bounds`: Not read.
- `context`: Menu block that supplies the camera, selection and open fractions. MUST NOT be null.

### menuItemExtraSize_menuDrawmenumodel

```c
static inline s32 menuItemExtraSize_menuDrawmenumodel(MenuBuildItem *definition);
```

Gives the private block size a menu item needs; inline copy of Menu_GetMenuItemExtraSize.

Behavior:

- Reads only the item type.

Parameters:

- `definition`: Item definition; MUST NOT be null.

Returns: 1152 for item type 3, otherwise 0.

### initializeMenuEntry_menuDrawmenumodel

```c
static inline void initializeMenuEntry_menuDrawmenumodel(MenuBuildEntry *entry, MenuBuildItem *definition, s32 index, MenuBuildState *menu, u8 **extra);
```

Fills one live entry from its item definition and gives it the next private block.

Behavior:

- Copies type, flags (with 0x1800000 added), position, colour bytes and resource, records the definition and menu and sets selection to -1. A type 3 item takes 1152 bytes and has its preview marked active.

Parameters:

- `entry`: Entry to fill; MUST NOT be null.
- `definition`: Item definition the entry copies; MUST NOT be null.
- `index`: Position of the entry in its menu.
- `menu`: Menu that owns the entry.
- `extra`: In and out cursor over the private blocks, advanced past the block taken.

### Menu_InitializeMenu

```c
void Menu_InitializeMenu(MenuBuildState *menu, void **allocation, MenuBuildDefinition *definition, s32 openMode, struct Player *player, struct ControllerProfile *input, void *extraArgument, MessageList *owner);
```

Builds a menu in a preallocated block from its definition.

Behavior:

- Copies selection, position and kind from the definition, builds the entries, resets fade, open state and pulse, takes the list rotation as ownerSlot, builds both vertex banks from g_menuBoxCorners and clears the input buttons, pressed buttons and second history word. It then starts the pulse, calls the definition initialize callback and, for every entry whose item has flag 0x4000000, its activate callback. It does not link the menu into the list.

Parameters:

- `menu`: Block to fill; MUST hold the header, one entry per item and 1152 bytes per type 3 item.
- `allocation`: Cache node of the block, kept so the menu can be released.
- `definition`: Menu definition; MUST NOT be null and SHOULD outlive the menu.
- `openMode`: Value stored in openMode; menu creators use it to record the dialog to reopen.
- `player`: Player stored on the menu.
- `input`: Controller profile that drives the menu. MUST NOT be null; its button words are cleared.
- `extraArgument`: Value stored in extraArgument.
- `owner`: Message list of the camera that shows the menu; MUST NOT be null.

### Menu_MoveMenuCursor

```c
void Menu_MoveMenuCursor(MenuBuildState *menu, u8 dir);
```

Pointer hazard: Loops forever if the chain of links never reaches a selectable entry, for example through a zero link on an unselectable one.

Moves the selection along the current entry's direction link until it lands on a selectable entry.

Behavior:

- Adds the signed offset stored in the entry's red, green, blue or alpha byte, wrapping to the other end of the entry list. An entry reached with its 0x80000, 0x40000, 0x200000 or 0x100000 flag (matching left, right, up, down) has its opposite link overwritten with the step back. Entries lacking flags 0x1800000 or an activate callback are passed over.

Parameters:

- `menu`: Menu whose selection changes; MUST NOT be null.
- `dir`: Direction: 16 left, 17 right, 18 up, 19 down. Other values MUST NOT be passed.

### Menu_UpdateMenuEntries

```c
s32 Menu_UpdateMenuEntries(MenuBuildState *menu, void *context);
```

Runs one frame of a menu: callbacks, open and close animation, controller input and activation.

Behavior:

- Calls the definition hold callback and every entry update callback, advances fade and the pulse, and steps state 0 (openA rises), 1 (openB rises), 2 (open), 3 (openB falls) and 4 (openA falls). In states 0 to 2 it moves the cursor, or changes a type 2 slider by 2 within 0 to 255; in state 2 an A press, or left or right on a flag 0x400000 entry, calls activate and starts closing unless it returns zero. An entry with flag 8 takes no input.

Parameters:

- `menu`: Menu to update; MUST NOT be null.
- `context`: Value passed to the hold, update and activate callbacks (the owning list).

Returns: 1 once the closing animation has finished, otherwise 0.

Note: A nonzero hold result jumps straight to state 4, skipping the openB fade. An entry without an activate callback closes the menu when confirmed.

### Menu_DrawMenuEntries

```c
void Menu_DrawMenuEntries(struct MenuStyle *menu, s8 *member);
```

Lays out the visible entries of a menu around the camera view centre and draws each through its draw callback.

Behavior:

- Measures all entries with flag 0x800000 to find the block bounds, returning if they are empty. Each is then placed relative to the block, except flag 0x20000000 entries which keep their own position at the view origin, and flags 1, 2 and 4 centre, left-align or right-align it. The selected entry (unless kind 3 or flag 8) gets a pulsing green box. Resets g_multiplayerItemRenderState and writes the display list.

Parameters:

- `menu`: Menu block viewed as MenuStyle; MUST NOT be null.
- `member`: Message list member of the camera that shows the menu.

### textBoundsFont_pakMenuEntries

```c
static __inline__ TextBoundsFont *textBoundsFont_pakMenuEntries(TextBoundsText *text);
```

Selects the font record for a text item's style bits, without the language offset.

Behavior:

- Reads only the item flags.

Parameters:

- `text`: Text item whose flags bits 0x3FE0 pick the style; MUST NOT be null.

Returns: Pointer to g_menuFontStyles entry 0 to 8; no bit or more than one style bit selects entry 0.

### Menu_DrawMenuPanel

```c
void Menu_DrawMenuPanel(StyledMenuTextPanel *menu, TextBoundsText *text, s32 relative);
```

Draws a dark translucent band across the view behind a menu, at its bottom or at its top.

Behavior:

- Measures every entry and returns when the combined extent is negative. Otherwise it draws a box as wide as the reference viewport, centred on the view plus menu->x, with a height of about 21.6 percent of the viewport less 13 pixels (9 below 223 lines) and alpha menu->alpha * 192. Writes the display list.

Parameters:

- `menu`: Menu block that supplies the entries, count, offsets, alpha and camera. MUST NOT be null.
- `text`: Item whose style picks a font that is then not used; MUST NOT be null.
- `relative`: Nonzero places the band at the bottom of the view, zero at the top.

### Menu_CreateMenuFromParameters

```c
void *Menu_CreateMenuFromParameters(struct MessageList *owner, struct MenuCreationParameters *params);
```

Opens the dialog recorded in a parameter block, typically a menu's way back to its parent.

Behavior:

- Allocates a cache block sized for the dialog's entries, builds the menu with the dialog value as openMode, prepends it to the list and advances the list rotation modulo 4.

Parameters:

- `owner`: Message list that receives the menu; MUST NOT be null.
- `params`: Block with the dialog at offset 0x18 and player, input and extra argument after it; MUST NOT be null.

Returns: The new menu, or null when the dialog is null or the allocation fails.

### Menu_CountLineChars

```c
int Menu_CountLineChars(LayeredText *item);
```

Counts the characters in the first line of a menu item's text.

Behavior:

- Uses the run-time text for mode 5, otherwise the stored text (the current language entry on European builds). Changes nothing itself.

Parameters:

- `item`: Text item; MUST NOT be null.

Returns: Number of bytes before the first newline or terminator, or 0 when the text pointer is null.

### Menu_DrawMenuItemLabel

```c
void Menu_DrawMenuItemLabel(struct Field *object, s32 second, s32 third, s32 fourth);
```

Draw callback for a menu item with a stored label.

Behavior:

- Draws the label (the current language entry on European builds, otherwise the first) with Menu_DrawStyledMenuText.

Parameters:

- `object`: Item whose text field holds the string table; MUST NOT be null.
- `second`: Placed rectangle of the item, forwarded as entry.
- `third`: Bounds of the menu, forwarded and unused.
- `fourth`: Menu block, forwarded as the style panel.

### Menu_DrawLocalizedMenuItemText

```c
void Menu_DrawLocalizedMenuItemText(struct Field *object, s32 second, s32 third, s32 fourth);
```

Draw callback for a menu item with per-language text; it does the same work as Menu_DrawMenuItemLabel.

Behavior:

- Draws the text (the current language entry on European builds, otherwise the first) with Menu_DrawStyledMenuText.

Parameters:

- `object`: Item whose text field holds the string table; MUST NOT be null.
- `second`: Placed rectangle of the item, forwarded as entry.
- `third`: Bounds of the menu, forwarded and unused.
- `fourth`: Menu block, forwarded as the style panel.

### Menu_DrawMenuCharacter

```c
void Menu_DrawMenuCharacter(struct ObjectPakDrawMenuCharacter *object, s32 second, s32 third, s32 fourth);
```

Draw callback that shows the single character stored in a menu item.

Behavior:

- Builds a one-character string on the stack and draws it with Menu_DrawStyledMenuText.

Parameters:

- `object`: Item whose byte at offset 0x17, the low byte of the resource word, is the character.
- `second`: Placed rectangle of the item.
- `third`: Bounds of the menu, forwarded and unused.
- `fourth`: Menu block used as the style panel.

### Menu_DrawDynamicMenuText

```c
void Menu_DrawDynamicMenuText(LayeredText *object, s32 second, s32 third, s32 fourth);
```

Draw callback for a menu item whose text is produced at run time.

Behavior:

- Fetches the item's run-time text and draws it with Menu_DrawStyledMenuText in forced tile mode 6.

Parameters:

- `object`: Text item handed to the dynamic text lookup.
- `second`: Placed rectangle of the item.
- `third`: Bounds of the menu, forwarded and unused.
- `fourth`: Menu block used as the style panel.

### Menu_SelectPreviewModel

```c
PreviewWidget *Menu_SelectPreviewModel(MenuBuildEntry *widget,int selection,int kind);
```

Changes which actor definition a preview entry shows.

Behavior:

- On failure clears the preview active flag. Otherwise it records the selection, sets the flag, copies the definition with position and direction zeroed and depth 10240, and saves its size.

Parameters:

- `widget`: Menu entry whose extra block is a MenuCharacterPreviewState; MUST NOT be null and MUST have one (not checked).
- `selection`: Actor definition kind, or -1 for any.
- `kind`: Definition character, or -1 for any.

Returns: Pointer to the preview model in the entry's block, or null when no definition matches.

### Menu_GetObjectDetailData

```c
char *Menu_GetObjectDetailData(struct MenuBuildEntry *object);
```

Locates the data that follows a Profile-sized region in a menu entry's private block.

Behavior:

- Reads only object->extra.

Parameters:

- `object`: Menu entry; MUST NOT be null.

Returns: extra plus sizeof(Profile), or null when the entry has no private block.

### Menu_GetGlyphAdvance

```c
f32 Menu_GetGlyphAdvance(s32 ch, u8 nextCh, f32 scale, f32 specialAdvance);
```

Gives the horizontal advance of one glyph, narrowing or widening particular letters.

Behavior:

- Pure function with no side effects.

Parameters:

- `ch`: Glyph code; only the low byte is used.
- `nextCh`: Following character, used to tighten L and A before t or T.
- `scale`: Base advance in pixels.
- `specialAdvance`: Advance in pixels for '$', '&' and '~'.

Returns: specialAdvance for those three glyphs, otherwise scale times 0.5 (I), 0.7 (L before T), 0.8 (A before T), 1.2 (M), 0.4 (! and .) or 1.0; letters match in both cases.

### Menu_MeasureLine

```c
f32 Menu_MeasureLine(u8 *p, f32 sx, f32 sy);
```

Measures the pixel width of the first line of a string.

Behavior:

- Reads the string only.

Parameters:

- `p`: String; may be null.
- `sx`: Base glyph advance in pixels.
- `sy`: Advance for the special glyphs '$', '&' and '~'.

Returns: Sum of glyph advances up to the terminator or newline, 0 for a null or empty string.

### Menu_TryCreateMenu

```c
s32 Menu_TryCreateMenu(void *first, void *second, void *third);
```

Activate callback that opens the dialog a menu has recorded and reports whether it did.

Behavior:

- Calls Menu_CreateMenuFromParameters with the list and the block.

Parameters:

- `first`: Not read.
- `second`: Parameter block, normally the current menu.
- `third`: Message list that receives the new menu.

Returns: 1 when a menu was created (which closes the caller's menu), otherwise 0.

### Menu_ReturnZeroTemplateHook

```c
s32 Menu_ReturnZeroTemplateHook(void);
```

Callback stub that always reports zero.

Behavior:

- Has no side effects.

Returns: 0.

### Menu_GetInnerMenuLock

```c
s32 Menu_GetInnerMenuLock(struct Outer *outer);
```

Reads the lock count word of the rules object wrapped by an outer record.

Behavior:

- Reads only.

Parameters:

- `outer`: Record pointing at the rules object; it and its inner pointer MUST NOT be null.

Returns: The inner object's locked word.

### Menu_AdjustValue

```c
s32 Menu_AdjustValue(MenuBuildState *menu,s32 value,s32 step,s32 minimum,s32 maximum,s32 wrap);
```

Moves a setting by one step according to the menu's controller input.

Behavior:

- Left subtracts step, right or A adds it; both can apply in one call. The range check is applied even without input. No memory is written.

Parameters:

- `menu`: Menu whose input is tested; MUST NOT be null.
- `value`: Current value.
- `step`: Amount added or subtracted.
- `minimum`: Lowest allowed value.
- `maximum`: Highest allowed value.
- `wrap`: Nonzero jumps to the opposite end when the range is left, zero clamps.

Returns: The adjusted value within the range.

### Menu_StepValue

```c
s32 Menu_StepValue(MenuBuildState *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap);
```

Moves a setting left or right according to the menu's controller input.

Behavior:

- Left subtracts step and then checks only the minimum; right adds step and then checks only the maximum. Without input the value is returned unchanged even if out of range. No memory is written.

Parameters:

- `menu`: Menu whose input is tested; MUST NOT be null.
- `value`: Current value.
- `step`: Amount added or subtracted.
- `minimum`: Lowest allowed value.
- `maximum`: Highest allowed value.
- `wrap`: Nonzero jumps to the opposite end when the range is left, zero clamps.

Returns: The new value.

### Menu_InitMenuMessageList

```c
void Menu_InitMenuMessageList(void *object);
```

Initializes an empty menu list.

Behavior:

- Empties the intrusive list with the previous link at node offset 0x1D0 and the next link at 0x1D4, and zeroes the rotation.

Parameters:

- `object`: MessageList to initialize; MUST NOT be null.

### Menu_OpenDialog

```c
MenuBuildState *Menu_OpenDialog(void *parent, MenuBuildDefinition *list, struct Player *player, struct ControllerProfile *controller, void *extraArgument);
```

Creates a menu from a definition and adds it to a message list.

Behavior:

- Allocates a cache block sized for the entries, builds the menu with openMode 0, prepends it to the list and advances the list rotation modulo 4.

Parameters:

- `parent`: Message list that receives the menu; MUST NOT be null.
- `list`: Menu definition; MUST NOT be null.
- `player`: Player stored on the menu.
- `controller`: Address of the controller profile that drives the menu.
- `extraArgument`: Stored on the menu.

Returns: The new menu, or null when the allocation fails.

### Menu_CreateMenuFromTemplate

```c
MenuBuildState *Menu_CreateMenuFromTemplate(struct MessageList *owner, struct MenuTemplateParameters *params, MenuBuildDefinition *list);
```

Creates a menu that inherits open mode, player, controller and extra argument from another menu.

Behavior:

- Allocates a cache block sized for the entries, builds the menu, prepends it to the list and advances the list rotation modulo 4.

Parameters:

- `owner`: Message list that receives the menu; MUST NOT be null.
- `params`: Block read at offsets 0x18 to 0x24 (normally the current menu); MUST NOT be null.
- `list`: Menu definition; MUST NOT be null.

Returns: The new menu, or null when the allocation fails.

### Menu_AllocateMenu

```c
MenuBuildState *Menu_AllocateMenu(struct MessageList *owner, struct ParamsPakAllocateMenu *params, MenuBuildDefinition *list);
```

Creates a child menu that records the parent's definition as its open mode, so it can reopen the parent.

Behavior:

- Allocates a cache block sized for the entries, builds the menu, prepends it to the list and advances the list rotation modulo 4.

Parameters:

- `owner`: Message list that receives the menu; MUST NOT be null.
- `params`: Block read at offsets 0x14 (definition), 0x1C (player), 0x20 (input) and 0x24 (extra argument), normally the parent menu.
- `list`: Menu definition; MUST NOT be null.

Returns: The new menu, or null when the allocation fails.

### Menu_UpdateDialogList

```c
void Menu_UpdateDialogList(MessageList *list);
```

Updates every menu of a list and destroys those that have finished closing.

Behavior:

- While g_matchEndingTeamWheelClose holds any menu, fully open (state 2) menus of other lists are not updated. A menu whose update returns nonzero has its finalize callback run, its controller buttons cleared, is unlinked and its cache block is released.

Parameters:

- `list`: Menu list; MUST NOT be null.

### Menu_DispatchMenuListCallback

```c
void Menu_DispatchMenuListCallback(struct MenuCallbackListOwner *owner);
```

Draws every menu of a list, oldest first, through each definition's draw callback.

Behavior:

- Starting at the oldest menu and following the previous links to the newest, calls the fifth word of each menu's definition (the draw callback) with the menu and the list. The callback MUST be non-null.

Parameters:

- `owner`: Message list viewed so that head is its tail pointer; MUST NOT be null.

### Menu_CountLiveNodes

```c
int Menu_CountLiveNodes(struct CMenu_t **head);
```

Counts the menus of a list that are not in their final closing state.

Behavior:

- Walks the next links and changes nothing.

Parameters:

- `head`: Address of the list's head pointer; MUST NOT be null.

Returns: Number of menus whose state is not 4.

### Menu_GetListContext

```c
void *Menu_GetListContext(void *member);
```

Recovers the camera that embeds a message list.

Behavior:

- Subtracts the member offset; no memory is accessed.

Parameters:

- `member`: Address of the messageList member of a GameplayCamera.

Returns: Address of the enclosing GameplayCamera.

### Menu_ClearMenuItemList

```c
void Menu_ClearMenuItemList(struct ListPakClearMenuItemList *list);
```

Destroys every menu in a list at once, without closing animations.

Behavior:

- Repeatedly takes the head menu, runs its finalize callback, clears its controller buttons, unlinks it and releases its cache block until the list is empty.

Parameters:

- `list`: Menu list; MUST NOT be null.

### Menu_MeasureMenuItemText

```c
void Menu_MeasureMenuItemText(MenuBuildEntry *object, f32 scale);
```

Measures an entry's text line and discards the result.

Behavior:

- Obtains the string (the current language entry on European builds) and calls Menu_MeasureLine. Nothing is stored.

Parameters:

- `object`: Menu entry with text in resource, or run-time text when its type is 5; MUST NOT be null.
- `scale`: Advance used for both normal and special glyphs.

Note: The measured width is thrown away, so the call has no lasting effect beyond the run-time text lookup.

### Menu_StopMenuPulse

```c
void Menu_StopMenuPulse(MenuBuildState *object);
```

Cancels the pulse animation of a menu.

Behavior:

- Zeroes pulseActive and pulseFrame.

Parameters:

- `object`: Menu; MUST NOT be null.

### Menu_StartMenuPulse

```c
void Menu_StartMenuPulse(MenuBuildState *object);
```

Starts the one-shot pulse animation of a menu.

Behavior:

- Sets pulseActive to 1 and pulseFrame to 0 unless a pulse is already running.

Parameters:

- `object`: Menu; MUST NOT be null.

### Menu_StepSpriteFrame

```c
void Menu_StepSpriteFrame(MenuBuildState *object);
```

Advances the pulse animation of a menu by one frame.

Behavior:

- Adds pulseActive to pulseFrame and clears both when the frame reaches 48.

Parameters:

- `object`: Menu; MUST NOT be null.

### Menu_GetMirroredMenuFrame

```c
s32 Menu_GetMirroredMenuFrame(MenuBuildState *object);
```

Folds the pulse frame into a rising and falling ramp.

Behavior:

- Reads only.

Parameters:

- `object`: Menu; MUST NOT be null.

Returns: pulseFrame when below 24, otherwise 47 minus pulseFrame.

### Menu_DrawAnimatedMenuSprite

```c
void Menu_DrawAnimatedMenuSprite(MenuBuildState *e);
```

Draws the red pulse sprite of a menu at the top left of its camera view while the pulse runs.

Behavior:

- When pulseActive is nonzero, sets up sprite drawing with red colours and draws the mirrored frame of resource 103, scaled by the view size over the reference viewport times 5 horizontally and 4 vertically. Writes the display list.

Parameters:

- `e`: Menu whose context is a GameplayCamera; MUST NOT be null.

### Menu_GetMenuItemExtraSize

```c
s32 Menu_GetMenuItemExtraSize(s16 *record);
```

Gives the private block size that a menu item type needs.

Behavior:

- Reads only.

Parameters:

- `record`: Address of the item type halfword; MUST NOT be null.

Returns: 1152 for type 3, otherwise 0.

### Menu_EnableMenuItemExtra

```c
void Menu_EnableMenuItemExtra(s16 *record, struct MenuCharacterPreviewState *object);
```

Marks the preview block of a type 3 menu item active.

Behavior:

- Sets object->active to 1 for type 3 and otherwise does nothing.

Parameters:

- `record`: Address of the item type halfword; MUST NOT be null.
- `object`: Preview block; MUST NOT be null when the type is 3.

### Menu_InitMenuItemFromDescriptor

```c
void Menu_InitMenuItemFromDescriptor(CMenuItem *w, WidgetDescriptor *d, char **arena, int id, int arg);
```

Fills one menu item from its descriptor and reserves its private block.

Behavior:

- Copies type, flags (with 0x1800000 added), position, colour and value, records the descriptor, sets index to -1 and, for type 3, assigns the block at the cursor and marks its preview active.

Parameters:

- `w`: Item to fill; MUST NOT be null.
- `d`: Descriptor to copy; MUST NOT be null.
- `arena`: In and out cursor over private blocks, advanced by 1152 for type 3.
- `id`: Index of the item in its menu.
- `arg`: Owning menu, stored as an integer.

### Menu_GetWidgetStyle

```c
struct CMenuFontInfo_t *Menu_GetWidgetStyle(MenuBuildEntry *widget, s32 unused);
```

Selects the font style record for a menu entry's style bits.

Behavior:

- Reads only.

Parameters:

- `widget`: Entry whose flags bits 0x3FE0 pick the style; MUST NOT be null.
- `unused`: Not read.

Returns: Pointer into g_menuFontStyles at style 0 to 8 (0 when none or several bits are set), plus g_languageIndex * 9 on European builds.

---

## Related

- Uses: [game_session](../../Include/Common/game_session.md), [weapon_marker_and_profile_views](../../Include/Common/weapon_marker_and_profile_views.md), [pak_menu_entries](../../Include/Menu/Pak/pak_menu_entries.md), [bound](../../Include/Menu/bound.md), [menu_box](../../Include/Menu/menu_box.md), [menu_createmenufromparameters](../../Include/Menu/menu_createmenufromparameters.md), [pak_load](../../Include/Menu/pak_load.md), [pak_records](../../Include/Menu/pak_records.md), [types](../../Include/types.md), [player_updateplayercamera](../Ai/player_updateplayercamera.md)
- Used By: none
- Related Blobs: none
