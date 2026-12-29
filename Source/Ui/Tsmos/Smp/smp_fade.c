#include "Common/frustum.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Ui/smp_slider.h"
#include "Frontend/frontend.h"
#include "Smp/smp_slider.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Frontend/node.h"

/**
 * Animates the zoom of a fade controller's frame widget for one tick, opening it horizontally then vertically or closing it in the reverse order.
 *
 * @behavior Does nothing unless `running` is 1. In phase 1 it grows the frame's X scale by `scaleX` to `g_fadeProgressTarget`, then its Y scale by `scaleY`; passing the target sets `g_fadeProgressMinimum` as an overshoot, and the next tick snaps to the target and enters phase 3. In phase 2 it shrinks Y to near `g_fadeProgressAlternateTarget`, then X to 0, and enters phase 4. Other phases change nothing.
 * @param object Fade controller; its `frame` widget MUST be set.
 * @return Always 0.
 */
s32 Smp_UpdateFadeProgress(MenuFadeWidget *object) {
    MenuFadeWidget *owner = object;
    f32 value, target, result;
    MenuFadeWidget *frame;
    if (object->running == 1) {
        switch (object->phase) {
        case 1:
            frame = object->frame;
            target = g_fadeProgressTarget;
            value = frame->progressX;
            if (value != target) {
                if (value < target) {
                    result = value + object->scaleX;
                    if (result < 0.0f) result = 0.0f;
                    else if (target < result) result = target;
                    frame->progressX = result;
                } else frame->progressX = value - g_fadeProgressRetreatStep;
            } else {
                value = frame->progressY;
                if (value != target) {
                    if (value < target) {
                        frame->progressY = value + object->scaleY;
                        object = object->frame;
                        if (target < object->progressY) object->progressY = g_fadeProgressMinimum;
                    } else {
                        frame->progressY = target;
                        object->phase = 3;
                    }
                }
            }
            break;
        case 2:
            frame = object->frame;
            target = g_fadeProgressAlternateTarget;
            value = frame->progressY;
            if (target < value - target) {
                if (target < value) {
                    result = value - object->scaleY;
                    if (result < target) result = target;
                    else if (g_fadeProgressHorizontalMaximum < result) result = g_fadeProgressHorizontalMaximum;
                    frame->progressY = result;
                } else frame->progressY = value + g_fadeProgressAdvanceStep;
            } else {
                value = frame->progressX;
                if (value != 0.0f) {
                    if (0.0f < value) {
                        result = value - object->scaleX;
                        if (result < 0.0f) result = 0.0f;
                        else if (g_fadeProgressMaximum < result) result = g_fadeProgressMaximum;
                        frame->progressX = result;
                    } else frame->progressX = value + g_fadeProgressHorizontalAdvanceStep;
                } else owner->phase = 4;
            }
            break;
        case 3: break;
        }
    }
    return 0;
}

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
const float g_fadeProgressConstants[8] = {
    1.0f, 0.01f, 1.2f, 0.05f, 1.0f, 0.01f,
    1.0f, 0.01f,
};
#endif

/**
 * Creates a controller that zooms a frame widget open from zero width and starts it with the opening sound.
 *
 * @behavior Allocates and zeroes a 124-byte kind 2912 widget linked to the frame and the colour widget, sets both scale steps to `g_fadeWidgetInitialScale`, sets the frame's scale to (0, `g_fadeWidgetInitialProgress`), copies the four colours and derives two colour steps over 75 ticks. Sets `active` and `running`, enters phase 1, which plays flat sound 3703, and inserts the controller before the frame.
 * @param frameId Resource id of the frame widget on the current menu screen.
 * @param itemId Resource id of the widget whose colours are copied.
 * @return The new fade controller.
 * @note The colour steps are unsigned, so a negative channel difference wraps to a large value. This file does not read them back.
 * @hazard The lookups and the allocation are not checked for null.
 */
MenuFadeWidget *SmpFade_CreateFadeWidget(s32 frameId, s32 itemId) {
    MenuFadeWidget *frame;
    s32 context;
    MenuFadeWidget *result;

    frame = Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), frameId & 0xFFFF);
    context = Node_GetScreenData(GetMenuScreenOwner());
    result = Cache_AllocateMemory(124);
    XPlus_FillBytes(result, 0, 124);
    result->kindB = 2912;
    result->flags = 8;
    result->kindA = 2912;
    result->frame = frame;
    result->item = Node_FindWidgetByResourceId((void*)context, itemId & 0xFFFF);
    result->scaleX = g_fadeWidgetInitialScale;
    result->scaleY = g_fadeWidgetInitialScale;
    result->frame->progressXWord = 0;
    result->frame->progressY = g_fadeWidgetInitialProgress;
    result->copies[0] = result->item->colours[0];
    result->copies[1] = result->item->colours[1];
    result->copies[2] = result->item->colours[2];
    result->copies[3] = result->item->colours[3];
    result->greenStep = (((result->item->colours[1] & 0xFF0000) >> 16) -
                         ((result->item->colours[0] & 0xFF0000) >> 16)) / 75;
    result->redStep = (((u32)result->item->colours[0] >> 24) - ((u32)result->item->colours[1] >> 24)) / 75U;
    result->active = 1;
    SmpSlider_EnableTransition(result);
    SmpSlider_SetTransitionMode(result, 1);
    Node_InsertWidgetBefore(frame, result);
    return result;
}

/**
 * Registers the fade widget kind with the screen manager.
 *
 * @behavior Binds `SmpSlider_DispatchTransitionEvent` as event handler and `SmpSlider_IgnoreFormattedMessage` as draw handler of widget kind 2912, with handler flags 3.
 */
void SmpFade_RegisterFadeClass(void) {
    SmSmngr_RegisterElementHandlers(2912, g_SmpSlider_DispatchTransitionEventAddress, g_SmpSlider_IgnoreFormattedMessageAddress, 3);
}

#if !(defined(VERSION_US_REV1))
const float g_fadeWidgetSecondaryProgressConstants[2] = {
    0.33333334f, 0.05f,
};
#endif

#if defined(VERSION_US)
unsigned int k_SmpFadeData[2] = {
    0x00000000, 0x00164D55,
};
#endif

#if defined(VERSION_EU_X)
float g_smpFadeScaleConstants[2] = {
    0.10810811f, 0.5f,
};
#endif

#if defined(VERSION_EU)
unsigned int g_smpFadeUnreferencedWordsEu[2] = {
    0x0800FFE0, 0x01270134,
};
#endif

#if defined(VERSION_DE)
void *g_smpFadeDispatchEntryPointers[2] = {
    &g_actionEnterDispatchTable[0x70],
    &g_damageDispatchTable[0x90],
};
#endif

#if defined(VERSION_US_REV1)
const float g_fadeWidgetProgressConstants[2] = {
    0.33333334f, 0.05f,
};
#endif

#if defined(VERSION_US_REV1)
float g_fadeWidgetPulseConstants[2] = {
    0.10810811f, 0.5f,
};
#endif
