<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model.md) | [Up](../../Home.md) | [Next](nodepair.md)

# node

Source: `Source/Frontend/node.c`

## Data

### struct Texture

```c
struct Texture
```

No docblock yet.

### struct TextureSlot

```c
struct TextureSlot
```

No docblock yet.

### struct Tile

```c
struct Tile
```

No docblock yet.

### struct BankImage

```c
struct BankImage
```

No docblock yet.

### struct Bank

```c
struct Bank
```

No docblock yet.

## Functions

### Node_FindWidgetByResourceId

```c
MenuWidget *Node_FindWidgetByResourceId(void *root, s32 identifier);
```

No docblock yet.

### Node_FindWidgetPredecessor

```c
struct Tree *Node_FindWidgetPredecessor(struct Tree *node, s32 id);
```

No docblock yet.

### Node_ReplaceWidgetLinks

```c
void Node_ReplaceWidgetLinks(NodeFrontendReplaceWidgetLinks *node, NodeFrontendReplaceWidgetLinks *parent, NodeFrontendReplaceWidgetLinks *oldWidget, NodeFrontendReplaceWidgetLinks *newWidget);
```

No docblock yet.

### findPredecessor

```c
static inline struct Tree *findPredecessor(struct Tree *node, s32 id);
```

No docblock yet.

### Node_InsertWidgetBefore

```c
void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added);
```

No docblock yet.

### Node_ResolveWidgetResourceReference

```c
static inline void Node_ResolveWidgetResourceReference(UiWidget *widget);
```

No docblock yet.

### Node_WrapNodeInParent

```c
void Node_WrapNodeInParent(struct Tree *node, struct Tree *added);
```

No docblock yet.

### Node_ReplaceNodeRefs

```c
void Node_ReplaceNodeRefs(WidgetReferenceNodeView *node, void *from, void *to);
```

No docblock yet.

### Node_SwapWidgetTreePositions

```c
void Node_SwapWidgetTreePositions(WidgetTreePositionView *a, WidgetTreePositionView *b);
```

No docblock yet.

### Node_MeasureTextPrefix

```c
s32 Node_MeasureTextPrefix(s32 font, u8 *text, s32 length);
```

No docblock yet.

### Node_SetRecordBytePair

```c
void Node_SetRecordBytePair(struct Pair2C *record, u8 first, u8 second);
```

No docblock yet.

### Node_SetArchiveHandle

```c
void Node_SetArchiveHandle(void *object, int value);
```

Stores the archive handle of the object.

### Node_AssignArchiveHandle

```c
void Node_AssignArchiveHandle(void *object, int value);
```

Stores the archive handle of the object; identical to Node_SetArchiveHandle.

### Node_SetRecordValueQuad

```c
void Node_SetRecordValueQuad(struct WidgetRecordValueQuadView *record, s32 first, s32 second, s32 third, s32 fourth);
```

No docblock yet.

### Node_DrawButtonImage

```c
void Node_DrawButtonImage(ButtonWidget *widget, sm_dldc args);
```

No docblock yet.

### Node_DrawClippedChildren

```c
void Node_DrawClippedChildren(WidgetLayout *widget, sm_dldc args);
```

No docblock yet.

### Node_ClampRectToClip

```c
s32 Node_ClampRectToClip(struct WidgetRect *rect, struct WidgetRect *clip);
```

No docblock yet.

### Node_SetDisplayClipBounds

```c
void Node_SetDisplayClipBounds(s32 width, s32 height);
```

No docblock yet.

### Node_NoOperation

```c
void Node_NoOperation(void);
```

Perform no work.

### Node_CompareRecordShortValues

```c
int Node_CompareRecordShortValues(struct TextSpriteGlyphKey *a, struct TextSpriteGlyphKey *b);
```

No docblock yet.

### Node_ReleaseActiveChunkImages

```c
void Node_ReleaseActiveChunkImages(void);
```

No docblock yet.

### Node_RelocateWidgetTree

```c
void Node_RelocateWidgetTree(UiWidget *widget, s32 base, s32 old);
```

No docblock yet.

### Node_LoadLanguageStrings

```c
void Node_LoadLanguageStrings(s32 languageIndex);
```

