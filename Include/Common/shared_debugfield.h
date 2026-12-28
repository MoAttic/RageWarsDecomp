#ifndef COMMON_SHARED_DEBUGFIELD_H
#define COMMON_SHARED_DEBUGFIELD_H
#include "Menu/built_menu.h"
#include "Common/runtime_declarations.h"
#include "types.h"
struct Shared_DebugField;
typedef struct Shared_DebugField Shared_DebugField;
/**
 * Debug menu field descriptor: name, value type, limits, step, scale and a getter returning the value pointer.
 * @behavior The debug menu MUST step and format the value it describes through these fields.
 */
struct Shared_DebugField {
    /** Label of the variable. @behavior It MAY be null. */
    char *name;
    /** Storage type of the value. @behavior Readers MUST select the load width by it. */
    u32 type;
    /** Lowest allowed value. @behavior Stepping MUST clamp to it. */
    f32 minimum;
    /** Highest allowed value. @behavior Stepping MUST clamp to it. */
    f32 maximum;
    /** Amount of one step. @behavior Input MUST move the value by it. */
    f32 step;
    /** Display divisor. @behavior Formatting MUST divide by it. */
    f32 scale;
    /** Getter of the value. @behavior It MUST return the address of the value. */
    void *(*get)(void);
};
typedef struct Shared_DebugWidget Shared_DebugWidget;
struct PlayerRankInner;
/**
 * A menu entry that holds a debug field descriptor or a text table.
 * @behavior Gives label rows the descriptor or text table they show.
 */
struct Shared_DebugWidget {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 index;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** Content of the entry. @behavior MUST be read as the entry type dictates. */
    union {
        /** Debug field the row shows. @behavior Its getter MUST be valid. */
        struct Shared_DebugField *field;
        /** Text table of the row. @behavior MUST hold one string per language. */
        char **text;
    };
    /** Shared text block of the row definition. @behavior Label writers MUST edit its string. */
    struct PlayerRankInner *inner;
};





extern struct Shared_DebugField *g_profileSelectionResources[];
#endif
