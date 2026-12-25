#include "Data/rom_callback_word.h"
#ifndef COMMON_AI_BEHAVIOUR_TYPES_H
#define COMMON_AI_BEHAVIOUR_TYPES_H
#include "types.h"
typedef struct Behaviour Behaviour;
#include "Common/brain.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/resident_event_handler.h"

struct AiBehaviourEntry;
struct AiBehaviourTable;
struct AiTarget;
struct Player;
extern float g_difficultyAimAmountScale;

/**
 * Behaviour a computer player is running: the leading words of its behaviour table entry.
 * @behavior Brain.behaviour points here; the frame update calls update when its address is nonzero.
 */
struct Behaviour {
    /** Behaviour id. */
    s32 id;
    /** Callback run when the behaviour is selected. */
    RomCallbackWord enter;
    /** Callback run every frame while the behaviour is selected. */
    RomCallbackWord update;
};

extern float g_difficultyAimHeightOffset;
extern f32 g_targetPitchDownAngle;
extern f32 g_targetPitchUpAngle;

#include "Common/aiprofile.h"
/**
 * Candidate target of a computer player, laid over the record of a player.
 * @behavior Target selection reads record.pos, tests record.actorParts[0].flags (0x300000 marks a player that may be
 * targeted) and follows record.linkedPlayer to the player record.
 */
typedef struct AiTarget {
    /** The targeted record. */
    Player record;
} AiTarget;
/**
 * One entry of an AI behaviour table.
 * @behavior Scaled_SetBehaviourState selects the entry whose id matches; an id of -1 ends the entry list.
 */
typedef struct AiBehaviourEntry {
    /** Behaviour id, or -1 at the end of the list. */
    s32 id;
    /** Callback run when the behaviour is selected. */
    RomCallbackWord enter;
    /** Callback run every frame while the behaviour is selected. */
    RomCallbackWord update;
    u8 pad0C[0x14];
} AiBehaviourEntry;
/**
 * Linked table of AI behaviours or weapon animations.
 * @behavior Behaviour lookup walks entries and then next; weapon model changes read defaultAnimation.
 */
typedef struct AiBehaviourTable {
    /** Next table searched when an id is not found here, or null. */
    struct AiBehaviourTable *next;
    u8 pad04[0xC];
    /** Animation given to the weapon model that uses this table. */
    s32 defaultAnimation;
    u8 pad14[0xC];
    /** Entries, ended by an id of -1. */
    AiBehaviourEntry entries[1];
} AiBehaviourTable;
/**
 * State of one computer controlled player: route, targets, wheel rays, aim solver and action timers.
 * @behavior Navigation, targeting and aiming updates share this record; it is the storage that Brain names.
 */
