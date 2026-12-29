#include "Ovlgame/match.h"
#include "Common/pakqueuestate.h"
#include "Libultra/Os/control_updatecontrollerrumble_data.CPP.h"
#include "Ui/Smos/SM_SMngr.h"
#include "Render/setn64_updatefadetransition.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Control/control.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* render_controller_input.CPP */

/**
 * Completes the pending serial interface transaction chosen by the pak front end state.
 *
 * @behavior State 0 blocks for the pad read, feeds the four profiles and rebuilds g_combinedControllerProfile (ORed flags and buttons, stick sums scaled by g_controllerInputScale). State 1 blocks for the status query and refreshes all four connections. State 3 resets the controllers; state 2 does nothing.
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

/**
 * Runs the once-per-frame controller and rumble update.
 *
 * @behavior Does nothing until g_controllerInputReady. Recycles finished rumble nodes and tries the read lock without waiting; with it, reads the controller states, updates all four rumble motors, then starts a status query (state 0 with a pak enabled, moving to state 1) or a pad read (other cases, returning to state 0), and releases the lock.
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

/**
 * Tracks removal and reinsertion of controller paks.
 *
 * @behavior For each port with the pak enabled, a present pak is marked as seen and, if it had gone missing, raises the port's change state to 1; a seen pak that is now absent is marked for that. Ports without the pak enabled have all three flags cleared.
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
 * Refreshes the connection state of a controller profile after a status query.
 *
 * @behavior A newly plugged controller has its mode, listener position, sticks, input buttons and button history cleared (repeat delay 48), its pak fields cleared and its rumble pool set up. The connected flag is always set to the plug state from the port's status byte.
 * @param profile Controller profile whose port is checked.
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
 * Feeds one pad reading into a controller profile's latched input.
 *
 * @behavior Does nothing when not connected. Adds stick direction bits 0x10000..0x80000 beyond 30, shrinks the stick toward zero by 3 and clamps it to 80, then latches buttons and new presses. For 20 button bits it tracks double taps within 30 frames, a press with repeat after 48 frames then every 5, and releases after at most 8 held frames.
 * @param state Controller profile to update.
 * @param x Raw stick x.
 * @param y Raw stick y.
 * @param buttons Raw pad buttons; only the low 16 bits are used.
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
 * Pulses the rumble motor of a controller according to its active effects.
 *
 * @behavior Acts only with an active pak. Zeroes the level and frees the effects when mode is 0, the clock is paused, the world is frozen or the game mode word is not 13; otherwise sums the global pool's level at the profile's position and its own pool. The level accumulates in pakTimer; reaching the update interval starts the motor, any other frame stops it.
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

/**
 * Reinitializes the rumble pak of a connected controller.
 *
 * @behavior When input is ready and the controller is connected, waits for the read lock, reads the controller states, sets mode, level and timer to 0, rebuilds the rumble nodes, initializes the motor, stops it twice and initializes it again, setting pakActive on success. Leaves the front end state at 2 and releases the lock.
 * @param pakProfile Controller profile to reset.
 * @note The profile mode is left 0, and pakActive is not cleared when the second initialization fails.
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
 * Tests whether START was newly pressed.
 *
 * @behavior Reads bit 0x1000 of the word at 0xB4, the pressed buttons of a controller profile.
 * @param object Controller profile of the player.
 * @return 1 when the bit is set, otherwise 0.
 */
int Control_IsStartPressed(struct ControllerProfile *object) {
    int flags = object->pressedButtons & 0x1000;
    return flags != 0;
}

/**
 * Tests the START press bit; same test as Control_IsStartPressed.
 *
 * @behavior Reads bit 0x1000 of the word at 0xB4, the pressed buttons of a controller profile.
 * @param effect Controller profile of the player.
 * @return 1 when the bit is set, otherwise 0.
 */
int Control_IsStartButtonSet(struct ControllerProfile *effect) {
    int flag = effect->pressedButtons & 0x1000;
    return flag != 0;
}

