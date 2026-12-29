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

Looks up a widget by resource id anywhere in a widget tree.

Behavior:

- Walks the sibling list from root, searching each widget's children before moving to the next sibling, and stops at the first match. Changes nothing.

Parameters:

- `root`: first widget of the sibling list to search; MAY be null.
- `identifier`: resource id to look for; only the low 16 bits are used.

Returns: the first matching widget in depth first order, or null when none matches.

### Node_FindWidgetPredecessor

```c
struct Tree *Node_FindWidgetPredecessor(struct Tree *node, s32 id);
```

Looks up the widget whose next sibling carries a given id, so that the sibling list can be relinked.

Behavior:

- Walks the sibling list from node, testing each widget's next sibling and then searching its children depth first. Changes nothing.

Parameters:

- `node`: first widget of the sibling list to search; MAY be null.
- `id`: resource id of the widget whose predecessor is wanted; only the low 16 bits are used.

Returns: the sibling just before the match, or null. A first child has no predecessor and is never reported as one.

### Node_ReplaceWidgetLinks

```c
void Node_ReplaceWidgetLinks(NodeFrontendReplaceWidgetLinks *node, NodeFrontendReplaceWidgetLinks *parent, NodeFrontendReplaceWidgetLinks *oldWidget, NodeFrontendReplaceWidgetLinks *newWidget);
```

Repoints every tree link from one widget to its replacement throughout a widget tree.

Behavior:

- Recurses over siblings and children. Rewrites each parent, next sibling and first child link that names oldWidget to newWidget. When the walk reaches oldWidget itself, copies its three links into newWidget.

Parameters:

- `node`: first widget to scan; MAY be null.
- `parent`: passed down the sibling recursion; no link is read from or written through it.
- `oldWidget`: widget being replaced; it MUST be in the scanned tree for newWidget to inherit its links.
- `newWidget`: widget that takes its place; it MUST NOT be null when oldWidget is in the tree.

### findPredecessor

```c
static inline struct Tree *findPredecessor(struct Tree *node, s32 id);
```

Inline copy of Node_FindWidgetPredecessor used by the tree editing functions, which recurses through that function for children.

Behavior:

- Walks the sibling list from node and searches children depth first. Changes nothing.

Parameters:

- `node`: first widget to search; MAY be null.
- `id`: resource id of the sibling to find; only the low 16 bits are used.

Returns: the widget just before the match, or null when there is none.

### Node_InsertWidgetBefore

```c
void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added);
```

Pointer hazard: When node is not the first child and the id search finds no predecessor, a null pointer is written through.

Splices a new widget into the tree immediately ahead of an existing one.

Behavior:

- Gives added the same parent as node, sets node as its next sibling and clears its child link. Makes added the parent's first child when node was, and otherwise links it after the predecessor found by node's id.

Parameters:

- `node`: widget the new one goes in front of; it MUST have a parent.
- `added`: widget to insert; its parent, next and child links are overwritten.

### Node_ResolveWidgetResourceReference

```c
static inline void Node_ResolveWidgetResourceReference(UiWidget *widget);
```

Converts the first three value words of a button widget from packed screen references into addresses.

Behavior:

- Splits each nonzero word into a screen number (high 16 bits) and byte offset (low 16 bits) and replaces it with the screen's data address plus the offset. A screen that is not resident is acquired first and flagged protected in the screen flags.

Parameters:

- `widget`: widget whose words 0 to 2 are rewritten; they MUST still hold packed references.

Note: A zero word is left as zero, so offset 0 of screen 0 cannot be referenced.

### Node_WrapNodeInParent

```c
void Node_WrapNodeInParent(struct Tree *node, struct Tree *added);
```

Pointer hazard: When node is not the first child and the id search finds no predecessor, a null pointer is written through.

Slips a wrapper widget between a widget and its parent.

Behavior:

- Gives added the node's parent, next sibling and place in the sibling list, and makes node its only child. Clears the node's next link and its x and y position.

Parameters:

- `node`: widget that becomes the child; it MUST have a parent.
- `added`: wrapper widget; its parent, next and child links are overwritten.

### Node_ReplaceNodeRefs

```c
void Node_ReplaceNodeRefs(MenuWidget *node, void *from, void *to);
```

Repoints the data references held by widgets from one object to another across a widget tree.

Behavior:

