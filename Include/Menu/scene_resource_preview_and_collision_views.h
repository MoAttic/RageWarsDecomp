#ifndef MENU_SCENE_RESOURCE_PREVIEW_AND_COLLISION_VIEWS_H
#define MENU_SCENE_RESOURCE_PREVIEW_AND_COLLISION_VIEWS_H
#include "types.h"
#include "Common/gameplay_camera.h"
#include "Common/level_actor.h"
#include "Common/objb.h"
#include "Common/packed.h"
#include "Common/sharedplayer.h"
typedef struct Node_Items_FindPlacedObjectsByKey Node_Items_FindPlacedObjectsByKey;
/**
 * The resource header is followed by count input records or runtime actors.
 * @behavior Holds the actors of a level resource with their count and total size, which scene loading walks to place objects.
 */
typedef struct LevelBlock {
    s32 size;
    s32 count;
    LevelActor objects[1];
} LevelBlock;
/**
 * A search record of the placed object lookup with an index and two links.
 * @behavior Carries the position of the lookup and the two links it follows when it searches placed objects by key.
 */
struct Node_Items_FindPlacedObjectsByKey {
    s32 index;
    s32 link[2];
};

/**
 * The header of a collision build resource with a count and five section offsets.
 * @behavior Tells the collision build where each list of the resource starts.
 */
typedef struct CollisionBuildHeader {
    s32 count;
    s32 offsets[5];
} CollisionBuildHeader;
/**
 * A list of collision faces with its kind and count.
 * @behavior Gives the collision build the faces of one section of the resource.
 */
typedef struct CollisionBuildList {
    s32 kind;
    s32 count;
    CollisionBuildFace items[0];
} CollisionBuildList;
/**
 * A mesh handle seen either as a cache resource node or as a data pointer with size, reference count and flags.
 * @behavior Lets the collision build hold a collision mesh in the resource cache and track how many users it has.
 */
typedef union CollisionBuildMeshHandle {
    struct CacheResourceNode canonical;
    struct { void *data; s32 size,refs,flags; } payload;
} CollisionBuildMeshHandle;
/**
 * A list of collision vertices with its kind and count.
 * @behavior Gives the collision build the vertices that its triangles index.
 */
typedef struct CollisionBuildVertexList { s32 kind,count; CollisionBuildVertex items[0]; } CollisionBuildVertexList;
/**
 * A list of collision triangles with its kind and count.
 * @behavior Gives the collision build the triangles it assembles into collision geometry.
 */
typedef struct CollisionBuildTriangleList { s32 kind,count; CollisionBuildTriangle items[0]; } CollisionBuildTriangleList;

#endif