/**
 * Tests whether A was newly pressed.
 *
 * @behavior Reads bit 0x8000 of the pressed buttons.
 * @param profile Controller profile.
 * @return 1 when the bit is set, otherwise 0.
 */
unsigned int Control_IsAButtonPressed(struct ControllerProfile *profile) {
    return ((u8)(profile->pressedButtons >> 8)) >> 7;
}

/**
 * Tests for a left press or repeat from any left input.
 *
 * @behavior Tests buttonState against 0x20202 (D-pad, C and stick left).
 * @param object Controller profile.
 * @return 1 or 0.
 */
int Control_IsLeftPressed(struct ControllerProfile *object) {
    return (object->buttonState & 0x20202) != 0;
}

/**
 * Tests for a right press or repeat from any right input.
 *
 * @behavior Tests buttonState against 0x40101 (D-pad, C and stick right).
 * @param object Controller profile.
 * @return 1 or 0.
 */
int Control_IsRightPressed(struct ControllerProfile *object) {
    return (object->buttonState & 0x40101) != 0;
}

/**
 * Tests for an up press or repeat from any up input.
 *
 * @behavior Tests buttonState against 0x10808 (D-pad, C and stick up).
 * @param controllerProfile Controller profile.
 * @return 1 or 0.
 */
int Control_IsNavUp(ControllerProfile *controllerProfile) {
    int flag = controllerProfile->buttonState & 0x10808;
    return flag != 0;
}

/**
 * Tests for a down press or repeat from any down input.
 *
 * @behavior Tests buttonState against 0x80404 (D-pad, C and stick down).
 * @param controllerProfile Controller profile.
 * @return 1 or 0.
 */
int Control_IsNavDown(ControllerProfile *controllerProfile) {
    int flag = controllerProfile->buttonState & 0x80404;
    return flag != 0;
}

/**
 * Tests the B press bit.
 *
 * @behavior Reads bit 0x4000 of the word at 0xB4, the pressed buttons of a controller profile.
 * @param effect Controller profile of the player.
 * @return 1 when the bit is set, otherwise 0.
 */
int Control_IsButtonBSet(struct ControllerProfile *effect) {
    int flag = effect->pressedButtons & 0x4000;
    return flag != 0;
}

/**
 * Tests the A press bit; same test as Control_IsAButtonPressed.
 *
 * @behavior Reads bit 0x8000 of the pressed buttons.
 * @param controllerProfile Controller profile.
 * @return 1 when the bit is set, otherwise 0.
 */
int Control_IsButtonAPressed(struct ControllerProfile *controllerProfile) {
    return ((u8)(controllerProfile->pressedButtons >> 8)) >> 7;
}

/**
 * Commits the latched input of all controllers for the frame.
 *
 * @behavior When input is ready, commits each of the four profiles and, only when both Tsmos_IsFrontendActive and Tsmos_IsControllerStateActive return 1, dispatches that profile's changes. Then commits g_combinedControllerProfile.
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
 * Moves a profile's latched input into the fields the game reads.
 *
 * @behavior Saves buttons as previousButtons, copies stickX and stickY to previousStickX and previousStickY, copies the input buttons, presses and three history words to buttons, pressedButtons, history and buttonState, and clears the latched presses and histories.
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
 * @behavior Receives from g_controllerReadMessageQueue and records the calling thread id on success.
 * @param block Message queue flag: 1 waits for the lock, 0 returns at once.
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
 * @behavior Sets the recorded thread id to -1 and sends the token back to the read queue, waiting if it is full.
 */
void Control_ReleasePakLock(void) {

    g_controllerAudioThreadId = -1;
    osSendMesg(&g_controllerReadMessageQueue, 0, 1);
}

/**
 * Reads and clears the pak reinsertion state of a port.
 *
 * @behavior Returns 0 without touching anything when the port's pak is not enabled. Otherwise clears the port's g_controllerPakState.
 * @param controllerPort Controller port, 0..3.
 * @return The state before clearing.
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
 * Reads the pak reinsertion state of a port without clearing it.
 *
 * @behavior Reads g_controllerPakState; writes nothing.
 * @param controllerPort Controller port, 0..3.
 * @return The state, or 0 when the port's pak is not enabled.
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
 * @behavior Reads bit 3 of the port's status byte; a clear bit means connected.
 * @param controllerPort Controller port, 0..3.
 * @return 1 or 0.
 */
