#ifndef MENU_PAK_SNAPSHOT_LAYOUTS_H
#define MENU_PAK_SNAPSHOT_LAYOUTS_H
#include "types.h"

#if (defined(VERSION_DE))
/**
 * Partial view of a threshold label whose text list sits at offset 0x14.
 * @behavior Gives the German pak screen the strings of a threshold label.
 */
typedef struct { char pad0[0x14]; char **text; } PakThresholdLabel;
#endif
#endif
