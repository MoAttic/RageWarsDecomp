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
struct WeaponPlayerPermissionView;
typedef struct WeaponPlayerPermissionView WeaponPlayerPermissionView;

struct WeaponSwitchActionView;
/**
 * Player fields used by the weapon switch actions.
 * @behavior The weapon switch reads and writes the single round flags and the reserved words and pointers of the player through this layout.
 */
struct WeaponSwitchActionView {
    char pad0[0x2C];
    char * reservedPointerA;
    char pad2C[0x108 - 0x2C - sizeof(char*)];
    char * reservedPointerB;
    char pad108[0x10C - 0x108 - sizeof(char*)];
    char * reservedPointerC;
    char pad10C[0x124 - 0x10C - sizeof(char*)];
    s32 reservedWordB;
    char pad124[0x128 - 0x124 - sizeof(s32)];
    s32 reservedWordC;
    char pad128[0x12C - 0x128 - sizeof(s32)];
    f32 reservedFloat;
    char pad12C[0x130 - 0x12C - sizeof(f32)];
    s32 reservedWordD;
    char pad130[0x138 - 0x130 - sizeof(s32)];
    s32 reservedWord;
    char pad138[0x13C - 0x138 - sizeof(s32)];
    s32 singleRoundFlag;
    char pad13C[0x144 - 0x13C - sizeof(s32)];
    s32 singleRoundFlagSecondary;
    char pad144[0x148 - 0x144 - sizeof(s32)];
    s32 reservedWordE;
    char pad148[0x14C - 0x148 - sizeof(s32)];
    s32 reservedWordF;
    char pad14C[0x150 - 0x14C - sizeof(s32)];
    s32 reservedWordG;
};

extern float g_weaponSpinClampedFeedback;

struct WeaponNormalFireActionView;
typedef struct WeaponNormalFireActionView WeaponNormalFireActionView;

extern float g_weaponFireInitialValue;

struct SourceWeaponApplyScaledSideYaw;
/**
 * Source field of the side yaw.
 * @behavior The side yaw reads the source speed through this layout.
 */
struct SourceWeaponApplyScaledSideYaw {
    char pad[0x294];
    float speed;
};
struct Event;
struct SourceWeaponApplyScaledSideYaw;
/**
 * Side yaw event.
 * @behavior The side yaw reads the event's side and its source through this layout.
 */
struct Event {
    int reservedWord;
    int side;
    struct SourceWeaponApplyScaledSideYaw *source;
};

extern float g_weaponSpinNegativeFeedbackLimit;

extern float g_weaponSpinPositiveOutputScale;

extern float g_weaponSpinPositiveFeedbackScale;



struct WeaponPlayerPermissionView;
/**
 * Player fields used to check weapon permission.
 * @behavior The permission check reads the player's character, hud, weapon, shield and bot flag through this layout.
 */
struct WeaponPlayerPermissionView {
    char pad0[0x5D4];
    int character;
    char pad5D8[4];
    void *hud;
    char pad5E0[0x62E - 0x5E0];
    short weapon;
    char pad630[0x11D8 - 0x630];
    float shield;
    char pad11DC[0x1450 - 0x11DC];
    int isBot;
};

extern float g_chargedAlternateScreenMessageDuration;

extern float g_weaponTriggerStunThreshold;

extern void Weaponai_ApplyWeaponSwitch(void *part, void *body);



struct Event;
typedef struct Event Event;


struct WeaponSwitchActionView;
typedef struct WeaponSwitchActionView WeaponSwitchActionView;

extern s32 Weapon_IsSpecialSwitchGroup(s32 weaponId);

struct Player;
struct WeaponFireState;


extern float g_spinWeaponChargeRateScale;



extern float g_weaponPermissionNoticeDuration;

extern float g_weaponSideYawSpeedScale;

struct WeaponNormalFireActionView;
/**
 * Player fields of the normal fire action.
 * @behavior The normal fire action reads and writes the fire request flag through this layout.
 */
struct WeaponNormalFireActionView {
    char pad0[0x64];
    f32 reservedFloat;
    char pad64[0x130 - 0x64 - sizeof(f32)];
    f32 reservedFloatB;
    char pad130[0x13C - 0x130 - sizeof(f32)];
    s32 fireRequestFlag;
};

extern s32 Weapon_IsPrimarySwitchGroup(s32 weaponId);

struct Dest;
struct Lookup;
extern void Weapon_DrawWeaponLookupModel(void *actor, struct Dest *weaponState, struct Lookup *lookup);

extern float g_chargedAlternatePlayerViewMessageDuration;

extern void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState);


extern void Playerai_StartPrimaryAttachedSound(struct Player *actor, s32 soundId);
extern void YawMatrixLocal(void *, f32);

extern float g_playerSwimConstants;

extern void Weaponai_DrawRedMarkerQuad(void *, void *);
#endif
