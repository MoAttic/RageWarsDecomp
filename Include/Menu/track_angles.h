#ifndef MENU_TRACK_ANGLES_H
#define MENU_TRACK_ANGLES_H
#include "types.h"

extern void Menu_TriggerTrackEvent(int event);
/**
 * Partial view of a track angle entry whose kind byte sits at offset 8.
 * @behavior Tells track code what kind of angle an entry holds.
 */
typedef struct TrackAngleKindView {
    char pad0[0x8];
    char kind;
} TrackAngleKindView;

#endif
