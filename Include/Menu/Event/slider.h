#ifndef MENU_EVENT_SLIDER_H
#define MENU_EVENT_SLIDER_H
#include "types.h"
#include "Common/widget_tree.h"
extern s32 Event_HandleSliderMessage(Slider *slider, s32 msg, s32 value, s32 inputState);

/* Slider messages: the first group are input directions, the 0x1000 range reads and writes the slider. */
enum {
    SLIDER_MSG_INCREASE_A = 5,
    SLIDER_MSG_DECREASE_A = 6,
    SLIDER_MSG_DECREASE_B = 7,
    SLIDER_MSG_INCREASE_B = 8,
    SLIDER_MSG_GET_VALUE = 4096,
    SLIDER_MSG_GET_MIN = 4098,
    SLIDER_MSG_GET_MAX = 4099,
    SLIDER_MSG_SET_RANGE = 4100,
    SLIDER_MSG_SET_VALUE = 4101,
    SLIDER_MSG_GET_STEP = 4102,
    SLIDER_MSG_SET_STEP = 4103,
    SLIDER_MSG_GET_FLAGS = 4104,
    SLIDER_MSG_SET_FLAGS = 4105,
    SLIDER_MSG_VALUE_CHANGED = 4106
};

#endif
