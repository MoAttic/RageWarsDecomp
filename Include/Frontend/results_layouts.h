#ifndef FRONTEND_RESULTS_LAYOUTS_H
#define FRONTEND_RESULTS_LAYOUTS_H
#include "types.h"

/**
 * Partial view of a results preview record whose kind byte sits at offset 4.
 * @behavior Lets the results screen read what kind of preview a record holds.
 */
typedef struct PreviewRecord {
    char pad[4];
    u8 kind;
} PreviewRecord;
#endif
