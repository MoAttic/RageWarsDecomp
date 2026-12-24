<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model.md) | [Up](../../Home.md) | [Next](nodepair.md)

# node

Source: `Source/Frontend/node.c`

## Data

None.

## Functions

### Node_FindWidgetByResourceId

```c
MenuWidget *Node_FindWidgetByResourceId(void *root, s32 identifier);
```

Finds the widget with a resource id in a widget tree.

Behavior:

- Returns the widget that carries the resource id anywhere under the root and its siblings.

Parameters:

- `root`: first widget of the sibling list to search.
- `identifier`: resource id to look for, compared as 16 bits.

Returns: the first matching widget, searching depth first, or null.

### Node_FindWidgetPredecessor

```c
struct Tree *Node_FindWidgetPredecessor(struct Tree *node, s32 id);
```

Finds the widget that comes right before the widget with a given id.

Behavior:

- Returns the sibling whose next link points at the widget with the id, searching children depth first.

Parameters:

- `node`: first widget of the sibling list to search.
- `id`: id of the widget whose predecessor is wanted.

Returns: the preceding sibling, or null.

### Node_ReplaceWidgetLinks

```c
void Node_ReplaceWidgetLinks(NodeFrontendReplaceWidgetLinks *node, NodeFrontendReplaceWidgetLinks *parent, NodeFrontendReplaceWidgetLinks *oldWidget, NodeFrontendReplaceWidgetLinks *newWidget);
```

Replaces a widget with another one throughout a linked widget tree.

Behavior:

- Every link to the old widget points at the new one afterwards, and the new widget inherits the old widget's links.

Parameters:

- `node`: first widget to scan.
- `parent`: parent of the scanned list.
- `oldWidget`: widget being replaced.
- `newWidget`: widget that takes its place.

### findPredecessor

```c
static inline struct Tree *findPredecessor(struct Tree *node, s32 id);
```

Finds the node whose next sibling has an id, searching the children too.

Parameters:

- `node`: First node to search.
- `id`: Id of the sibling to find.

Returns: The node before it, or null when there is none.

### Node_InsertWidgetBefore

```c
void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added);
```

Inserts a widget into the tree just before another widget.

Behavior:

- The added widget shares the node's parent and takes the node's place in the sibling order. It starts without children.

Parameters:

- `node`: widget the new one is placed in front of.
- `added`: widget to insert.

### Node_ResolveWidgetResourceReference

```c
static inline void Node_ResolveWidgetResourceReference(UiWidget *widget);
```

Turns the packed resource references of a widget into addresses, loading each archive entry that is not resident yet.

Parameters:

- `widget`: Widget whose resource words are rewritten.

### Node_WrapNodeInParent

```c
void Node_WrapNodeInParent(struct Tree *node, struct Tree *added);
```

Puts a new widget between a widget and its parent.

Behavior:

- The added widget replaces the node in its parent's child list and holds the node as its child.

Parameters:

- `node`: widget that becomes the child of the new one.
- `added`: widget that takes the node's place in the tree.

### Node_ReplaceNodeRefs

```c
void Node_ReplaceNodeRefs(MenuWidget *node, void *from, void *to);
```

Replaces every reference to one widget with another across a widget tree.

Behavior:

- No link field in the tree points at the old reference afterwards.

Parameters:

- `node`: first widget to scan.
- `from`: reference to replace.
- `to`: reference to put in its place.

### Node_SwapWidgetTreePositions

```c
void Node_SwapWidgetTreePositions(WidgetTreeNode *a, WidgetTreeNode *b);
```

Swaps the places of two widgets in the widget tree.

Behavior:

- Each widget ends up where the other was, with the parent and sibling links updated to match.

Parameters:

- `a`: first widget.
- `b`: second widget.

### Node_MeasureTextPrefix

```c
s32 Node_MeasureTextPrefix(s32 font, u8 *text, s32 length);
```

Measures the pixel width of the start of a string in a font.

Behavior:

- Sums the character widths of the first characters and adds the font's letter spacing between each pair.

Parameters:

- `font`: font index.
- `text`: string to measure.
- `length`: number of characters to measure.

Returns: width in pixels.

### Node_SetRecordBytePair

```c
void Node_SetRecordBytePair(struct Pair2C *record, u8 first, u8 second);
```

Stores a pair of bytes in a record.

Behavior:

- The record holds both bytes together afterwards.

Parameters:

- `record`: record to change.
- `first`: first byte.
- `second`: second byte.

