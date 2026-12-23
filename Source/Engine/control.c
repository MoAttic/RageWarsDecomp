#include "Ovlgame/match.h"
#include "Common/pakqueuestate.h"
#include "Libultra/Os/control_updatecontrollerrumble_data.CPP.h"
#include "Ui/Smos/SM_SMngr.h"
#include "Render/setn64_updatefadetransition.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Control/control.h"

/* render_controller_input.CPP */

/* In state 0, waits for the pad-read reply and combines the four input profiles
 * by ORing their flags and summing and scaling their stick values. State 1
 * waits for the query reply and refreshes the four connection records.
 * State 3 resets the controllers. State 2 leaves the profiles alone. */

/**
 * Reads the controller state from the serial interface.
 *
 * @behavior By the pak front end state. State 0 waits for the pad read, updates each of the four profiles from
 *    its stick and buttons and builds the combined profile by merging them, scaling the sticks. State 1 waits
 *    for the status query and refreshes every profile's connection. State 3 resets the controllers and state 2
 *    does nothing.
 */
void Control_ReadControllerStates(void) {
    ControllerProfile *summary;
    s32 i;
    f32 scale;

    switch (g_controllerPakFrontendState) {
    case 0:
        osRecvMesg((OSMesgQueue *)&g_controllerSiMessageQueue, (OSMesg *)g_controllerSiMessageBuffer, 1);
        osContGetReadData(g_controllerPadData);
        g_combinedControllerProfile.port = -1;
        g_combinedControllerProfile.connected = 0;
        g_combinedControllerProfile.stickX = 0;
        g_combinedControllerProfile.stickY = 0;
        g_combinedControllerProfile.previousStickX = 0;
        g_combinedControllerProfile.previousStickY = 0;
        g_combinedControllerProfile.buttons = 0;
        g_combinedControllerProfile.previousButtons = 0;
        g_combinedControllerProfile.pressedButtons = 0;
        g_combinedControllerProfile.history[0] = 0;
        g_combinedControllerProfile.history[1] = 0;
        g_combinedControllerProfile.buttonState = 0;
        g_combinedControllerProfile.inputButtons = 0;
        g_combinedControllerProfile.inputPreviousButtons = 0;
        g_combinedControllerProfile.inputPressedButtons = 0;
        g_combinedControllerProfile.inputHistory[0] = 0;
        g_combinedControllerProfile.inputHistory[1] = 0;
        g_combinedControllerProfile.inputHistory[2] = 0;
        summary = &g_combinedControllerProfile;
        for (i = 0; i < 4; i++) {
            Control_UpdateControllerInput(&g_controllerProfiles[i], g_controllerPadData[i].stick_x, g_controllerPadData[i].stick_y,
                             g_controllerPadData[i].button);
            summary->connected |= g_controllerProfiles[i].connected;
            summary->stickX += g_controllerProfiles[i].stickX;
            summary->stickY += g_controllerProfiles[i].stickY;
            summary->previousStickX += g_controllerProfiles[i].previousStickX;
            summary->previousStickY += g_controllerProfiles[i].previousStickY;
            summary->buttons |= g_controllerProfiles[i].buttons;
            summary->pressedButtons |= g_controllerProfiles[i].pressedButtons;
            summary->history[0] |= g_controllerProfiles[i].history[0];
            summary->history[1] |= g_controllerProfiles[i].history[1];
            summary->buttonState |= g_controllerProfiles[i].buttonState;
            summary->inputButtons |= g_controllerProfiles[i].inputButtons;
            summary->inputPreviousButtons |= g_controllerProfiles[i].inputPreviousButtons;
            summary->inputPressedButtons |= g_controllerProfiles[i].inputPressedButtons;
            summary->inputHistory[0] |= g_controllerProfiles[i].inputHistory[0];
            summary->inputHistory[1] |= g_controllerProfiles[i].inputHistory[1];
            summary->inputHistory[2] |= g_controllerProfiles[i].inputHistory[2];
        }
        scale = g_controllerInputScale;
        g_combinedControllerProfile.stickX = (s32)(g_combinedControllerProfile.stickX * scale);
        g_combinedControllerProfile.stickY = (s32)(g_combinedControllerProfile.stickY * scale);
        g_combinedControllerProfile.previousStickX = (s32)(g_combinedControllerProfile.previousStickX * scale);
        g_combinedControllerProfile.previousStickY = (s32)(g_combinedControllerProfile.previousStickY * scale);
        break;
    case 1:
        osRecvMesg((OSMesgQueue *)&g_controllerSiMessageQueue, (OSMesg *)g_controllerSiMessageBuffer, 1);
        osContGetQuery(g_controllerQueryStatus);
        for (i = 0; i < 4; i++) {
            Control_RefreshControllerConnection(&g_controllerProfiles[i]);
        }
        break;
    case 2:
        break;
    case 3:
        osContReset(&g_controllerSiMessageQueue, g_controllerQueryStatus);
        break;
    }
}

/* With controller input ready, recycles finished rumble effects and tries to
 * take the Pak queue lock without waiting. After handling the current input
 * state and updating rumble, state 0 starts a status query if any Pak is
 * enabled, otherwise a pad read. States 1 to 3 return to state 0 and start
 * a pad read. The routine then returns the lock token. */

/**
 * Per frame controller update.
 *
 * @behavior Does nothing until input is ready. It recycles finished rumble nodes and tries to take the read
 *    lock without waiting. With the lock it reads the controller states and updates the rumble of the four
 *    profiles. Then it starts a status query when state is 0 and some pak is enabled, otherwise a pad read,
 *    returning states 1 to 3 to state 0. It releases the lock.
 */
void Control_PollControllerPaks(void) {
    s32 locked;
    s32 i;

    if (g_controllerInputReady != 0) {
        Rumble_RecycleFinishedEffectNodes(&g_controllerRumblePool);
        if ((locked = osRecvMesg(&g_controllerReadMessageQueue, 0, 0) == 0)) {
            g_controllerAudioThreadId = osGetThreadId(0);
        }
        if (locked) {
            Control_ReadControllerStates();
            for (i = 0; i < 4; i++) {
                Control_UpdateControllerRumble(&g_controllerProfiles[i]);
            }
            switch (g_controllerPakFrontendState) {
            case 0:
                if (Control_IsAnyControllerPakEnabled() != 0) {
                    g_controllerPakFrontendState = 1;
                    osContStartQuery(&g_controllerSiMessageQueue);
                } else {
                    osContStartReadData(&g_controllerSiMessageQueue);
                }
                break;
            case 1:
            case 2:
            case 3:
                g_controllerPakFrontendState = 0;
                osContStartReadData(&g_controllerSiMessageQueue);
                break;
            }
            g_controllerAudioThreadId = -1;
            osSendMesg(&g_controllerReadMessageQueue, 0, 1);
        }
    }
}

