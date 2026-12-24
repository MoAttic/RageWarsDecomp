#ifndef COMMON_LEVEL_H
#define COMMON_LEVEL_H
#include "types.h"
#include "Common/world.h"
struct ItemOvlSceneDispatchSelectedEntityKinds;
typedef struct ItemOvlSceneDispatchSelectedEntityKinds ItemOvlSceneDispatchSelectedEntityKinds;



struct ItemOvlSceneDispatchSelectedEntityKinds;

/**
 * World trigger whose activation code selects dispatch.
 * @behavior Only activation codes 1, 2, 4 and 10 MUST be dispatched at load.
 */
struct ItemOvlSceneDispatchSelectedEntityKinds {
    WorldTrigger trigger; /* the trigger record */
};

struct Level;

struct Level;

#endif