### Node_SetArchiveHandle

```c
void Node_SetArchiveHandle(void *object, int value);
```

Stores the archive handle of an object.

Behavior:

- The object refers to the given archive afterwards.

Parameters:

- `object`: object to change.
- `value`: archive handle to store.

### Node_AssignArchiveHandle

```c
void Node_AssignArchiveHandle(void *object, int value);
```

Stores the archive handle of an object, exactly like Node_SetArchiveHandle.

Behavior:

- The object refers to the given archive afterwards.

Parameters:

- `object`: object to change.
- `value`: archive handle to store.

### Node_SetRecordValueQuad

```c
void Node_SetRecordValueQuad(struct UiWidget *record, s32 first, s32 second, s32 third, s32 fourth);
```

Stores four values in a record.

Behavior:

- The record holds the four values in order afterwards.

Parameters:

- `record`: record to change.
- `first`: first value.
- `second`: second value.
- `third`: third value.
- `fourth`: fourth value.

### Node_DrawButtonImage

```c
void Node_DrawButtonImage(ButtonWidget *widget, sm_dldc args);
```

Draws the image of a button in its pressed, highlighted or normal state.

Behavior:

- Shows the image that fits the button's state, offset by the image's own offset. Nothing is drawn when the button is outside its clip.

Parameters:

- `widget`: button widget.
- `args`: draw context with the style and flags.

### Node_DrawClippedChildren

```c
void Node_DrawClippedChildren(WidgetLayout *widget, sm_dldc args);
```

Draws the first child of a window, clipped to the window when it asks for it.

Behavior:

- Shows the child inside the window's clip rectangle. The earlier clip comes back afterwards.

Parameters:

- `widget`: window widget.
- `args`: draw context with the style and flags.

### Node_ClampRectToClip

```c
s32 Node_ClampRectToClip(struct WidgetRect *rect, struct WidgetRect *clip);
```

Cuts a rectangle down to the part inside a clip rectangle.

Behavior:

- The rectangle becomes the overlap of the two and is at least one unit wide and tall.

Parameters:

- `rect`: rectangle to cut, changed in place.
- `clip`: clip rectangle.

Returns: nonzero when the result is not empty.

### Node_SetDisplayClipBounds

```c
void Node_SetDisplayClipBounds(s32 width, s32 height);
```

Sets the display clip bounds to the full screen of a given size.

Behavior:

- Drawing is clipped to the area from the top left corner to the last pixel of the given size.

Parameters:

- `width`: screen width in pixels.
- `height`: screen height in pixels.

### Node_NoOperation

```c
void Node_NoOperation(void);
```

Does nothing.

Behavior:

- Returns at once and changes nothing.

### Node_CompareRecordShortValues

```c
int Node_CompareRecordShortValues(struct TextSpriteGlyphKey *a, struct TextSpriteGlyphKey *b);
```

Compares two records by their short value, in the form a sort routine expects.

Behavior:

- Orders records by their short value.

Parameters:

- `a`: first record.
- `b`: second record.

Returns: negative, zero or positive as the first value is less than, equal to or greater than the second.

### Node_ReleaseActiveChunkImages

```c
void Node_ReleaseActiveChunkImages(void);
```

Frees the images of every font chunk that is in use.

Behavior:

- Releases the loaded pixel data of each active chunk and marks the chunk inactive, so it loads again on next use.

### Node_RelocateWidgetTree

```c
void Node_RelocateWidgetTree(UiWidget *widget, s32 base, s32 old);
```

Moves the stored addresses of a widget tree from an old base to a new base.

Behavior:

- Every stored address in the widgets that carry addresses now points inside the new copy of the data.

Parameters:

- `widget`: first widget of the list to fix up.
- `base`: new base address.
- `old`: old base address.

### Node_LoadLanguageStrings

```c
void Node_LoadLanguageStrings(s32 languageIndex);
```

Loads the text strings of one language from the resource archive.

Behavior:

- The string table answers for the chosen language afterwards.

Parameters:

- `languageIndex`: language to load.

### Node_OpenResourceArchive

```c
void Node_OpenResourceArchive(u8 *name);
```

Opens a frontend resource archive by name.

Behavior:

- Reads the archive header and sets up the screen, texture and font tables so its resources can be used.

Parameters:

- `name`: archive file name.

### Frontend_TouchTextureEntry

```c
static inline void Frontend_TouchTextureEntry(s32 index, s32 mode);
```

