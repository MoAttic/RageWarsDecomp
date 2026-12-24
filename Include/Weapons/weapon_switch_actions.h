#ifndef WEAPONS_WEAPON_SWITCH_ACTIONS_H
#define WEAPONS_WEAPON_SWITCH_ACTIONS_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/weapon_marker_and_profile_views.h"
#include "Common/effectrender.h"
#include "Common/lens_flare.h"
#include "Common/approachlocation.h"
#include "Common/globals.h"
#include "Common/shared_debugfield.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Common/menu_ui_providers.h"
typedef struct SourceWeaponApplyScaledSideYaw SourceWeaponApplyScaledSideYaw;
extern float g_weaponSpinClampedFeedback;

struct WeaponFireState;

extern float g_weaponFireInitialValue;

struct SourceWeaponApplyScaledSideYaw;
/**
 * The yaw source of a weapon event, seen up to its speed.
 * @behavior The side yaw MUST be scaled from this speed.
 */
struct SourceWeaponApplyScaledSideYaw {
    /** Actor members before the speed. @behavior Readers MUST NOT use this member. */
    char pad[0x294];
    /** Yaw speed. @behavior MAY be negative. */
    float speed;
};
struct Event;
struct SourceWeaponApplyScaledSideYaw;
/**
 * A side yaw event of a weapon.
 * @behavior The yaw MUST apply only when the side suits the weapon class.
 */
struct Event {
    /** Leading word the yaw handlers skip. @behavior The handlers MUST NOT read it. */
    int unusedHead;
    /** Side of the event. @behavior MUST select the yaw direction. */
    int side;
    /** Source of the speed. @behavior MUST NOT be null. */
    struct SourceWeaponApplyScaledSideYaw *source;
};

extern float g_weaponSpinNegativeFeedbackLimit;

extern float g_weaponSpinPositiveOutputScale;

extern float g_weaponSpinPositiveFeedbackScale;

extern float g_chargedAlternateScreenMessageDuration;

extern float g_weaponTriggerStunThreshold;

extern void Weaponai_ApplyWeaponSwitch(void *part, void *body);

struct Event;
typedef struct Event Event;

extern s32 Weapon_IsSpecialSwitchGroup(s32 weaponId);

struct Player;
struct WeaponFireState;

extern float g_spinWeaponChargeRateScale;

extern float g_weaponPermissionNoticeDuration;

extern float g_weaponSideYawSpeedScale;

struct WeaponFireState;

extern s32 Weapon_IsPrimarySwitchGroup(s32 weaponId);

struct Dest;
struct Lookup;
extern void Weapon_DrawWeaponLookupModel(void *actor, struct Dest *weaponState, struct Lookup *lookup);

extern float g_chargedAlternatePlayerViewMessageDuration;

extern void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState);

extern void Playerai_StartPrimaryAttachedSound(struct Player *actor, s32 soundId);
extern float g_playerSwimConstants;

extern void Weaponai_DrawRedMarkerQuad(void *, void *);
#endif