/* Updates the state of the four controller ports: a port whose device is gone clears all three flags; a port whose device responds is marked ready, turning a pending reconnection into a reconnect event; a ready port that stops responding is marked pending. */

/**
 * Tracks the insertion and removal of controller paks.
 *
 * @behavior For each of the four ports with the pak enabled it marks a present pak as seen and, if a
 *    reinitialize was pending, sets its state to 1. A pak that disappeared is flagged for reinitialize. Ports
 *    without the pak enabled are cleared.
 */
void Control_TrackControllerPakChanges(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (Control_IsControllerPakEnabled(i) != 0) {
            if (Control_IsControllerPakPresent(i) != 0) {
                g_controllerPakProbePending[i] = 1;
                if (g_controllerPakReinitializePending[i] != 0) {
                    g_controllerPakState[i] = 1;
                    g_controllerPakReinitializePending[i] = 0;
                }
            } else if (g_controllerPakProbePending[i] != 0) {
                g_controllerPakReinitializePending[i] = 1;
            }
        } else {
            g_controllerPakState[i] = 0;
            g_controllerPakReinitializePending[i] = 0;
            g_controllerPakProbePending[i] = 0;
        }
    }
}

/**
 * Refreshes the connection state of a controller profile.
 *
 * @behavior Reads the plugged status of the profile's port. A newly plugged controller is reset, its pak data
 *    cleared and its rumble pool set up. The connected flag is set to the current plug state.
 * @param profile Controller profile to refresh.
 */
void Control_RefreshControllerConnection(ControllerProfile *profile) {
    ControllerProfile *controller = profile;
    s32 port;
    s32 plugged;
    s32 rechecked;
    s32 i;

    port = controller->port;
    plugged = ((g_controllerReadStatusBytes[port * 4] >> 3) ^ 1) & 1;
    if (plugged != 0 && controller->connected == 0) {
        i = 0;
        controller->port = port;
        controller->connected = 0;
        controller->pakActive = 0;
        controller->mode = 0;
        controller->reset = 0;
        controller->spatialX = 0;
        controller->spatialY = 0;
        controller->spatialZ = 0;
        controller->stickX = 0;
        controller->stickY = 0;
        controller->previousStickX = 0;
        controller->previousStickY = 0;
        controller->inputPreviousButtons = 0;
        controller->inputButtons = 0;
        controller->inputPressedButtons = 0;
        controller->inputHistory[0] = 0;
        controller->inputHistory[1] = 0;
        controller->inputHistory[2] = 0;
        do {
            controller->buttonHistory[i].taps = 0;
            controller->buttonHistory[i].age = 0;
            controller->buttonHistory[i].repeat = 48;
            controller->buttonHistory[i].held = 0;
            i += 1;
        } while (i < 32);
        rechecked = ((g_controllerReadStatusBytes[port * 4] >> 3) ^ 1) & 1;
        controller->pakAmount = 0;
        controller->pakTimer = 0;
        controller->connected = rechecked;
        Rumble_InitPoolNodes(&controller->effectPool, &controller->effectNodes, 3);
    }
    controller->connected = plugged;
}

/**
 * Feeds the stick and buttons of a controller into its profile.
 *
 * @behavior Returns when the profile is not connected. It adds the stick direction bits to the button mask
 *    beyond a dead zone of 30, shifts the stick toward zero by 3 and updates the button history, press and
 *    repeat tracking with a repeat of 48 frames.
 * @param state Controller profile.
 * @param x Stick x.
 * @param y Stick y.
 * @param buttons Button bits.
 */
void Control_UpdateControllerInput(ControllerProfile *state, s8 x, s8 y, u32 buttons) {
    f32 fx, fy;
    u32 old, pressed, mask;
    ControllerButtonHistory *button;
    s32 i;
    if (state->connected == 0) return;
    buttons &= 0xFFFF;
    if (x < -30) buttons |= 0x20000;
    else if (x > 30) buttons |= 0x40000;
    if (y < -30) buttons |= 0x80000;
    else if (y > 30) buttons |= 0x10000;
    if (x > 0) { x = x - 3; if (x < 0) x = 0; }
    else { x = x + 3; if (x > 0) x = 0; }
    if (y > 0) { y = y - 3; if (y < 0) y = 0; }
    else { y = y + 3; if (y > 0) y = 0; }
    fx = x;
    fy = y;
    if (fx == -128.0f) fx = -127.0f;
    if (fy == -128.0f) fy = -127.0f;
    fx = fx < -80.0f ? -80.0f : fx;
    fx = 80.0f < fx ? 80.0f : fx;
    if (fy < -80.0f) fy = -80.0f;
    if (80.0f < fy) fy = 80.0f;
    old = state->inputButtons;
    state->stickX = (s32)fx;
    state->stickY = (s32)fy;
    state->inputButtons = buttons;
    state->inputPreviousButtons = old;
    pressed = (old ^ buttons) & buttons;
    state->inputPressedButtons |= pressed;
    state->inputHistory[2] |= pressed;
    mask = 1;
    button = state->buttonHistory;
    i = 19;
    do {
        if (pressed & mask) {
            if ((s8)button->age < 30) {
                button->age = 0;
                button->taps++;
                if (button->taps > 1) { state->inputHistory[1] |= mask; button->taps = 0; }
            } else { button->taps = 1; button->age = 0; }
        }
        button->age++;
        if ((s8)button->age > 30) button->age = 30;
        if (buttons & mask) {
            if ((s8)button->held >= 0) button->held += 2;
            button->repeat--;
            if ((s8)button->repeat < 0) { button->repeat += 5; state->inputHistory[2] |= mask; }
        } else {
            if ((u8)button->held < 17) {
                if (!(state->inputPreviousButtons & mask)) button->held = 0;
                else { state->inputHistory[0] |= mask; button->held = 0; }
            } else button->held = 0;
            state->inputHistory[2] &= ~mask;
            button->repeat = 48;
        }
        button++;
        mask <<= 1;
    } while (i-- != 0);
}