- Recurses over siblings and children. In widgets flagged 0x10 it rewrites any of the four words at offsets 0x2C to 0x38 equal to from, and in widgets of kind 2 it rewrites the pointer at 0x44. Parent, sibling and child links are not touched.

Parameters:

- `node`: first widget to scan; MAY be null.
- `from`: address to replace.
- `to`: address written in its place.

### Node_SwapWidgetTreePositions

```c
void Node_SwapWidgetTreePositions(WidgetTreeNode *a, WidgetTreeNode *b);
```

Pointer hazard: Before swapping, it walks up from a until it meets a widget of type 2. A tree without one dereferences a null parent.

Exchanges the positions of two widgets in the widget tree.

Behavior:

- Relinks each widget's predecessor or parent to the other widget, then swaps the two parent and next sibling links. Children and screen positions stay with their widget.

Parameters:

- `a`: first widget; it MUST have a parent.
- `b`: second widget; it MUST have a parent.

### Node_MeasureTextPrefix

```c
s32 Node_MeasureTextPrefix(s32 font, u8 *text, s32 length);
```

Computes the pixel width of the leading characters of a string as drawn in a font.

Behavior:

- Sums the glyph widths of the first length characters and adds the font's letter spacing times length minus 1. Changes nothing.

Parameters:

- `font`: font index in the open archive.
- `text`: string to measure; its first length bytes MUST be 32 or above.
- `length`: number of characters to measure; SHOULD be at least 1.

Returns: width in pixels.

Note: A length of 0 or less yields the letter spacing times length minus 1, not 0.

### Node_SetRecordBytePair

```c
void Node_SetRecordBytePair(struct Pair2C *record, u8 first, u8 second);
```

Writes the two adjacent option bytes at offset 0x2C of a record.

Behavior:

- Stores first at offset 0x2C and second at offset 0x2D.

Parameters:

- `record`: record to change.
- `first`: byte stored at offset 0x2C.
- `second`: byte stored at offset 0x2D.

### Node_SetArchiveHandle

```c
void Node_SetArchiveHandle(void *object, int value);
```

Writes the data word at offset 0x2C of a widget, which is the image number on an image widget.

Behavior:

- Stores value in the widget. No texture is loaded or released.

Parameters:

- `object`: widget to change.
- `value`: word to store.

### Node_AssignArchiveHandle

```c
void Node_AssignArchiveHandle(void *object, int value);
```

Second entry point with the same effect as Node_SetArchiveHandle.

Behavior:

- Stores value in the word at offset 0x2C of the widget. No texture is loaded or released.

Parameters:

- `object`: widget to change.
- `value`: word to store.

### Node_SetRecordValueQuad

```c
void Node_SetRecordValueQuad(struct UiWidget *record, s32 first, s32 second, s32 third, s32 fourth);
```

Writes all four data words of a widget at once.

Behavior:

- Stores the values in the widget's words 0 to 3, starting at offset 0x2C.

Parameters:

- `record`: widget to change.
- `first`: value for word 0.
- `second`: value for word 1.
- `third`: value for word 2.
- `fourth`: value for word 3.

### Node_DrawButtonImage

```c
void Node_DrawButtonImage(DraftWidget *widget, sm_dldc args);
```

Renders the image of a button that matches its interaction state.

Behavior:

- Picks the pressed image when draw flag 0x100 is set, else the highlighted image for flag 0x40, else the normal one. Draws it shifted back by the image's own offset times the draw scale. Draws nothing when the widget bounds are rejected or that image is null.

Parameters:

- `widget`: button widget with its normal, selected and disabled images.
- `args`: draw context passed by value: position, scale and state flags.

### Node_DrawClippedChildren

```c
void Node_DrawClippedChildren(WidgetLayout *widget, sm_dldc args);
```

Renders the children of a window widget, confining them to the window when its flag 0x200 is set.

Behavior:

- Clears the frontend render state initialized flag. When the window bounds are accepted, draws the visible child list. With flag 0x200 it narrows the global clip rectangle to the window for the draw and restores it afterwards.

Parameters:

- `widget`: window widget.
- `args`: draw context passed by value and handed on to the children.

Note: Nothing is drawn when the window and the current clip rectangle do not overlap.

### Node_ClampRectToClip

```c
s32 Node_ClampRectToClip(struct WidgetRect *rect, struct WidgetRect *clip);
```

Intersects a rectangle with a clip rectangle in place.

Behavior:

