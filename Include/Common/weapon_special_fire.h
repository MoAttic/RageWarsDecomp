#ifndef COMMON_WEAPON_SPECIAL_FIRE_H
#define COMMON_WEAPON_SPECIAL_FIRE_H
#include "types.h"
#include "Common/camera_shake.h"




extern float g_weaponShakeInitialAngle;

extern float g_weaponShakeAngleRate;

extern float g_weaponEasedSpinNegativeFeedbackLimit;

extern float g_weaponReleaseSpinTarget;


extern float g_weaponDelayStateLifetime;




extern float g_weaponEasedSpinClampedFeedback;


extern float g_weaponAlternateFireAnimationThreshold;


extern float g_weaponShakeActiveDecay;

extern float g_weaponEasedSpinPositiveFeedbackScale;


extern float g_weaponEasedSpinSpinTargetScale;

extern float g_weaponEasedSpinPositiveOutputScale;

extern float g_weaponShakeIdleDecay;


extern float g_weaponEasedSpinNegativeFeedbackScale;

#endif
