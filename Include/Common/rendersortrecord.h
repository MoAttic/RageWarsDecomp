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

struct PlaneContactStorageView;
/**
 * @behavior Overlays a plane contact record to expose the cleared words, the invalid contact index and the contact distance.
 */
struct PlaneContactStorageView {
    s32 clearedWordFirst;
    char pad0[0x54 - 0x0 - sizeof(s32)];
    s32 clearedWordSecond;
    char pad54[0x58 - 0x54 - sizeof(s32)];
    s32 invalidContactIndex;
    char pad58[0xCC - 0x58 - sizeof(s32)];
    f32 contactDistance;
};


struct Plane;
typedef struct Plane Plane;





struct Shape;



extern float g_planeInitialContactDistance;


struct PlaneContactStorageView;
typedef struct PlaneContactStorageView PlaneContactStorageView;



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