/* CONTROL.CPP */

/**
 * Steps the rumble motor of a controller.
 *
 * @behavior For an active profile it clears the rumble amount and frees its effect nodes when the state is 0,
 *    the clock is paused, the world is frozen or the game is not in the playing mode. Otherwise it recycles
 *    finished effects and sums the spatial rumble levels into the amount. It adds the amount to the timer and
 *    starts the motor when the timer passes the update interval, and stops the motor otherwise.
 * @param profile Controller profile with rumble state.
 */
void Control_UpdateControllerRumble(ControllerProfile *profile) {
    Triple zero;
    void *object;
    s32 *global;
    f32 first;

    if (profile->pakActive != 0) {
        zero.x = 0;
        zero.y = 0;
        zero.z = 0;
        if (profile->mode == 0) {
            goto reset;
        }
        global = &g_gameSession.clockPaused;
        if ((*global != 0) || (g_world.frozen != 0) || (global[-6] != 13)) {
reset:
            profile->pakAmount = 0.0f;
            Rumble_FreeAllPoolNodes(&profile->effectPool);
        } else {
            object = &profile->effectPool;
            Rumble_RecycleFinishedEffectNodes(object);
            first = Rumble_GetSpatialEffectLevel(&g_controllerRumblePool, profile->spatialX, profile->spatialY, profile->spatialZ);
            profile->pakAmount = first + Rumble_GetSpatialEffectLevel(object, zero.x, zero.y, zero.z);
        }
        if (profile->pakActive != 0) {
            if (profile->pakAmount != 0.0f) {
                profile->pakTimer += profile->pakAmount;
                if (profile->pakTimer >= g_controllerRumbleUpdateInterval) {
                    profile->pakTimer -= g_controllerRumbleUpdateInterval;

#if defined(VERSION_EU)
Control_StartMotorEu
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
Control_StartMotorEuX
#elif defined(VERSION_US)
osMotorStart
#else
osMotorStart
#endif
((void *)&profile->pak);
                    return;
                }
            }

#if defined(VERSION_EU)
Control_StopMotorEu
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_EU) || defined(VERSION_US)
Control_StopMotorEuX
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
((unsigned int (*)(void *))Control_StopMotorEuX)
#endif
#elif defined(VERSION_US)
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
osMotorStop
#elif defined(VERSION_US)
((unsigned int (*)(void *))osMotorStop)
#endif
#else
#if defined(VERSION_DE)
((unsigned int (*)(void *))Control_StopMotorDe)
#elif defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Control_StopMotorDe
#endif
#endif
((void *)&profile->pak);
        }
    }
}

/* When input is ready and the profile has Pak flags, takes the Pak queue
 * lock and calls the input state handler before clearing rumble state.
 * Initializes the motor and runs the version-specific stop routine twice.
 * A successful second initialization marks the Pak active before the queue
 * token is returned. */

/**
 * Resets a controller pak profile.
 *
 * @behavior When input is ready and the profile has flags, it takes the read lock, reads the controller states
 *    and clears the rumble state, amount and timer. It sets up the rumble effect nodes, initializes the motor,
 *    stops it twice and initializes it again, marking the pak active when that succeeds. It releases the lock.
 * @param pakProfile Controller profile to reset.
 */
void Control_ResetControllerPak(ControllerProfile *pakProfile) {

    u32 address=(u32)pakProfile;
    char *o=(char *)address;

    if (g_controllerInputReady != 0 && ((ControllerProfile *)address)->connected != 0) {
        if (osRecvMesg(&g_controllerReadMessageQueue, 0, 1) == 0) {
            g_controllerAudioThreadId = osGetThreadId(0);
        }
        Control_ReadControllerStates();
        g_controllerPakFrontendState = 2;
        ((ControllerProfile *)o)->mode = 0;
        ((ControllerProfile *)o)->pakAmount = 0;
        ((ControllerProfile *)o)->pakTimer = 0;
        Rumble_InitPoolNodes(&((ControllerProfile *)o)->effectPool, &((ControllerProfile *)o)->effectNodes, 3);
        osMotorInit(&g_controllerSiMessageQueue, &((ControllerProfile *)o)->pak, pakProfile->port);

#if defined(VERSION_EU)
Control_StopMotorEu
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_EU) || defined(VERSION_US)
Control_StopMotorEuX
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
((u32 (*)(void *))Control_StopMotorEuX)
#endif
#elif defined(VERSION_US)
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
osMotorStop
#elif defined(VERSION_US)
((u32 (*)(void *))osMotorStop)
#endif
#else
#if defined(VERSION_DE)
((u32 (*)(void *))Control_StopMotorDe)
#elif defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Control_StopMotorDe
#endif
#endif
(&((ControllerProfile *)o)->pak);

#if defined(VERSION_EU)
Control_StopMotorEu
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
#if defined(VERSION_EU) || defined(VERSION_US)
Control_StopMotorEuX
#elif defined(VERSION_EU_X) || defined(VERSION_US_REV1)
((u32 (*)(void *))Control_StopMotorEuX)
#endif
#elif defined(VERSION_US)
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
osMotorStop
#elif defined(VERSION_US)
((u32 (*)(void *))osMotorStop)
#endif
#else
#if defined(VERSION_DE)
((u32 (*)(void *))Control_StopMotorDe)
#elif defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
Control_StopMotorDe
#endif
#endif
(&((ControllerProfile *)o)->pak);
        if (osMotorInit(&g_controllerSiMessageQueue, &((ControllerProfile *)o)->pak, pakProfile->port) == 0) {
            ((ControllerProfile *)o)->pakActive = 1;
        }
        g_controllerPakFrontendState = 2;
        g_controllerAudioThreadId = -1;
        osSendMesg(&((PakQueueState *)&g_controllerPakFrontendState)->queue, 0, 1);
    }
}

/**
 * Report whether flag 0x1000 is set in the word.
 *
 * @behavior Returns whether flag 0x1000 is set in the state.
 * @param object Controller state.
 * @return 1 or 0.
 */