- Narrows each edge of rect to clip. When the overlap is empty on an axis, forces that axis to span one unit.

Parameters:

- `rect`: rectangle to narrow.
- `clip`: rectangle to stay within.

Returns: 1 when the two overlap, 0 when either axis had to be forced.

### Node_SetDisplayClipBounds

```c
void Node_SetDisplayClipBounds(s32 width, s32 height);
```

Establishes the drawable area for a screen of the given size.

Behavior:

- Stores width - 1 and height - 1 as the frontend viewport limits and sets the frontend clip rectangle from (0, 0) to those limits.

Parameters:

- `width`: screen width in pixels.
- `height`: screen height in pixels.

### Node_NoOperation

```c
void Node_NoOperation(void);
```

Empty hook that the screen manager calls during teardown.

Behavior:

- Returns at once and changes nothing.

### Node_CompareRecordShortValues

```c
int Node_CompareRecordShortValues(struct TextSprite *a, struct TextSprite *b);
```

Sort comparator that orders glyph keys by their unsigned halfword at offset 0x14.

Behavior:

- Changes nothing.

Parameters:

- `a`: first record.
- `b`: second record.

Returns: the first value minus the second: negative, zero or positive.

### Node_ReleaseActiveChunkImages

```c
void Node_ReleaseActiveChunkImages(void);
```

Evicts the cached glyph images of every font that is currently in use.

Behavior:

- For each active font with a nonzero use count, releases every loaded glyph image, clears its flags and timer and lowers the use count. A font whose count reaches 0 has its bitmap buffer freed and is marked inactive, so it reloads on next use.

### Node_RelocateWidgetTree

```c
void Node_RelocateWidgetTree(UiWidget *widget, s32 base, s32 old);
```

Rebases every address in a freshly loaded screen so that it points into its current memory block.

Behavior:

- Walks siblings and children, adding base - old to the parent, child, next and data pointers. Clears out of range image numbers, sets flag 0x800 on type 2 widgets, zeroes word 3 of type 4 widgets and resolves the packed references of type 8 widgets, which MAY load further screens.

Parameters:

- `widget`: first widget of the list; MAY be null.
- `base`: address the screen data now sits at.
- `old`: value the stored addresses are relative to.

Note: A type 2 widget with neither siblings nor children has its parent word cleared instead of rebased.

### Node_LoadLanguageStrings

```c
void Node_LoadLanguageStrings(s32 languageIndex);
```

Pointer hazard: Reads through the stream handle in the resource state and neither opens nor closes it, so the caller's archive stream MUST be valid.

Replaces the in memory string table with that of one language from the open archive.

Behavior:

- Frees the previous string buffer and pointer table, reads the language's section into a new buffer and builds a pointer to the start of each zero terminated string.

Parameters:

- `languageIndex`: language number, from 0 up to the archive's language count minus 1; not range checked.

Note: Strings previously returned by Node_GetStringByIndex become invalid.

### Node_OpenResourceArchive

```c
void Node_OpenResourceArchive(u8 *name);
```

Mounts the frontend resource archive and builds the tables through which its textures, strings, screens and fonts are reached.

Behavior:

- Reads the header, allocates the texture, language, screen and font tables, loads the strings of language 0 and each font's glyph metrics and palettes, records the archive name and closes the file. Screen data and textures are loaded later on demand.

Parameters:

- `name`: archive file name, a zero terminated string that is copied into the resource state.

Note: The pristine screen copies used by resident mode are only allocated when that mode is already on.

### Frontend_TouchTextureEntry

```c
static inline void Frontend_TouchTextureEntry(s32 index, s32 mode);
```

Records one use of a cached texture so that eviction knows how long to keep it.

Behavior:

- Mode 1 sets the expiry to the current frame plus 10 unless pinned, mode 2 pins it with an expiry of -1 and mode 3 adds one hold. Other modes change nothing.

Parameters:

- `index`: texture number in the archive.
- `mode`: 1, 2 or 3.

### Node_CloseResourceArchive

```c
void Node_CloseResourceArchive(void);
```

Unmounts the frontend resource archive and frees everything that was loaded from it.

Behavior:

- Releases textures, glyph images and screen buffers, closes the stream if open, frees every table and zeroes the whole resource state.

Note: Pointers to strings, screens, fonts and textures of the archive MUST NOT be used afterwards.

### Node_EvictExpiredImages

