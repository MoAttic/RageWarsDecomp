#ifndef COMMON_RENDERSORTRECORD_H
#define COMMON_RENDERSORTRECORD_H
#include "types.h"

/**
 * Sortable render item.
 * @behavior Represents a sortable render item as an eight byte record of an item index and its depth.
 */
typedef struct RenderSortRecord {
    s32 index; /* index of the item */
    f32 depth; /* sort key; smaller sorts first */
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
 * Four cornered collision polygon.
 * @behavior Describes a four cornered collision surface with its kind, corner positions and surface normal.
 * @invariant The layout is the start of SurfaceHit.
 */
struct Quad {
    s32 type; /* 0x00: surface type */
    f32 response; /* 0x04: fraction of the response the surface takes away */
    s32 kind; /* 0x08: response behaviour of a contact */
    s32 category; /* 0x0C: material of the surface */
    u32 flags; /* 0x10: surface class bits */
    s32 vertexCount; /* 0x14: number of corners in use */
    CVector3 corner[4]; /* 0x18: corner points */
    CVector3 normal; /* 0x48: face normal */
};



struct IntPair;

struct Plane;
/**
 * Collision plane stored as a polygon.
 * @behavior Describes a collision plane with a position on the plane and its surface normal.
 * @invariant The layout is the start of SurfaceHit; vertices[0] is a point on the plane.
 */
struct Plane {
    s32 type; /* 0x00: surface type */
    f32 response; /* 0x04: fraction of the response the surface takes away */
    s32 kind; /* 0x08: response behaviour of a contact */
    s32 category; /* 0x0C: material of the surface */
    u32 flags; /* 0x10: surface class bits */
    s32 vertexCount; /* 0x14: number of vertices */
    CVector3 vertices[4]; /* 0x18: polygon points */
    CVector3 normal; /* 0x48: face normal */
};



int InstHdr_UsesDefaultDefinitionHandling(struct LevelActor *source);
#endif