Updates how long a texture stays resident.

Parameters:

- `index`: Texture index.
- `mode`: 1 keeps it ten more frames, 2 keeps it for good and 3 counts one more holder.

### Node_CloseResourceArchive

```c
void Node_CloseResourceArchive(void);
```

Closes the open frontend resource archive.

Behavior:

- Releases the archive's resources and file handle, so no archive resource stays valid.

### Node_EvictExpiredImages

```c
void Node_EvictExpiredImages(void);
```

Frees the texture images that have gone unused for too long.

Behavior:

- Releases each texture whose retention time has passed and which nothing holds. Nothing is freed while resources are set to never free.

### Node_GetImageTexture

```c
s32 Node_GetImageTexture(s32 index, s32 mode);
```

Returns the texture of an archive image, loading it first when needed.

Behavior:

- Hands back a usable texture for the image. A texture already loaded is reused.

Parameters:

- `index`: texture number in the archive.
- `mode`: load mode that decides how long the texture is kept.

Returns: the texture resource.

### Node_LoadTextureIntoOutput

```c
void Node_LoadTextureIntoOutput(s32 index, s32 output);
```

Loads an archive texture into a caller supplied image.

Behavior:

- The output image holds the texture's pixels and palette afterwards. A texture already loaded is copied.

Parameters:

- `index`: texture number in the archive.
- `output`: image that receives the texture.

### Node_UpdateImageReleaseTimers

```c
void Node_UpdateImageReleaseTimers(s32 mode);
```

Counts down the release timers of the loaded texture images.

Behavior:

- Each loaded texture whose timer has run out is freed.

Parameters:

- `mode`: 1 clears every timer first.

### Node_GetBankTileTexture

```c
void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass);
```

Returns the texture of one tile of a font bank for a render pass.

Behavior:

- Hands back a usable tile texture, loading it first when it is not in memory.

Parameters:

- `which`: tile number.
- `group`: font bank.
- `pass`: render pass.

Returns: the tile texture.

### Node_ReleaseChunkImages

```c
void Node_ReleaseChunkImages(s32 index);
```

Frees the loaded images of one font.

Behavior:

- Every loaded page image of the font is released and marked as not loaded.

Parameters:

- `index`: font index.

### Node_AcquireArchiveEntry

```c
void Node_AcquireArchiveEntry(s32 index);
```

Loads one archive buffer entry into memory.

Behavior:

- The entry's data is in memory and its stored addresses are valid afterwards. Entries already loaded gain a reference.

Parameters:

- `index`: buffer entry number.

### Node_ReleaseUnprotectedBuffers

```c
void Node_ReleaseUnprotectedBuffers(s32 force);
```

Frees the archive buffers that nothing protects.

Behavior:

- Releases each unprotected buffer entry and clears it, freeing memory for later loads.

Parameters:

- `force`: nonzero frees them even when protected by the usual rules.

### Node_SkipResourceOperation

```c
void Node_SkipResourceOperation(void);
```

Does nothing.

Behavior:

- Returns at once and changes nothing.

### Node_GetResourceScreenCount

```c
s16 Node_GetResourceScreenCount(void);
```

Returns how many screens the open archive holds.

Behavior:

- Reports the number of screens in the archive.

Returns: screen count.

### Node_GetResourceTextureCount

```c
s16 Node_GetResourceTextureCount(void);
```

Returns how many textures the open archive holds.

Behavior:

- Reports the number of textures in the archive.

Returns: texture count.

### Node_GetResourceFontCount

```c
s16 Node_GetResourceFontCount(void);
```

Returns how many fonts the open archive holds.

Behavior:

- Reports the number of fonts in the archive.

Returns: font count.

### Node_GetFirstResourceScreen

```c
s32 Node_GetFirstResourceScreen(void);
```

Returns the first screen of the open archive.

Behavior:

- Reports which screen the archive starts at.

Returns: first screen value from the archive header.

### Node_GetTextureEntryWidth

```c
s16 Node_GetTextureEntryWidth(s32 index);
```

Returns the width of an archive texture.

Behavior:

- Reports the texture width from the archive table.

Parameters:

- `index`: texture number.

Returns: width in pixels.

### Node_GetTextureEntryHeight

```c
s16 Node_GetTextureEntryHeight(s32 index);
```

Returns the height of an archive texture.

Behavior:

- Reports the texture height from the archive table.

Parameters:

- `index`: texture number.

Returns: height in pixels.