```c
void Node_EvictExpiredImages(void);
```

Per frame housekeeping that reclaims cached textures and glyph images whose time has run out.

Behavior:

- Releases the first loaded, unheld, unpinned texture that has expired and returns. With none, releases expired glyph images of active fonts, returning after one while that font still has others in use; an emptied font is unloaded. Does nothing while resources are set never to free.

### Node_GetImageTexture

```c
s32 Node_GetImageTexture(s32 index, s32 mode);
```

Provides the video memory image of an archive texture, loading it from the archive on first use.

Behavior:

- A loaded texture is only touched. Otherwise opens the archive, reads pixels and palette, records the chroma key, builds the image, marks the texture loaded and closes the file. Both paths apply the retention mode.

Parameters:

- `index`: texture number in the archive; not range checked.
- `mode`: 1 keeps it ten more frames, 2 pins it, 3 adds a hold that MUST be released with Node_ReleaseRetainedImageSlot.

Returns: address of the texture's owned image.

Note: Row stride is derived only for 4, 8 and 16 bit textures; for other depths the computed pixel size is 0.

### Node_LoadTextureIntoOutput

```c
void Node_LoadTextureIntoOutput(s32 index, s32 output);
```

Original bug: The palette is allocated at two bytes per colour but scanned as 32 bit words, which reads past the end of the buffer.

Decodes an archive texture into an image owned by the caller, leaving the texture cache unchanged.

Behavior:

- Copies the cached image when the texture is loaded. Otherwise opens the archive, reads pixels and palette into new buffers that the output owns, records the chroma key and closes the file.

Parameters:

- `index`: texture number in the archive; not range checked.
- `output`: address of the image record to fill; the caller MUST release it.

### Node_UpdateImageReleaseTimers

```c
void Node_UpdateImageReleaseTimers(s32 mode);
```

Drops one hold from every unpinned texture, freeing those that have none left.

Behavior:

- For each texture not pinned at -1, lowers a positive hold count by one; at zero, releases its image if loaded and clears its expiry. Mode 1 first clears all expiries and holds, which frees every loaded texture.

Parameters:

- `mode`: 1 to free everything including pinned textures; any other value for a single countdown step.

### Node_GetBankTileTexture

```c
void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass);
```

Provides the texture of one glyph of a font for a render style, loading it on first use.

Behavior:

- A loaded glyph has its expiry moved ten frames ahead. Otherwise reads the font's whole bitmap data on its first use, builds the texture with the style's palette, marks the glyph loaded and raises the font's use count.

Parameters:

- `which`: glyph number, 0 to 95.
- `group`: font index in the open archive.
- `pass`: palette and glyph slot set to use, below the font's bitmap count.

Returns: the glyph texture, or null when the glyph has a zero width or height field.

Note: The first load swizzles oversized glyphs in place in the shared bitmap data.

### Node_ReleaseChunkImages

```c
void Node_ReleaseChunkImages(s32 index);
```

Unloads one font's bitmaps and cached glyph images.

Behavior:

- Releases every loaded glyph image in each of the font's slot sets, frees the bitmap buffer, clears the 96 glyph data pointers and marks the font inactive.

Parameters:

- `index`: font index in the open archive.

Note: The font's in use count is left unchanged.

### Node_AcquireArchiveEntry

```c
void Node_AcquireArchiveEntry(s32 index);
```

Pointer hazard: Never free mode restores from the pristine copy, which exists only when resident mode was on.

Takes a reference on a screen and ensures its widget data is resident and relocated.

Behavior:

- Raises the screen's reference count. In never free mode a resident screen is restored from its pristine copy and relocated. A screen that is absent is read from the archive, copied when resident mode is on and relocated.

Parameters:

- `index`: screen number; not range checked. Release with Node_ReleaseReferencedBuffer.

### Node_ReleaseUnprotectedBuffers

```c
void Node_ReleaseUnprotectedBuffers(s32 force);
```

Purges resident screens regardless of how many references they hold.

Behavior:

- Frees each resident screen that is not flagged protected, plus its pristine copy in resident mode, and zeroes its reference count.

Parameters:

- `force`: nonzero purges protected screens too.

### Node_SkipResourceOperation

```c
void Node_SkipResourceOperation(void);
```

Empty placeholder in the resource interface.

Behavior:

- Returns at once and changes nothing.

### Node_GetResourceScreenCount

