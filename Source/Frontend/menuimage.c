#include "Frontend/menuimage.h"
#include "Render/rangenode.h"
#include "Engine/Audio/T2SoundElement.h"

/* unit MENUIMAGE.CPP */
/**
 * Resets a menu image to idle with its sprite resource and tint.
 * @behavior Zeroes `step`, `frame` and `state`, then stores the sprite resource and the three tint components.
 * @param record menu image state to initialise; MUST NOT be null.
 * @param first sprite resource id to draw.
 * @param second red tint, 0 to 255; only the low byte is drawn.
 * @param third green tint, 0 to 255; only the low byte is drawn.
 * @param fourth blue tint, 0 to 255; only the low byte is drawn.
 */
void Frontend_InitMenuImage(s32 *record, s32 first, s32 second, s32 third, s32 fourth) {
    ((MenuImageState *)record)->step = 0;
    ((MenuImageState *)record)->frame = 0;
    ((MenuImageState *)record)->state = 0;
    Frontend_SetMenuImageResource(record, first);
    Frontend_SetMenuImageColor(record, second, third, fourth);
}

/**
 * Starts the menu image animation.
 * @behavior Sets `step` to 1, `frame` to 0 and `state` to 1 (running), and plays flat sound 3715.
 * @param record menu image state; MUST NOT be null.
 */
void Frontend_StartMenuImageTransition(s32 *record) {
    ((MenuImageState *)record)->step = 1;
    ((MenuImageState *)record)->frame = 0;
    ((MenuImageState *)record)->state = 1;
    SoundElement_PlayFlatSound(3715);
}

/**
 * Advances the menu image animation by one step and finishes it at frame 13.
 * @behavior Adds `step` to `frame`. When `frame` reaches 13 or more, zeroes `frame` and `step` and sets `state` to 2 (complete).
 * @param record menu image state; MUST NOT be null.
 * @note An idle or finished image has `step` 0, so the call leaves it unchanged.
 */
void Frontend_AdvanceMenuImageTransition(s32 *record) {
    ((MenuImageState *)record)->frame += ((MenuImageState *)record)->step;
    if (((MenuImageState *)record)->frame >= 13) {
        ((MenuImageState *)record)->frame = 0;
        ((MenuImageState *)record)->step = 0;
        ((MenuImageState *)record)->state = 2;
    }
}

/**
 * Reads the current animation frame of a menu image.
 * @behavior Returns `frame` without changing the image.
 * @param record menu image state; MUST NOT be null.
 * @return the frame, 0 to 12 while running and 0 when idle or complete.
 */
s32 Frontend_GetMenuImageFrame(s32 *record) {
    return ((MenuImageState *)record)->frame;
}

/**
 * Tells whether the menu image animation has finished.
 * @behavior Compares `state` with 2 without changing the image.
 * @param record menu image state; MUST NOT be null.
 * @return 1 when complete, otherwise 0.
 */
s32 Frontend_IsMenuImageTransitionComplete(s32 *record) {
    return ((MenuImageState *)record)->state == 2;
}

/**
 * Chooses the sprite a menu image draws.
 * @behavior Stores the value in `resource`.
 * @param record menu image state; MUST NOT be null.
 * @param value sprite resource id.
 */
void Frontend_SetMenuImageResource(s32 *record, s32 value) {
    ((MenuImageState *)record)->resource = value;
}

/**
 * Sets the tint a menu image is drawn with.
 * @behavior Stores the three components in `color`.
 * @param record menu image state; MUST NOT be null.
 * @param first red, 0 to 255; only the low byte is drawn.
 * @param second green, 0 to 255; only the low byte is drawn.
 * @param third blue, 0 to 255; only the low byte is drawn.
 */
void Frontend_SetMenuImageColor(s32 *record, s32 first, s32 second, s32 third) {
    ((MenuImageState *)record)->color[0] = first;
    ((MenuImageState *)record)->color[1] = second;
    ((MenuImageState *)record)->color[2] = third;
}

/**
 * Reads whether a menu image is idle, running or complete.
 * @behavior Returns `state` without changing the image.
 * @param record menu image state; MUST NOT be null.
 * @return 0 idle, 1 animating, 2 complete.
 */
s32 Frontend_GetMenuImageState(s32 *record) {
    return ((MenuImageState *)record)->state;
}
