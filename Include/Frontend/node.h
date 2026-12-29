#ifndef FRONTEND_NODE_H
#define FRONTEND_NODE_H
#include "Common/menu_screen_elements.h"
#include "Common/runtime_declarations.h"
#include "Common/widget_tree.h"
#include "Frontend/frontend.h"
#include "Frontend/layout.h"
#include "Frontend/widget_layouts.h"
#include "Pr/ultratypes.h"
#include "types.h"

struct GlyphBuffer;
struct MenuWidget;
struct Pair2C;
struct TextSprite;
struct Tree;
struct UiWidget;
struct WidgetRect;
struct WidgetTreeNode;
struct sm_dllistbox;
struct t_dltext;

extern void Node_SkipResourceOperation(void);
extern s32 Node_GetFirstResourceScreen(void);
extern s16 Node_GetTextureEntryHeight(s32 index);
extern s16 Node_GetResourceScreenCount(void);
extern s16 Node_GetTextureEntryWidth(s32 index);
extern s32 Node_GetTextureChromaKey(s32 index);
extern void *Node_GetScreenData(s32 index);
s32 Node_IsValidScreenIndex(s32);
extern struct MenuWidget *Node_FindWidgetByResourceId(void *, s32);
extern void Node_InitializeResourceState(void);
extern s16 Node_GetResourceLanguageCount(void);
extern void Node_ReleaseUnretainedTextureEntries(void);
extern void Node_ClearResourceInitializationFlag(void);
extern short Node_GetFontVerticalOffset(int index);
extern int Node_ReturnOne(void);
extern int Node_ReturnConstantOne(void);
extern void Node_AcquireAllResourceTextures(void);
extern short Node_GetFontLineHeight(int index);
extern void Node_LoadLanguageStringsIfAny(s32);
extern short Node_GetFontBitmapCount(int index);
extern int Node_ReturnUnitValue(void);
extern signed char Node_GetFontCharacterPhysicalWidth(int entry, int index);
extern short Node_GetFontLetterSpacing(int index);
extern signed char Node_GetFontCharacterHeight(int entry, int index);
char *Node_GetStringByIndex(s32);
extern void Node_ReleaseChunkImages(s32 index);
extern void Node_ReleaseReferencedBuffer(s32 bufferId);
extern void Node_InsertWidgetBefore(struct Tree *node, struct Tree *added);
extern void Node_SwapWidgetTreePositions(struct WidgetTreeNode *a, struct WidgetTreeNode *b);
extern void Node_SetArchiveHandle(void *object, int value);
extern void Node_AssignArchiveHandle(void *object, int value);
extern int Node_CompareRecordShortValues(struct TextSprite *a, struct TextSprite *b);
extern void Node_NoOperation(void);
extern s32 Node_MeasureTextPrefix(s32 font, u8 *text, s32 length);
extern void Node_SetRecordBytePair(struct Pair2C *record, u8 first, u8 second);
extern void Node_SetDisplayClipBounds(s32 width, s32 height);
extern void Node_SetRecordValueQuad(struct UiWidget *record, s32 first, s32 second, s32 third, s32 fourth);
extern void Node_WrapNodeInParent(struct Tree *node, struct Tree *added);
s32 Node_ClampRectToClip(struct WidgetRect *rect, struct WidgetRect *clip);
void Node_RelocateWidgetTree(struct UiWidget *widget, s32 base, s32 old);
extern void Node_ReplaceNodeRefs(struct MenuWidget *node, void *from, void *to);
extern void Node_OpenResourceArchive(u8 *name);
extern s32 Node_DispatchTypedWidgetEvent(void *element, s32 event, s32 source, s32 parameter, s32 value);
extern void Node_CloseResourceArchive(void);
extern void Node_EvictExpiredImages(void);
extern s32 Node_GetImageTexture(s32 index, s32 mode);
void Node_ClampListCursorAndScroll(struct MenuWidget *list);
void Node_ConfigureScrolledTableCell(struct sm_dllistbox *table, struct t_dltext *cell, u32 row, u32 col);
extern struct GlyphBuffer *Node_GetGlyphBuffer(s32 index);
extern void Node_ReleaseRetainedImageSlot(s32 i);
void Node_ReleaseUnprotectedBuffers(s32 force);
extern void Node_ReleaseActiveChunkImages(void);
extern void Node_UpdateImageReleaseTimers(s32 mode);
extern void Node_ReleaseAllChunkImages(void);
extern void Node_AcquireArchiveEntry(s32 index);
void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass);
struct Tree *Node_FindWidgetPredecessor(struct Tree *node, s32 id);
void Node_ReplaceWidgetLinks(NodeFrontendReplaceWidgetLinks *node, NodeFrontendReplaceWidgetLinks *parent, NodeFrontendReplaceWidgetLinks *oldWidget, NodeFrontendReplaceWidgetLinks *newWidget);
void Node_DrawButtonImage(DraftWidget *widget, sm_dldc args);
void Node_DrawClippedChildren(WidgetLayout *widget, sm_dldc args);
void Node_LoadLanguageStrings(s32 languageIndex);
void Node_LoadTextureIntoOutput(s32 index, s32 output);
s16 Node_GetResourceTextureCount(void);
s16 Node_GetResourceFontCount(void);
void Node_SetSecondaryBufferMode(s32 value);
void Node_UpdateWidgetTextureRetention(Widget *widget, s32 load, s32 siblings);
void Node_DrawGridListCells(sm_dllistbox *gridList, sm_dldc style);
s32 Node_CreateGridListFromWidget(s32 widgetResourceId, u8 cellWidth, u8 cellHeight, u8 columnCount, u8 rowCount, u8 initialColumn, u8 initialRow);
void Node_SetGridCellValues(s32 identifier, s32 row, s32 column, s32 first, s32 second);
void Node_GetGridCellValues(s32 identifier, s32 row, s32 column, s32 *first, s32 *second);
void Node_SetGridForegroundColors(s32 identifier, s32 first, s32 second, s32 third);
void Node_SetGridBackgroundColors(s32 identifier, s32 first, s32 second, s32 third);
void Node_SetGridDimensionArrays(s32 identifier, s32 first, s32 second);
void Node_GetGridSelection(s32 identifier, s32 *first, s32 *second);
s32 Node_SelectPreviousGridRow(MenuWidget *list, void *second, void *third, s32 active);
s32 Node_SelectNextGridRow(MenuWidget *list, void *second, void *third, s32 active);
s32 Node_SelectPreviousGridColumn(MenuWidget *list, void *second, void *third, s32 active);
s32 Node_SelectNextGridColumn(MenuWidget *list, void *second, void *third, s32 active);
s32 Node_DestroyGridList(struct sm_dllistbox *object);

#endif