```c
s16 Node_GetResourceScreenCount(void);
```

Reports the number of screens in the open archive.

Behavior:

- Reads the resource state only.

Returns: screen count.

### Node_GetResourceTextureCount

```c
s16 Node_GetResourceTextureCount(void);
```

Reports the number of textures in the open archive.

Behavior:

- Reads the resource state only.

Returns: texture count.

### Node_GetResourceFontCount

```c
s16 Node_GetResourceFontCount(void);
```

Reports the number of fonts in the open archive.

Behavior:

- Reads the resource state only.

Returns: font count.

### Node_GetFirstResourceScreen

```c
s32 Node_GetFirstResourceScreen(void);
```

Names the screen the archive designates as its entry point.

Behavior:

- Reads the archive header only.

Returns: the header's first screen number.

### Node_GetTextureEntryWidth

```c
s16 Node_GetTextureEntryWidth(s32 index);
```

Looks up the width of an archive texture without loading it.

Behavior:

- Reads the texture table only.

Parameters:

- `index`: texture number; not range checked.

Returns: width in pixels.

### Node_GetTextureEntryHeight

```c
s16 Node_GetTextureEntryHeight(s32 index);
```

Looks up the height of an archive texture without loading it.

Behavior:

- Reads the texture table only.

Parameters:

- `index`: texture number; not range checked.

Returns: height in pixels.

### Node_GetTextureChromaKey

```c
s32 Node_GetTextureChromaKey(s32 index);
```

Looks up the transparent colour recorded when a texture was last loaded.

Behavior:

- Reads the chroma key table only.

Parameters:

- `index`: texture number; not range checked. The texture SHOULD have been loaded first.

Returns: the first transparent palette value, or 0xFF000000 for a palette without one.

### Node_ReturnOne

```c
int Node_ReturnOne(void);
```

Constant stub that always reports success.

Behavior:

- Changes nothing.

Returns: always 1.

### Node_ReleaseRetainedImageSlot

```c
void Node_ReleaseRetainedImageSlot(s32 i);
```

Gives up one hold on a cached texture, freeing it when there was no hold left.

Behavior:

- A pinned texture is left alone. A positive hold count is only lowered. Otherwise releases the loaded image and clears the expiry.

Parameters:

- `i`: texture number; not range checked.

Note: The call that lowers the last hold does not free the image; a later call or eviction does.

### Node_GetFontCharacterHeight

```c
signed char Node_GetFontCharacterHeight(int entry, int index);
```

Looks up the height of one glyph.

Behavior:

- Reads the font's glyph metrics only.

Parameters:

- `entry`: glyph number, the character code minus 32; only the low 8 bits are used and it SHOULD be below 96.
- `index`: font index.

Returns: height in pixels.

### Node_GetFontCharacterPhysicalWidth

```c
signed char Node_GetFontCharacterPhysicalWidth(int entry, int index);
```

Looks up the physical width of one glyph, which is distinct from the advance width used to measure text.

Behavior:

- Reads the font's glyph metrics only.

Parameters:

- `entry`: glyph number, the character code minus 32; only the low 8 bits are used and it SHOULD be below 96.
- `index`: font index.

Returns: physical width in pixels.

### Node_GetFontBitmapCount

```c
short Node_GetFontBitmapCount(int index);
```

Looks up how many bitmap sets a font has.

Behavior:

- Reads the font table only.

Parameters:

- `index`: font index.

Returns: bitmap count.

### Node_GetFontLetterSpacing

```c
short Node_GetFontLetterSpacing(int index);
```

Looks up the extra pixels a font places between adjacent characters.

Behavior:

- Reads the font table only.

Parameters:

- `index`: font index.

Returns: letter spacing in pixels.

### Node_GetFontVerticalOffset

```c
short Node_GetFontVerticalOffset(int index);
```

Looks up the vertical adjustment applied when text is drawn in a font.

Behavior:

- Reads the font table only.

Parameters:

- `index`: font index.

Returns: vertical offset in pixels.

### Node_GetFontLineHeight

```c
short Node_GetFontLineHeight(int index);
```

Looks up the distance between text lines in a font.

Behavior:

- Reads the font table only.

Parameters:

- `index`: font index.

Returns: line height in pixels.

### Node_ReturnConstantOne

```c
int Node_ReturnConstantOne(void);
```

Constant stub that always reports success.

Behavior:

- Changes nothing.

