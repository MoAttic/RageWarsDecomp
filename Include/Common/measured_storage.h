#ifndef COMMON_MEASURED_STORAGE_H
#define COMMON_MEASURED_STORAGE_H
#include "types.h"

/**
 * @behavior Storage access view of an item, exposing the bound value pointer at offset 20.
 */
struct ItemValueBindingView { unsigned char padding[20]; void * value; };
#endif