### Node_GetTextureChromaKey

```c
s32 Node_GetTextureChromaKey(s32 index);
```

Returns the chroma key colour of an archive texture.

Behavior:

- Reports the colour that counts as transparent for the texture.

Parameters:

- `index`: texture number.

Returns: chroma key colour.

### Node_ReturnOne

```c
int Node_ReturnOne(void);
```

Reports success.

Behavior:

- Always answers 1 and changes nothing.

Returns: 1.

### Node_ReleaseRetainedImageSlot

```c
void Node_ReleaseRetainedImageSlot(s32 i);
```

Gives up one hold on a texture slot.

Behavior:

- Lowers the slot's hold count. Once nothing holds the slot, its image is freed and the slot is cleared.

Parameters:

- `i`: texture slot number.

### Node_GetFontCharacterHeight

```c
signed char Node_GetFontCharacterHeight(int entry, int index);
```

Returns the height of one character of a font.

Behavior:

- Reports the character height from the font's character table.

Parameters:

- `entry`: character code.
- `index`: font index.

Returns: height in pixels.

### Node_GetFontCharacterPhysicalWidth

```c
signed char Node_GetFontCharacterPhysicalWidth(int entry, int index);
```

Returns the width of one character of a font.

Behavior:

- Reports the character width from the font's character table.

Parameters:

- `entry`: character code.
- `index`: font index.

Returns: width in pixels.

### Node_GetFontBitmapCount

```c
short Node_GetFontBitmapCount(int index);
```

Returns how many bitmaps a font uses.

Behavior:

- Reports the number of glyph bitmaps of the font.

Parameters:

- `index`: font index.

Returns: bitmap count.

### Node_GetFontLetterSpacing

```c
short Node_GetFontLetterSpacing(int index);
```

Returns the space a font leaves between letters.

Behavior:

- Reports the font's letter spacing.

Parameters:

- `index`: font index.

Returns: letter spacing in pixels.

### Node_GetFontVerticalOffset

```c
short Node_GetFontVerticalOffset(int index);
```

Returns the vertical offset of a font.

Behavior:

- Reports how far the font's text sits above or below the baseline.

Parameters:

- `index`: font index.

Returns: vertical offset in pixels.

### Node_GetFontLineHeight

```c
short Node_GetFontLineHeight(int index);
```

Returns the height of a text line in a font.

Behavior:

- Reports the line height of the font.

Parameters:

- `index`: font index.

Returns: line height in pixels.

### Node_ReturnConstantOne

```c
int Node_ReturnConstantOne(void);
```

Reports success.

Behavior:

- Always answers 1 and changes nothing.

Returns: 1.

### Node_ReturnUnitValue

```c
int Node_ReturnUnitValue(void);
```

Reports success.

Behavior:

- Always answers 1 and changes nothing.

Returns: 1.

### Node_ReleaseAllChunkImages

```c
void Node_ReleaseAllChunkImages(void);
```

Frees the loaded images of every font.

Behavior:

- Releases the page images of all fonts. Nothing is freed while resources are set to never free.

### Node_GetStringByIndex

```c
char *Node_GetStringByIndex(s32 index);
```

Returns a text string of the loaded language.

Behavior:

- Gives the string in the language last loaded.

Parameters:

- `index`: string number.

Returns: the string.

### Node_GetResourceLanguageCount

```c
s16 Node_GetResourceLanguageCount(void);
```

Returns how many languages the open archive holds.

Behavior:

- Reports the number of languages in the archive.

Returns: language count.

### Node_LoadLanguageStringsIfAny

```c
void Node_LoadLanguageStringsIfAny(s32 languageIndex);
```

Loads the strings of a language when the archive has any language.

Behavior:

- Loads the language strings. An archive with no languages is left alone.

Parameters:

- `languageIndex`: language to load.

### Node_GetScreenData

```c
void *Node_GetScreenData(s32 index);
```

Returns the widget data of a screen.

Behavior:

- Gives the loaded widget tree of the screen.

Parameters:

- `index`: screen number.

Returns: the screen's widget tree.

### Node_IsValidScreenIndex

```c
s32 Node_IsValidScreenIndex(s32 index);
```

Tells whether a screen number exists in the open archive.

Behavior:

- Accepts only screen numbers the archive holds.

Parameters:

- `index`: screen number.

Returns: nonzero when the number is valid.

### Node_ReleaseReferencedBuffer

```c
void Node_ReleaseReferencedBuffer(s32 i);
```

