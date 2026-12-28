#include "Engine/contpad.h"

/* CONTPAD.CPP */

/**
 * Builds the player's analog axes and button masks from its controller.
 *
 * @behavior Copies the controller button masks, remapped through g_controllerButtonRemap when controlType is 0 or 1 and controlSide is 1. For control mode 0 or 1 it sets turn, pitch, strafe and forward from the stick (1/80 per unit) and buttons; pitch steps scale with profile sensitivity, g_frameElapsedTime and chargeBlend damping, and mode 1 may recentre pitch through Graphu64_DecayToZero while moving. It then writes cubed turn and strafe and copies of pitch and forward.
 * @note The ROM keeps two pieces of dead source: a first per-mode table choice that the reset to NULL overrides, and a pitch-mode test whose two arms are the same. gcc deletes the dead stores and the merged branches, but their tests still load controlType once more and keep the profile live in a saved register across Graphu64_DecayToZero.
 * @param input Controller input record to update; its controller pointer MUST be set, and pitch carries over between calls.
 * @param player Player that supplies the profile, lock state and charge state.
 */
void ContPad_BuildControllerState(ControllerInput *input, Player *player) {
    PlayerSettings *profile;
    f32 forward;
    f32 sensitivity;
    f32 pitchStep;
    f32 pitch;
    f32 strafeSquared;
    f32 turnSquared;
    f32 strafe;
    f32 turn;
    f32 recenterStep;
    f32 pitchLimit;
    f32 nextPitch;
    f32 shapedStrafe;
    ButtonRemap *remap;
    s32 sourceButtons;
    s32 mappedButtons;
    s32 strafeButtons;
    s32 forwardButtons;
    s32 moveButtons;
    s32 pitchButtons;
    s8 stickY;
    s8 controlMode;
    struct ControllerProfile *controller;

    profile = player->profile;
    sensitivity = 1.0f - (player->chargeBlend * 0.99f);
    controller = input->controller;
    pitchStep = (f32)profile->vertAnalog * 0.0078125f - 1.0f;
    pitchStep = pitchStep * 0.75f + 1.0f;
    pitchStep *= g_frameElapsedTime * (sensitivity * 0.1f);
    switch (profile->controlType) {
    case 0:
        remap = g_controllerButtonRemap;
        break;
    case 1:
        remap = g_controllerButtonRemap;
        break;
    }
    remap = NULL;
    if (profile->controlType < 2) {
        if (profile->controlType >= 0 && profile->controlSide == 1) {
            remap = g_controllerButtonRemap;
        }
    }
    if (remap != NULL) {
        input->buttons = 0;
        input->pressedButtons = 0;
        input->history[0] = 0;
        input->history[1] = 0;
        input->buttonState = 0;
        if (remap->source != 0) {
            do {
                sourceButtons = remap->source;
                mappedButtons = remap->mapped;
                if (controller->buttons & sourceButtons) {
                    input->buttons |= mappedButtons;
                }
                if (controller->pressedButtons & sourceButtons) {
                    input->pressedButtons |= mappedButtons;
                }
                if (controller->history[0] & sourceButtons) {
                    input->history[0] |= mappedButtons;
                }
                if (controller->history[1] & sourceButtons) {
                    input->history[1] |= mappedButtons;
                }
                remap++;
                if (controller->buttonState & sourceButtons) {
                    input->buttonState |= mappedButtons;
                }
            } while (remap->source != 0);
        }
    } else {
        input->buttons = controller->buttons;
        input->pressedButtons = controller->pressedButtons;
        input->history[0] = controller->history[0];
        input->history[1] = controller->history[1];
        input->buttonState = controller->buttonState;
    }
    controlMode = profile->controlType;
    switch (controlMode) {
    case 0:
        strafeButtons = input->buttons;
        if (strafeButtons & 1) {
            input->strafe = 1.0f;
        } else if (strafeButtons & 2) {
            input->strafe = -1.0f;
        } else {
            input->strafe = 0.0f;
        }
        forwardButtons = input->buttons;
        input->turn = controller->previousStickX * 0.0125f;
        if (forwardButtons & 8) {
            input->forward = 1.0f;
        } else if (forwardButtons & 4) {
            input->forward = -1.0f;
        } else {
            input->forward = 0.0f;
        }
        if (profile->lookSpring != 0) {
            input->pitch = controller->previousStickY * 0.0125f;
        } else if (player->locked == 0) {
            stickY = controller->previousStickY;
            if (stickY != 0) {
                input->pitch += pitchStep * 0.0125f * stickY;
            }
            pitch = input->pitch;
            if (1.0f < pitch) {
                input->pitch = 1.0f;
            } else if (pitch < -1.0f) {
                input->pitch = -1.0f;
            }
        }
        break;
    case 1:
        moveButtons = input->buttons;
        input->turn = controller->previousStickX * 0.0125f;
        if (moveButtons & 1) {
            input->strafe = 1.0f;
        } else if (moveButtons & 2) {
            input->strafe = -1.0f;
        } else {
            input->strafe = 0.0f;
        }
        if (player->locked == 0) {
            input->forward = controller->previousStickY * 0.0125f;
        } else {
            input->forward = 0.0f;
        }
        pitchButtons = input->buttons;
        if (!(pitchButtons & 0x10)) {
            if (pitchButtons & 8) {
                nextPitch = input->pitch + pitchStep * 0.75f;
                pitchLimit = 1.0f;
                if (pitchLimit < nextPitch) {
                    nextPitch = pitchLimit;
                }
                input->pitch = nextPitch;
            } else if (pitchButtons & 4) {
                nextPitch = input->pitch - pitchStep * 0.75f;
                pitchLimit = -1.0f;
                if (nextPitch < pitchLimit) {
                    nextPitch = pitchLimit;
                }
                input->pitch = nextPitch;
            } else if (profile->lookSpring != 0) {
                forward = input->forward;
                if (forward != 0.0f && player->chargeEnabled == 0) {
                    recenterStep = forward * (sensitivity * 0.1f);
                    if (recenterStep < 0.0f) {
                        recenterStep = -recenterStep;
                    }
                    input->pitch = Graphu64_DecayToZero(input->pitch, recenterStep);
                }
            }
        }
        break;
    }
    strafe = input->strafe;
    strafeSquared = strafe * strafe;
    if (strafeSquared < 0.0f) {
        shapedStrafe = strafe * -strafeSquared;
    } else {
        shapedStrafe = strafe * strafeSquared;
    }
    turn = input->turn;
    turnSquared = turn * turn;
    input->shapedStrafe = shapedStrafe;
    if (turnSquared < 0.0f) {
        input->shapedTurn = turn * -turnSquared;
    } else {
        input->shapedTurn = turn * turnSquared;
    }
    if (profile->lookSpring != 0) {
        input->shapedForward = input->forward;
        input->shapedPitch = input->pitch;
    } else {
        input->shapedForward = input->forward;
        input->shapedPitch = input->pitch;
    }
}

