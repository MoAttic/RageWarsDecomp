#ifndef COMMON_CALLBACK_H
#define COMMON_CALLBACK_H
#include "types.h"
struct Callback;
struct Callback;
typedef struct Callback Callback;


/**
 * @behavior Stores the previous and current x, y and z readings of one controller axis group.
 */
typedef struct ControllerAxisState {
    s16 oldX, oldY, oldZ;
    s16 x, y, z;
} ControllerAxisState;

struct Callback;
/**
 * @behavior Holds the controller event dispatch state, with a callback pointer, the per device axis table and sixteen groups of four dispatch flags.
 */
struct Callback {
    s32 (*callback)(void);
    /* 8029A324: base + 4 + device * 0xC0 + axis * 12. */
    ControllerAxisState axes[16][16];
    u8 flags[64]; /* 0xC04: 16 groups of four dispatch flags; allocation is 0xC44 */
};


struct ScreenEventTreeNode;
typedef struct ScreenEventTreeNode ScreenEventTreeNode;





struct StreamBuffer;



struct ScreenEventTreeNode;
/**
 * @behavior Forms one binary tree node of screen events, with a header word, left and right children, a value, a type, alpha and flags.
 */
struct ScreenEventTreeNode {
    s32 headerWord;
    struct ScreenEventTreeNode *left;
    struct ScreenEventTreeNode *right;
    s16 value;
    u16 type;
    u16 alphaAndPadding;
    u16 flags;
};








/**
 * @behavior Holds a sequential read and write byte buffer with a capacity and independent read and append cursors, allocated by StreamBufferAllocate and freed by StreamBufferFree.
 */
typedef struct StreamBuffer {
    u8 *data;
    s32 capacity;
    s32 readPosition;
    s32 writePosition;
} StreamBuffer;
extern struct Callback *g_controllerEventState;
#endif
