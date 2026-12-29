#ifndef UI_TSMOS_SMP_LINKED_H
#define UI_TSMOS_SMP_LINKED_H
#include "Common/hud_effects.h"
#include "Pr/gbi.h"
#include "Pr/ultratypes.h"
#include "Render/animation_frame_and_ribbon_views.h"
#include "types.h"

struct GameplayCamera;
struct Morph;
struct RibbonActor;
struct RibbonSegment;
struct RibbonWorld;

void *Linked_AppendRibbonSegment(void *effectSystem, void *ribbon, void *local);
void Linked_DrawTexturedRibbon(struct RibbonWorld *pool, struct RibbonActor *actor, struct GameplayCamera *camera);
void Linked_UpdateRibbonMatrices(void *ribbon, void *camera);
extern void Linked_BuildRibbonSegmentMatrix(struct RibbonSegment *firstSegment, struct RibbonSegment *secondSegment, struct GameplayCamera *camera, void *matrix);
void Linked_BuildColoredRibbonVertices(struct RibbonActor *actor, struct RibbonSegment *clock, Vtx *vertices, struct Morph *morph);
void Linked_BuildTexturedRibbonVertices(RibbonActor *actor, RibbonSegment *clock, Vtx *out, f32 scale, Morph *morph);

#endif
