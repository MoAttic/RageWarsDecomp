#ifndef SCENE_SCENE_UPDATEANDDRAWWORLD_H
#define SCENE_SCENE_UPDATEANDDRAWWORLD_H
#include "Engine/gregion.h"
#include "Common/frontend_clock_state.h"
#include "Engine/scene.h"
#include "Common/world.h"
#include "Common/scene_switch.h"
#include "Common/worldsortentry.h"
struct CacheResourceNode;
/**
 * Grid of floor cells.
 *
 * @behavior The world update reads the stride, cell count and floor cells through this layout.
 */
typedef struct FloorGrid {
    /** Byte stride of a cell. @behavior Walks MUST step by it. */
    s32 stride;
    /** Number of cells. @behavior Walks MUST stop at it. */
    s32 cellCount;
    /** First cell. @behavior MUST be followed by the remaining cells. */
    FloorCell cells[0];
} FloorGrid;
/**
 * Counted polygon records in model resource section 2.
 *
 * @behavior Floor lookups read the polygon records of the model through this table.
 */
typedef struct FloorPolygonTable {
    /** Byte stride of a polygon. @behavior Lookups MUST step by it. */
    s32 stride;
    /** Number of polygons. @behavior Lookups MUST stop at it. */
    s32 count;
    /** First polygon. @behavior MUST be followed by the remaining polygons. */
    Node75 polygons[1];
} FloorPolygonTable;
/**
 * One axis of the floor grid.
 *
 * @behavior Separate pack sections keep their own element types, so the world update reads each axis through this layout.
 */
typedef struct GridAxisSection {
    /** Byte stride of a coordinate. @behavior Walks MUST step by it. */
    s32 stride;
    /** Number of coordinates. @behavior Walks MUST stop at it. */
    s32 count;
    /** First coordinate. @behavior MUST hold count values in order. */
    f32 coordinates[0];
} GridAxisSection;
/**
 * Table of world sector extents.
 * @behavior The world update reads the stride, count and sector extents through this table.
 */
typedef struct WorldSectorExtentTable {
    /** Byte stride of an extent. @behavior Readers MUST step by it. */
    s32 stride;
    /** Number of extents. @behavior Readers MUST stop at it. */
    s32 count;
    /** First sector extent. @behavior MUST hold count values. */
    WorldSectorExtent cells[0];
} WorldSectorExtentTable;
/**
 * Section of scene props.
 * @behavior The world update reads the stride, count and props through this section.
 */
typedef struct ScenePropSection {
    /** Byte stride of a prop. @behavior Readers MUST step by it. */
    s32 stride;
    /** Number of props. @behavior Readers MUST stop at it. */
    s32 count;
    /** First prop. @behavior MUST hold count values. */
    ObjA props[0];
} ScenePropSection;
extern void Scene_UpdateAndDrawWorld(void *sceneState);

extern void Cache_SendCompletionMessage(s32,s32);
#endif