int Control_IsStartPressed(Shared_Effect *object) {
    int flags = object->state & 0x1000;
    return flags != 0;
}

/**
 * Tests the start button state.
 *
 * @behavior Returns whether flag 0x1000 is set in the state.
 * @param effect Controller state.
 * @return 1 or 0.
 */
int Control_IsStartButtonSet(Shared_Effect *effect) {
    int flag = effect->state & 0x1000;
    return flag != 0;
}

/**
 * Return the high bit of the byte.
 *
 * @behavior Returns the top bit of the second byte of the pressed buttons.
 * @param profile Controller profile.
 * @return 1 or 0.
 */
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile) {
    return ((u8)(profile->pressedButtons >> 8)) >> 7;
}

/**
 * Report whether any of the selected object flag bytes are set.
 *
 * @behavior Returns whether any of the left bits 0x20202 is set in the button state.
 * @param object Controller profile.
 * @return 1 or 0.
 */
int Control_IsLeftPressed(struct ControllerProfile *object) {
    return (object->buttonState & 0x20202) != 0;
}

/**
 * Report whether any selected status bit is set.
 *
 * @behavior Returns whether any of the right bits 0x40101 is set in the button state.
 * @param object Controller profile.
 * @return 1 or 0.
 */
int Control_IsRightPressed(struct ControllerProfile *object) {
    return (object->buttonState & 0x40101) != 0;
}

/**
 * Tests the up direction.
 *
 * @behavior Returns whether any of the up bits 0x10808 is set in the button state.
 * @param controllerProfile Controller profile.
 * @return 1 or 0.
 */
int Control_IsNavUp(ControllerProfile *controllerProfile) {
    int flag = controllerProfile->buttonState & 0x10808;
    return flag != 0;
}

/**
 * Tests the down direction.
 *
 * @behavior Returns whether any of the down bits 0x80404 is set in the button state.
 * @param controllerProfile Controller profile.
 * @return 1 or 0.
 */
int Control_IsNavDown(ControllerProfile *controllerProfile) {
    int flag = controllerProfile->buttonState & 0x80404;
    return flag != 0;
}

/**
 * Tests the B button state.
 *
 * @behavior Returns whether flag 0x4000 is set in the state.
 * @param effect Controller state.
 * @return 1 or 0.
 */
int Control_IsButtonBSet(Shared_Effect *effect) {
    int flag = effect->state & 0x4000;
    return flag != 0;
}

/**
 * Tests the A button press.
 *
 * @behavior Returns the top bit of the second byte of the pressed buttons.
 * @param controllerProfile Controller profile.
 * @return 1 or 0.
 */
int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile) {
    return ((u8)(controllerProfile->pressedButtons >> 8)) >> 7;
}

/**
 * Commits the inputs of all controllers for the frame.
 *
 * @behavior When input is ready it commits each of the four profiles, dispatches profile changes unless the
 *    front end is active in the way that suppresses them, and then commits the combined profile.
 */
void Control_CommitControllerInputs(void) {
    s32 i;
    ControllerProfile *profile;
    s32 frontendActive;
    s32 frontendFlagOn;

    if (g_controllerInputReady != 0) {
        i = 0;
        frontendFlagOn = 1;
        profile = g_controllerProfiles;
        for (; i < 4; i++, profile += 1) {
            Control_CommitProfileInput(profile);
            frontendActive = Tsmos_IsFrontendActive();
            if (frontendActive != frontendFlagOn) {
                continue;
            }
            if (Tsmos_IsControllerStateActive() != frontendActive) {
                continue;
            }
            Controller_DispatchControllerProfileChanges(profile);
        }
        Control_CommitProfileInput(&g_combinedControllerProfile);
    }
}

/**
 * Shift the trailing state-history slots down and clear the newest slot.
 *
 * @behavior Moves the current stick and buttons to the previous values, computes the new pressed buttons and
 *    history from the raw state and stores the buttons, pressed buttons, history and button state.
 * @param controllerProfile Profile to commit.
 */
void Control_CommitProfileInput(ControllerProfile *controllerProfile) {
    u8 previousStickX;
    u8 previousStickY;
    s32 previousButtons;
    s32 newButtons;
    u32 newPressedButtons;
    s32 historySlot0;
    s32 historySlot1;
    s32 historySlot2;

    previousStickX = controllerProfile->stickX;
    previousStickY = controllerProfile->stickY;
    previousButtons = controllerProfile->buttons;
    newButtons = controllerProfile->inputButtons;
    newPressedButtons = controllerProfile->inputPressedButtons;
    historySlot0 = controllerProfile->inputHistory[0];
    historySlot1 = controllerProfile->inputHistory[1];
    historySlot2 = controllerProfile->inputHistory[2];
    controllerProfile->inputPressedButtons = 0;
    controllerProfile->inputHistory[0] = 0;
    controllerProfile->inputHistory[1] = 0;
    controllerProfile->inputHistory[2] = 0;
    controllerProfile->previousStickX = previousStickX;
    controllerProfile->previousStickY = previousStickY;
    controllerProfile->previousButtons = previousButtons;
    controllerProfile->buttons = newButtons;
    controllerProfile->pressedButtons = newPressedButtons;
    controllerProfile->history[0] = historySlot0;
    controllerProfile->history[1] = historySlot1;
    controllerProfile->buttonState = historySlot2;
}

/**
 * Takes the controller read lock.
 *
 * @behavior Receives from the read queue, blocking when asked, and records the audio thread id on success.
 * @param block Nonzero to wait for the lock.
 * @return 1 when the lock was taken, otherwise 0.
 */
s32 Control_AcquireControllerLock(s32 block) {

    s32 result;

    result = osRecvMesg(&g_controllerReadMessageQueue, 0, block) == 0;
    if (result != 0) {
        g_controllerAudioThreadId = osGetThreadId(0);
    }
    return result;
}

/**
 * Releases the controller read lock.
 *
 * @behavior Clears the audio thread id and sends the lock message back to the read queue.
 */
void Control_ReleasePakLock(void) {

    g_controllerAudioThreadId = -1;
    osSendMesg(&g_controllerReadMessageQueue, 0, 1);
}

/**
 * Fetch-and-clear: return the old slot value, then zero it.
 *
 * @behavior Returns 0 when the port's pak is not enabled. Otherwise it returns the pak state and clears it.
 * @param controllerPort Controller port.
 * @return The previous pak state.
 */
