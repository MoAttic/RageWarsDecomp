#include "Frontend/menuimage.h"
#include "Render/rangenode.h"
#include "Engine/Audio/T2SoundElement.h"

/* unit MENUIMAGE.CPP */
/**
 * Clears the step, frame and state of a menu image and stores its resource and three colour values.
 * @param record menu image record.
 * @param first resource value.
 * @param second first colour value.
 * @param third second colour value.
 * @param fourth third colour value.
 */
void Frontend_InitMenuImage(s32 *record, s32 first, s32 second, s32 third, s32 fourth) {
    ((MenuImageState *)record)->step = 0;
    ((MenuImageState *)record)->frame = 0;
    ((MenuImageState *)record)->state = 0;
    Frontend_SetMenuImageResource(record, first);
    Frontend_SetMenuImageColor(record, second, third, fourth);
}

/**
 * Starts a menu image transition: step 1, frame 0, state 1, and plays a sound.
 * @param record menu image record.
 */
void Frontend_StartMenuImageTransition(s32 *record) {
    ((MenuImageState *)record)->step = 1;
    ((MenuImageState *)record)->frame = 0;
    ((MenuImageState *)record)->state = 1;
    SoundElement_PlayFlatSound(3715);
}

/**
 * Advances the transition frame by the step and, at frame 13, clears frame and step and sets state 2.
 * @param record menu image record.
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
 * Reads the transition frame of a menu image.
 * @param record menu image record.
 * @return the frame field.
 */
s32 Frontend_GetMenuImageFrame(s32 *record) {
    return ((MenuImageState *)record)->frame;
}

/**
 * Tests whether the menu image has reached the transition complete state.
 * @param record menu image record.
 * @return nonzero when the state is 2.
 */
s32 Frontend_IsMenuImageTransitionComplete(s32 *record) {
    return ((MenuImageState *)record)->state == 2;
}

/**
 * Stores the resource value of a menu image.
 * @param record menu image record.
 * @param value resource value.
 */
void Frontend_SetMenuImageResource(s32 *record, s32 value) {
    ((MenuImageState *)record)->resource = value;
}

/**
 * Stores the three colour values of a menu image.
 * @param record menu image record.
 * @param first first colour value.
 * @param second second colour value.
 * @param third third colour value.
 */
void Frontend_SetMenuImageColor(s32 *record, s32 first, s32 second, s32 third) {
    ((MenuImageState *)record)->color[0] = first;
    ((MenuImageState *)record)->color[1] = second;
    ((MenuImageState *)record)->color[2] = third;
}

/**
 * Reads the state of a menu image.
 * @param record menu image record.
 * @return the state field.
 */
s32 Frontend_GetMenuImageState(s32 *record) {
    return ((MenuImageState *)record)->state;
}
