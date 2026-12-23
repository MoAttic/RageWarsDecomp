#ifndef PICKUP_LAYOUTS_H
#define PICKUP_LAYOUTS_H
#include "types.h"

/**
 * One row of the special pickup table.
 * @behavior A special pickup row gives its text per language, its id, its sound and its event.
 */
struct SpecialPickupDefinition {
    u8 ** text;
    s16 id;
    s16 sound;
    s16 event;
    char padA[0x2];
};
#endif
