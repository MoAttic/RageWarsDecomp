#include "types.h"

/* Control_UpdateControllerRumble consumes and subtracts this interval. */
float g_controllerRumbleUpdateInterval = 1.0f;

/* The two damage paths use separate copies of the final four values. */
const f32 k_damageEventScaleConstants[16] = {
    0.5f, 0.04f, 1.0f, 1.0f, 1.0f, 1.0f, 0.04f, 102.399994f,
    0.666667f, 0.25f, 75.0f, 11.0f,
    0.666667f, 0.25f, 75.0f, 11.0f,
};

float k_clipEventDefaultScale = 1.0f;
float k_clipEventHighFlagScale = 2.5f;
float k_clipEventLowFlagScale = 0.35f;

char g_buildVersionFormat[] = "%s %s";

/* Retained after SetN64_BeginSessionFadeIn. */
const f32 g_sessionFadeScales[2] = { 1.0f, 255.0f };