Gives up one hold on an archive buffer entry.

Behavior:

- Once nothing holds the entry its buffers are freed and the entry is cleared.

Parameters:

- `i`: buffer entry number.

### Node_InitializeResourceState

```c
void Node_InitializeResourceState(void);
```

Resets the resource state before an archive is opened.

Behavior:

- Leaves every buffer entry and texture slot empty.

### Node_ClearResourceInitializationFlag

```c
void Node_ClearResourceInitializationFlag(void);
```

Clears the flag that marks the widget state as changed.

Behavior:

- The widget state counts as unchanged afterwards.

### Node_SetSecondaryBufferMode

```c
void Node_SetSecondaryBufferMode(s32 value);
```

Chooses whether the archive stays resident in memory.

Behavior:

- Later loads follow the chosen mode.

Parameters:

- `value`: nonzero keeps the archive resident and uses secondary buffers.

### Node_AcquireAllResourceTextures

```c
void Node_AcquireAllResourceTextures(void);
```

Loads every buffer entry, texture and font chunk of the open archive. It sets the buffer pool flag, then acquires every buffer pool entry, every resource slot texture in mode 2 and every chunk texture.

Behavior:

- Everything the archive holds is in memory afterwards.

### Node_GetGlyphBuffer

```c
GlyphBuffer *Node_GetGlyphBuffer(s32 index);
```

Returns the glyph record of a font.

Behavior:

- Gives access to the character widths and spacing of the font.

Parameters:

- `index`: font index.

Returns: the font's glyph record.

### Node_ReleaseUnretainedTextureEntries

```c
void Node_ReleaseUnretainedTextureEntries(void);
```

Frees the texture entries that nothing holds.

Behavior:

- Every texture with no hold is released and its slot cleared.

### Node_UpdateWidgetTextureRetention

```c
void Node_UpdateWidgetTextureRetention(Widget *widget, s32 load, s32 siblings);
```

Loads or releases the textures a widget uses.

Behavior:

- The widget's textures are held in memory or given up, so they are ready when it draws.

Parameters:

- `widget`: widget whose textures change.
- `load`: nonzero loads the textures, zero releases them.
- `siblings`: nonzero applies the change to the siblings too.

### Node_ClampListCursorAndScroll

```c
void Node_ClampListCursorAndScroll(List *list);
```

Keeps a list cursor inside its range and in view.

Behavior:

- The cursor sits between its minimum and maximum, and the view scrolls so the cursor stays visible.

Parameters:

- `list`: list widget.

### Node_ConfigureScrolledTableCell

```c
void Node_ConfigureScrolledTableCell(sm_dllistbox *table, sm_dltext *cell, u32 row, u32 col);
```

Prepares the text widget of one visible cell of a scrolled table.

Behavior:

- The cell widget sits at its place in the table and uses the normal or highlight colours.

Parameters:

- `table`: table widget.
- `cell`: text widget that shows the cell.
- `row`: row number.
- `col`: column number.

### Node_DispatchTypedWidgetEvent

```c
s32 Node_DispatchTypedWidgetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Routes an event to the handler registered for it.

Behavior:

- Runs the first handler that matches the event for this widget. Handlers that name the wildcard kind accept any widget.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event code.
- `eventData0`: first event argument.
- `eventData1`: second event argument.
- `eventData2`: third event argument.

Returns: result of the handler, or 0 when none matches.

### Node_DrawGridListCells

```c
void Node_DrawGridListCells(GridList *gridList, sm_dldc style);
```

Draws every visible cell of a grid list.

Behavior:

- Shows each cell as text at its place in the grid.

Parameters:

- `gridList`: grid list widget.
- `style`: draw context with the style.

### Node_CreateGridListFromWidget

```c
s32 Node_CreateGridListFromWidget(s32 widgetResourceId, u8 cellWidth, u8 cellHeight, u8 columnCount, u8 rowCount, u8 initialColumn, u8 initialRow);
```

Replaces a widget with a grid list of cells.

Behavior:

- Builds an empty grid of the given size in the widget's place in the tree.

Parameters:

- `widgetResourceId`: resource id of the widget to replace.
- `cellWidth`: cell width.
- `cellHeight`: cell height.
- `columnCount`: number of columns.
- `rowCount`: number of rows.
- `initialColumn`: column the cursor starts in.
- `initialRow`: row the cursor starts in.

Returns: the new grid list.

### Node_SetGridCellValues

```c
void Node_SetGridCellValues(s32 identifier, s32 row, s32 column, s32 first, s32 second);
```

Stores two values in one cell of a grid list.

Behavior:

- The cell holds the two values afterwards.

Parameters:

- `identifier`: resource id of the grid list.
- `row`: cell row.
- `column`: cell column.
- `first`: first value.
- `second`: second value.

### Node_GetGridCellValues

```c
void Node_GetGridCellValues(s32 identifier, s32 row, s32 column, s32 *first, s32 *second);
```

Reads the two values of one cell of a grid list.

Behavior:

- Gives back the values stored in the cell.

Parameters:

- `identifier`: resource id of the grid list.
- `row`: cell row.
- `column`: cell column.
- `first`: receives the first value.
- `second`: receives the second value.

### Node_SetGridForegroundColors

```c
void Node_SetGridForegroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