No docblock yet.

### Node_OpenResourceArchive

```c
void Node_OpenResourceArchive(u8 *name);
```

No docblock yet.

### Frontend_TouchTextureEntry

```c
static inline void Frontend_TouchTextureEntry(s32 index, s32 mode);
```

No docblock yet.

### Node_CloseResourceArchive

```c
void Node_CloseResourceArchive(void);
```

No docblock yet.

### Node_EvictExpiredImages

```c
void Node_EvictExpiredImages(void);
```

No docblock yet.

### Node_GetImageTexture

```c
s32 Node_GetImageTexture(s32 index, s32 mode);
```

No docblock yet.

### Node_LoadTextureIntoOutput

```c
void Node_LoadTextureIntoOutput(s32 index, s32 output);
```

No docblock yet.

### Node_UpdateImageReleaseTimers

```c
void Node_UpdateImageReleaseTimers(s32 mode);
```

No docblock yet.

### Node_GetBankTileTexture

```c
void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass);
```

No docblock yet.

### Node_ReleaseChunkImages

```c
void Node_ReleaseChunkImages(s32 index);
```

No docblock yet.

### Node_AcquireArchiveEntry

```c
void Node_AcquireArchiveEntry(s32 index);
```

No docblock yet.

### Node_ReleaseUnprotectedBuffers

```c
void Node_ReleaseUnprotectedBuffers(s32 force);
```

No docblock yet.

### Node_SkipResourceOperation

```c
void Node_SkipResourceOperation(void);
```

Perform no work.

### Node_GetResourceScreenCount

```c
s16 Node_GetResourceScreenCount(void);
```

No docblock yet.

### Node_GetResourceTextureCount

```c
s16 Node_GetResourceTextureCount(void);
```

No docblock yet.

### Node_GetResourceFontCount

```c
s16 Node_GetResourceFontCount(void);
```

No docblock yet.

### Node_GetFirstResourceScreen

```c
s32 Node_GetFirstResourceScreen(void);
```

No docblock yet.

### Node_GetTextureEntryWidth

```c
s16 Node_GetTextureEntryWidth(s32 index);
```

No docblock yet.

### Node_GetTextureEntryHeight

```c
s16 Node_GetTextureEntryHeight(s32 index);
```

No docblock yet.

### Node_GetTextureChromaKey

```c
s32 Node_GetTextureChromaKey(s32 index);
```

No docblock yet.

### Node_ReturnOne

```c
int Node_ReturnOne(void);
```

Report success.

### Node_ReleaseRetainedImageSlot

```c
void Node_ReleaseRetainedImageSlot(s32 i);
```

No docblock yet.

### Node_GetFontCharacterHeight

```c
signed char Node_GetFontCharacterHeight(int entry, int index);
```

No docblock yet.

### Node_GetFontCharacterPhysicalWidth

```c
signed char Node_GetFontCharacterPhysicalWidth(int entry, int index);
```

No docblock yet.

### Node_GetFontBitmapCount

```c
short Node_GetFontBitmapCount(int index);
```

No docblock yet.

### Node_GetFontLetterSpacing

```c
short Node_GetFontLetterSpacing(int index);
```

No docblock yet.

### Node_GetFontVerticalOffset

```c
short Node_GetFontVerticalOffset(int index);
```

No docblock yet.

### Node_GetFontLineHeight

```c
short Node_GetFontLineHeight(int index);
```

No docblock yet.

### Node_ReturnConstantOne

```c
int Node_ReturnConstantOne(void);
```

Report success.

### Node_ReturnUnitValue

```c
int Node_ReturnUnitValue(void);
```

Report success.

### Node_ReleaseAllChunkImages

```c
void Node_ReleaseAllChunkImages(void);
```

No docblock yet.

### Node_GetStringByIndex

```c
char *Node_GetStringByIndex(s32 index);
```

No docblock yet.

### Node_GetResourceLanguageCount

```c
s16 Node_GetResourceLanguageCount(void);
```

No docblock yet.

### Node_LoadLanguageStringsIfAny

```c
void Node_LoadLanguageStringsIfAny(s32 languageIndex);
```

No docblock yet.