/**
 * Resets a controller input record and attaches its controller.
 *
 * @behavior Clears the record through ContPad_ClearControllerInput, then stores attributes as its controller pointer.
 * @param input Controller input record.
 * @param attributes Address of the controller record the input will read.
 */
void ContPad_InitControllerInput(struct ControllerInput *input, s32 attributes) {
    ContPad_ClearControllerInput(input);
    input->controller = (struct ControllerProfile *)attributes;
}

/**
 * Clears the analog and button fields of a controller input record.
 *
 * @behavior Zeroes the four axes, the four shaped axes, the held and pressed button masks, both history words and the button state. The controller pointer stays as it was.
 * @param object Controller input record to clear.
 */
void ContPad_ClearControllerInput(ControllerInput *object) {
    object->turn = 0;
    object->pitch = 0;
    object->strafe = 0;
    object->forward = 0;
    object->shapedTurn = 0;
    object->shapedPitch = 0;
    object->shapedStrafe = 0;
    object->shapedForward = 0;
    object->buttons = 0;
    object->pressedButtons = 0;
    object->history[0] = 0;
    object->history[1] = 0;
    object->buttonState = 0;
}

/**
 * Swaps two pairs of button bits in a button mask.
 *
 * @behavior Exchanges bit 0x10000 with bit 0x8 and bit 0x80000 with bit 0x4. All other bits pass through; touches no state.
 * @param buttons Button mask to remap.
 * @return The remapped button mask.
 */
