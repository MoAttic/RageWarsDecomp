#ifndef COMMON_LEVEL_H
#define COMMON_LEVEL_H
#include "types.h"
struct ItemOvlSceneDispatchSelectedEntityKinds;
typedef struct ItemOvlSceneDispatchSelectedEntityKinds ItemOvlSceneDispatchSelectedEntityKinds;



struct ItemOvlSceneDispatchSelectedEntityKinds;
/**
 * @behavior Partial view of a selected scene entity that exposes its kind byte.
 */
struct ItemOvlSceneDispatchSelectedEntityKinds {
    char pad0[0x11];
    u8 kind;
    char pad12[2];
};

struct Level;

struct Level;
typedef struct Level Level;

#endif