### Node_GetScreenData

```c
void *Node_GetScreenData(s32 index);
```

No docblock yet.

### Node_IsValidScreenIndex

```c
s32 Node_IsValidScreenIndex(s32 index);
```

No docblock yet.

### Node_ReleaseReferencedBuffer

```c
void Node_ReleaseReferencedBuffer(s32 i);
```

No docblock yet.

### Node_InitializeResourceState

```c
void Node_InitializeResourceState(void);
```

No docblock yet.

### Node_ClearResourceInitializationFlag

```c
void Node_ClearResourceInitializationFlag(void);
```

No docblock yet.

### Node_SetSecondaryBufferMode

```c
void Node_SetSecondaryBufferMode(s32 value);
```

No docblock yet.

### Node_AcquireAllResourceTextures

```c
void Node_AcquireAllResourceTextures(void);
```

No docblock yet.

### Node_GetGlyphBuffer

```c
GlyphBuffer *Node_GetGlyphBuffer(s32 index);
```

No docblock yet.

### Node_ReleaseUnretainedTextureEntries

```c
void Node_ReleaseUnretainedTextureEntries(void);
```

No docblock yet.

### Node_UpdateWidgetTextureRetention

```c
void Node_UpdateWidgetTextureRetention(WidgetTextureRetentionView *widget, s32 load, s32 siblings);
```

No docblock yet.

### Node_ClampListCursorAndScroll

```c
void Node_ClampListCursorAndScroll(List *list);
```

No docblock yet.

### Node_ConfigureScrolledTableCell

```c
void Node_ConfigureScrolledTableCell(sm_dllistbox *table, sm_dltext *cell, u32 row, u32 col);
```

No docblock yet.

### Node_DispatchTypedWidgetEvent

```c
s32 Node_DispatchTypedWidgetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

No docblock yet.

### Node_DrawGridListCells

```c
void Node_DrawGridListCells(GridList *gridList, sm_dldc style);
```

No docblock yet.

### Node_CreateGridListFromWidget

```c
s32 Node_CreateGridListFromWidget(s32 widgetResourceId, u8 cellWidth, u8 cellHeight, u8 columnCount, u8 rowCount, u8 initialColumn, u8 initialRow);
```

No docblock yet.

### Node_SetGridCellValues

```c
void Node_SetGridCellValues(s32 identifier, s32 row, s32 column, s32 first, s32 second);
```

No docblock yet.

### Node_GetGridCellValues

```c
void Node_GetGridCellValues(s32 identifier, s32 row, s32 column, s32 *first, s32 *second);
```

No docblock yet.

### Node_SetGridForegroundColors

```c
void Node_SetGridForegroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

No docblock yet.

### Node_SetGridBackgroundColors

```c
void Node_SetGridBackgroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

No docblock yet.

### Node_SetGridDimensionArrays

```c
void Node_SetGridDimensionArrays(s32 identifier, s32 first, s32 second);
```

No docblock yet.

### Node_GetGridSelection

```c
void Node_GetGridSelection(s32 identifier, s32 *first, s32 *second);
```

No docblock yet.

### Node_SelectPreviousGridRow

```c
s32 Node_SelectPreviousGridRow(List *list, void *second, void *third, s32 active);
```

No docblock yet.

### Node_SelectNextGridRow

```c
s32 Node_SelectNextGridRow(List *list, void *second, void *third, s32 active);
```

No docblock yet.

### Node_SelectPreviousGridColumn

```c
s32 Node_SelectPreviousGridColumn(List *list, void *second, void *third, s32 active);
```

No docblock yet.

### Node_SelectNextGridColumn

```c
s32 Node_SelectNextGridColumn(List *list, void *second, void *third, s32 active);
```

No docblock yet.

### Node_DestroyGridList

```c
s32 Node_DestroyGridList(struct ObjectFrontendDestroyGridList *object);
```

No docblock yet.

---

## Related

- Uses: [widget_texture_retention](../../Include/Common/widget_texture_retention.md), [type_text_event_table](../../Include/Data/Ui/type_text_event_table.md), [archivedata](../../Include/Frontend/archivedata.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md), [N64_Eng](../Ui/Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