s32 ContPad_SwapButtonPairs(s32 buttons)
{
  int secondSourceMask;
  s32 remappedButtons;
  secondSourceMask = 0x80000;
  remappedButtons = buttons & 0xFFF6FFF3;
  if (buttons & 0x10000)
  {
    remappedButtons |= 8;
  }
  if (buttons & 8)
  {
    remappedButtons = remappedButtons | 0x10000;
  }
  if (buttons & secondSourceMask)
  {
    remappedButtons |= 4;
  }
  if (buttons & 4)
  {
    remappedButtons |= 0x80000;
  }
  return remappedButtons;
}

/* G_CONTROLLERBUTTONREMAP_DE.CPP */
#if defined(VERSION_DE)
ButtonRemap g_controllerButtonRemap[20] = {
    { 0x8000, 0x8000 },
    { 0x4000, 0x4000 },
    { 0x20, 0x10 },
    { 0x10, 0x20 },
    { 0x2000, 0x2000 },
    { 0x1000, 0x1000 },
    { 0x800, 0x8 },
    { 0x200, 0x2 },
    { 0x100, 0x1 },
    { 0x400, 0x4 },
    { 0x8, 0x800 },
    { 0x2, 0x200 },
    { 0x1, 0x100 },
    { 0x4, 0x400 },
    { 0x10000, 0x10000 },
    { 0x20000, 0x20000 },
    { 0x40000, 0x40000 },
    { 0x80000, 0x80000 },
    { 0, 0 },
    /* The DE table holds one more record after its terminator; no instruction reads it. */
    { 0, (s32)0xFFFFFFFF },
};
#endif

/* G_CONTROLLERBUTTONREMAP_RESOURCES.CPP */
#if defined(VERSION_EU)
ButtonRemap g_controllerButtonRemap[19] = {
    { 0x8000, 0x8000 },
    { 0x4000, 0x4000 },
    { 0x20, 0x10 },
    { 0x10, 0x20 },
    { 0x2000, 0x2000 },
    { 0x1000, 0x1000 },
    { 0x800, 0x8 },
    { 0x200, 0x2 },
    { 0x100, 0x1 },
    { 0x400, 0x4 },
    { 0x8, 0x800 },
    { 0x2, 0x200 },
    { 0x1, 0x100 },
    { 0x4, 0x400 },
    { 0x10000, 0x10000 },
    { 0x20000, 0x20000 },
    { 0x40000, 0x40000 },
    { 0x80000, 0x80000 },
    { 0, 0 },
};
#if defined(VERSION_EU)
char g_staleTextEnToute[8] __attribute__((aligned(4))) = "EN TOUTE";
#endif
#endif

/* G_CONTROLLERBUTTONREMAP.CPP */
#if defined(VERSION_EU_X)
ButtonRemap g_controllerButtonRemap[19] = {
    { 0x8000, 0x8000 },
    { 0x4000, 0x4000 },
    { 0x20, 0x10 },
    { 0x10, 0x20 },
    { 0x2000, 0x2000 },
    { 0x1000, 0x1000 },
    { 0x800, 0x8 },
    { 0x200, 0x2 },
    { 0x100, 0x1 },
    { 0x400, 0x4 },
    { 0x8, 0x800 },
    { 0x2, 0x200 },
    { 0x1, 0x100 },
    { 0x4, 0x400 },
    { 0x10000, 0x10000 },
    { 0x20000, 0x20000 },
    { 0x40000, 0x40000 },
    { 0x80000, 0x80000 },
    { 0, 0 },
};
float g_controllerStickScalePair[2] = {
    1.0341676f, 1.0330299f,
};
#endif

/* G_CONTROLLERBUTTONREMAP_US.CPP */
#if defined(VERSION_US)
ButtonRemap g_controllerButtonRemap[19] = {
    { 0x8000, 0x8000 },
    { 0x4000, 0x4000 },
    { 0x20, 0x10 },
    { 0x10, 0x20 },
    { 0x2000, 0x2000 },
    { 0x1000, 0x1000 },
    { 0x800, 0x8 },
    { 0x200, 0x2 },
    { 0x100, 0x1 },
    { 0x400, 0x4 },
    { 0x8, 0x800 },
    { 0x2, 0x200 },
    { 0x1, 0x100 },
    { 0x4, 0x400 },
    { 0x10000, 0x10000 },
    { 0x20000, 0x20000 },
    { 0x40000, 0x40000 },
    { 0x80000, 0x80000 },
    { 0, 0 },
};
/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_buttonRemapTagWords[2] = {
    0x4E476571, 0x75520000,
};
#endif

