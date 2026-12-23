#include "Data/rom_callback_word.h"
#ifndef COMMON_AI_BEHAVIOUR_TYPES_H
#define COMMON_AI_BEHAVIOUR_TYPES_H
#include "types.h"
#include "Common/brain.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"

struct AiBehaviourEntry;
struct AiBehaviourTable;
struct AiTarget;
struct PitchModel;
struct PitchPlayer;
struct PitchProfile;
struct PitchTarget;
struct Player;
struct SharedPlayer;
extern float g_difficultyAimAmountScale;


struct PlayerAimActorView;
typedef struct PlayerAimActorView PlayerAimActorView;






struct PlayerAimActorView;
/**
 * @behavior View of a player actor used for aiming. Exposes the current gear at offset 0x594 and the steering value.
 */
struct PlayerAimActorView {
    char pad0[0x594];
    s32 gear;
    char pad598[0x104];
    f32 steer;
};






struct PlayerAimBrainView;
typedef struct PlayerAimBrainView PlayerAimBrainView;

struct PlayerAimBrainView;
struct PlayerAimActorView;
/**
 * @behavior View of an AI brain used for aiming. Exposes the controlled player pointer and four speed values.
 */
struct PlayerAimBrainView {
    struct PlayerAimActorView *player;
    char pad4[0x244];
    f32 speed[4];
};









struct Body;
struct Character;
struct Controller;
struct Controls;
struct Ctrl;
struct Held;
struct Mode;
struct Model;
struct Mount;
struct Profile;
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

struct Behaviour;
/**
 * @behavior Behaviour object of a player. Holds the update callback word at offset 0x8.
 */
struct Behaviour {
    char pad0[8];
    RomCallbackWord update;
};
struct Behaviour;





extern float g_difficultyAimHeightOffset;

/**
 * @behavior Profile view used when computing target pitch. Exposes the scaled flag byte at offset 0x8F.
 */
typedef struct PitchProfile { char pad00[0x8F]; u8 scaled; } PitchProfile;
/**
 * @behavior Model view used when computing target pitch. Exposes the model height at offset 0x12C.
 */
typedef struct PitchModel { char pad00[0x12C]; f32 height; } PitchModel;
/**
 * @behavior Player view used when computing target pitch. Exposes position, profile and model pointers and the transformed flag.
 */
typedef struct PitchPlayer {
    char pad00[8]; CVector3 position; char pad14[0x5C4];
    struct PitchProfile *profile; struct PitchModel *model;
    char pad5E0[0xE70]; s32 transformed;
} PitchPlayer;
/**
 * @behavior Target view used when computing target pitch. Exposes the targeted player pointer at offset 0x1D8.
 */
typedef struct PitchTarget { char pad00[0x1D8]; PitchPlayer *player; } PitchTarget;
/**
 * @behavior Brain view used when computing target pitch. Holds the player and target pointers, current and previous angle, target position and distance.
 */
typedef struct PitchBrain {
    struct PitchPlayer *player; char pad04[0x60]; struct PitchTarget *target;
    char pad68[0x1E0]; f32 angle, previousAngle; char pad250[8];
    CVector3 targetPosition; f32 distance;
} PitchBrain;
extern f32 g_targetPitchDownAngle;
extern f32 g_targetPitchUpAngle;


#include "Common/aiprofile.h"
/**
 * @behavior Candidate target seen by an AI controller. Holds the position, a flag word where 0x300000 marks it targetable, and the player pointer.
 */
typedef struct AiTarget {
    u8 pad0[0x8];
    CVector3 position; /* 0x8 */
    u8 pad14[0xEC];
    u32 flags; /* 0x100: 0x300000 = may be targeted */
    u8 pad104[0xD4];
    struct Player * player; /* 0x1D8 */
} AiTarget;
/**
 * @behavior One entry of an AI behaviour table. Holds the behaviour id and its enter and update callback words.
 */