Returns: always 1.

### Node_ReturnUnitValue

```c
int Node_ReturnUnitValue(void);
```

Constant stub that always reports success.

Behavior:

- Changes nothing.

Returns: always 1.

### Node_ReleaseAllChunkImages

```c
void Node_ReleaseAllChunkImages(void);
```

Unloads the bitmaps and glyph images of every font in the archive.

Behavior:

- Releases each font's glyph images and bitmap buffer. Does nothing while resources are set never to free.

### Node_GetStringByIndex

```c
char *Node_GetStringByIndex(s32 index);
```

Fetches a localized string of the currently loaded language.

Behavior:

- Reads the string pointer table only.

Parameters:

- `index`: string number; not range checked.

Returns: pointer into the string buffer, valid until another language is loaded or the archive closes.

### Node_GetResourceLanguageCount

```c
s16 Node_GetResourceLanguageCount(void);
```

Reports the number of languages in the open archive.

Behavior:

- Reads the resource state only.

Returns: language count.

### Node_LoadLanguageStringsIfAny

```c
void Node_LoadLanguageStringsIfAny(s32 languageIndex);
```

Guarded form of the language string load for archives that carry text.

Behavior:

- Calls Node_LoadLanguageStrings unless the language count is 0.

Parameters:

- `languageIndex`: language number, below the language count.

### Node_GetScreenData

```c
void *Node_GetScreenData(s32 index);
```

Fetches the loaded widget tree of a screen.

Behavior:

- Reads the screen table only and never loads.

Parameters:

- `index`: screen number; not range checked.

Returns: the screen data, or null when it is not resident.

### Node_IsValidScreenIndex

```c
s32 Node_IsValidScreenIndex(s32 index);
```

Range checks a screen number against the open archive.

Behavior:

- Changes nothing.

Parameters:

- `index`: screen number.

Returns: 1 when 0 <= index < screen count, otherwise 0.

### Node_ReleaseReferencedBuffer

```c
void Node_ReleaseReferencedBuffer(s32 i);
```

Drops a reference on a screen and frees it when the last one goes.

Behavior:

- Lowers the screen's reference count. At zero, frees the resident data and, in resident mode, its pristine copy.

Parameters:

- `i`: screen number; not range checked. Each call MUST match an earlier Node_AcquireArchiveEntry.

### Node_InitializeResourceState

```c
void Node_InitializeResourceState(void);
```

Puts the resource subsystem into its empty starting state.

Behavior:

- Zeroes the resource state without freeing anything, sets the widget state changed flag and turns resident mode off.

### Node_ClearResourceInitializationFlag

```c
void Node_ClearResourceInitializationFlag(void);
```

Lowers the flag that Node_InitializeResourceState raises.

Behavior:

- Clears the frontend widget state changed flag.

### Node_SetSecondaryBufferMode

```c
void Node_SetSecondaryBufferMode(s32 value);
```

Selects whether pristine copies of screens are kept beside the live ones.

Behavior:

- Stores the resident mode flag that later archive opens, loads and releases test.

Parameters:

- `value`: nonzero keeps pristine copies.

Note: It SHOULD be set before Node_OpenResourceArchive, which allocates the table of copies only in resident mode.

### Node_AcquireAllResourceTextures

```c
void Node_AcquireAllResourceTextures(void);
```

Preloads the whole archive into memory and stops it from being evicted.

Behavior:

- Turns on never free mode, acquires every screen, loads and pins every texture and loads the bitmaps of every font.

### Node_GetGlyphBuffer

```c
GlyphBuffer *Node_GetGlyphBuffer(s32 index);
```

Exposes a font record for reading its glyph metrics.

Behavior:

- Changes nothing.

Parameters:

- `index`: font index; not range checked.

Returns: pointer to the font's record.

### Node_ReleaseUnretainedTextureEntries

```c
void Node_ReleaseUnretainedTextureEntries(void);
```

Frees cached textures that nothing holds, without waiting for them to expire.

Behavior:

- Releases every loaded texture that is neither pinned nor held.

### Node_UpdateWidgetTextureRetention

```c
void Node_UpdateWidgetTextureRetention(Widget *widget, s32 load, s32 siblings);
```

Takes or drops texture holds for all images under a widget, so a screen's graphics stay resident while it is shown.

Behavior:

