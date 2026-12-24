#ifndef SCENE_SCENE_UPDATEANDDRAWWORLD_H
#define SCENE_SCENE_UPDATEANDDRAWWORLD_H
#include "Engine/gregion.h"
#include "Common/frontend_clock_state.h"
#include "Engine/scene.h"
#include "Common/world.h"
#include "Common/scene_switch.h"
#include "Common/worldsortentry.h"
typedef struct GlobalMode GlobalMode;
typedef struct Entity Entity;
struct CacheResourceNode;
/**
 * Grid of floor cells.
 * @behavior The world update reads the stride, cell count and floor cells through this layout.
 */
typedef struct FloorGrid {
    s32 stride;
    s32 cellCount;
    FloorCell cells[0];
} FloorGrid;
/**
 * Counted polygon records in model resource section 2.
 * @behavior Floor lookups read the polygon records of the model through this table.
 */
typedef struct FloorPolygonTable {
    s32 stride;
    s32 count;
    Node75 polygons[1];
} FloorPolygonTable;
/**
 * A placed prop instance (0xE8 bytes), stored inline in a scene cell resource's section 0.
 * @behavior The world update reads the flag and index of a placed prop instance through this layout.
 */
struct Entity {
    char pad0[0xF];
    unsigned char flag;
    char pad10[3];
    unsigned char index;
};
/**
 * Global mode byte.
 * @behavior The world update reads the global mode through this layout.
 */
struct GlobalMode {
    char pad[0x1295];
    u8 mode;
};
/**
 * Separate pack sections retain their actual element types; no payload overlay.
 * @behavior The world update reads the stride, count and coordinates of one grid axis from this section.
 */
typedef struct GridAxisSection {
    s32 stride, count;
    f32 coordinates[0];
} GridAxisSection;
/**
 * Table of world sector extents.
 * @behavior The world update reads the stride, count and sector extents through this table.
 */
typedef struct WorldSectorExtentTable {
    s32 stride, count;
    WorldSectorExtent cells[0];
} WorldSectorExtentTable;
/**
 * Section of scene props.
 * @behavior The world update reads the stride, count and props through this section.
 */
typedef struct ScenePropSection {
    s32 stride, count;
    ObjA props[0];
} ScenePropSection;
extern void Scene_UpdateAndDrawWorld(void *sceneState);

extern void Cache_SendCompletionMessage(s32,s32);
#endif