typedef struct AiBehaviourEntry { s32 id; RomCallbackWord enter; RomCallbackWord update; u8 reserved[0x14]; } AiBehaviourEntry;
/**
 * @behavior Linked table of AI behaviours. Holds the next table pointer, a default animation and the array of behaviour entries.
 */
typedef struct AiBehaviourTable { struct AiBehaviourTable *next; u8 reserved[0xC]; s32 defaultAnimation; u8 pad14[0xC]; AiBehaviourEntry entries[1]; } AiBehaviourTable;
/**
 * @behavior State of one computer controlled player. Holds the current behaviour, route and target candidates, wheel ray measurements, aim and speed values, and action timers.
 */
typedef struct AiController {
    struct Player * player; /* 0x0 */
    s32 current; /* 0x4 */
    s32 previous; /* 0x8 */
    s32 mode; /* 0xC: requested goal node of the route */
    s32 fallback; /* 0x10: destination node of the route */
    s32 queue[4]; /* 0x14 */
    u8 pad24[4];
    s32 routeGoal; /* 0x28 */
    CVector3 destination; /* 0x2C */
    s32 candidateCount; /* 0x38 */
    struct AiTarget * candidates[10]; /* 0x3C */
    struct AiTarget * target; /* 0x64 */
    struct Player *routeObject; /* 0x68 */
    s32 candidateAccepted[10]; /* 0x6C */
    s32 candidateDistances[10]; /* 0x94: weighted by Nav_EvaluateAttackTarget */
    s32 routeState; /* 0xBC */
    u8 padC0[0xF0];
    CVector3 home; /* 0x1B0 */
    s32 linkState; /* 0x1BC: cleared when the route is rebuilt */
    s32 selection; /* 0x1C0: set to -1 when the route is rebuilt */
    u8 pad1C4[0xC];
    f32 reach[8]; /* 0x1D0: free distance along each wheel ray (Wheel_MeasureWheelReach) */
    f32 clearance[8]; /* 0x1F0: ground found along each wheel ray (Wheel_MeasureWheelClearance) */
    f32 length; /* 0x210: wheel ray length */
    struct AiBehaviourTable * table; /* 0x214 */
    struct AiBehaviourEntry * behaviour; /* 0x218 */
    s32 state; /* 0x21C */
    s32 handlerIndex; /* 0x220 */
    u8 pad224[8];
    s32 roamingGoal; /* 0x22C: remembered randomly selected navigation goal */
    u8 pad230[0xC];
    s32 fireRequested; /* 0x23C */
    s32 actionFlagFrames; /* 0x240 */
    f32 aim; /* 0x244 */
    f32 speed[4]; /* 0x248 */
    CVector3 targetPosition; /* 0x258 */
    f32 distance; /* 0x264 */
    u8 pad268[0x24];
    struct AiTarget * preferred; /* 0x28C */
    u8 pad290[0x54];
    s32 actionDelay; /* 0x2E4 */
    s32 actionDuration; /* 0x2E8 */
    s32 alternateCountdown; /* 0x2EC */
    u8 pad2F0[0x4];
    s32 behaviorStateWordA; /* 0x2F4 */
    s32 behaviorStateWordB; /* 0x2F8 */
    s32 behaviorResetFlag; /* 0x2FC */
    s32 routeComplete; /* 0x300 */
    s32 airPitchNode; /* 0x304 */
    s32 jumpLinkActive; /* 0x308 */
    s32 kindFourLinkActive; /* 0x30C */
    s32 holdMovement; /* 0x310 */
    s32 linkTraversalPhase; /* 0x314 */
    s32 reservedWord; /* 0x318 */
    s32 reservedWord1; /* 0x31C */
    s32 jumpTimer; /* 0x320: timed jump route countdown */
    s32 attackedTimer; /* 0x324: set to 500 when hit, counts down */
    struct Player * lastAttacker; /* 0x328 */
    s32 previousPortalLink; /* 0x32C */
} AiController;

extern void OnScreen_SetFirstBarTarget(char *, s32);


extern void *Playerai_FindPlayerWithMarker(char *);
#endif
