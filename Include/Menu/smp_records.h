#ifndef MENU_SMP_RECORDS_H
#define MENU_SMP_RECORDS_H
#include "types.h"

/**
 * A 20 byte key label text.
 * @behavior Holds the text of a button key that the button owner shows as selected.
 */
struct Key {
    u8 text[20];
};

typedef struct Key Key;

/**
 * Partial view of a record whose word at offset 0x5C is read.
 * @behavior Lets Smp code read that one word of the record.
 */
struct Access_s32_5C {
    char padBeforeField[0x5C]; /* @unread */
    s32 field;
};

typedef struct Access_s32_5C Access_s32_5C;

/**
 * Partial view of a state block whose flicker pending flag sits at offset 0x84.
 * @behavior Tells the flicker widget whether a flicker still has to start.
 */
struct StateBlock {
    char pad0[0x84]; /* @unread */
    s32 flickerPending;
};

typedef struct StateBlock StateBlock;



#endif
