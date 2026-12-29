#include "menu.h"
#include "Math/math_controller_events.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Common/menu_screen_elements.h"
#include "Ui/smos.h"

/**
 * Tests the held bit of a button on a device.
 * @behavior Reads one bit of the four flag bytes of the device.
 * @param device device index, 0 to 15.
 * @param control button index, 0 to 31.
 * @return nonzero when the button is recorded as held.
 */
static inline s32 ControllerButtonIsHeld(s16 device, s16 control) {
    s32 index = control / 8;
    s32 bit = 1 << (control - index * 8);
    return (s8)g_controllerEventState->flags[index + device * 4] & bit;
}

/**
 * Records whether a button on a device is held.
 * @behavior Sets the button's held bit when pressed is 1 and clears it otherwise.
 * @param device device index, 0 to 15.
 * @param control button index, 0 to 31.
 * @param pressed 1 for a press, any other value for a release.
 */
static inline void ControllerButtonSetHeld(s16 device, s16 control, s16 pressed) {
    s32 index = control / 8;
    s32 bit = 1 << (control - index * 8);
    if (pressed == 1) {
        g_controllerEventState->flags[index + device * 4] |= bit;
    } else {
        g_controllerEventState->flags[index + device * 4] &= ~bit;
    }
}

/**
 * Turns a button press or release into the menu events of the current screen.
 * @behavior On a first press, button 11 (A) sends event 1 and button 12 (B) sends event 2. Buttons 4 to 7 (D-pad
 *     up, down, left, right) send events 5 to 8 with amount 0 on each press event, preceded by one with amount 1
 *     on a first press. Every button then sends 10 on a first press and 9 on each press, or 11 on release, and its
 *     held bit is updated. The payload is source and device packed into one word.
 * @param event button event; control -1 is ignored.
 */
void DispatchControllerButtonEvent(input_event *event) {
    s32 manager;
    s32 source;
    s32 control;
    s16 pressed;

    manager = GetMenuScreenOwner();
    source = ((u16)event->source << 16) | (u16)event->device;
    control = event->control;
    pressed = event->pressed == 1;
    if (control == -1) {
        return;
    }
    switch (control) {
    case 11:
        if (pressed && !ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 1, source, control, 0);
        break;
    case 12:
        if (pressed && !ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 2, source, control, 0);
        break;
    case 4:
        if (pressed) {
            if (!ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 5, source, 1, 10000);
            Menu_RouteElementEvent(manager, 5, source, 0, 10000);
        }
        break;
    case 5:
        if (pressed) {
            if (!ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 6, source, 1, 10000);
            Menu_RouteElementEvent(manager, 6, source, 0, 10000);
        }
        break;
    case 6:
        if (pressed) {
            if (!ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 7, source, 1, 10000);
            Menu_RouteElementEvent(manager, 7, source, 0, 10000);
        }
        break;
    case 7:
        if (pressed) {
            if (!ControllerButtonIsHeld((u16)event->device, control)) Menu_RouteElementEvent(manager, 8, source, 1, 10000);
            Menu_RouteElementEvent(manager, 8, source, 0, 10000);
        }
        break;
    }
    if (pressed == 1) {
        if (!ControllerButtonIsHeld((u16)event->device, control)) {
            Menu_RouteElementEvent(manager, 10, source, control, 0);
        }
        Menu_RouteElementEvent(manager, 9, source, control, 0);
    } else {
        Menu_RouteElementEvent(manager, 11, source, control, 0);
    }
    ControllerButtonSetHeld((u16)event->device, control, pressed);
}

/**
 * Returns the stored axis state of an axis group on a device.
 * @behavior Computes the address only.
 * @param device device index, 0 to 15.
 * @param control axis group index, 0 to 15.
 * @return pointer into the controller event state.
 */
static inline ControllerAxisState *Controller_FindAxisState(s32 device, s16 control) {
    return &g_controllerEventState->axes[device][control];
}

/**
 * Records an axis event and sends direction events for the axes that changed.
 * @behavior Stores the new position of axis group control - 352. A rising or falling y sends event 5 or 6, x sends
 *     8 or 7, to the current screen. The event's amount is 1 only when this change crossed the repeat threshold
 *     (positive or negative) and its context is the new axis value. The old x and y are then brought up to date.
 * @param event axis event; kind 2 updates x only, 3 x and y, 4 x, y and z. control MUST be 352 to 367.
 * @note Events are sent on every change of value; only those with amount 1 move menu focus.
 */
