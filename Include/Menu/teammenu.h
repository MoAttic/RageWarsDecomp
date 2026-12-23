#ifndef MENU_TEAMMENU_H
#define MENU_TEAMMENU_H
#include "types.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Cteamselect/player_resetplayerforround_data.h"
#include "Ai/ai_shared_symbols.h"
#include "Ovlgame/ovlgame_address_symbols.h"
#include "Common/numberpadscreen.h"
#include "Common/track_spline.h"
#include "Common/animation.h"
#include "Menu/scroll.h"
#include "Menu/extraoptions.h"
struct TeamMenu;
typedef struct TeamMenu TeamMenu;

extern float g_weaponWheelPositiveAnglePeriod;

extern float g_teamMenuFloatConstantDe;

struct Player;

/**
 * The weapon barrel (wheel) menu: CBarrel_t and CBarrelWeapon_t of the debug catalog.
 * @behavior Describes one weapon on the wheel, its enabled state and its rotation, spin and scale, which the wheel animates and draws.
 */
typedef struct CBarrelWeapon_t {
    s32 m_Weapon;
    void *m_pInfo;
    s32 m_bEnabled;
    f32 m_Rot;
    f32 m_Spin;
    f32 m_Scale;
} CBarrelWeapon;
/**
 * The weapon wheel with its mode, timers, rotation, glow, 36 weapon slots and selection state.
 * @behavior Runs the weapon selection wheel a player opens in play, which tracks the opening, the highlighted weapon and the quick select.
 */
typedef struct CBarrel_t {
    s32 m_Mode;
    f32 m_Time;
    f32 m_Alpha;
    f32 m_Rot;
    s32 m_Dir;
    f32 m_Glow;
    s32 CurrentWeaponListSize;
    CBarrelWeapon m_WeaponList[36];
    s32 m_Selected;
    s32 m_QuickSelect;
    s32 m_ButtonAWheel;
    s32 m_DisplaySlot;
    s32 m_UnderwaterWhenSetup;
    s32 m_WheelIndexLastFrame;
} CBarrel;

extern float g_weaponWheelNegativeAnglePeriod;

struct Item;
typedef struct Item Item;

struct TeamMenuSlotView;
typedef struct TeamMenuSlotView TeamMenuSlotView;


struct Entry;
typedef struct Entry Entry;

struct TeamMenuPlayerControllerView;
typedef struct TeamMenuPlayerControllerView TeamMenuPlayerControllerView;

struct MenuCteamselectDrawTeamWheel;
typedef struct MenuCteamselectDrawTeamWheel MenuCteamselectDrawTeamWheel;

struct ControllerAxesView;
struct TeamMenuPlayerControllerView;
/**
 * Partial view of a player whose controller pointer sits at offset 0x698.
 * @behavior Lets the team menu reach the controller axes of a player.
 */
struct TeamMenuPlayerControllerView {
    char pad0[0x698];
    struct ControllerAxesView *controller;
};

struct TeamWeaponRuntimePlayerView;
/**
 * Partial view of a player with its options, shield duration, controller and lock state.
 * @behavior Gives the team weapon wheel the player fields it reads and changes while the wheel is open.
 */
struct TeamWeaponRuntimePlayerView {
    char pad0[0x5D8];
    char * options;
    char pad5D8[0x670 - 0x5D8 - sizeof(char*)];
    f32 shieldDuration;
    char pad670[0x698 - 0x670 - sizeof(f32)];
    char * controller;
    char pad698[0x11B4 - 0x698 - sizeof(char*)];
    s32 locked;
    char pad11B4[0x11B8 - 0x11B4 - sizeof(s32)];
    s32 lockState;
};

struct TeamMenuIconView;
typedef struct TeamMenuIconView TeamMenuIconView;


struct Item;
/**
 * One drawn item of the team wheel with its slot, weapon, position, icon and size.
 * @behavior Places one weapon icon on the wheel.
 */
struct Item {
    s32 slot;
    s32 weapon;
    CVector3 position;
    s32 icon;
    f32 width;
    f32 height;
};

struct TeamMenuSlotView;
/**
 * One slot of the team wheel with its team, angle, angular velocity and scale.
 * @behavior Tracks where a team sits on the wheel as it turns.
 */
struct TeamMenuSlotView {
    s32 team;
    s32 unused;
    f32 angle;
    s32 angleVelocity;
    f32 scale;
};

/**
 * The team wheel menu with its states, opening amount, spin, four team slots, cursor and hover.
 * @behavior Lets a player pick a team from a wheel, which opens, spins to the choice and reports the cursor and hover slot.
 */
struct TeamMenu {
    s32 state;
    s32 subState;
    f32 open;
    s32 reset;
    u8 reserved10[4];
    f32 spin;
    s32 count;
    TeamMenuSlotView slots[4];
    s32 cursor;
    s32 hover;
};

struct TeamWeaponRuntimePlayerView;
typedef struct TeamWeaponRuntimePlayerView TeamWeaponRuntimePlayerView;