int Control_IsControllerConnected(int controllerPort) {
    return ((g_controllerReadStatusBytes[controllerPort * 4] >> 3) ^ 1) & 1;
}

/**
 * Tests whether a controller pak is inserted.
 *
 * @behavior Reads bit 0 of the port's pak status byte.
 * @param controllerPort Controller port, 0..3.
 * @return 1 or 0.
 */
int Control_IsControllerPakPresent(int controllerPort) {
    return g_controllerPakStatusBytes[controllerPort * 4] & 1;
}

/**
 * Tests whether any controller is plugged in.
 *
 * @behavior Scans the four status bytes and stops at the first connected port.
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
 * @behavior Reads the four status bytes; writes nothing.
 * @return Number of connected ports, 0..4.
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
 * @behavior Scans the ports in order, counting the connected ones.
 * @param connectedOrdinal Zero-based position among connected controllers; MUST NOT be negative.
 * @return The port 0..3, or -1 when there are not that many controllers.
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
 * Tests whether the pak of any port is enabled.
 *
 * @behavior Scans the four enable bytes.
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
 * Reads whether the pak of a port is enabled.
 *
 * @behavior Reads the port's enable byte.
 * @param controllerPort Controller port, 0..3.
 * @return The enable byte.
 */
int Control_IsControllerPakEnabled(int controllerPort) {
    return g_controllerPakEnabledBytes[controllerPort];
}

/**
 * Enables the pak of a port.
 *
 * @behavior Sets the port's enable byte to 1.
 * @param controllerPort Controller port, 0..3.
 */
void Control_EnableControllerPak(int controllerPort) {
    g_controllerPakEnabledBytes[controllerPort] = 1;
}

/**
 * Disables the pak of a port.
 *
 * @behavior Sets the port's enable byte to 0.
 * @param controllerPort Controller port, 0..3.
 */
void Control_DisableControllerPak(int controllerPort) {
    g_controllerPakEnabledBytes[controllerPort] = 0;
}

/**
 * Enables the paks of all four ports.
 *
 * @behavior Sets the four enable bytes to 1, from port 3 down.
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

/**
 * Disables the paks of all four ports.
 *
 * @behavior Sets the four enable bytes to 0, from port 3 down.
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

const float g_snapshotModeColorScale[3] = {
    1.0f, 1.0f, 0.003921569f,
};

/**
 * Sets the rumble mode of one controller profile.
 *
 * @behavior Stores the mode; mode 0 also reinitializes the profile's pak through Control_ResetControllerPak.
 * @param slot Controller profile.
 * @param profileMode New mode; 0 disables rumble.
 */
void Control_SetProfileMode(ControllerProfile *slot, s32 profileMode) {
    slot->mode = profileMode;
    if (profileMode == 0) {
        Control_ResetControllerPak(slot);
    }
}

/**
 * Reinitializes the pak of every controller profile.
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
 * Sets the rumble mode of all four controller profiles.
 *
 * @behavior Stores the mode in each profile. Mode 0 also reinitializes each pak and frees all global rumble nodes.
 * @param a New mode; 0 disables rumble.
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
 * Saves the four rumble modes and resets the paks.
 *
 * @behavior Copies each profile's mode into g_controllerSnapshotProfileValues, frees all global rumble nodes, reinitializes the four paks (which leaves connected profiles at mode 0) and sets g_controllerSetupSaved.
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
 * Restores the saved rumble modes.
 *
 * @behavior Does nothing unless a setup was saved. Reinitializes the four paks, then writes the saved modes back, frees all global rumble nodes and clears g_controllerSetupSaved.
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
 * @behavior Sets g_controlMenuControlFlag to 0.
 */