s32 Control_TakePakChange(s32 controllerPort) {
    s32 old;

    if (Control_IsControllerPakEnabled(controllerPort) == 0) {
        return 0;
    }
    old = g_controllerPakState[controllerPort];
    g_controllerPakState[controllerPort] = 0;
    return old;
}

/**
 * Reads the pak change state of a port.
 *
 * @behavior Returns 0 when the port's pak is not enabled, otherwise the pak state without clearing it.
 * @param controllerPort Controller port.
 * @return The pak state.
 */
s32 Control_PeekPakChange(s32 controllerPort) {
    if (Control_IsControllerPakEnabled(controllerPort) == 0) {
        return 0;
    }
    return g_controllerPakState[controllerPort];
}

/**
 * Tests whether a controller is plugged in.
 *
 * @behavior Reads the inverse of the not-connected bit of the port's status byte.
 * @param controllerPort Controller port.
 * @return 1 or 0.
 */
int Control_IsControllerConnected(int controllerPort) {
    return ((g_controllerReadStatusBytes[controllerPort * 4] >> 3) ^ 1) & 1;
}

/**
 * Tests whether a controller pak is inserted.
 *
 * @behavior Reads the low bit of the port's pak status byte.
 * @param controllerPort Controller port.
 * @return 1 or 0.
 */
int Control_IsControllerPakPresent(int controllerPort) {
    return g_controllerPakStatusBytes[controllerPort * 4] & 1;
}

/**
 * Tests whether any controller is plugged in.
 *
 * @behavior Scans the four ports and returns 1 at the first connected one.
 * @return 1 or 0.
 */
s32 Control_AnyControllerConnected(void) {
    s32 i = 0;
    while (1) {
        if (!(((g_controllerReadStatusBytes[i * 4] >> 3) ^ 1) & 1)) {
            i += 1;
            if (i >= 4) {
                return 0;
            }
        } else {
            return 1;
        }
    }
}

/**
 * Counts the plugged controllers.
 *
 * @behavior Counts the connected ports of the four.
 * @return The number of connected controllers.
 */
s32 Control_CountConnectedControllers(void) {
    s32 count;
    s32 i;

    count = 0;
    i = 0;
    do {
        if (((g_controllerReadStatusBytes[i * 4] >> 3) ^ 1) & 1) {
            count += 1;
        }
        i += 1;
    } while (i < 4);
    return count;
}

/**
 * Finds the port of the nth connected controller.
 *
 * @behavior Scans the ports in order counting the connected ones and returns the port of the requested ordinal,
 *    or -1.
 * @param connectedOrdinal Zero based position among the connected controllers.
 * @return The port, or -1.
 */
s32 Control_FindConnectedControllerPort(s32 connectedOrdinal) {
    s32 connectedCount;
    s32 controllerPort;

    connectedCount = 0;
    controllerPort = 0;
loop_1:
    if (((g_controllerReadStatusBytes[controllerPort * 4] >> 3) ^ 1) & 1) {
        connectedCount += 1;
    }
    if ((connectedCount - 1) != connectedOrdinal) {
        controllerPort += 1;
        if (controllerPort >= 4) {
            return -1;
        }
        goto loop_1;
    }
    return controllerPort;
}

/**
 * Tests whether any controller pak is enabled.
 *
 * @behavior Scans the four enabled bytes and returns 1 at the first set one.
 * @return 1 or 0.
 */
s32 Control_IsAnyControllerPakEnabled(void) {
    s32 i = 0;
    while (1) {
        if (g_controllerPakEnabledBytes[i] == 0) {
            i += 1;
            if (i >= 4) {
                return 0;
            }
        } else {
            return 1;
        }
    }
}

/**
 * Tests whether the pak of a port is enabled.
 *
 * @behavior Reads the enabled byte of the port.
 * @param controllerPort Controller port.
 * @return The enabled flag.
 */
int Control_IsControllerPakEnabled(int controllerPort) {
    return g_controllerPakEnabledBytes[controllerPort];
}

/**
 * Enables the pak of a port.
 *
 * @behavior Sets the enabled byte of the port to 1.
 * @param controllerPort Controller port.
 */
void Control_EnableControllerPak(int controllerPort) {
    g_controllerPakEnabledBytes[controllerPort] = 1;
}

/**
 * Disables the pak of a port.
 *
 * @behavior Sets the enabled byte of the port to 0.
 * @param controllerPort Controller port.
 */
void Control_DisableControllerPak(int controllerPort) {
    g_controllerPakEnabledBytes[controllerPort] = 0;
}

/* Visit the four enable bytes in descending port order, starting at the last-byte symbol. */
/**
 * Enables the paks of all four ports.
 *
 * @behavior Sets the enabled byte of each port to 1.
 */
void Control_EnableAllControllerPaks(void)
{
  int pakEnabled;
  s8 *lastEnabledByte;
  s32 controllerIndex;
  s8 *enabledByte;
  pakEnabled = 1;
  controllerIndex = 3;
  lastEnabledByte = &g_controllerPakEnabledLastByte;
  enabledByte = lastEnabledByte;
  do
  {
    *enabledByte = pakEnabled;
    controllerIndex -= 1;
    enabledByte -= 1;
  }
  while (controllerIndex >= 0);
}

/* Clear the same four enable bytes in descending port order. */
/**
 * Disables the paks of all four ports.
 *
 * @behavior Sets the enabled byte of each port to 0.
 */
void Control_DisableAllControllerPaks(void) {
    s32 controllerIndex;
    s8 *enabledByte;
    controllerIndex = 3;
    enabledByte = &g_controllerPakEnabledLastByte;
    do {
        *enabledByte = 0;
        controllerIndex -= 1;
        enabledByte -= 1;
    } while (controllerIndex >= 0);
}

/* CONTROL_CYCLEACTORSNAPSHOTMODE.CPP */

/* Advances the replay mode: when replays are possible (SetN64_IsModeThirteen, g_sessionOptionResetMode and the handle table) it
 * cycles the mode 0 -> 1 -> 2 -> 0, snapshots the actors and records the camera target, promoting mode 1
 * to 2 when the player's target changed or the player is in states 0x16 to 0x21 and recording the player's
 * target instead; otherwise the mode is cleared. An active mode arms the 240-frame timer. */

