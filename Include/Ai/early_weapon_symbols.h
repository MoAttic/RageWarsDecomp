#ifndef AI_EARLY_WEAPON_SYMBOLS_H
#define AI_EARLY_WEAPON_SYMBOLS_H
#include "types.h"
#include "address_symbols.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Callbacks and animation lists of the earlier weapon state tables. */
extern u32 g_earlyChargedAlternateMode[];
extern u32 g_earlyApproachSpinPhase[];
extern u32 g_earlyForceMarkerTrigger[];
extern u32 g_earlyInitializeFireCallbacks[];
extern u32 g_earlyAmmoCost[];
extern u32 g_earlyStartStateB[];
extern u32 g_earlyUpdateStateB[];
extern u32 g_earlyAlternateEight[];
extern u32 g_earlySpecialFireAmmo[];
extern u32 g_earlyAlternateAmmo[];
extern u32 g_earlyRequestRelease[];
extern u32 g_earlyAlternateCue[];
extern u32 g_earlyAlternateCompletion[];
extern u32 g_earlyReleaseLinkedHandles[];
extern u32 g_earlyAnimationChoicesB[];
extern u32 g_earlySpinAlternate[];
extern u32 g_earlyStartupCue[];
extern u32 g_earlyAdvanceSpin[];
extern u32 g_earlySelectReleased[];
extern u32 g_earlyToggleMode[];
extern u32 g_earlyEnterChargeCues[];
extern u32 g_earlyRepeatSpin[];
extern u32 g_earlyToggleAmmoMode[];
extern u32 g_earlyStartRepeat[];
extern u32 g_earlyUpdateRepeat[];
extern u32 g_earlyAnimatedFire[];
extern u32 g_earlyDelayStateEight[];
extern u32 g_earlyTriggerRelease[];
extern u32 g_earlyHeldFire[];
extern u32 g_earlyInitializeSwitch[];
extern u32 g_earlyResetControllerAndSpin[];
extern u32 g_earlyReleaseHandles[];
extern u32 g_earlyIdleSelection[];
extern u32 g_earlyAlternateFire[];
extern u32 g_earlyInitializeCharge[];
extern u32 g_earlyChargeAndLoop[];
extern u32 g_earlyAnimationChoicesA[];
#endif
#endif