void DispatchControllerAxisEvents(input_event *event) {
    s32 id, threshold, yValue, xValue, yCode, xCode, yCross, xCross;
    s16 dimensions;
    s32 device;
    u32 range;
    s32 hasZ;
    u16 sourceId;
    ControllerAxisState *state;
    sourceId = event->source;
    device = event->device;
    dimensions = (u16)event->kind;
    id = ((u32)sourceId << 16) | (u16)device;
    threshold = Smos_GetControlRepeatLimit();
    yValue = 0;
    xValue = 0;
    range = (u16)(dimensions - 3);
    hasZ = (s16)dimensions == 4;
    state = Controller_FindAxisState(device, event->control - 352);
    state->oldX = state->x;
    if (range < 2) state->oldY = state->y;
    if (hasZ) state->oldZ = state->z;
    state->x = event->x;
    if (range < 2) state->y = event->y;
    if (hasZ) state->z = event->z;
    yCode = 0; xCode = 0; yCross = 0; xCross = 0;
    if (state->y > state->oldY) {
        if (state->oldY < threshold) yCross = threshold < state->y;
        yCode = 5; yValue = state->y;
    } else if (state->y < state->oldY) {
        if (-threshold < state->oldY && state->y < -threshold) yCross = 1;
        yCode = 6; yValue = state->y;
    }
    if (state->x > state->oldX) {
        if (state->oldX < threshold && threshold < state->x) xCross = 1;
        xCode = 8; xValue = state->x;
    } else if (state->x < state->oldX) {
        if (-threshold < state->oldX && state->x < -threshold) xCross = 1;
        xCode = 7; xValue = state->x;
    }
    if (yCode != 0) Menu_RouteElementEvent(GetMenuScreenOwner(), yCode, id, yCross, yValue);
    if (xCode != 0) Menu_RouteElementEvent(GetMenuScreenOwner(), xCode, id, xCross, xValue);
    state->oldX = state->x;
    state->oldY = state->y;
}

/**
 * Routes a raw controller event by kind, unless the installed filter consumes it.
 * @behavior Returns at once when the filter returns 1. Kind 0 sends menu event 17. Kind 1 (button) and kinds 2 to
 *     4 (axis) are handled only for source 4, which is rewritten to 3 before the button or axis dispatcher runs.
 *     Other events are ignored.
 * @param event event to dispatch; its source field is modified for button and axis events.
 */