/** Return the global word at g_controllerActorSnapshotSavedActorId. */

/** Clear the global word. */

/* Restores every actor from the global replay table: copies its saved state block back into the actor and, when
 * the table's mode is 1, also restores its position, its saved value and its identifier resolved from the
 * saved handle through Scene_GetModelSectionTwoRecord. */

const float g_snapshotModeColorScale[3] = {
    1.0f, 1.0f, 0.003921569f,
};
/* Mode zero runs the guarded Pak reset synchronously. */
/**
 * Sets the mode of one controller profile.
 *
 * @behavior Stores the mode and resets the profile's pak when the mode is 0.
 * @param slot Controller profile.
 * @param profileMode New mode.
 */
void Control_SetProfileMode(ControllerProfile *slot, s32 profileMode) {
    slot->mode = profileMode;
    if (profileMode == 0) {
        Control_ResetControllerPak(slot);
    }
}

/**
 * Resets the pak of every controller profile.
 *
 * @behavior Calls Control_ResetControllerPak on the four profiles.
 */
void Control_ResetControllerProfiles(void) {
    ControllerProfile *slot;
    s32 i;

    i = 0;
    slot = g_controllerProfiles;
    do {
        Control_ResetControllerPak(slot);
        i += 1;
        slot += 1;
    } while (i < 4);
}

/**
 * Sets the mode of all controller profiles.
 *
 * @behavior Stores the mode in the four profiles and resets their paks when the mode is 0, in which case it
 *    also frees all rumble pool nodes.
 * @param a New mode.
 */
void Control_SetControllerMode(s32 a) {
    ControllerProfile *slot;
    s32 i;

    i = 0;
    slot = g_controllerProfiles;
    do {
        slot->mode = a;
        if (a == 0) {
            Control_ResetControllerPak(slot);
        }
        i += 1;
        slot += 1;
    } while (i < 4);
    if (a == 0) {
        Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
    }
}

/**
 * Saves the controller mode setup.
 *
 * @behavior Copies the mode value of each profile into the snapshot array, resets each profile's pak and marks
 *    the setup as saved.
 */
void Control_SaveControllerSetup(void)
{
  s32 profileValue;
  s32 profileIndex;
  s32 profileByteOffset;
  s32 profilesReset;
  ControllerProfile *profileCursor;
  profileIndex = 0;
  profileByteOffset = 0;
  do
  {
    profileValue = *((s32 *) ((&g_controllerProfileModeBase) + profileByteOffset));
 do { g_controllerSnapshotProfileValues[profileIndex] = profileValue; profileIndex += 1; profileByteOffset += 548; } while (0);
  }
  while (profileIndex < 4);
  profilesReset = 0;
  Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
  profileCursor = g_controllerProfiles;
  do
  {
    Control_ResetControllerPak(profileCursor);
    profilesReset += 1;
    profileCursor += 1;
  }
  while (profilesReset < 4);
  g_controllerSetupSaved = 1;
}

/**
 * Restores the saved controller mode setup.
 *
 * @behavior Does nothing unless a setup was saved. It resets each profile's pak, writes the saved mode values
 *    back, frees all rumble pool nodes and clears the saved flag.
 */
void Control_RestoreControllerSetup(void) {
    ControllerProfile *slot;
    s32 i;
    s32 j;
    s32 profileByteOffset;
    s32 savedProfileValue;

    if (g_controllerSetupSaved != 0) {
        i = 0;
        slot = g_controllerProfiles;
        do {
            Control_ResetControllerPak(slot);
            i += 1;
            slot += 1;
        } while (i < 4);
        j = 0;
        profileByteOffset = 0;
        do {
            savedProfileValue = g_controllerSnapshotProfileValues[j];
            j += 1;
            *(s32 *)(&g_controllerProfileModeBase + profileByteOffset) = savedProfileValue;
            profileByteOffset += 548;
        } while (j < 4);
        Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
        g_controllerSetupSaved = 0;
    }
}

/**
 * Clears the menu control flag.
 *
 * @behavior Sets the flag to 0.
 */
void Control_ClearMenuControlFlag(void) {
    g_controlMenuControlFlag = 0;
}

/**
 * Sets the menu control flag.
 *
 * @behavior Sets the flag to 1.
 */
void Control_SetMenuControlFlag(void) {
    g_controlMenuControlFlag = 1;
}

/**
 * Cycles the actor snapshot between its modes from the debug input.
 *
 * @behavior When the mode test and the session option allow it, it steps the snapshot mode through 0, 1 and 2,
 *    saves the actors and records the actor id. In single player mode 1 falls back to mode 2 when the player's
 *    model differs from the active kind or its pose is in the range 22 to 33. A nonzero mode sets the countdown
 *    to 240 and activates the snapshot, otherwise both are cleared.
 */
void Control_CycleActorSnapshotMode(void) {
    Snapshot *snapshot;
    Player *player;
    s32 enabled;
    Shared_Game *options;

    enabled = SetN64_IsModeThirteen() != 0;
    snapshot = &g_controllerActorSnapshot;
    if (g_sessionOptionResetMode == 0) {
        enabled = 0;
    }
    if (&g_world.mode == 0) {
        enabled = 0;
    }
    if (enabled) {
        switch (snapshot->mode) {
        case 0:
            snapshot->mode = 1;
            break;
        case 1:
            snapshot->mode = 2;
            break;
        case 2:
        default:
            snapshot->mode = 0;
            break;
        }
        Control_SaveActorSnapshot();
        snapshot->savedActorId = g_activeActorKind;
        options = &g_playerViewRenderContext.game;
        if (options->local == 0) {
            player = Playerai_GetFirstPlayer(&g_playerViewRenderContext);
            if (player != 0) {
                if (snapshot->mode == 1 &&
                    (g_activeActorKind != ((Player *)player)->model ||
                     (u16)(((Player *)player)->pose - 22) < 12)) {
                    snapshot->mode = 2;
                }
                snapshot->savedActorId = ((Player *)player)->model;
            }
        }
    } else {
        snapshot->mode = 0;
    }
    if (snapshot->mode != 0) {
        snapshot->countdown = 240;
        snapshot->active = 1;
    } else {
        snapshot->countdown = 0;
        snapshot->active = 0;
    }
}

/**
 * Clears the actor snapshot state.
 *
 * @behavior Sets the active flag, mode and countdown to 0.
 */