Sets the text colour of a grid list.

Behavior:

- Cells of the grid draw their text in the new colour.

Parameters:

- `identifier`: resource id of the grid list.
- `first`: red.
- `second`: green.
- `third`: blue.

### Node_SetGridBackgroundColors

```c
void Node_SetGridBackgroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

Sets the background colour of a grid list.

Behavior:

- Cells of the grid draw on the new background colour.

Parameters:

- `identifier`: resource id of the grid list.
- `first`: red.
- `second`: green.
- `third`: blue.

### Node_SetGridDimensionArrays

```c
void Node_SetGridDimensionArrays(s32 identifier, s32 first, s32 second);
```

Sets the two per cell size arrays of a grid list.

Behavior:

- The grid uses the given arrays for its cell sizes.

Parameters:

- `identifier`: resource id of the grid list.
- `first`: first array.
- `second`: second array.

### Node_GetGridSelection

```c
void Node_GetGridSelection(s32 identifier, s32 *first, s32 *second);
```

Reads the selected cell of a grid list.

Behavior:

- Gives back where the cursor sits in the grid.

Parameters:

- `identifier`: resource id of the grid list.
- `first`: receives the selected column.
- `second`: receives the selected row.

### Node_SelectPreviousGridRow

```c
s32 Node_SelectPreviousGridRow(List *list, void *second, void *third, s32 active);
```

Moves the grid cursor up one row.

Behavior:

- Moves the cursor up unless it is at the first row, keeps it in view and consumes the event.

Parameters:

- `list`: grid list widget.
- `second`: unused event argument.
- `third`: unused event argument.
- `active`: nonzero when the list has focus.

Returns: 0.

### Node_SelectNextGridRow

```c
s32 Node_SelectNextGridRow(List *list, void *second, void *third, s32 active);
```

Moves the grid cursor down one row.

Behavior:

- Moves the cursor down unless it is at the last row, keeps it in view and consumes the event.

Parameters:

- `list`: grid list widget.
- `second`: unused event argument.
- `third`: unused event argument.
- `active`: nonzero when the list has focus.

Returns: 0.

### Node_SelectPreviousGridColumn

```c
s32 Node_SelectPreviousGridColumn(List *list, void *second, void *third, s32 active);
```

Moves the grid cursor left one column.

Behavior:

- Moves the cursor left unless it is at the first column, keeps it in view and consumes the event.

Parameters:

- `list`: grid list widget.
- `second`: unused event argument.
- `third`: unused event argument.
- `active`: nonzero when the list has focus.

Returns: 0.

### Node_SelectNextGridColumn

```c
s32 Node_SelectNextGridColumn(List *list, void *second, void *third, s32 active);
```

Moves the grid cursor right one column.

Behavior:

- Moves the cursor right unless it is at the last column, keeps it in view and consumes the event.

Parameters:

- `list`: grid list widget.
- `second`: unused event argument.
- `third`: unused event argument.
- `active`: nonzero when the list has focus.

Returns: 0.

### Node_DestroyGridList

```c
s32 Node_DestroyGridList(struct ObjectFrontendDestroyGridList *object);
```

Frees a grid list and its cells.

Behavior:

- The grid list and its cell table are released and must not be used afterwards.

Parameters:

- `object`: grid list to free.

Returns: 0.

---

## Related

- Uses: [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [type_text_event_table](../../Include/Data/Ui/type_text_event_table.md), [archivedata](../../Include/Frontend/archivedata.md), [node_layouts](../../Include/Frontend/node_layouts.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md), [types](../../Include/types.md), [N64_Eng](../Ui/Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