void Control_ClearMenuControlFlag(void) {
    g_controlMenuControlFlag = 0;
}

/**
 * Sets the menu control flag.
 *
 * @behavior Sets g_controlMenuControlFlag to 1.
 */
void Control_SetMenuControlFlag(void) {
    g_controlMenuControlFlag = 1;
}

/**
 * Cycles the actor snapshot through its modes.
 *
 * @behavior When SetN64_IsModeThirteen and g_sessionOptionResetMode allow, steps the mode 0, 1, 2, 0, saves the actors and records the active actor kind; with game.local 0 it records the first player's model instead and turns mode 1 into 2 when that model differs from the active kind or the pose is 22..33. Otherwise the mode is 0. A nonzero mode arms a 240-frame countdown and activates the snapshot.
 * @note A test of the address of g_world.mode against zero never fires.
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
 * @behavior Sets the snapshot's active flag, mode and countdown to 0.
 */
void Control_ResetActorSnapshot(void) {
    g_controllerActorSnapshot.active = 0;
    g_controllerActorSnapshot.mode = 0;
    g_controllerActorSnapshot.countdown = 0;
}

/**
 * Returns the actor id recorded with the snapshot.
 *
 * @behavior Reads savedActorId; writes nothing.
 * @return The saved actor id.
 */
s32 Control_GetSnapshotActorId(void) {
    return g_controllerActorSnapshot.savedActorId;
}

/**
 * Tests whether the actor snapshot is active.
 *
 * @behavior Reads the active flag; writes nothing.
 * @return The active flag, 1 or 0.
 */
int Control_IsSnapshotActive(void) {
    return g_controllerActorSnapshot.active;
}

/**
 * Deactivates the actor snapshot.
 *
 * @behavior Sets the active flag to 0, leaving mode and countdown.
 */
void Control_DeactivateActorSnapshot(void) {
    g_controllerActorSnapshot.active = 0;
}

/**
 * Restores the actors from the snapshot.
 *
 * @behavior Copies each listed actor's saved state block back. In snapshot mode 1 it also restores position and heading and sets the first actor part's model from the saved section index.
 * @hazard The snapshot holds 8 entries and the actor count is not checked against it.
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
            actor->actorParts[0].region = Scene_GetModelSectionTwoRecord(&g_world, snapshot->handles[i]);
        }
    }
}

/**
 * Counts down the snapshot timer.
 *
 * @behavior Lowers a nonzero countdown by one and sets the snapshot mode to 0 when it reaches zero.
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
 * @behavior For each listed actor stores its state block, position, heading and the model section index of its first part.
 * @hazard The snapshot holds 8 entries and the actor count is not checked against it.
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
        snapshot->handles[i] = Scene_GetModelSectionTwoIndex(&g_world, actor->actorParts[0].region);
        list = (ActorList *)&g_playerViewRenderContext;
    }
}

/**
 * Binds a curve player to a curve and rewinds it.
 *
 * @behavior Writes value to the first word and zeroes the time and value words.
 * @param record Curve player of three words.
 * @param value Address of the curve.
 */
void Control_InitializeCurvePlayer(unsigned int *record, unsigned int value) {
    record[0] = value;
    record[1] = 0;
    record[2] = 0;
}

/**
 * Advances an effect curve player by one frame.
 *
 * @behavior Type 0 adds a frame step, divided by the refresh rate, to the time. Type 1 subtracts a step and, at or below zero, adds the period and picks a new random value between the scaled minimum and maximum. Other types do nothing.
 * @param curvePlayer Curve player.
 * @return 1 when a type 0 curve's time has reached its length, otherwise 0.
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

/**
 * Returns the current value of an effect curve.
 *
 * @behavior Type 0 indexes its 16 byte samples by time * 16 / length and scales by 1/255. Type 1 returns the player's random value. Writes nothing.
 * @param p Curve player.
 * @return The curve value, or 0 for other types.
 * @hazard A type 0 player whose time has reached length indexes past the samples; callers MUST drop it once Control_AdvanceEffectCurve returns 1.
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
