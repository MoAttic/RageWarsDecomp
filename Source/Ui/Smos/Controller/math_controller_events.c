#include "menu.h"
#include "Math/math_controller_events.h"
#include "Scene/cache_allocateresourceat.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Common/menu_screen_elements.h"

/**
 * Tests the held flag bit of a control on a device.
 * @param device device index.
 * @param control control index.
 * @return nonzero when the control's held bit is set.
 */
static inline s32 ControllerButtonIsHeld(s16 device, s16 control) {
    s32 index = control / 8;
    s32 bit = 1 << (control - index * 8);
    return (s8)g_controllerEventState->flags[index + device * 4] & bit;
}

/**
 * Sets the held flag bit of a control on a device on a press and clears it otherwise.
 * @param device device index.
 * @param control control index.
 * @param pressed 1 for a press.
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
 * Turns one control event into screen manager events: directional controls send their own event, then every control sends 10 on a first press and 9 on a press, or 11 on a release, and its held flag is updated.
 * @param event control event to turn into menu events.
 * @behavior Translates a button press or release into the screen events menus react to, including direction events for the pad, and tracks whether the button is held.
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
 * Finds the stored axis state of a control on a device.
 * @param device device index.
 * @param control axis control index.
 * @return the axis state.
 */
static inline ControllerAxisState *Controller_FindAxisState(s32 device, s16 control) {
    return &g_controllerEventState->axes[device][control];
}

/**
 * Updates a device's stored axis position from the event and sends direction events for each axis that moved, flagging crossings of the repeat threshold.
 * @param event axis event.
 * @behavior Turns stick movement into direction events, sending one when an axis crosses the repeat threshold.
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
 * Runs the controller filter, then routes a control event by kind to the button or axis dispatcher, or as a plain menu event.
 * @param event control event to dispatch.
 * @behavior Passes a controller event through the installed filter, then sends whatever remains to the button, axis or menu path.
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
 * Dispatch the first controller-button edge since the previous sample.
 *
 * @name CInput__DispatchButtonEdges
 * @param controllerProfile Per-controller input context: its port
 *             identifier is carried by emitted events, it holds the current and
 *             previous button bitfields and the current analog-stick X and Y samples.
 *
 * The analog-stick sample is posted first through Controller_SendControllerStickEvent. If the
 * digital button bitfields differ, the masks are then tested in priority
 * order. The first 0-to-1 transition calls Controller_SendControllerButtonEvent(port, event, 1) for
 * a press, while the first 1-to-0 transition calls it with 0 for a release;
 * the function returns after dispatching that one digital edge.
 *
 * Button event map: Start 0x1000 -> 13; A 0x8000 -> 11; B 0x4000 -> 12;
 * L 0x0020 -> 9; R 0x0010 -> 8; Z 0x2000 -> 10; D-Up 0x0800 -> 4;
 * D-Left 0x0200 -> 6; D-Right 0x0100 -> 7; D-Down 0x0400 -> 5;
 * C-Up 0x0008 -> 0; C-Left 0x0002 -> 2; C-Right 0x0001 -> 3;
 * C-Down 0x0004 -> 1.
 *
 * Game role: Converts raw controller state into the press/release events used
 * by firing, jumping, weapon switching, menu navigation, and pausing.
 * @behavior Compares the controller profile with the previous sample and dispatches the first button that changed.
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
 * Sets the callback that may consume controller events before dispatch.
 * @param filter callback returning 1 to consume an event.
 * @behavior Installs a callback that may swallow controller events before they reach the menus.
 */
void Controller_SetControllerEventFilter(s32 (*filter)(void)) {
    g_controllerEventState->callback = filter;
}

/**
 * Clears the held flags of all 16 devices.
 * @behavior Forgets every held button on all sixteen devices, so no input appears stuck down.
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

/** Store a word through the global pointer at g_controllerEventState. */

struct Record *Cache_AllocateMemory(s32 size);

/**
 * Allocates and clears the controller event state.
 * @behavior Creates the cleared event state that controller dispatch keeps between frames.
 */
void Controller_AllocateControllerContext(void) {
    Callback *callback;
    callback = Cache_AllocateMemory(3140);
    g_controllerEventState = callback;
    XPlus_FillBytes(callback, 0, 3140);
}

/**
 * Frees the controller event state and clears its pointer.
 * @behavior Discards the controller event state, after which dispatch must not run until it is allocated again.
 */
void Controller_FreeControllerContext(void) {
    Cache_FreeMemory(g_controllerEventState);
    g_controllerEventState = 0;
}

/**
 * Builds a button event for a device and control and dispatches it.
 * @param device device index.
 * @param control control index.
 * @param pressed nonzero for a press.
 * @behavior Injects a button press or release for a device as if the player had pressed it.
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
 * Builds a stick event from scaled stick values and dispatches it.
 * @param device device index.
 * @param stickX stick x value, scaled by 100.
 * @param stickY stick y value, scaled by 100.
 * @behavior Injects a stick position for a device as if the player had moved it.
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