void Controller_DispatchControllerEvent(input_event *event) {

    s32 source;

    if (g_controllerEventState->callback != 0 && g_controllerEventState->callback() == 1) {
        return;
    }

    switch (event->kind) {
    case 0:
        source = ((u16)event->source << 16) | (u16)event->device;
        Menu_RouteElementEvent(GetMenuScreenOwner(), 17, source, event->pressed, event->control);
        break;
    case 1:
        if (event->source == 4) {
            event->source = 3;
            DispatchControllerButtonEvent(event);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (event->source == 4) {
            event->source = 3;
            DispatchControllerAxisEvents(event);
        }
        break;
    }
}

/**
 * Posts a controller's stick position and the first button change since the previous frame.
 * @behavior Always sends a stick event. Then tests the buttons in the order Start, A, B, L, R, Z, D-pad up, left,
 *     right, down, C up, left, right, down, mapped to button ids 13, 11, 12, 9, 8, 10, 4, 6, 7, 5, 0, 2, 3 and 1,
 *     and sends a press or release for the first one that differs.
 * @param controllerProfile controller profile (struct ControllerProfile) giving port, current and previous button
 *     masks and stick values.
 * @note Only one button edge is posted per call, so further changes made in the same frame are not reported.
 */
void Controller_DispatchControllerProfileChanges(char *controllerProfile) {
    s32 current;
    s32 previous;
    current = ((struct ControllerProfile *)(controllerProfile))->buttons;
    previous = ((struct ControllerProfile *)(controllerProfile))->previousButtons;
    Controller_SendControllerStickEvent(((struct ControllerProfile *)(controllerProfile))->port, ((struct ControllerProfile *)(controllerProfile))->stickX,
                  ((struct ControllerProfile *)(controllerProfile))->stickY);
    if (current == previous) {
        return;
    }
    if (!(current & (0x1000))) goto release_start; if (previous & (0x1000)) goto select_start; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (13), 1); return; release_start: if (!(previous & (0x1000))) goto next_start; select_start: if (current & (0x1000)) goto next_start; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (13), 0); return; next_start: /* Start */
    if (!(current & (0x8000))) goto release_a; if (previous & (0x8000)) goto select_a; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (11), 1); return; release_a: if (!(previous & (0x8000))) goto next_a; select_a: if (current & (0x8000)) goto next_a; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (11), 0); return; next_a: /* A */
    if (!(current & (0x4000))) goto release_b; if (previous & (0x4000)) goto select_b; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (12), 1); return; release_b: if (!(previous & (0x4000))) goto next_b; select_b: if (current & (0x4000)) goto next_b; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (12), 0); return; next_b: /* B */
    if (!(current & (0x20))) goto release_l; if (previous & (0x20)) goto select_l; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (9), 1); return; release_l: if (!(previous & (0x20))) goto next_l; select_l: if (current & (0x20)) goto next_l; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (9), 0); return; next_l: /* L */
    if (!(current & (0x10))) goto release_r; if (previous & (0x10)) goto select_r; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (8), 1); return; release_r: if (!(previous & (0x10))) goto next_r; select_r: if (current & (0x10)) goto next_r; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (8), 0); return; next_r: /* R */
    if (!(current & (0x2000))) goto release_z; if (previous & (0x2000)) goto select_z; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (10), 1); return; release_z: if (!(previous & (0x2000))) goto next_z; select_z: if (current & (0x2000)) goto next_z; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (10), 0); return; next_z: /* Z */
    if (!(current & (0x800))) goto release_d_up; if (previous & (0x800)) goto select_d_up; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (4), 1); return; release_d_up: if (!(previous & (0x800))) goto next_d_up; select_d_up: if (current & (0x800)) goto next_d_up; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (4), 0); return; next_d_up: /* D-Up */
    if (!(current & (0x200))) goto release_d_left; if (previous & (0x200)) goto select_d_left; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (6), 1); return; release_d_left: if (!(previous & (0x200))) goto next_d_left; select_d_left: if (current & (0x200)) goto next_d_left; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (6), 0); return; next_d_left: /* D-Left */
    if (!(current & (0x100))) goto release_d_right; if (previous & (0x100)) goto select_d_right; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (7), 1); return; release_d_right: if (!(previous & (0x100))) goto next_d_right; select_d_right: if (current & (0x100)) goto next_d_right; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (7), 0); return; next_d_right: /* D-Right */
    if (!(current & (0x400))) goto release_d_down; if (previous & (0x400)) goto select_d_down; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (5), 1); return; release_d_down: if (!(previous & (0x400))) goto next_d_down; select_d_down: if (current & (0x400)) goto next_d_down; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (5), 0); return; next_d_down: /* D-Down */
    if (!(current & (8))) goto release_c_up; if (previous & (8)) goto select_c_up; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (0), 1); return; release_c_up: if (!(previous & (8))) goto next_c_up; select_c_up: if (current & (8)) goto next_c_up; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (0), 0); return; next_c_up: /* C-Up */
    if (!(current & (2))) goto release_c_left; if (previous & (2)) goto select_c_left; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (2), 1); return; release_c_left: if (!(previous & (2))) goto next_c_left; select_c_left: if (current & (2)) goto next_c_left; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (2), 0); return; next_c_left: /* C-Left */
    if (!(current & (1))) goto release_c_right; if (previous & (1)) goto select_c_right; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (3), 1); return; release_c_right: if (!(previous & (1))) goto next_c_right; select_c_right: if (current & (1)) goto next_c_right; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (3), 0); return; next_c_right: /* C-Right */
    if (!(current & (4))) goto release_c_down; if (previous & (4)) goto select_c_down; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (1), 1); return; release_c_down: if (!(previous & (4))) goto next_c_down; select_c_down: if (current & (4)) goto next_c_down; Controller_SendControllerButtonEvent(((struct ControllerProfile *)(controllerProfile))->port, (1), 0); return; next_c_down: /* C-Down */
}

