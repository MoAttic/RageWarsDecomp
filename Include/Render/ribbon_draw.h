#ifndef RENDER_RIBBON_DRAW_H
#define RENDER_RIBBON_DRAW_H
#include "Common/effectcontribution.h"
struct RibbonWorld;
Vtx *Fx_AllocateRibbonVertices(struct RibbonWorld *pool, s32 count);
struct RibbonSegment;
struct GameplayCamera;
extern void Linked_BuildRibbonSegmentMatrix(struct RibbonSegment *firstSegment, struct RibbonSegment *secondSegment, struct GameplayCamera *camera, void *matrix);
#endif