/* G_CONTROLLERBUTTONREMAP_CONTPAD.CPP */
#if defined(VERSION_US_REV1)

ButtonRemap g_controllerButtonRemap[19] = {
    { 0x8000, 0x8000 },
    { 0x4000, 0x4000 },
    { 0x20, 0x10 },
    { 0x10, 0x20 },
    { 0x2000, 0x2000 },
    { 0x1000, 0x1000 },
    { 0x800, 0x8 },
    { 0x200, 0x2 },
    { 0x100, 0x1 },
    { 0x400, 0x4 },
    { 0x8, 0x800 },
    { 0x2, 0x200 },
    { 0x1, 0x100 },
    { 0x4, 0x400 },
    { 0x10000, 0x10000 },
    { 0x20000, 0x20000 },
    { 0x40000, 0x40000 },
    { 0x80000, 0x80000 },
    { 0, 0 },
};
#endif
#if defined(VERSION_US_REV1)

/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned int g_buttonRemapScalePair[2] = {
    0x3F84F47C, 0x3F84CF4E,
};
#endif

/* CONTROL_RESETCONTROLLERPAK_DATA.CPP */

#if defined(VERSION_DE)
u8 g_controllerInputReady = 0;
#endif
#if defined(VERSION_EU)
u8 g_controllerInputReady = 0;
#endif
#if defined(VERSION_EU_X)
u8 g_controllerInputReady = 0;
#endif
#if defined(VERSION_US)
u8 g_controllerInputReady = 0;
#endif
#if defined(VERSION_US_REV1)
u8 g_controllerInputReady = 0;
#endif

/* OVLGAME_INITIALIZECONTROLLERSESSION_DATA.CPP */

unsigned char g_OvlgameInitializecontrollersessionEncodedBytes[1] __attribute__((aligned(1))) = {
    0x00,
};

#ifdef VERSION_DE
/* A 16-bit flag followed by seven 32-bit words that start two bytes in, so the record is packed to keep them unaligned. Its words are read at g_frontendTransitionCountdown. */
struct {
    unsigned short flag;
    unsigned int countdownWords[7];
} __attribute__((packed)) g_controllerSessionCountdownRecord = {
    0x0000,
    {
        0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000001,
        0x0000F000, 0x0001E800, 0x0001CC00,
    },
};
#endif
#ifdef VERSION_EU
/* A 16-bit flag followed by seven 32-bit words that start two bytes in, so the record is packed to keep them unaligned. Its words are read at g_frontendTransitionCountdown. */
struct {
    unsigned short flag;
    unsigned int countdownWords[7];
} __attribute__((packed)) g_controllerSessionCountdownRecord = {
    0x0000,
    {
        0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000001,
        0x4C455552, 0x20434F4D, 0x50524548,
    },
};
#endif
#ifdef VERSION_EU_X
/* A 16-bit flag followed by seven 32-bit words that start two bytes in, so the record is packed to keep them unaligned. Its words are read at g_frontendTransitionCountdown. */
struct {
    unsigned short flag;
    unsigned int countdownWords[7];
} __attribute__((packed)) g_controllerSessionCountdownRecord = {
    0x0000,
    {
        0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000001,
        0x3F835A18, 0x3F8334A1, 0x3F830F24,
    },
};
#endif
#ifdef VERSION_US
/* A 16-bit flag followed by seven 32-bit words that start two bytes in, so the record is packed to keep them unaligned. Its words are read at g_frontendTransitionCountdown. */
struct {
    unsigned short flag;
    unsigned int countdownWords[7];
} __attribute__((packed)) g_controllerSessionCountdownRecord = {
    0x0000,
    {
        0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000001,
        0x45425241, 0x4C5F424F, 0x52455F42,
    },
};
#endif
#ifdef VERSION_US_REV1
/* A 16-bit flag followed by seven 32-bit words that start two bytes in, so the record is packed to keep them unaligned. Its words are read at g_frontendTransitionCountdown. */
struct {
    unsigned short flag;
    unsigned int countdownWords[7];
} __attribute__((packed)) g_controllerSessionCountdownRecord = {
    0x0000,
    {
        0x00000000, 0x00000000, 0xFFFFFFFF, 0x00000001,
        0x3F83EFAF, 0x3F83CA53, 0x3F83A4F0,
    },
};
#endif
