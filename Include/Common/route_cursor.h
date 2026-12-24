#ifndef COMMON_ROUTE_CURSOR_H
#define COMMON_ROUTE_CURSOR_H
#include "types.h"
typedef struct RouteCursorState RouteCursorState;
/**
 * @behavior Cursor over a route that stores the current state, the clip, the frame and the previous frame.
 */
struct RouteCursorState {
    s8 state;
    s8 clip;
    s16 frame;
    s16 previous;
};
#endif