- Image widgets (kind 3) load their texture with a hold or release it. Button widgets (kind 8) apply the change to their three state images. Recurses through children and, when asked, siblings.

Parameters:

- `widget`: root of the subtree; MAY be null.
- `load`: nonzero takes holds, zero releases them.
- `siblings`: nonzero also visits next siblings, at every level of the subtree.

Note: With siblings zero only the chain of first children is visited.

### Node_ClampListCursorAndScroll

```c
void Node_ClampListCursorAndScroll(MenuWidget *list);
```

Restores a list's cursor to its allowed range and scrolls so that it is on screen.

Behavior:

- Clamps both cursor axes between their minimum and maximum, then moves each scroll position until the cursor lies inside the visible body, the visible size less the minimum.

Parameters:

- `list`: list widget whose cursor and scroll are updated.

Note: The upper clamp allows a cursor equal to the maximum, one past the last index that cursor movement reaches.

### Node_ConfigureScrolledTableCell

```c
void Node_ConfigureScrolledTableCell(sm_dllistbox *table, sm_dltext *cell, u32 row, u32 col);
```

Pointer hazard: Body cells take their size from the last header entry, so both header counts MUST be at least 1.

Lays out one visible cell of a scrolling table as a text widget, keeping header rows and columns fixed while the body scrolls.

Behavior:

- Copies the table layout into cell, picks header or body fonts, maps the position to a content entry, sets its offset and size from the width and height arrays and applies the selected fonts to the selected entry.

Parameters:

- `table`: table widget.
- `cell`: text widget to fill.
- `row`: visible row, counting header rows.
- `col`: visible column, counting header columns.

### Node_DispatchTypedWidgetEvent

```c
s32 Node_DispatchTypedWidgetEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2);
```

Forwards an event of the grid list widget to its handler.

Behavior:

- Scans the handler table for the first row with this event whose kind is the widget's resource id or the 30000 wildcard, and calls it with all five arguments.

Parameters:

- `widget`: widget the event targets.
- `eventId`: event code.
- `eventData0`: first event argument.
- `eventData1`: second event argument.
- `eventData2`: third event argument.

Returns: the handler's result, or 0 when no row matches.

### Node_DrawGridListCells

```c
void Node_DrawGridListCells(sm_dllistbox *gridList, sm_dldc style);
```

Renders the visible cells of a grid list.

Behavior:

- Lays out each visible row and column in a temporary text widget and draws it.

Parameters:

- `gridList`: grid list widget.
- `style`: draw context passed by value.

### Node_CreateGridListFromWidget

```c
s32 Node_CreateGridListFromWidget(s32 widgetResourceId, u8 cellWidth, u8 cellHeight, u8 columnCount, u8 rowCount, u8 initialColumn, u8 initialRow);
```

Pointer hazard: Neither the widget lookup nor the allocations are checked for null.

Turns a placeholder widget of the current screen into an empty grid list.

Behavior:

- Allocates a widget of kind 11 and a zeroed cell table of 8 bytes per entry, copies the source widget's header and repoints the screen's tree links to the new widget.

Parameters:

- `widgetResourceId`: resource id of the widget to replace; it MUST exist on the current screen.
- `cellWidth`: number of rows visible at once, headers included.
- `cellHeight`: number of columns visible at once, headers included.
- `columnCount`: number of content rows.
- `rowCount`: number of content columns.
- `initialColumn`: number of header rows, also the starting cursor and scroll row.
- `initialRow`: number of header columns, also the starting cursor and scroll column.

Returns: always 1, not the new widget.

### Node_SetGridCellValues

```c
void Node_SetGridCellValues(s32 identifier, s32 row, s32 column, s32 first, s32 second);
```

Fills one content entry of a grid list on the current screen.

Behavior:

- Writes the pair at row times column count plus column. The first word is the string the cell draws.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `row`: content row; not range checked.
- `column`: content column; not range checked.
- `first`: string address for the cell.
- `second`: second word stored beside it, which cell layout does not read.

### Node_GetGridCellValues

```c
void Node_GetGridCellValues(s32 identifier, s32 row, s32 column, s32 *first, s32 *second);
```

Reads back one content entry of a grid list on the current screen.

Behavior:

- Copies the pair at row times column count plus column to the outputs.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `row`: content row; not range checked.
- `column`: content column; not range checked.
- `first`: receives the first word.
- `second`: receives the second word.

### Node_SetGridForegroundColors