void Control_ResetActorSnapshot(void) {
    g_controllerActorSnapshot.active = 0;
    g_controllerActorSnapshot.mode = 0;
    g_controllerActorSnapshot.countdown = 0;
}

/**
 * Returns the saved actor id of the snapshot.
 *
 * @behavior Reads the saved actor id.
 * @return The actor id.
 */
s32 Control_GetSnapshotActorId(void) {
    return g_controllerActorSnapshot.savedActorId;
}

/**
 * Tests whether the actor snapshot is active.
 *
 * @behavior Returns the active flag.
 * @return The active flag.
 */
int Control_IsSnapshotActive(void) {
    return g_controllerActorSnapshot.active;
}

/**
 * Deactivates the actor snapshot.
 *
 * @behavior Sets the active flag to 0.
 */
void Control_DeactivateActorSnapshot(void) {
    g_controllerActorSnapshot.active = 0;
}

/**
 * Restores the actors from the snapshot.
 *
 * @behavior For each actor of the player view list it restores the saved block, and in mode 1 also the
 *    position, yaw and the model record looked up from the saved handle.
 */
void Control_RestoreActorSnapshot(void) {
    s32 i;
    Player *actor;
    Snapshot *snapshot;
    ActorList *list;

    list = (ActorList *)&g_playerViewRenderContext;
    snapshot = &g_controllerActorSnapshot;
    for (i = 0; i < list->count; i++, list = (ActorList *)&g_playerViewRenderContext) {
        actor = &list->actors[i];
        *(Block70 *)&actor->state = snapshot->blocks[i];
        if (snapshot->mode == 1) {
            *(Triple *)&actor->pos = snapshot->positions[i];
            actor->heading = snapshot->values[i];
            actor->actorParts[0].model = Scene_GetModelSectionTwoRecord(&g_world, snapshot->handles[i]);
        }
    }
}

/**
 * Counts down the snapshot timer.
 *
 * @behavior Lowers a nonzero countdown by one and clears the snapshot mode when it reaches zero.
 */
void Control_TickSnapshotCountdown(void) {
    Snapshot *p = &g_controllerActorSnapshot;
    s32 v = p->countdown;
    if (v != 0) {
        v = v - 1;
        p->countdown = v;
        if (v == 0) {
            p->mode = 0;
        }
    }
}

/**
 * Saves the actors into the snapshot.
 *
 * @behavior For each actor of the player view list it saves the block, position, yaw and the handle of its
 *    model section.
 */
void Control_SaveActorSnapshot(void) {
    s32 i;
    Player *actor;
    Snapshot *snapshot;
    ActorList *list;

    list = (ActorList *)&g_playerViewRenderContext;
    snapshot = &g_controllerActorSnapshot;
    for (i = 0; i < list->count; i++) {
        actor = &list->actors[i];
        snapshot->blocks[i] = *(Block70 *)&actor->state;
        snapshot->positions[i] = *(Triple *)&actor->pos;
        snapshot->values[i] = actor->heading;
        snapshot->handles[i] = Scene_GetModelSectionTwoIndex(&g_world, actor->actorParts[0].model);
        list = (ActorList *)&g_playerViewRenderContext;
    }
}

/**
 * Initialize a three-word record with a value and two zero words.
 *
 * @behavior Stores the curve in the first word and clears the second and third words.
 * @param record Curve player record.
 * @param value Curve pointer value.
 */
void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value) {
    record[0] = value;
    record[1] = 0;
    record[2] = 0;
}

/**
 * Advances a sampled effect curve by one frame.
 *
 * @behavior A sampled curve of type 0 advances its time by one frame and returns 1 when the time reaches its
 *    length. A random curve of type 1 counts its time down and, at zero, adds its period and picks a new random
 *    value between its minimum and maximum. Both return 0 otherwise.
 * @param curvePlayer Curve player.
 * @return 1 when a sampled curve ended, otherwise 0.
 */
s32 Control_AdvanceEffectCurve(SampledEffectCurveState *curvePlayer) {
    f32 advancedTime;
    f32 remainingTime;
    s32 type;
    SampledCurve *curve;

    curve = curvePlayer->curve;
    type = curve->type;
    switch (type) {
    case 0: {
        f32 divisor = g_displayedFramebufferAndRefreshRate[1];
        advancedTime = curvePlayer->time + (g_controllerEffectTimeAdvanceScale / divisor);
        curvePlayer->time = advancedTime;
        if (curve->length <= advancedTime) {
            return 1;
        }
        goto block_7;
    }
    case 1: {
        RandomCurve *random = (void *)curve;
        f32 divisor = g_displayedFramebufferAndRefreshRate[1];
        remainingTime = curvePlayer->time - (g_controllerEffectTimeRetreatScale / divisor);
        curvePlayer->time = remainingTime;
        if (remainingTime <= 0.0f) {
            curvePlayer->time =
                remainingTime + random->period;
            curvePlayer->value = Graphu64_RandomBetween(
                (f32)random->minimum * g_controllerEffectRandomRangeScale,
                (f32)random->maximum * g_controllerEffectRandomRangeScale);
        }
        goto block_7;
    }
    default:
block_7:
        return 0;
    }
}

/* Samples a curve at the player's time: a byte-sample curve (type 0) indexes its samples by time times 16 over the curve length and scales the byte to 0..1, a constant curve (type 1) returns the player's value, and any other type yields zero. */

/**
 * Samples the current value of an effect curve.
 *
 * @behavior A type 0 curve returns the sample at the current time position scaled to 0 to 1. A type 1 curve
 *    returns its current random value and other types return 0.
 * @param p Curve player.
 * @return The curve value.
 */
float Control_SampleEffectCurve(SampledEffectCurveState *p) {
    SampledCurve *c = p->curve;

    switch (c->type) {
    case 0:
        return c->samples[(int)(p->time * 16.0f / c->length)] * (1.0f / 255.0f);
    case 1:
        return p->value;
    }
    return 0.0f;
}

/* CONTROL_READCONTROLLERSTATES_DATA.CPP */

const float g_controllerStatesQuarter[1] = {
    0.25f,
};

/* CONTROL_THREAD_LABELS_GERMAN.CPP */

