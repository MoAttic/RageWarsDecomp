#ifndef ENGINE_UNICOL_POLYCOL_POLYCOL_TRACEGEOMETRY_H
#define ENGINE_UNICOL_POLYCOL_POLYCOL_TRACEGEOMETRY_H
#include "Engine/Unicol/Polycol/polycol_tracemeshtriangle.h"
#include "types.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/runtime_declarations.h"
#include "Common/packed_callback_symbols.h"
#include "Anim/collision_ray.h"
#include "Engine/Unicol/polycol.h"
#include "Render/rangenode.h"
#include "Collide/ccollision_testsegmentdisk.h"
#include "Engine/Unicol/plane.h"
#include "Gsky/sky.h"
struct WorldCollisionElementTable;
extern void CPolyCollision_TraceElementMesh(void *contextAddress);
#include "Anim/collision_ray.h"
#include "Common/resident_event_handler.h"
#include "Common/approachlocation.h"
#include "Common/ballisticparams.h"
#include "Common/gameplay_movement.h"
#include "Common/motion_step.h"
#include "Common/world.h"
#include "Common/output.h"
#include "Common/objb.h"
#include "Common/triple.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Graphu64/graphu64_packfixedmatrix.h"

/* The world's counted table of collision elements: its entries start after a 0x5AC-byte header. */
/**
 * Table of the world's collision elements.
 *
 * @behavior Skips a 0x5AC byte header and holds the count and the entries.
 */
typedef struct WorldCollisionElementTable {
    char header[0x5AC];
    s32 count;
    EntryC entries[1];
} WorldCollisionElementTable;
extern struct WorldCollisionElementTable g_worldCollisionElementTable;

extern void CPlane_BuildTriangleNormal(void *query);
#endif