```c
void Node_SetGridForegroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

Chooses the fonts a grid list uses for its header, body and selected cells.

Behavior:

- Stores the three font numbers in the grid list on the current screen.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `first`: font of header cells.
- `second`: font of body cells.
- `third`: font of the selected cell.

### Node_SetGridBackgroundColors

```c
void Node_SetGridBackgroundColors(s32 identifier, s32 first, s32 second, s32 third);
```

Chooses the font palettes a grid list uses for its header, body and selected cells.

Behavior:

- Stores the three palette numbers in the grid list on the current screen.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `first`: palette of header cells.
- `second`: palette of body cells.
- `third`: palette of the selected cell.

### Node_SetGridDimensionArrays

```c
void Node_SetGridDimensionArrays(s32 identifier, s32 first, s32 second);
```

Gives a grid list on the current screen the column widths and row heights of its cells.

Behavior:

- Stores the two array addresses without copying them.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `first`: address of the column width array, one word each.
- `second`: address of the row height array, one word each.

Note: Both arrays MUST outlive the grid list.

### Node_GetGridSelection

```c
void Node_GetGridSelection(s32 identifier, s32 *first, s32 *second);
```

Reports the cursor position of a grid list on the current screen.

Behavior:

- Copies the cursor row and column to the outputs.

Parameters:

- `identifier`: resource id of the grid list; low 16 bits used.
- `first`: receives the cursor row.
- `second`: receives the cursor column.

### Node_SelectPreviousGridRow

```c
s32 Node_SelectPreviousGridRow(MenuWidget *list, void *second, void *third, s32 active);
```

Input handler that moves a grid cursor up one row.

Behavior:

- Steps the cursor back when allowed and above the minimum row, then clamps and scrolls the list and marks the menu event handled.

Parameters:

- `list`: grid list widget.
- `second`: unused event code.
- `third`: unused event argument.
- `active`: nonzero permits the move.

Returns: always 0.

### Node_SelectNextGridRow

```c
s32 Node_SelectNextGridRow(MenuWidget *list, void *second, void *third, s32 active);
```

Input handler that moves a grid cursor down one row.

Behavior:

- Advances the cursor when allowed and below the last row, then clamps and scrolls the list and marks the menu event handled.

Parameters:

- `list`: grid list widget.
- `second`: unused event code.
- `third`: unused event argument.
- `active`: nonzero permits the move.

Returns: always 0.

### Node_SelectPreviousGridColumn

```c
s32 Node_SelectPreviousGridColumn(MenuWidget *list, void *second, void *third, s32 active);
```

Input handler that moves a grid cursor left one column.

Behavior:

- Steps the cursor back when allowed and above the minimum column, then clamps and scrolls the list and marks the menu event handled.

Parameters:

- `list`: grid list widget.
- `second`: unused event code.
- `third`: unused event argument.
- `active`: nonzero permits the move.

Returns: always 0.

### Node_SelectNextGridColumn

```c
s32 Node_SelectNextGridColumn(MenuWidget *list, void *second, void *third, s32 active);
```

Input handler that moves a grid cursor right one column.

Behavior:

- Advances the cursor when allowed and below the last column, then clamps and scrolls the list and marks the menu event handled.

Parameters:

- `list`: grid list widget.
- `second`: unused event code.
- `third`: unused event argument.
- `active`: nonzero permits the move.

Returns: always 0.

### Node_DestroyGridList

```c
s32 Node_DestroyGridList(struct sm_dllistbox *object);
```

Releases the memory of a grid list widget.

Behavior:

- Frees the cell table when present, then the widget itself. Tree links are not updated.

Parameters:

- `object`: grid list to free; it MUST NOT be used afterwards.

Returns: always 0.

---

## Related

- Uses: [widget_tree](../../Include/Common/widget_tree.md), [type_text_event_table](../../Include/Data/Ui/type_text_event_table.md), [archivedata](../../Include/Frontend/archivedata.md), [layout](../../Include/Frontend/layout.md), [node_layouts](../../Include/Frontend/node_layouts.md), [text_render](../../Include/Frontend/text_render.md), [widget_layouts](../../Include/Frontend/widget_layouts.md), [resmgr_string_memory](../../Include/Resmgr/resmgr_string_memory.md), [types](../../Include/types.md), [N64_Eng](../Ui/Quag/N64_Eng.md)
- Used By: none
- Related Blobs: none