/**
 * Installs the callback that may consume controller events before dispatch.
 * @behavior Stores the callback in the controller event state, which MUST be allocated.
 * @param filter callback returning 1 to consume the event, or 0 to remove the filter.
 */
void Controller_SetControllerEventFilter(s32 (*filter)(void)) {
    g_controllerEventState->callback = filter;
}

/**
 * Marks every button of all 16 devices as released.
 * @behavior Clears the 64 held flag bytes; the axis states and the filter are kept.
 */
void Controller_ClearControllerFlags(void) {
    s32 idx;
    s32 i;
    s32 j;
    Callback *context;

    j = 0;
    do {
        i = 0;
        do {
            idx = i + j * 4;
            i += 1;
            context = g_controllerEventState;
            context->flags[idx] = 0;
        } while (i < 4);
        j += 1;
    } while (j < 16);
}

struct Record *Cache_AllocateMemory(s32 size);

/**
 * Creates the controller event state.
 * @behavior Allocates 3140 bytes from the resource heap, stores them in g_controllerEventState and clears them.
 * @hazard The allocation is not checked for failure.
 */
void Controller_AllocateControllerContext(void) {
    Callback *callback;
    callback = Cache_AllocateMemory(3140);
    g_controllerEventState = callback;
    XPlus_FillBytes(callback, 0, 3140);
}

/**
 * Releases the controller event state.
 * @behavior Frees it and clears g_controllerEventState. No controller event MUST be dispatched until it is
 *     allocated again.
 */
void Controller_FreeControllerContext(void) {
    Cache_FreeMemory(g_controllerEventState);
    g_controllerEventState = 0;
}

/**
 * Posts a button press or release for a device.
 * @behavior Builds a kind 1 event with source 4 and passes it to Controller_DispatchControllerEvent.
 * @param device device index, 0 to 15.
 * @param control button index, 0 to 31.
 * @param pressed nonzero for a press, 0 for a release.
 */
void Controller_SendControllerButtonEvent(s16 device, s16 control, s32 pressed) {
    input_event event;

    event.source = 4;
    event.device = device;
    event.kind = 1;
    event.control = control;
    event.clearedAfterControl = 0;
    event.pressed = pressed != 0;
    event.x = 0;
    event.y = 0;
    event.z = 0;
    Controller_DispatchControllerEvent(&event);
}

/**
 * Posts a stick position for a device.
 * @behavior Builds a kind 3 event for axis control 354 with both values multiplied by 100 and dispatches it.
 * @param device device index, 0 to 15.
 * @param stickX raw stick x value.
 * @param stickY raw stick y value.
 */
void Controller_SendControllerStickEvent(s16 device, s32 stickX, s32 stickY) {
    input_event m;

    m.source = 4;
    m.kind = 3;
    m.control = 354;
    m.x = stickX * 100;
    m.device = device;
    m.clearedAfterControl = 0;
    m.pressed = 0;
    m.y = stickY * 100;
    m.z = 0;
    Controller_DispatchControllerEvent(&m);
}

#if !(defined(VERSION_EU) || defined(VERSION_US))
/* Jump table of the controller button dispatch switch: nine entries, five consecutive cases, three shared defaults and two early cases. */
#endif

#if defined(VERSION_DE)
float k_MathControllerEventsData[3] = {
    0.0f, 1.875f, 0.0f,
};
#endif

#if defined(VERSION_US)
const unsigned int k_dispatchControllerButtonEventJumpTableTrailingWords[3] = { 0x00400000, 0x00020004, 0x00000004 };
#endif
#if defined(VERSION_EU)
const unsigned int k_dispatchControllerButtonEventJumpTableTrailingWords[3] = { 0x00C81804, 0x00A91006, 0x00624025 };
#endif

#if defined(VERSION_EU_X)
char s_specialThanksHeadingFragmentEuX[12] = "  SPECIAL TH";
#endif

#if defined(VERSION_US_REV1)
char s_specialThanksHeadingFragmentUsRev1[12] = "ECIAL THANKS";
#endif
