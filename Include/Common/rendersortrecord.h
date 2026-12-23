#ifndef COMMON_RENDERSORTRECORD_H
#define COMMON_RENDERSORTRECORD_H
#include "types.h"

/**
 * @behavior Represents a sortable render item as an eight byte record of an item index and its depth.
 */
typedef struct RenderSortRecord {
    s32 index;
    f32 depth;
} RenderSortRecord;
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"
#include "Common/box_contact.h"

struct Plane;
typedef struct Plane Plane;





struct Shape;



extern float g_planeInitialContactDistance;




struct Quad;
/**
 * @behavior Describes a four cornered collision surface with its kind, corner positions and surface normal.
 */
struct Quad {
    char pad0[0x14];
    s32 kind;
    CVector3 corner[4];
    CVector3 normal;
};



struct IntPair;

struct Plane;
/**
 * @behavior Describes a collision plane with a position on the plane and its surface normal.
 */
struct Plane {
    char pad[0x18];
    CVector3 pos;
    char pad24[0x24];
    CVector3 normal;
};



int InstHdr_UsesDefaultDefinitionHandling(struct LevelActor *source);
#endif
