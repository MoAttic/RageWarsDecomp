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
    /** Weapon id of the slot. @behavior MUST name the weapon the slot selects. */
    s32 m_Weapon;
    /** Weapon information. @behavior MUST be read for drawing. */
    void *m_pInfo;
    /** Slot can be chosen. @behavior A zero slot MUST NOT be selected. */
    s32 m_bEnabled;
    /** Angle of the slot. @behavior Drawing MUST place the icon by it. */
    f32 m_Rot;
    /** Spin of the icon. @behavior Drawing MUST apply it. */
    f32 m_Spin;
    /** Scale of the icon. @behavior Drawing MUST apply it. */
    f32 m_Scale;
} CBarrelWeapon;
/**
 * The weapon wheel with its mode, timers, rotation, glow, 36 weapon slots and selection state.
 * @behavior Runs the weapon selection wheel a player opens in play, which tracks the opening, the highlighted weapon and the quick select.
 */
typedef struct CBarrel_t {
    /** Phase of the wheel. @behavior Updates MUST switch on it. */
    s32 m_Mode;
    /** Time in the phase. @behavior Phase changes MUST reset it. */
    f32 m_Time;
    /** Opacity of the wheel. @behavior Drawing MUST apply it. */
    f32 m_Alpha;
    /** Rotation of the wheel. @behavior Turning MUST update it. */
    f32 m_Rot;
    /** Turn direction. @behavior Turning MUST follow it. */
    s32 m_Dir;
    /** Highlight glow phase. @behavior Drawing MUST pulse by it. */
    f32 m_Glow;
    /** Number of weapons listed. @behavior Index MUST stay below it. */
    s32 CurrentWeaponListSize;
    /** The listed weapon slots. @behavior Index MUST stay below 36. */
    CBarrelWeapon m_WeaponList[36];
    /** Highlighted slot. @behavior MUST name a listed slot. */
    s32 m_Selected;
    /** Quick selection state. @behavior MAY bypass the open wheel. */
    s32 m_QuickSelect;
    /** Wheel was opened by a button. @behavior Closing MUST honor it. */
    s32 m_ButtonAWheel;
    /** Slot shown on the display. @behavior Drawing MUST mark it. */
    s32 m_DisplaySlot;
    /** Wheel was set up under water. @behavior Updates MUST rebuild on a change. */
    s32 m_UnderwaterWhenSetup;
    /** Index of the last frame. @behavior Updates MUST compare it to detect a move. */
    s32 m_WheelIndexLastFrame;
} CBarrel;

extern float g_weaponWheelNegativeAnglePeriod;

struct Item;
typedef struct Item Item;

struct TeamMenuSlot;
typedef struct TeamMenuSlot TeamMenuSlot;


struct Entry;
typedef struct Entry Entry;

struct MenuCteamselectDrawTeamWheel;
typedef struct MenuCteamselectDrawTeamWheel MenuCteamselectDrawTeamWheel;

struct TeamMenuIcon;
typedef struct TeamMenuIcon TeamMenuIcon;


struct Item;
/**
 * One drawn item of the team wheel with its slot, weapon, position, icon and size.
 * @behavior Places one weapon icon on the wheel.
 */
struct Item {
    /** Wheel slot of the item. @behavior MUST name a listed slot. */
    s32 slot;
    /** Weapon the item shows. @behavior MUST select the icon. */
    s32 weapon;
    /** Position on the wheel. @behavior Drawing MUST project it. */
    CVector3 position;
    /** Icon image id. @behavior MUST be drawn. */
    s32 icon;
    /** Icon width. @behavior Drawing MUST apply it. */
    f32 width;
    /** Icon height. @behavior Drawing MUST apply it. */
    f32 height;
};

struct TeamMenuSlot;
/**
 * One slot of the team wheel: its team, enabled state, angle, angular velocity and scale.
 * @behavior A disabled slot MUST NOT be chosen.
 */
struct TeamMenuSlot {
    /** Team offered by the slot. @behavior MUST be copied to the player that picks it. */
    s32 team;
    /** Nonzero when the team can be chosen. @behavior The wheel MUST skip a zero slot. */
    s32 enabled;
    /** Angle on the wheel. @behavior Drawing MUST place the icon by it. */
    f32 angle;
    /** Angular velocity. @behavior Turning updates MUST apply it. */
    s32 angleVelocity;
    /** Icon scale. @behavior Drawing MUST apply it. */
    f32 scale;
};

/**
 * The team wheel menu: its phase, opening amount, spin, four slots, cursor and hover.
 * @behavior A player MUST pick an enabled slot before the wheel closes.
 */