#if defined(VERSION_DE)
struct {
    unsigned int w0[3];
    unsigned char b1[88];
} g_threadLabelWordsGerman = {
    {
        0x6F000000, 0x73636865, 0x64756C65,
    },
    {
        0x61, 0x75, 0x64, 0x69, 0x6F, 0x00, 0x00, 0x00, 0x73, 0x63, 0x68, 0x65, 0x64, 0x75, 0x6C, 0x65,
        0x72, 0x00, 0x00, 0x00, 0x64, 0x65, 0x66, 0x72, 0x61, 0x67, 0x67, 0x65, 0x72, 0x00, 0x00, 0x00,
        0x63, 0x61, 0x63, 0x68, 0x65, 0x00, 0x00, 0x00, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x72, 0x00, 0x00,
        0x64, 0x65, 0x63, 0x6F, 0x6D, 0x70, 0x72, 0x65, 0x73, 0x73, 0x6F, 0x72, 0x00, 0x00, 0x00, 0x00,
        0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x00, 0x00, 0x6D, 0x61, 0x69, 0x6E, 0x00, 0x00, 0x00, 0x00,
        0x69, 0x64, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00,
    },
};
#endif

/* CONTROL_RESTOREACTORSNAPSHOT.CPP */
#if defined(VERSION_US)


struct {
    unsigned int w0[3];
    unsigned char b1[88];
} g_threadLabelWordsUs = {
    {
        0x00000000, 0x116D5F46, 0x61646554,
    },
    {
        0x61, 0x75, 0x64, 0x69, 0x6F, 0x00, 0x00, 0x00, 0x73, 0x63, 0x68, 0x65, 0x64, 0x75, 0x6C, 0x65,
        0x72, 0x00, 0x00, 0x00, 0x64, 0x65, 0x66, 0x72, 0x61, 0x67, 0x67, 0x65, 0x72, 0x00, 0x00, 0x00,
        0x63, 0x61, 0x63, 0x68, 0x65, 0x00, 0x00, 0x00, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x72, 0x00, 0x00,
        0x64, 0x65, 0x63, 0x6F, 0x6D, 0x70, 0x72, 0x65, 0x73, 0x73, 0x6F, 0x72, 0x00, 0x00, 0x00, 0x00,
        0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x00, 0x00, 0x6D, 0x61, 0x69, 0x6E, 0x00, 0x00, 0x00, 0x00,
        0x69, 0x64, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00,
    },
};
#endif
#if defined(VERSION_EU)

struct {
    unsigned int w0[3];
    unsigned char b1[88];
} g_threadLabelWordsEuropean = {
    {
        0x24420010, 0xA7C20000, 0x00111400,
    },
    {
        0x61, 0x75, 0x64, 0x69, 0x6F, 0x00, 0x00, 0x00, 0x73, 0x63, 0x68, 0x65, 0x64, 0x75, 0x6C, 0x65,
        0x72, 0x00, 0x00, 0x00, 0x64, 0x65, 0x66, 0x72, 0x61, 0x67, 0x67, 0x65, 0x72, 0x00, 0x00, 0x00,
        0x63, 0x61, 0x63, 0x68, 0x65, 0x00, 0x00, 0x00, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x72, 0x00, 0x00,
        0x64, 0x65, 0x63, 0x6F, 0x6D, 0x70, 0x72, 0x65, 0x73, 0x73, 0x6F, 0x72, 0x00, 0x00, 0x00, 0x00,
        0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x00, 0x00, 0x6D, 0x61, 0x69, 0x6E, 0x00, 0x00, 0x00, 0x00,
        0x69, 0x64, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00,
    },
};
#endif

/* CONTROL_THREAD_LABELS_EUROPEAN_X.CPP */
#if defined(VERSION_EU_X)


struct {
    unsigned int w0[3];
    unsigned char b1[88];
} g_threadLabelWordsEuropeanX = {
    {
        0x0044EE24, 0x0044EE24, 0x0044EE24,
    },
    {
        0x61, 0x75, 0x64, 0x69, 0x6F, 0x00, 0x00, 0x00, 0x73, 0x63, 0x68, 0x65, 0x64, 0x75, 0x6C, 0x65,
        0x72, 0x00, 0x00, 0x00, 0x64, 0x65, 0x66, 0x72, 0x61, 0x67, 0x67, 0x65, 0x72, 0x00, 0x00, 0x00,
        0x63, 0x61, 0x63, 0x68, 0x65, 0x00, 0x00, 0x00, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x72, 0x00, 0x00,
        0x64, 0x65, 0x63, 0x6F, 0x6D, 0x70, 0x72, 0x65, 0x73, 0x73, 0x6F, 0x72, 0x00, 0x00, 0x00, 0x00,
        0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x00, 0x00, 0x6D, 0x61, 0x69, 0x6E, 0x00, 0x00, 0x00, 0x00,
        0x69, 0x64, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00,
    },
};
#endif

/* CONTROL_THREAD_LABELS_US_REV1.CPP */

#if defined(VERSION_US_REV1)
struct {
    unsigned int w0[3];
    unsigned char b1[88];
} g_threadLabelWordsUsRevision = {
    {
        0x0044E674, 0x0044E674, 0x0044E674,
    },
    {
        0x61, 0x75, 0x64, 0x69, 0x6F, 0x00, 0x00, 0x00, 0x73, 0x63, 0x68, 0x65, 0x64, 0x75, 0x6C, 0x65,
        0x72, 0x00, 0x00, 0x00, 0x64, 0x65, 0x66, 0x72, 0x61, 0x67, 0x67, 0x65, 0x72, 0x00, 0x00, 0x00,
        0x63, 0x61, 0x63, 0x68, 0x65, 0x00, 0x00, 0x00, 0x6C, 0x6F, 0x61, 0x64, 0x65, 0x72, 0x00, 0x00,
        0x64, 0x65, 0x63, 0x6F, 0x6D, 0x70, 0x72, 0x65, 0x73, 0x73, 0x6F, 0x72, 0x00, 0x00, 0x00, 0x00,
        0x66, 0x61, 0x75, 0x6C, 0x74, 0x00, 0x00, 0x00, 0x6D, 0x61, 0x69, 0x6E, 0x00, 0x00, 0x00, 0x00,
        0x69, 0x64, 0x6C, 0x65, 0x00, 0x00, 0x00, 0x00,
    },
};
#endif
