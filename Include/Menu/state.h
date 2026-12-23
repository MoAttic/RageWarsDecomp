#ifndef MENU_STATE_H
#define MENU_STATE_H
#include "types.h"

struct StateMenuConfirmGermanExtraOptions;
/**
 * Partial view of the German extra options confirmation with a first pointer and a ready flag at offset 0x34.
 * @behavior Tells the confirmation menu whether the German extra options choice is ready.
 */
struct StateMenuConfirmGermanExtraOptions {
    void *first;
    char pad4[0x34 - 4];
    s32 ready;
};
#endif
