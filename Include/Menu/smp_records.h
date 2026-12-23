#ifndef MENU_SMP_RECORDS_H
#define MENU_SMP_RECORDS_H
#include "types.h"

/**
 * Partial view of a control item of an Smp list with its next link, kind and alpha.
 * @behavior Lets Smp code walk a chain of control items and read how each is drawn.
 */
typedef struct SmpControlItemView {
    s32 pad0;
    struct SmpControlItemView *next;
    char pad8[0xE - 8];
    u16 kind;
    u8 alpha;
} SmpControlItemView;

/**
 * Partial view of an Smp control list with its first item at offset 8 and its state at 0x54.
 * @behavior Gives Smp code the head of the control items and the state of the list.
 */
typedef struct SmpControlItemListView {
    char pad0[8];
    struct SmpControlItemView *items;
    char padC[0x54 - 0xC];
    s32 state;
} SmpControlItemListView;

/**
 * A 20 byte key label text.
 * @behavior Holds the text of a button key that the button owner shows as selected.
 */
struct Key {
    u8 text[20];
};

typedef struct Key Key;

/**
 * Partial view of a button owner whose selected key pointer sits at offset 0x38.
 * @behavior Tells a button which key its owner has selected.
 */
struct SmpButtonOwnerView {
    char pad[0x38];
    struct Key *selected;
};

/**
 * Partial view of an overlay whose widget node slots start at offset 0x4C.
 * @behavior Gives Smp overlay code the widget node held in each slot.
 */
struct SmpOverlaySlotsView {
    char pad[0x4C];
    struct WidgetNode *values[1];
};

/**
 * Partial view of a record whose word at offset 0x5C is read.
 * @behavior Lets Smp code read that one word of the record.
 */
struct Access_s32_5C {
    char pad[0x5C];
    s32 field;
};

typedef struct Access_s32_5C Access_s32_5C;

/**
 * Partial view of a state block whose flicker pending flag sits at offset 0x84.
 * @behavior Tells the flicker widget whether a flicker still has to start.
 */
struct StateBlock {
    char pad0[0x84];
    s32 flickerPending;
};

typedef struct StateBlock StateBlock;

/**
 * Partial view of a flicker resource with its value byte at offset 0x10 and frame at 0x2C.
 * @behavior Gives flicker creation the value and frame that it copies into the new widget.
 */
struct ResourceSmpFlickerCreateFlickerWidget {
    char pad[0x10];
    unsigned char value;
    char pad11[0x1B];
    signed int frame;
};

typedef struct ResourceSmpFlickerCreateFlickerWidget ResourceSmpFlickerCreateFlickerWidget;

#endif
