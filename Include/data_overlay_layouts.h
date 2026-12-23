#ifndef DATA_OVERLAY_LAYOUTS_H
#define DATA_OVERLAY_LAYOUTS_H
#include "types.h"
/**
 * Scissor rectangle of an overlay screen.
 * @behavior Overlay code reads the left, top, right and bottom edges of the clip area from this record.
 */
typedef struct OverlayScissorRect { s32 left, top, right, bottom; } OverlayScissorRect;
/**
 * Resources of one trial widget group.
 * @behavior The trial menu reads the first, second and optional resource of a widget group from this record.
 */
typedef struct OverlayTrialWidgetGroup { s32 firstResource, secondResource, optionalResource; } OverlayTrialWidgetGroup;
/**
 * One stage of a trial and its neighbors.
 * @behavior The trial menu reads the stage's resource, kind and the four neighboring stages from this record.
 */
typedef struct OverlayTrialStage { s32 resource, kind, stage; s32 neighbor[4]; } OverlayTrialStage;
#endif