typedef struct AiController {
    /** Controlled player. */
    struct Player * player;
    /** Node the player is at. */
    s32 current;
    /** Node the player was at before. */
    s32 previous;
    /** Requested goal node of the route. */
    s32 mode;
    /** Destination node of the route. */
    s32 fallback;
    /** Queued route nodes, -1 when empty. */
    s32 queue[4];
    u8 pad24[4];
    /** Chosen pickup node, -1 for none. */
    s32 routeGoal;
    /** Point the steering moves toward. */
    CVector3 destination;
    /** Number of candidate targets. */
    s32 candidateCount;
    /** Candidate targets. */
    struct AiTarget * candidates[10];
    /** Target being fought, or null. */
    struct AiTarget * target;
    /** Object that routing follows. */
    struct Player *routeObject;
    /** Nonzero when the candidate is accepted. */
    s32 candidateAccepted[10];
    /** Candidate distances, weighted by Nav_EvaluateAttackTarget. */
    s32 candidateDistances[10];
    /** Phase of the route. */
    s32 routeState;
    /** Scored legs of the detour. */
    NavigationStage stages[10];
    /** Directions from each candidate to a leg end. */
    CVector3 directions[10];
    /** Aim point of the detour. */
    CVector3 home;
    /** Stage of the running detour, cleared when the route is rebuilt. */
    s32 linkState;
    /** Chosen detour node, set to -1 when the route is rebuilt. */
    s32 selection;
    /** Node inserted by the last route splice. */
    s32 lastNode;
    /** Number of kind 6 links leaving the chosen node. */
    s32 matches;
    /** Next wheel ray to measure. */
    s32 wheelRay;
    /** Free distance along each wheel ray (Wheel_MeasureWheelReach). */
    f32 reach[8];
    /** Ground found along each wheel ray (Wheel_MeasureWheelClearance). */
    f32 clearance[8];
    /** Wheel ray length. */
    f32 length;
    /** Behaviour table in use. */
    struct AiBehaviourTable * table;
    /** Running behaviour entry, or null. */
    struct AiBehaviourEntry * behaviour;
    /** Id of the running behaviour. */
    s32 state;
    /** Step of the running handler sequence. */
    s32 handlerIndex;
    /** Patrol route id. */
    s32 patrolRoute;
    /** Position on the patrol route. */
    s32 patrolPosition;
    /** Remembered randomly selected navigation goal. */
    s32 roamingGoal;
    /** Behaviour to return to after moving. */
    s32 combat;
    u8 pad234[4];
    /** Set when an object chase arrives. */
    s32 arrived;
    /** Fire request, also the burst waiting flag. */
    s32 fireRequested;
    /** Frames the fire buttons stay held. */
    s32 actionFlagFrames;
    /** Aim jitter. */
    f32 aim;
    /** Pitch before solving, in degrees. */
    f32 initialPitch;
    /** Pitch of the last iteration, in degrees. */
    f32 previousPitch;
    /** Pitch correction of the primary pass. */
    f32 pitchDelta;
    /** Pitch correction of the second pass. */
    f32 previousPitchDelta;
    /** Point being aimed at. */
    CVector3 targetPosition;
    /** Distance to the aim point. */
    f32 distance;
    /** Solver iteration, 0 before the solver starts. */
    s32 trajectoryInitialized;
    /** Weapon the solve belongs to. */
    s32 trajectoryMode;
    /** Nonzero while the primary pass is pending. */
    s32 trajectoryPending;
    /** Nonzero while the second pass is wanted. */
    s32 trajectoryComplete;
    /** Pitch being tried, in degrees. */
    f32 targetPitch;
    /** Upper pitch bound, in degrees. */
    f32 upperPitchBound;
    /** Lower pitch bound, in degrees. */
    f32 lowerPitchBound;
    /** 45 degree band being searched. */
    s32 pitchSearchStep;
    /** Nonzero when the wheel probe is ready. */
    s32 wheelReady;
    /** Preferred target, or null. */
    struct AiTarget * preferred;
    u8 pad290[0x48];
    /** Frames until the strafe pattern changes. */
    s32 strafeTimer;
    /** Strafe pattern: 0 left, 1 right, 2 stand. */
    s32 strafePattern;
    /** Squared distance to hold from the target. */
    s32 holdDistance;
    /** Delay before the next action. */
    s32 actionDelay;
    /** Frames the action lasts. */
    s32 actionDuration;
    /** Frames until the alternate action, -1 during the alternate phase. */
    s32 alternateCountdown;
    u8 pad2F0[4];
    /** First behaviour scratch word. */
    s32 behaviorStateWordA;
    /** Second behaviour scratch word. */
    s32 behaviorStateWordB;
    /** Behaviour reset flag, cleared on entering a behaviour. */
    s32 behaviorResetFlag;
    /** Set when the route is done. */
    s32 routeComplete;
    /** Set when the next node needs air pitch. */
    s32 airPitchNode;
    /** Set while a jump link is being crossed. */
    s32 jumpLinkActive;
    /** Set while a kind 4 link is being crossed. */
    s32 kindFourLinkActive;
    /** Steering does not move while set. */
    s32 holdMovement;
    /** Phase of a link traversal. */
    s32 linkTraversalPhase;
    /** Frames spent in combat. */
    s32 combatFrames;
    /** Nonzero when the target is in sight. */
    s32 targetVisible;
    /** Timed jump route countdown, also the fire timer in combat. */
    s32 jumpTimer;
    /** Set to 500 when hit, counts down. */
    s32 attackedTimer;
    /** Player that last hit this one. */
    struct Player * lastAttacker;
    /** Previously used portal link. */
    s32 previousPortalLink;
} AiController;

extern void OnScreen_SetFirstBarTarget(char *, s32);

extern void *Playerai_FindPlayerWithMarker(char *);
#endif