struct TeamMenu {
    /** Phase of the wheel. @behavior Updates MUST switch on it. */
    s32 state;
    /** Secondary phase. @behavior Updates MAY ignore it. */
    s32 subState;
    /** Opening amount from 0 to 1. @behavior Drawing MUST fade by it. */
    f32 open;
    /** Reset word. @behavior A wheel reset MUST clear it. */
    s32 reset;
    /** Word the wheel never reads. @behavior Readers MUST NOT depend on it. */
    s32 unusedAfterReset;
    /** Highlight phase angle. @behavior MUST advance while the wheel is open. */
    f32 spin;
    /** Number of slots. @behavior MUST be four. */
    s32 count;
    /** The four team slots. @behavior Index MUST stay below four. */
    TeamMenuSlot slots[4];
    /** Highlighted slot. @behavior The stick MAY move it. */
    s32 cursor;
    /** Slot under the stick. @behavior -1 MUST mean none. */
    s32 hover;
};


struct TeamMenu;


struct TeamMenu;


struct Entry;
/**
 * The wheel seen from one slot: offsetting the menu by a slot stride lands its team and enabled words.
 * @behavior Lookups MUST step by the size of one slot.
 */
struct Entry {
    /** Words before the slot. @behavior Slot lookups MUST NOT use them. */
    s32 state, subState;
    /** Opening amount of the menu. @behavior Slot lookups MUST NOT use it. */
    f32 open;
    /** Reset and following word of the menu. @behavior Slot lookups MUST NOT use them. */
    s32 reset, wordAfterReset;
    /** Highlight angle of the menu. @behavior Slot lookups MUST NOT use it. */
    f32 spin;
    /** Slot count of the menu. @behavior Slot lookups MUST NOT use it. */
    s32 count;
    /** Upper half of the slot team word. @behavior Readers MUST NOT use it. */
    u16 teamUpper;
    /** Team of the slot. @behavior MUST be given to the player that picks the slot. */
    u16 team;
    /** Nonzero when the slot can be chosen. @behavior A zero slot MUST be skipped. */
    s32 enabled;
};


struct TeamMenuIcon;
/**
 * One icon of the team wheel with its slot, position, icon and size.
 * @behavior Places one team icon on the wheel.
 */
struct TeamMenuIcon {
    /** Team slot of the icon. @behavior MUST stay below four. */
    s32 slot;
    /** Position on the wheel. @behavior Drawing MUST project it. */
    CVector3 position;
    /** Icon image id. @behavior MUST be drawn. */
    s32 icon;
    /** Icon width. @behavior Drawing MUST apply it. */
    f32 width;
    /** Icon height. @behavior Drawing MUST apply it. */
    f32 height;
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
struct PlayerCamera;
struct ControllerProfile;

extern float g_barrelApproachClearance;

extern float g_teamWheelPlayerShieldDuration;


struct MenuCteamselectDrawTeamWheel;
/**
 * The wheel as drawing reads it.
 * @behavior Drawing MUST show the wheel only while it is active.
 */
struct MenuCteamselectDrawTeamWheel {
    /** Phase of the wheel. @behavior Zero MUST mean that nothing is drawn. */
    s32 active;
    /** Secondary phase. @behavior Drawing MAY ignore it. */
    s32 subState;
    /** Opening amount from 0 to 1. @behavior Drawing MUST fade by it. */
    f32 open;
    /** Reset word and the word after it. @behavior Drawing MAY ignore them. */
    s32 reset, wordAfterReset;
    /** Highlight phase angle. @behavior Icon drawing MUST pulse by it. */
    f32 spin;
    /** Number of slots. @behavior MUST be four. */
    s32 count;
    /** The four team slots. @behavior Index MUST stay below four. */
    TeamMenuSlot slots[4];
    /** Highlighted slot. @behavior Drawing MUST mark it. */
    s32 cursor;
};


struct Player;
extern void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, struct Player *player);

extern void SoundElement_StopAudioBySecondaryValue(s32);

extern f32 g_trackCameraScaleAndYawOffset[];


extern char *g_pakDefaultPreviewNameTexts_eu[], *g_pakPreviewNameTexts_eu[];

struct MenuBuildState;
extern s32 Menu_StepValue(struct MenuBuildState *menu, s32 value, s32 step, s32 minimum, s32 maximum, s32 wrap);


extern void SmpFade_RegisterFadeClass(void);

extern void SmpList_RegisterListClass(void);

extern f32 Track_EvaluateTrackOpacity(f32);
#endif
