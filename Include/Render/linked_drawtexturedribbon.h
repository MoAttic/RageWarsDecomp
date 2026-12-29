#ifndef RENDER_LINKED_DRAWTEXTUREDRIBBON_H
#define RENDER_LINKED_DRAWTEXTUREDRIBBON_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Render/ribbon_draw.h"

struct RibbonWorld;
struct RibbonActor;
struct GameplayCamera;
struct LinkOwner802A;
void Linked_UpdateLinkedNodeTransforms(struct LinkOwner802A *owner);
struct StateSmpUpdateRibbonLifetime;
s32 Linked_UpdateRibbonLifetime(s32 owner, struct StateSmpUpdateRibbonLifetime *state);
#endif