struct TeamMenuSelectionPairView;
/**
 * Partial view of a team menu with its cursor at offset 0x6C and hover at 0x70.
 * @behavior Lets selection code read the cursor and hover slots of the menu.
 */
struct TeamMenuSelectionPairView {
    char pad0[0x6C];
    s32 cursor;
    char pad6C[0x70 - 0x6C - sizeof(s32)];
    s32 hover;
};

struct Entry34;
/**
 * A weapon entry with its weapon id, info pointer, owned flag and position.
 * @behavior Describes a weapon the wheel can show and whether the player owns it.
 */
struct Entry34 {
    char pad0[0x1C];
    s32 weapon;
    void *info;
    s32 owned;
    f32 x;
    s32 y;
    f32 z;
};


struct TeamMenuSelectionPairView;
typedef struct TeamMenuSelectionPairView TeamMenuSelectionPairView;


struct TeamMenuPlayerLinksView;
typedef struct TeamMenuPlayerLinksView TeamMenuPlayerLinksView;

struct Entry;
/**
 * Partial view of a team entry with its team at offset 0x1E and enabled flag after it.
 * @behavior Tells the team wheel which team an entry stands for and whether it can be chosen.
 */
struct Entry {
    char pad0[0x1E];
    u16 team;
    s32 enabled;
};

struct Entry34;
typedef struct Entry34 Entry34;


struct TeamMenuIconView;
/**
 * One icon of the team wheel with its slot, position, icon and size.
 * @behavior Places one team icon on the wheel.
 */
struct TeamMenuIconView {
    s32 slot;
    CVector3 position;
    s32 icon;
    f32 width;
    f32 height;
};

struct TeamMenuPlayerLinksView;
/**
 * Partial view of a player with its options pointer at offset 0x5D8 and controller pointer at 0x698.
 * @behavior Lets the team menu reach a player's options and controller.
 */
struct TeamMenuPlayerLinksView {
    unsigned char padding_0[1496];
    void *options;
    unsigned char padding_5DC[188];
    void *controller;
};

extern float g_barrelEffectSoundMaximumPitch;

extern float g_weaponWheelResetAngleStep;

struct Body;
struct Character;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
struct Record;
struct Rider;
struct Settings;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct View;
struct ControllerButtonFlagsView;

extern float g_barrelApproachClearance;

extern float g_teamWheelPlayerShieldDuration;

struct TeamWeaponSelectionPlayerView;
/**
 * Partial view of a player with its flags, options, selected, requested and pending weapon, controller and lock state.
 * @behavior Gives the team weapon selection the player fields it reads and writes while a weapon is chosen.
 */
struct TeamWeaponSelectionPlayerView {
    char pad0[0x38];
    s32 flags;
    char pad38[0x5D8 - 0x38 - sizeof(s32)];
    char * options;
    char pad5D8[0x62E - 0x5D8 - sizeof(char*)];
    s16 selectedWeapon;
    char pad62E[0x698 - 0x62E - sizeof(s16)];
    char * controller;
    char pad698[0x770 - 0x698 - sizeof(char*)];
    s16 requestedWeapon;
    char pad770[0xCC0 - 0x770 - sizeof(s16)];
    s32 pendingWeapon;
    char padCC0[0x11B4 - 0xCC0 - sizeof(s32)];
    s32 locked;
};


struct TeamWeaponSelectionPlayerView;
typedef struct TeamWeaponSelectionPlayerView TeamWeaponSelectionPlayerView;

struct MenuCteamselectDrawTeamWheel;
/**
 * The state the team select screen draws its wheel from, with the open amount, four slots and the cursor.
 * @behavior Tells the wheel drawing whether the wheel is active, how open it is and where each team slot and the cursor sit.
 */
struct MenuCteamselectDrawTeamWheel {
    s32 active;
    s32 unused;
    f32 open;
    char padC[0x10];
    TeamMenuSlotView slots[4];
    s32 cursor;
};

/**
 * Partial view of a controller input whose stick x and y sit at offset 0xC6.
 * @behavior Reports the analog stick position that the wheel reads.
 */
typedef struct StickInput { char pad00[0xC6]; s8 x, y; } StickInput;
/**
 * Partial view of a player whose input pointer sits at offset 0x698.
 * @behavior Lets the wheel reach the stick input of a player.
 */
typedef struct StickPlayer { char pad00[0x698]; StickInput *input; } StickPlayer;



struct Player;
extern void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, struct Player *player);

extern void SoundElement_StopAudioBySecondaryValue(s32);

extern f32 g_trackCameraScaleAndYawOffset[];


extern char *g_pakDefaultPreviewNameTexts_eu[], *g_pakPreviewNameTexts_eu[];

extern s32 Menu_StepValue(struct MenuValueStepView *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap);


extern void Menu_ProcessTrackItemEvents(void);


extern void SmpFade_RegisterFadeClass(void);

extern void SmpList_RegisterListClass(void);

extern f32 Track_EvaluateTrackOpacity(f32);
#endif
