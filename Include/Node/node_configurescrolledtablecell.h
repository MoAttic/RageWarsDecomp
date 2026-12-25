#ifndef NODE_NODE_CONFIGURESCROLLEDTABLECELL_H
#define NODE_NODE_CONFIGURESCROLLEDTABLECELL_H
struct GlyphBuffer;
struct MenuWidget;
void Node_ClampListCursorAndScroll(struct MenuWidget *list);
struct sm_dllistbox;
struct t_dltext;
void Node_ConfigureScrolledTableCell(struct sm_dllistbox *table, struct t_dltext *cell, u32 row, u32 col);
#include "Frontend/frontend.h"
#include "Common/runtime_declarations.h"
#include "types.h"
extern struct GlyphBuffer *Node_GetGlyphBuffer(s32 index);
extern void Node_ReleaseRetainedImageSlot(s32 i);
void Node_ReleaseUnprotectedBuffers(s32 force);
extern void Node_ReleaseActiveChunkImages(void);
extern void Node_UpdateImageReleaseTimers(s32 mode);
extern void Node_ReleaseAllChunkImages(void);

extern void Node_AcquireArchiveEntry(s32 index);

void *Node_GetBankTileTexture(u8 which, s32 group, s32 pass);
#endif
