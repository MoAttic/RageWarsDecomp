#ifndef PICKUP_LAYOUTS_H
#define PICKUP_LAYOUTS_H
#include "types.h"

/**
 * One row of the special pickup table.
 * @behavior Collecting the pickup SHOULD show its text, play its sound and raise its event.
 */
struct SpecialPickupDefinition {
    u8 ** text; /* message per language */
    s16 id; /* pickup id */
    s16 sound; /* sound played on collection */
    s16 event; /* event raised on collection */
};
#endif
