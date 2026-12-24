#ifndef COMMON_BRAIN_H
#define COMMON_BRAIN_H
#include "types.h"
#include "Common/vector.h"

struct Player;
struct Behaviour;
struct AiBehaviourTable;

/**
 * One leg of a navigation route: its two nodes and the score computed for it.
 * @behavior Route splicing MUST read a stage only after it has been scored.
 */
struct NavigationStage {
    /** End node of the leg. @behavior MUST be the node spliced into the route. */
    s32 to;
    /** Start node of the leg. @behavior MUST be the node the link leaves. */
    s32 from;
    /** Direction weighted squared distance. @behavior Only positive scores MAY be chosen. */
    f32 distance;
};
typedef struct NavigationStage NavigationStage;

/**
 * State of one computer player: route, goals, target, wheel probe, combat timers and ballistic solver.
 * @behavior Frame, pursuit, combat and aiming updates MUST share this one record per computer player.
 * @hazard Several words hold a different meaning per update; a reader MUST use the member of its own phase.
 */
typedef struct Brain {
    /** Controlled player. @behavior MUST be valid while the brain updates. */
    struct Player *player;
    /** Node the player is at. @behavior Route searches MUST start from it. */
    s32 currentNode; /* 0x4 */
    /** Node the player was at before. @behavior -1 MUST mean that none is recorded yet. */
    s32 previousNode; /* 0x8 */
    /** Goal node. @behavior -1 MUST mean that no goal is chosen. */
    s32 destination; /* 0xC */
    /** Last seen node of the target. @behavior A change MUST trigger a route relation check. */
    s32 node; /* 0x10 */
    /** Previously visited route nodes and the route queue. @behavior -1 MUST mean unset. */
    s32 recentNodes[4]; /* 0x14 */
    /** Word no code reads. @behavior Readers MUST NOT depend on it. */
    s32 unusedAfterRecentNodes;
    /** Chosen pickup node. @behavior -1 MUST mean that no pickup is chosen. */
    s32 pickupGoal; /* 0x28 */
    /** Goal bookkeeping counters. @behavior Resets MUST clear them. */
    s32 goalCounters[3]; /* 0x2C */
    /** Goal search members, or the detour candidate list. @behavior A reader MUST use the view of the running behaviour. */
    union {
        struct {
            /** Search switch. @behavior Every reset MUST set it again. */
            s32 searchEnabled; /* 0x38 */
            /** Recent goal entries. @behavior Resets MUST clear them. */
            s32 goalHistory[10]; /* 0x3C */
            /** Player being fought. @behavior MAY be null. */
            struct Player *target; /* 0x64 */
            /** Object that routing follows. @behavior Resets MUST clear it. */
            void *routeObject; /* 0x68 */
            /** First goal scoring table. @behavior Resets MUST clear it. */
            s32 goalSlotsA[10]; /* 0x6C */
            /** Second goal scoring table. @behavior Resets MUST clear it. */
            s32 goalSlotsB[10]; /* 0x94 */
            /** Route phase. @behavior Followers MUST advance it as the route progresses. */
            s32 routeState; /* 0xBC */
        }; /**< Goal search view. @behavior Goal updates MUST use these members. */
        struct {
            /** Number of candidate players of the detour. @behavior Readers MUST stop at this count. */
            s32 candidateCount; /* 0x38 */
            /** Candidate players of the detour. @behavior A null entry MUST end the list. */
            struct Player *candidates[33]; /* 0x3C */
        }; /**< Detour candidate view. @behavior Detour steps MUST use these members. */
    };
    /** Scored legs of the detour. @behavior Index MUST stay below ten. */
    NavigationStage stages[10]; /* 0xC0 */
    /** Directions from each candidate to a leg end. @behavior Index MUST stay below ten. */
    CVector3 directions[10]; /* 0x138 */
    /** Aim point of the detour. @behavior The detour MUST write it before moving toward it. */
    CVector3 home; /* 0x1B0 */
    /** Stage number of the running detour. @behavior Route rebuilds MUST clear it. */
    s32 stage; /* 0x1BC */
    /** Chosen detour node. @behavior -1 MUST mean that none is chosen. */
    s32 selection; /* 0x1C0 */
    /** Node inserted by the last splice. @behavior The centroid step MUST read it. */
    s32 lastNode; /* 0x1C4 */
    /** Number of kind 6 links leaving the chosen node. @behavior MUST be counted once per detour. */
    s32 matches; /* 0x1C8 */
    /** Next wheel ray to measure. @behavior MUST wrap to 0 after ray 7. */
    s32 wheelRay; /* 0x1CC */
    /** Free distance along each wheel ray. @behavior A probe reset MUST refill all eight. */
    f32 reach[8]; /* 0x1D0 */
    /** Ground distance along each wheel ray. @behavior Strafing MUST check it before moving. */
    f32 clearance[8]; /* 0x1F0 */
    /** Length of the wheel rays. @behavior A probe reset MUST restore the initial length. */
    f32 wheelLength; /* 0x210 */
    /** Behaviour table in use. @behavior Behaviour lookups MUST search it. */
    struct AiBehaviourTable *table; /* 0x214 */
    /** Running behaviour. @behavior MAY be null. */
    struct Behaviour *behaviour; /* 0x218 */
    /** Id of the running behaviour. @behavior Behaviour changes MUST update it. */
    s32 behaviourState; /* 0x21C */
    /** Step of the running handler. @behavior Entering a behaviour MUST set it to 0. */
    s32 state; /* 0x220 */
    /** Patrol route id. @behavior Patrol updates MUST keep it. */
    s32 patrolRoute; /* 0x224 */
    /** Position on the patrol route. @behavior Patrol updates MUST advance it. */
    s32 patrolPosition; /* 0x228 */
    /** Remembered random goal node. @behavior Roaming MAY reuse it. */
    s32 roamingGoal; /* 0x22C */
    /** Behaviour to return to after moving. @behavior MUST name a combat behaviour. */
    s32 combat; /* 0x230 */
    /** Word no code reads. @behavior Readers MUST NOT depend on it. */
    s32 unusedAfterCombat;
    /** Set when an object chase arrives. @behavior Chase updates MUST raise it on arrival. */
    s32 arrived; /* 0x238 */
    /** Burst wait and fire request share this word. @behavior A reader MUST use the member of its own update. */
    union {
        /** Burst is waiting. @behavior Alternating action updates MUST set it while waiting. */
        s32 waitingFlag; /* 0x23C */
        /** Fire is requested. @behavior The action update MAY raise it. */
        s32 fireRequested;
    };
    /** Pursuit flag and held button frames share this word. @behavior A reader MUST use the member of its own update. */
    union {
        /** Pursuit wait ran out. @behavior Pursuit updates MUST raise it. */
        s32 pursuitEndedFlag; /* 0x240 */
        /** Frames the fire buttons stay held. @behavior Button updates MUST count it down. */
        s32 actionFlagFrames;
    };
    /** Tracking reset words or ballistic aim values. @behavior A reset MUST clear all eight words. */
    union {
        /** Tracking words reset together. @behavior Resets MUST clear all eight. */
        f32 tracking[8]; /* 0x244 */
        struct {
            /** Aim jitter. @behavior Difficulty updates MUST bound it. */
            f32 aim; /* 0x244 */
            /** Pitch before solving, in degrees. @behavior A direct aim MUST set it. */
            f32 initialPitch; /* 0x248 */
            /** Pitch of the last iteration. @behavior The solver MUST keep it. */
            f32 previousPitch; /* 0x24C */
            /** Pitch correction of the primary pass. @behavior MUST be 0 before solving. */
            f32 pitchDelta; /* 0x250 */
            /** Pitch correction of the second pass. @behavior MUST be 0 before solving. */
            f32 previousPitchDelta; /* 0x254 */
            /** Point being aimed at. @behavior MUST be set before the solver runs. */
            CVector3 targetPosition; /* 0x258 */
        }; /**< Ballistic aim view. @behavior The solver MUST use these members. */
    };
    /** Distance to the aim point. @behavior A zero value MUST skip the arc test. */
    f32 trajectoryDistance; /* 0x264 */
    /** Solver iteration. @behavior 0 MUST mean that the solver has not started. */
    s32 trajectoryInitialized; /* 0x268 */
    /** Weapon the solve belongs to. @behavior A weapon change MUST restart the solve. */
    s32 trajectoryMode; /* 0x26C */
    /** Primary pass is pending. @behavior The solver MUST clear it when the pass ends. */
    s32 trajectoryPending; /* 0x270 */
    /** Second pass is wanted. @behavior The solver MUST clear it when the pass ends. */
    s32 trajectoryComplete; /* 0x274 */
    /** Pitch being tried, in degrees. @behavior The solver MUST bisect it between the bounds. */
    f32 targetPitch; /* 0x278 */
    /** Upper pitch bound, in degrees. @behavior MUST be at or above the lower bound. */
    f32 upperPitchBound; /* 0x27C */
    /** Lower pitch bound, in degrees. @behavior MUST be at or below the upper bound. */
    f32 lowerPitchBound; /* 0x280 */
    /** 45 degree band searched. @behavior A blocked arc MUST move to a higher band. */
    s32 pitchSearchStep; /* 0x284 */
    /** Wheel probe is ready. @behavior A probe reset MUST set it to 1. */
    s32 wheelReady; /* 0x288 */
    /** Preferred target record. @behavior Target selection MAY set it. */
    s32 preferred; /* 0x28C */
    /** Words no code reads. @behavior Readers MUST NOT depend on them. */
    s32 unusedAfterPreferred[18];
    /** Frames until the strafe pattern changes. @behavior Combat MUST reroll the pattern at 0. */
    s32 timer; /* 0x2D8 */
    /** Strafe pattern: 0 left, 1 right, 2 stand. @behavior A blocked side MUST select 2. */
    s32 pattern; /* 0x2DC */
    /** Squared distance to hold from the target. @behavior Combat MUST move toward it. */
    s32 distance; /* 0x2E0 */
    /** Delay before the next action. @behavior Actions MUST wait while positive. */
    s32 actionDelay; /* 0x2E4 */
    /** Frames the action lasts. @behavior Updates MUST count it down. */
    s32 actionDuration; /* 0x2E8 */
    /** Frames until the alternate action. @behavior -1 MUST mean that the alternate phase runs. */
    s32 alternateCountdown; /* 0x2EC */
    /** Word no code reads. @behavior Readers MUST NOT depend on it. */
    s32 unusedAfterCountdown;
    /** First behaviour scratch word. @behavior Behaviour entry MAY clear it. */
    s32 behaviorStateWordA; /* 0x2F4 */
    /** Second behaviour scratch word. @behavior Behaviour entry MAY clear it. */
    s32 behaviorStateWordB; /* 0x2F8 */
    /** Behaviour reset flag. @behavior Entering a behaviour MUST clear it. */
    s32 behaviorResetFlag; /* 0x2FC */
    /** Route is done. @behavior Followers MUST raise it at the goal. */
    s32 routeComplete; /* 0x300 */
    /** Node that needs air pitch. @behavior Jump links MAY set it. */
    s32 airPitchNode; /* 0x304 */
    /** A jump link is being crossed. @behavior MUST be cleared on landing. */
    s32 jumpLinkActive; /* 0x308 */
    /** A kind 4 link is being crossed. @behavior MUST be cleared past the link. */
    s32 kindFourLinkActive; /* 0x30C */
    /** Movement is held. @behavior Steering MUST NOT move while set. */
    s32 holdMovement; /* 0x310 */
    /** Phase of a link traversal. @behavior Link updates MUST advance it. */
    s32 linkTraversalPhase; /* 0x314 */
    /** Frames spent in combat. @behavior Sight MUST be tested every fourth frame. */
    s32 frames; /* 0x318 */
    /** Target is in sight. @behavior Combat MUST NOT fire while 0. */
    s32 visible; /* 0x31C */
    /** Frames until the next shot. @behavior A negative value MUST be rerolled. */
    s32 fireTimer; /* 0x320 */
    /** Attacked countdown. @behavior Damage MUST reload it. */
    s32 cooldown; /* 0x324 */
    /** Player that last hit this one. @behavior MAY be 0. */
    s32 lastAttacker; /* 0x328 */
    /** Previously used portal link. @behavior Routing MUST update it on traversal. */
    s32 previousPortalLink; /* 0x32C */
} Brain;
#endif
