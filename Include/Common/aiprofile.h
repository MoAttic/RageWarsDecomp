#ifndef COMMON_AIPROFILE_H
#define COMMON_AIPROFILE_H
#include "Ai/ai_shared_symbols.h"
#include "types.h"
#include "Common/small_records.h"
#include "Common/player_score_table.h"
#include "Menu/teammenu.h"
#include "Menu/option_and_text_layer_views.h"
struct AiProfile;
struct GameplayCamera;
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include "Common/model_instance.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Common/level_actor.h"
#include "Common/hud_effects.h"
#include "onscrn.h"
#include "Ai/Player/player_buildplayerviewtransform.h"
#include "Ai/Player/player_placeplayerforround.h"
#include "Engine/gdynlight.h"
struct Player;
struct RangeNode;
/**
 * HUD model effect block of a player.
 * @behavior Reset record of the HUD effect block inside the player record. Holds slot, owner, state, scale, frame, angle, phase, mode, position, flags and count.
 */
typedef struct PlayerHudEffect {
    /** Effect slot. @behavior -1 MUST mean none. */
    s32 slot; /* 0x00 */
    /** Effect owner. @behavior -1 MUST mean none. */
    s32 owner;
    /** Model to draw. @behavior 0 MUST draw nothing. */
    s32 state;
    /** Fixed point transforms of the model. @behavior MUST be written for the current display buffer before drawing. */
    Mtx matrices[2]; /* 0x10 */
    /** Scale on x. @behavior Drawing MUST apply it. */
    f32 scaleX; /* 0x90 */
    /** Scale on y. @behavior Drawing MUST apply it. */
    f32 scaleY;
    /** Scale on z. @behavior Drawing MUST apply it. */
    f32 scaleZ;
    /** Pitch angle of the model. @behavior The reset MUST zero it. */
    s32 frame;
    /** Yaw angle of the model. @behavior The reset MUST set a quarter turn. */
    f32 angle;
    /** Effect phase. @behavior The reset MUST zero it. */
    s32 phase;
    /** Position x of the model. @behavior The reset MUST zero it. */
    s32 mode;
    /** Position y of the model. @behavior The reset MUST set the default. */
    f32 positionX;
    /** Position z of the model. @behavior The reset MUST set the default. */
    f32 positionY;
    /** Nonzero while the model is shown. @behavior The reset MUST zero it. */
    s32 flags;
    /** Trailing count word. @behavior The reset MUST zero it. */
    s32 count;
} PlayerHudEffect;


struct CDLight_t;
/**
 * Saved player profile.
 * @behavior Saved profile of one player. Holds round totals and counts, control settings, character, name, round flags, team and difficulty.
 */
typedef struct AiProfile {
    /** Totals of the round. @behavior A round reset MUST clear them. */
    s16 roundTotals[6]; /* +0x00: round-reset totals */
    /** Per round counts, four rows of eight. @behavior A round reset MUST clear them. */
    s16 roundCounts[4][8]; /* +0x0C */
    /** Owned flag of each weapon id. @behavior The results weapon menu MUST read it. */
    u8 weapons[22]; /* +0x4C: owned flag per weapon id */
    /** Level at which each owned item is equipped. @behavior The results weapon menu MUST read it. */
    u8 loadoutLevels[22]; /* +0x62: level at which each owned item is equipped */
    /** First navigation reset flag. @behavior MUST be read together with sessionApplied to select a navigation reset. */
    u8 loadFlagFirst; /* +0x78: together with loadFlagSecond, selects navigation reset */
    /** Turn sensitivity. @behavior View angle updates MUST scale by it. */
    u8 yawSensitivity; /* 0x79: Player_UpdateViewAngles */
    /** Look sensitivity. @behavior Controller state building MUST apply it. */
    u8 sensitivity; /* 0x7A: ContPad_BuildControllerState */
    /** Control scheme. @behavior Controller state building MUST select the mapping by it. */
    s8 controlMode; /* 0x7B */
    /** Button remap choice. @behavior Controller state building MUST apply it. */
    u8 remap; /* 0x7C */
    /** Pitch control mode. @behavior MUST select how the stick drives the pitch. */
    u8 pitchMode; /* 0x7D */
    u8 pad7E;
    /** Slot number of a joining player. @behavior Frontend mode choice MUST store it. */
    u8 slot; /* +0x7F: slot number of a joining player */
    /** Chosen character. @behavior Model and definition lookup MUST use it. */
    s8 character; /* 0x80 */
    /** Chosen costume. @behavior Character drawing MUST apply it. */
    s8 variant; /* 0x81: Geometry_DrawCharacterEffectParts */
    /** Weapon wheel input mode. @behavior The wheel MUST follow it. */
    u8 weaponWheelMode; /* 0x82: weapon wheel input mode */
    /** Controller selection of the profile menu. @behavior The menu MUST restore it. */
    u8 menuSelection; /* +0x83: profile controller selection */
    /** Player name. @behavior MUST be zero terminated within its nine bytes. */
    char name[9]; /* +0x84: source-effect owner display name (unsure: one lane read 10 bytes, which overlaps roundFlags) */
    /** Flags of the round. @behavior A round reset MUST clear them; the second MUST mark an ended round. */
    u8 roundFlags[2]; /* 0x8D: cleared on round reset; [1] is also the round-ended flag */
    /** Nonzero while the player carries the frag tag or flag. @behavior A round reset MUST clear it. */
    u8 bonus; /* 0x8F: Geometry_DrawCharacterEffectParts, Player_UpdateRunEndPlayer */
    union { /* 0x90: frag tag assigned flag */
        /** Frag tag assignment state. @behavior A round reset MUST clear it. */
        s8 state90;
        /** Frag tag assigned flag, same byte as state90. @behavior MUST be set once the player has a tag. */
        u8 assigned;
    };
    /** Profile unlocks applied this session. @behavior MUST also serve as the level load navigation reset flag. */
    u8 sessionApplied; /* 0x91: profile unlocks applied this session; also the level-load navigation reset flag */
    /** Team of the player. @behavior Team play targeting MUST read it. */
    u8 team; /* 0x92: Target_UpdateTargetSelection (team play) */
    /** Difficulty of a computer player. @behavior Navigation MUST read it. */
    u8 difficulty; /* 0x93 */
    /** Nonzero while the profile is enabled. @behavior Character drawing MUST read it. */
    u8 enabled; /* 0x94: Geometry_DrawCharacterEffectParts */
} AiProfile;


/**
 * Resource load bookkeeping.
 * @behavior Load state of a resource. Holds the handle and two bookkeeping words that are cleared together on release.
 */
typedef struct ResourceLoadState {
    /** Resource handle. @behavior Release MUST free it. */
    s32 handle;
    /** First bookkeeping word. @behavior Release MUST clear it with state8. */
    s32 state4;
    /** Second bookkeeping word. @behavior Release MUST clear it with state4. */
    s32 state8;
} ResourceLoadState;

/**
 * Player record of a match.
 * @behavior Runtime record of one player. Holds actor parts, position, orientation, movement and weapon flags, controller state, profile links and HUD data.
 */
struct Player {
    union {
        /** Body actor and weapon actor of the player. @behavior Motion, collision and animation code MUST use these records. */
        LevelActor actorParts[2]; /* +0x000, +0x2E8 */
        struct {
            /** Actor kind of the body. @behavior MUST mark a player actor. */
            u8 kind; /* 0x00 */
            /** Team of the body actor. @behavior MUST match the level actor field. */
            s8 team; /* 0x01 */
            /** Second spawn byte of the body actor. @behavior MUST match the level actor field. */
            char spawnSecond; /* 0x02 */
            /** Player number. @behavior MUST index per player tables. */
            u8 playerId; /* 0x03 */
            /** Model index of the body actor. @behavior MUST select the model in the level table. */
            s16 modelIndex; /* 0x04 */
            u8 pad6[2];
            /** World position of the body. @behavior Movement MUST update it. */
            CVector3 pos; /* 0x08 */
            /** Model of the surface under the player. @behavior MAY be null. */
            struct Shared_Model *model14; /* 0x14 */
            /** Character definition of the body. @behavior MUST be non null while the player is placed. */
            void *definition; /* 0x18 */
            /** Velocity words of the body actor. @behavior Motion code MUST treat them as a vector. */
            s32 actorMotionWords[3]; /* 0x1C */
            /** Current that pushes the body. @behavior Motion code MUST apply it apart from velocity. */
            CVector3 motionAngles; /* 0x28 */
            /** Instance the body stands on. @behavior MAY be null. */
            void *attached; /* 0x34 */
            /** Collision flag bits of the last move. @behavior Collision MUST set them. */
            s32 movementFlags; /* 0x38 */
            /** Ground material of the last ground test. @behavior MUST follow that test. */
            s32 motionIndex; /* 0x3C */
            /** Height of the floor under the player. @behavior MUST follow the last ground test. */
            f32 emitterFloat; /* 0x40: floor height */
            /** Normal of the floor. @behavior MUST follow the last ground test. */
            CVector3 floorDirection; /* 0x44 */
            /** Model scale. @behavior Matrix building MUST apply it. */
            CVector3 scale; /* 0x50 */
            /** Orientation that tilts the body to the ground. @behavior Matrix building MUST apply it. */
            CQuatern orientation; /* 0x5C */
            /** Yaw of the body in radians. @behavior Turning MUST add to it. */
            f32 heading; /* 0x6C */
            /** Height of the collision volume above the origin. @behavior Collision MUST offset by it. */
            f32 eyeHeight; /* 0x70 */
            /** World matrix of the body. @behavior MUST be rebuilt after the orientation changes. */
            f32 matrix[16]; /* 0x74 */
            /** Matrices of the current frame. @behavior MAY be null until drawn. */
            void *animationMatrices; /* 0xB4 */
            /** Matrices of the previous frame. @behavior MAY be null until drawn. */
            s32 alternateAnimationMatrices; /* 0xB8 */
            /** Shadow matrix. @behavior MAY be null without a shadow. */
            void *shadow; /* 0xBC */
            /** Display list of the body. @behavior MAY be null. */
            void *displayList; /* 0xC0 */
            /** Object info resource. @behavior MUST be requested before the model is used. */
            s32 resource; /* 0xC4 */
            /** Animation resource. @behavior MUST be requested before an animation plays. */
            s32 resourceKey; /* 0xC8 */
            /** Model index resource. @behavior MUST map a model number to its data. */
            s32 animationKey; /* 0xCC */
            /** Size of the object info resource. @behavior MUST match the loaded resource. */
            s32 resourceFlags; /* 0xD0 */
            /** Size of the model index resource. @behavior MUST match the loaded resource. */
            s32 resourceAlignment; /* 0xD4 */
            /** Model currently loaded. @behavior A change MUST request new model data. */
            s32 resourceHandle; /* 0xD8 */
            /** Data of the loaded model. @behavior MAY be zero while it loads. */
            s32 resourceState; /* 0xDC */
            /** Size of the model data. @behavior MUST match the loaded resource. */
            s32 resourceWindow; /* 0xE0 */
            /** Object type id of the body. @behavior MUST select the character model behaviour. */
            u16 objectId; /* 0xE4 */
        };
    };
    /** State of the player in the match. @behavior A round reset MUST set it to 1. */
    s32 actorState; /* +0x5D0 */
    /** Player slot. @behavior MUST index the slot tables. */
    s32 slot; /* 0x5D4 */
    union { /* 0x5D8 */
        /** Saved profile of the player. @behavior MUST be non null during a match. */
        struct AiProfile * profile;
        /** Profile seen as its control settings. @behavior MUST alias profile. */
        struct Controls * controls;
        /** Profile seen as its flag byte. @behavior MUST alias profile. */
        struct Ctrl * ctrl;
        /** Profile seen by the profile menu. @behavior MUST alias profile. */
        struct Shared_Profile * profile5D8;
        /** Profile seen as a saved profile. @behavior MUST alias profile. */
        struct Profile * profile5D8B;
        /** Profile seen as a match record. @behavior MUST alias profile. */
        struct Record * record;
        /** Profile seen as a settings block. @behavior MUST alias profile. */
        struct Settings * settings;
        /** Profile seen as player options. @behavior MUST alias profile. */
        struct PlayerOptions * options;
        /** Profile seen as a match settings record. @behavior MUST alias profile. */
        struct Shared_PlayerSettingsRecord * settingsRecord;
    };
    union { /* 0x5DC: the camera following this player */
        /** Camera that follows the player. @behavior MAY be null. */
        struct GameplayCamera *camera;
        /** Camera seen as an opaque entity. @behavior MUST alias camera. */
        void * entity;
        /** Camera seen as a shared HUD. @behavior MUST alias camera. */
        struct Shared_Hud * hud5DC;
        /** Camera that receives messages. @behavior MUST alias camera. */
        void * messageCamera;
        /** Camera seen as a transform owner. @behavior MUST alias camera. */
        struct MatrixF * transformOwner;
        /** Camera seen as a message target. @behavior MUST alias camera. */
        char * messages;
        /** Camera seen by rider code. @behavior MUST alias camera. */
        struct Rider * rider;
        /** Camera seen as storage for shake calls. @behavior MUST alias camera. */
        char * storage;
        /** Camera seen as a view. @behavior MUST alias camera. */
        void * view;
        /** Camera seen as a player camera. @behavior MUST alias camera. */
        struct GameplayCamera * view5DC;
    };
    /** Game state word of the player. @behavior Snapshot copies MUST start here. */
    s32 state; /* 0x5E0 */
    /** Remaining health with 8 fraction bits. @behavior Damage MUST lower it. */
    s32 health; /* 0x5E4 */
    /** Fraction of health. @behavior Regeneration MUST carry it. */
    u16 healthFraction; /* +0x5E8 */
    /** Sequence actor state used at respawn. @behavior A round start MUST set the run type. */
    s16 respawnHealth; /* +0x5EA: sequence-actor state */
    /** Spawn model key. @behavior Placement MUST pass it to the spawn point search. */
    s32 model; /* 0x5EC: Player_UpdateRunEndPlayer passes it to Player_PlacePlayerAtSpawnPoint */
    /** Checkpoint id recorded by a saving surface. @behavior Pool initialization MUST clear it. */
    s32 saveCheckpointId; /* +0x5F0: checkpoint id recorded by a saving surface; cleared on pool initialization */
    union { /* 0x5F4: ammo per weapon; pickups add to the first three as unsigned bonus counts */
        /** Ammo of each weapon class. @behavior Pickups MUST add to it. */
        s16 ammo[7];
        /** Unsigned view of ammo. @behavior Pickups MUST add bonus rounds through it. */
        u16 bonusCount[7];
    };
    union { /* +0x602 */
        /** Owned flag and action id of each weapon. @behavior -1 MUST mark a free action. */
        s8 actions[22][2];
        /** Slot view of actions. @behavior MUST alias actions. */
        Shared_Slot weaponSlots[22];
    };
    /** Selected weapon. @behavior MUST index the weapon table or be -1. */
    s16 selectedAction; /* 0x62E */
    /** Weapon queued for selection. @behavior The switch MUST consume it. */
    s16 queuedAction; /* 0x630 */
    /** Previously selected weapon. @behavior A switch MUST record it. */
    s16 lastAction; /* 0x632 */
    u8 pad634[4];
    /** Track event bit set. @behavior A round reset MUST zero it. */
    u32 trackEventBits; /* +0x638: Menu_TriggerTrackEvent bit set; Player_ResetPlayerForRound zeroes it */
    /** First round state word. @behavior A round reset MUST set it to 1. */
    s32 roundStateB; /* 0x63C */
    /** Second round state word. @behavior A round reset MUST zero it. */
    s32 roundStateC; /* 0x640 */
    union {
        /** Two rows of six event counters. @behavior A round reset MUST clear them. */
        u8 eventCounters[2][6]; /* +0x644, +0x64A: round-reset counters */
        struct { /* +0x644: multiplayer item availability flags and the two item counts */
            /** Availability flags of the multiplayer items. @behavior MUST alias eventCounters. */
            u8 itemFlags[9];
            /** First item count. @behavior MUST alias eventCounters. */
            u8 itemCount64D;
            /** Second item count. @behavior MUST alias eventCounters. */
            u8 itemCount64E;
        };
    };
    /** Current movement state. @behavior Changes MUST go through the state setter. */
    s16 pose; /* 0x650 */
    /** Movement state before the last change. @behavior The state setter MUST record it. */
    s16 previous; /* +0x652 */
    /** State at the start of the frame. @behavior The update MUST copy pose into it. */
    s16 prevState; /* +0x654 */
    union { /* 0x658: the controller reset clears it as a word */
        /** Seconds spent in the pose. @behavior The update MUST add the frame time. */
        f32 poseTimer;
        /** Word view of poseTimer. @behavior The controller reset MUST clear it as a word. */
        s32 poseStride;
    };
    /** Sequence flags at the start of the frame. @behavior The update MUST copy sequenceFlags into it. */
    s32 savedStateTimer; /* +0x65C */
    /** Player feature flags. @behavior Regeneration MUST test its bits. */
    s32 flags660; /* 0x660 */
    /** Motion transition and short sequence gates. @behavior State handlers MUST test them. */
    s32 sequenceFlags; /* +0x664: motion-transition and short-sequence gates */
    s32 reservedWord668; /* +0x668: cleared when the controller initializes */
    /** Frame time scaled by cameraScale. @behavior Movement MUST multiply displacements by it. */
    f32 movementTimeScale; /* +0x66C: frame time scaled by cameraScale */
    /** Seconds of damage immunity. @behavior The update MUST count it down to zero. */
    f32 damageCooldown; /* 0x670 */
    /** Timer of the extended powerup 1801. @behavior The powerup MUST set it. */
    f32 europeanEffectTimer; /* 0x674: Pickup_ApplyEuropeanExtendedPowerup, powerup 1801 */
    /** Time left of the player effect lights. @behavior Lights MUST be released at zero. */
    f32 rangeTimer; /* 0x678: Player_UpdatePlayerEffectLights */
    /** Dynamic lights of the player. @behavior A null entry MUST mean not allocated. */
    struct CDLight_t *rangeNodes[3]; /* 0x67C: created by Gdynlight_AllocateLightNode */
    /** Leading controller input words: the four stick axes. @behavior Controller state building MUST treat the block as a ControllerInput. */
    u8 tuning[16]; /* 0x688 */
    union { /* 0x698 */
        /** Controller record of the player. @behavior Controller code MUST read it. */
        void *weaponAnimation;
        /** Controller record seen as a Controller. @behavior MUST alias weaponAnimation. */
        struct Controller * controller698;
        /** Controller record seen as an emitter. @behavior MUST alias weaponAnimation. */
        char * emitter;
        /** Controller record seen as a title string. @behavior MUST alias weaponAnimation. */
        char * title;
        /** Word view of the controller record, used as a sound base. @behavior MUST alias weaponAnimation. */
        s32 menuValue;
    };
    /** Shaped turn input. @behavior Movement MUST read it. */
    f32 steer; /* 0x69C */
    /** Shaped pitch input. @behavior View updates MUST read it. */
    f32 pitch; /* 0x6A0 */
    /** Shaped strafe input. @behavior Movement MUST read it. */
    f32 strafe; /* 0x6A4 */
    /** Shaped forward input. @behavior Movement MUST read it. */
    f32 forward; /* 0x6A8 */
    /** Held buttons. @behavior Controller state building MUST set them. */
    s32 inputFlags; /* 0x6AC */
    /** Buttons pressed this frame. @behavior The movement step MUST see them once. */
    s32 actionFlags; /* 0x6B0 */
    /** History words of the controller input. @behavior Controller state building MUST set them. */
    s32 buttonHistory[2]; /* +0x6B4: history words of the controller input */
    /** Button state word of the controller input. @behavior Controller state building MUST set it. */
    s32 buttonState; /* +0x6BC: button state word of the controller input */
    /** Forward speed. @behavior Thrust MUST ease it toward its target. */
    f32 stick; /* 0x6C0 */
    /** Sideways speed, also used by leap direction and landing damping. @behavior Thrust MUST ease it. */
    f32 lateralSpeed; /* +0x6C4: leap direction and landing damping */
    union { /* 0x6C8 */
        /** Horizontal speed. @behavior The update MUST compute it from stick and lateralSpeed. */
        f32 landing;
        /** Alias of landing used by camera bob. @behavior MUST alias landing. */
        f32 cameraBobSpeed;
    };
    union { /* 0x6CC */
        /** Word view of the last vertical velocity. @behavior MUST alias lastVelY. */
        s32 landingLateral;
        /** Vertical velocity of the last frame. @behavior Landing MUST read it. */
        f32 lastVelY;
    };
    /** Nonzero while a boost is running. @behavior Boost code MUST set it. */
    s32 active; /* 0x6D0 */
    union {
        /** Word view of the forward boost speed. @behavior MUST alias forwardBoostSpeed. */
        s32 activeElapsed;
        /** Forward speed added by a boost. @behavior MUST decay with the boost. */
        f32 forwardBoostSpeed;
    };
    union {
        /** Word view of the boost strength. @behavior MUST alias boostStrength. */
        s32 activeBlend;
        /** Strength of the boost. @behavior MUST decay with the boost. */
        f32 boostStrength;
    };
    union {
        /** Word view of the boost cooldown. @behavior MUST alias boostCooldown. */
        s32 activeResidual;
        /** Seconds until the next boost. @behavior A boost MUST add to it. */
        f32 boostCooldown;
    };
    /** Scale applied to movement. @behavior Movement MUST multiply by it. */
    f32 movementScale; /* 0x6E0 */
    /** Delay before a grounded jump. @behavior A jump MUST wait for it. */
    f32 jumpDelay; /* +0x6E4: grounded jump delay */
    /** Position being advanced this frame. @behavior Movement MUST add displacements to it. */
    CVector3 previousPosition; /* 0x6E8 */
    union { /* 0x6F4: the controller reset clears it as a word */
        /** Height adjustment of the eye. @behavior The controller reset MUST take it from the definition. */
        f32 heightDelta;
        /** Word view of heightDelta. @behavior The controller reset MUST clear it without a definition. */
        s32 heightDeltaWord;
    };
    /** Target position of the last frame. @behavior The controller reset MUST set it to the position. */
    CVector3 previousTarget; /* 0x6F8 */
    /** Time a mount lifts the rider. @behavior The update MUST count it down to zero. */
    f32 rideLiftTimer; /* +0x704: counts down while a mount lifts the rider */
    /** Pitch correction subtracted from the view. @behavior View building MUST subtract it. */
    f32 pitchBias;
    /** Pitch bias at the start of a blend. @behavior The blend MUST start from it. */
    f32 pitchBlendStart;
    /** Pitch bias a blend moves to. @behavior The blend MUST end on it. */
    f32 pitchBlendTarget;
    /** Progress of the pitch blend. @behavior MUST run from 0 to 1. */
    f32 pitchBlendProgress;
    /** Eye drop of a crouch. @behavior View building MUST subtract it. */
    f32 crouchDepth; /* 0x718 */
    /** Nonzero while the player must crouch. @behavior Low ceilings MUST set it. */
    s32 forceCrouch; /* 0x71C */
    /** Vertical eye offset. @behavior Height handling MUST subtract it. */
    f32 eyeOffset; /* 0x720 */
    /** View pitch. @behavior View building MUST apply it. */
    f32 pitchOffset; /* 0x724 */
    /** Yaw kick added to the heading. @behavior View building MUST add it. */
    f32 kickYaw; /* 0x728: Player_BuildPlayerViewTransform adds it to the heading */
    /** Roll kick. @behavior View building MUST add it to the roll. */
    f32 lean; /* 0x72C: kick roll */
    /** Pitch, yaw and roll sway angles. @behavior View building MUST add them. */
    f32 sway[3]; /* 0x730: pitch, yaw, roll sway angles */
    /** Weapon side offset. @behavior View building MUST add it to x. */
    f32 sideOffset; /* 0x73C: weapon side offset (x) */
    /** Eye height of the character. @behavior View building MUST start from it. */
    f32 baseHeight; /* 0x740 */
    /** Weapon forward offset. @behavior View building MUST add it to z. */
    f32 forwardOffset; /* 0x744: weapon forward offset (z) */
    union { /* 0x748: the controller reset clears it as words */
        /** Velocity of the player. @behavior The controller reset MUST zero it. */
        CVector3 velocity;
        /** Word view of velocity. @behavior The controller reset MUST clear it as words. */
        Triple velocityWords;
    };
    /** Scale applied to velocity. @behavior The controller reset MUST set the default. */
    f32 velocityScale; /* 0x754 */
    union {
        /** Word view of the bob strength. @behavior MUST alias bobStrength. */
        s32 state758;
        /** Accumulated view bob strength. @behavior Movement MUST add to it. */
        f32 bobStrength;
    };
    union {
        /** Word view of the bob phase. @behavior MUST alias bobSpeed. */
        s32 state75C;
        /** Accumulated view bob phase. @behavior Movement MUST add to it. */
        f32 bobSpeed;
    };
    /** Orientation copied from the following camera. @behavior HUD initialization MUST set it. */
    CQuatern cameraOrientation; /* +0x760: copied from the following camera at HUD initialization */
    /** Weapon being held. @behavior Switching MUST update it. */
    s16 weapon; /* 0x770 */
    /** Position requested for a teleport. @behavior The placement MUST consume it. */
    CVector3 requestedPosition; /* 0x774 */
    union { /* 0x780: the controller reset clears it as a word */
        /** Camera height offset. @behavior Surface blending MUST ease it. */
        f32 cameraOffset;
        /** Word view of cameraOffset. @behavior The controller reset MUST clear it. */
        s32 cameraOffsetWord;
    };
    /** Movement and camera scale of the surface. @behavior Surfaces MUST multiply it. */
    f32 cameraScale; /* 0x784 */
    /** Target lock state: 0 hidden, 1 acquiring, 2 locked. @behavior Aim code MUST step through them. */
    s32 controllerMode; /* 0x788 */
    /** Seconds in the current lock step. @behavior A step change MUST reset it. */
    f32 controllerTimer; /* 0x78C */
    s32 reservedWord790; /* +0x790: cleared when the controller initializes */
    /** Actor the lock holds. @behavior MAY be null. */
    void *controllerOwner; /* +0x794: controlled-actor owner */
    /** Crosshair icon of the aim point. @behavior -1 MUST draw nothing. */
    s32 aimModelResource; /* +0x798: crosshair icon id of the aim point, -1 for none */
    union { /* +0x79C: sprung crosshair position */
        /** Sprung position of the crosshair. @behavior Aim code MUST spring it toward the aim. */
        CVector3 crosshairPosition;
        /** Word view of crosshairPosition. @behavior The controller reset MUST clear it. */
        Triple crosshairPositionWords;
    };
    union { /* +0x7A8: spring velocity of the crosshair */
        /** Spring velocity of the crosshair. @behavior MUST be damped each frame. */
        CVector3 crosshairVelocity;
        /** Word view of crosshairVelocity. @behavior The controller reset MUST clear it. */
        Triple crosshairVelocityWords;
    };
    /** Actor under the crosshair waiting to take the lock. @behavior MAY be null. */
    struct LevelActor *candidateTarget; /* +0x7B4: actor under the crosshair, waiting to take the lock */
    /** Crosshair icon of the lock marker. @behavior -1 MUST draw nothing. */
    s32 lockedAimModelResource; /* +0x7B8: crosshair icon id of the lock marker, -1 for none */
    union { /* 0x7BC */
        /** Word view of timer. @behavior A round start MUST zero it. */
        s32 cinemaTimer;
        /** Animation time of the aim icons. @behavior The aim HUD MUST advance it. */
        f32 timer;
    };
    /** Sprung position that follows the target. @behavior Aim code MUST spring it toward the target. */
    CVector3 aimSpringPosition; /* +0x7C0: sprung position that follows the target */
    /** Spring velocity of aimSpringPosition. @behavior MUST be damped each frame. */
    CVector3 aimSpringVelocity; /* +0x7CC: spring velocity of aimSpringPosition */
    /** Aim rotation toward the target. @behavior A controller reset MUST set identity. */
    CQuatern aimRotation; /* +0x7D8: aim rotation toward the target, identity after a controller reset */
    /** Alternate fire and sight state. @behavior Controller state building MUST read it. */
    s32 chargeEnabled; /* 0x7E8: ContPad_BuildControllerState */
    /** Blend of the charge effect. @behavior MUST ease toward its target. */
    f32 chargeBlend; /* 0x7EC */
    /** Target of the charge effect blend. @behavior The charge state MUST set it. */
    f32 chargeBlendTarget; /* 0x7F0: charge effect blend target */
    union { /* +0x7F4: model-effect state or travel timer */
        /** State of the travel model effect. @behavior A new effect MUST zero it. */
        s32 modelState;
        /** Time travelled by the effect. @behavior MUST alias modelState. */
        f32 travelElapsed;
    };
    /** Horizontal angle of the model effect displacement. @behavior The effect start MUST set it. */
    f32 modelDistance; /* +0x7F8: horizontal angle of model-effect displacement */
    /** Region record of the travel effect. @behavior MAY be null. */
    void *effectModel; /* +0x7FC: model entry returned for the effect */
    /** Origin of the travel effect. @behavior MUST be taken from the source actor. */
    CVector3 effectPosition; /* +0x800: model-effect origin */
    union { /* 0x80C */
        /** Nonzero while the player is mounted. @behavior Drawing MUST test it. */
        s32 controllerEnabled;
        /** Mount the player rides. @behavior MAY be null. */
        struct Mount * mount;
    };
    /** Kind of the mount. @behavior Kind 310 MUST apply the seat offset. */
    s32 kind810; /* +0x810 */
    /** Seat offset on the mount. @behavior MUST be copied from the ride tables. */
    Triple offset; /* +0x814 */
    u8 reservedBytes820[0x18];
    /** Time driving the sway wave of a ride. @behavior A ride MUST add the frame time. */
    f32 rideWaveTime; /* +0x838: time driving the sway wave of a ride */
    /** Distance ridden since the last bump. @behavior A bump MUST subtract the threshold. */
    f32 rideBumpDistance; /* +0x83C: distance ridden since the last bump */
    union { /* +0x840: Playerai_ApplyDamageOverTime tick accumulator */
        /** Recovery time of a damage reaction. @behavior A controller reset MUST zero it. */
        f32 recoveryTime;
        /** Word view used by surfacing. @behavior MUST alias recoveryTime. */
        s32 surfaced;
        /** Tick accumulator of damage over time. @behavior MUST alias recoveryTime. */
        s32 effectTimer;
    };
    u8 pad844[4];
    /** Landing and damage reaction state. @behavior A controller reset MUST zero it. */
    s32 collisionState; /* +0x848: landing / damage reaction state */
    /** Tick of periodic effects. @behavior The update MUST advance it. */
    s32 periodicTick; /* +0x84C */
    /** Gate of the short round end sequence. @behavior The sequence MUST set it. */
    s32 shortSequenceState; /* +0x850: gates the short round-end sequence */
    /** Seconds until the next surface damage. @behavior A deadly surface MUST reload it. */
    f32 effectCountdown; /* +0x854 */
    /** Nonzero to open the alternate dialog. @behavior The player menu MUST set it. */
    s32 alternateDialogFlag; /* +0x858: set by the player menu to open the alternate dialog */
    /** Controller profile state needs a refresh. @behavior The menu MUST refresh it when set. */
    s32 playerStateDirty; /* +0x85C: menu controller-profile state needs refresh */
    /** Seconds waited at the round end. @behavior MUST reset for a new round. */
    f32 roundEndWait; /* +0x860: elapsed round-end wait */
    s32 reservedWord864; /* +0x864: cleared at spawn */
    s32 reservedWord868; /* +0x868: cleared at spawn */
    /** Effect animation of the player. @behavior The HUD effect MUST read it. */
    s32 animation; /* 0x86C */
    /** Second effect id. @behavior -1 MUST mean none. */
    s32 secondEffectId; /* 0x870 */
    union { /* 0x878 */
        /** HUD model effect. @behavior The reset MUST apply the defaults. */
        PlayerHudEffect hud;
        /** The HUD effect seen as a state record. @behavior MUST alias hud. */
        Shared_Effect effect;
    };
    /** Weapon barrel menu. @behavior The wheel update MUST own it. */
    CBarrel weaponWheel; /* +0x938: weapon barrel menu */
    /** Team selection wheel. @behavior A round reset MUST close it. */
    TeamMenu teamWheel; /* +0xCCC: team selection wheel */
    /** Toggle item menu. @behavior A round reset MUST clear it. */
    CItemMenu itemMenu; /* +0xD40 */
    /** Moving HUD widgets. @behavior A round reset MUST reset them. */
    struct COverlay hudMovers[15]; /* +0xE2C: round-reset HUD widgets */
    /** Deaths of the player. @behavior A death MUST add one. */
    s32 deathCount; /* 0x11B0 */
    /** Nonzero while the player is locked. @behavior A respawn MUST clear it. */
    s32 locked; /* 0x11B4 */
    /** State of the lock. @behavior A respawn MUST clear it. */
    s32 lockState; /* 0x11B8 */
    /** First object handle held. @behavior Release MUST free it. */
    void *firstHandle; /* 0x11BC */
    /** Second object handle held. @behavior Release MUST free it. */
    void *secondHandle; /* 0x11C0 */
    union { /* 0x11C4 */
        /** Kills of the player. @behavior MUST alias soundTime. */
        s32 killCount;
        /** Time of the player sound. @behavior MUST alias killCount. */
        f32 soundTime;
    };
    u8 pad11C8[4];
    /** Animation frame of the score sprite. @behavior MUST wrap at four steps per frame. */
    s32 scoreSpriteFrame; /* +0x11CC: animation frame of the score sprite */
    /** Animation frame of the capture icon. @behavior MUST wrap at four steps per frame. */
    s32 captureIconFrame; /* +0x11D0: animation frame of the capture icon */
    /** Animation frame of the frag tag icon. @behavior MUST wrap at four steps per frame. */
    s32 fragTagIconFrame; /* +0x11D4: animation frame of the frag tag icon */
    /** Stun time left. @behavior MUST NOT exceed 75. */
    f32 cooldown; /* 0x11D8 */
    union { /* +0x11DC: accumulated impulse; a pickup reaction lengthens it */
        /** Accumulated impulse. @behavior MUST alias bonusDuration. */
        f32 impulse;
        /** Duration of a pickup reaction bonus. @behavior A pickup MUST lengthen it. */
        f32 bonusDuration;
    };
    /** Time scale of the player. @behavior The update MUST scale the frame time by it. */
    f32 timeScale; /* +0x11E0 */
    /** Pending effect time. @behavior A respawn MUST zero it. */
    f32 pending; /* 0x11E4 */
    /** Actor the player carries. @behavior A respawn MUST release it. */
    struct LevelActor *carriedActor; /* +0x11E8: actor the player carries, released on respawn */
    /** Glow strength. @behavior Character drawing MUST apply it. */
    f32 glow; /* 0x11EC: Geometry_DrawCharacterEffectParts */
    /** Hold time of a weapon choice. @behavior A new requested weapon MUST clear it. */
    s32 weaponDraftHold; /* +0x11F0: cleared when the requested weapon changes */
    /** Spin of the firing effect. @behavior The weapon MUST advance it. */
    f32 fireSpin; /* 0x11F4 */
    /** Frame of the firing effect. @behavior The weapon MUST advance it. */
    s32 fireFrame; /* 0x11F8 */
    union { /* +0x11FC */
        /** Zoom amount. @behavior MUST alias idleAnimationState. */
        f32 zoom;
        /** State of the idle animation. @behavior MUST alias zoom. */
        s32 idleAnimationState;
    };
    /** Position the player aims at. @behavior Aim code MUST set it. */
    CVector3 aimPosition; /* 0x1200 */
    union { /* 0x120C */
        /** Zoom mode. @behavior MUST alias forceMarkerModelSelector. */
        s32 zoomMode;
        /** Model choice of the force marker. @behavior MUST alias zoomMode. */
        s32 forceMarkerModelSelector;
    };
    /** Active alternate fire overlay. @behavior 0 MUST mean none. */
    s32 overlay; /* 0x1210 */
    /** State of the overlay. @behavior Ending the overlay MUST zero it. */
    s32 overlayState; /* 0x1214 */
    /** Flips on every hit the player lands. @behavior A death MUST zero it. */
    s32 damageToggle; /* +0x1218: flips on every hit the player lands */
    /** Ammo drop definition group. @behavior Drops MUST come from it. */
    s32 projectileBase; /* +0x121C: ammo-drop definition group */
    /** Next ammo drop slot. @behavior MUST alternate between the two slots. */
    s32 projectileIndex; /* +0x1220: alternating ammo-drop slot */
    /** Lock on targets of the player. @behavior Pickup dispatch MUST clear them. */
    void *projectiles[2]; /* +0x1224: Pickup_DispatchHandler clears lock-on targets */
    union { /* 0x122C */
        /** Power and reaction flags. @behavior Damage code MUST test them. */
        s32 reactionFlags;
        /** Unsigned view of reactionFlags. @behavior MUST alias reactionFlags. */
        u32 flags;
    };
    /** Time left of the pickup flash. @behavior A death MUST clear it. */
    f32 fxTime; /* +0x1230: time left of the pickup flash, cleared on death */
    /** Speed of the pickup flash. @behavior A death MUST clear it. */
    f32 fxSpeed; /* +0x1234: speed of the pickup flash, cleared on death */
    /** Stage of the pickup flash. @behavior -1 MUST mean none. */
    s32 fxStage; /* +0x1238: flash stage, -1 for none */
    /** Body colour. @behavior Body drawing MUST apply it. */
    u8 color[3]; /* 0x123C: Player_DrawPlayerBodyAndWeapon */
    union { /* 0x1240 */
        /** Body opacity. @behavior MUST alias fxLevel. */
        f32 opacity;
        /** Effect level. @behavior MUST alias opacity. */
        f32 fxLevel;
    };
    /** Right stick axis value. @behavior Controller state building MUST set it. */
    f32 rightAxisValue; /* +0x1244 */
    /** Damage over time effects. @behavior A free slot MUST have no frames left. */
    Timer damageTimers[5]; /* +0x1248: damage over time effects */
    /** Reaction reserve. @behavior Damage dispatch MUST deplete it first. */
    f32 reserve; /* +0x12C0: reserve depleted before damage dispatch */
    /** Last victim scored under frag tag. @behavior MAY be null. */
    struct Player *lastCountRuleVictim; /* +0x12C4: last victim scored under frag tag */
    /** Last victim under capture the flag. @behavior MAY be null. */
    struct Player *lastSquadVictim; /* +0x12C8: last victim under capture the flag */
    /** Ring of recent victims. @behavior A null entry MUST be skipped. */
    struct Player *killHistory[8]; /* +0x12CC: ring of recent victims */
    /** Player that last killed this one. @behavior MAY be null. */
    struct Player *partner; /* 0x12EC: player that last killed this one; Player_FormatPlayerPartnerStatus reads it */
    /** Localized partner status selector. @behavior The partner status text MUST follow it. */
    u32 partnerStatus; /* 0x12F0: localized partner-status selector */
    /** Display alpha of each kill history entry. @behavior MUST fade to zero. */
    s32 killHistoryTimers[8]; /* +0x12F4: display alpha of each kill history entry */
    /** Drawn width of each name in the kill ticker. @behavior Drawing MUST refresh it. */
    s32 killNameWidths[8]; /* +0x1314: drawn width of each name in the kill ticker */
    /** Oldest kill history entry still shown. @behavior MUST advance when it fades out. */
    s32 killHistoryOldest; /* +0x1334: oldest entry of the kill history still shown */
    /** Newest kill history entry. @behavior A kill MUST advance it. */
    s32 killHistoryIndex; /* +0x1338: newest entry of the kill history */
    /** Countdown of the run. @behavior The run end update MUST count it. */
    s32 countdown; /* 0x133C: Player_UpdateRunEndPlayer */
    /** Reset state of the run. @behavior A round start MUST set it. */
    s32 resetState; /* 0x1340 */
    /** Circular message text buffers. @behavior MUST be indexed by messageIndex. */
    u8 messageHistory[5][0x15]; /* +0x1344: circular message text buffers */
    /** Circular message slot. @behavior MUST wrap within the buffers. */
    s32 messageIndex; /* +0x13B0: circular message slot */
    union { /* 0x13B4 */
        /** Action animation table. @behavior MUST alias actionDefinitions. */
        void *animationTable;
        /** Movement mode records. @behavior MUST be indexed by pose. */
        struct Mode * actionDefinitions;
        /** State table seen as shared state info. @behavior MUST alias actionDefinitions. */
        struct Shared_StateInfo * states;
        /** State table seen as state info. @behavior MUST alias actionDefinitions. */
        struct StateInfo * states13B4;
    };
    /** Nonzero after the weapon changed. @behavior The switch MUST set it. */
    s32 weaponChanged; /* +0x13B8: Weaponai_ApplyWeaponSwitch */
    /** Nonzero after the secondary weapon changed. @behavior The switch MUST set it. */
    s32 secondaryChanged; /* +0x13BC */
    /** Nonzero after the special weapon changed. @behavior The switch MUST set it. */
    s32 specialChanged; /* +0x13C0 */
    /** Side of the last projectile hit: 0 none, 1 rear, 2 front. @behavior A hit MUST set it. */
    u8 specialState; /* +0x13C4 */
    /** Overkill damage. @behavior Body drawing MUST read it. */
    s32 overkill; /* 0x13C8: Player_ApplyPlayerDamage, Player_DrawPlayerBodyAndWeapon */
    u8 pad13CC[8];
    union { /* 0x13D4 */
        /** Toggle mode. @behavior The action button MUST flip it. */
        s32 toggle;
        /** Alias of toggle. @behavior MUST alias toggle. */
        s32 toggleState;
    };
    union { /* 0x13D8 */
        /** Actor that owns a reaction. @behavior A respawn MUST clear it. */
        void *reactionOwner;
        /** Held actor view of reactionOwner. @behavior MUST alias reactionOwner. */
        struct Held * held;
    };
    s32 reservedWord13DC; /* +0x13DC: cleared on respawn */
    union { /* +0x13E0: Player_StartSourceEffect; a special pickup clears the expiry kind */
        /** Player whose effect is shown. @behavior MAY be null. */
        struct Player *effectSource;
        /** Kind of the expiring pickup. @behavior A special pickup MUST clear it. */
        s32 pickupExpiryKind;
    };
    /** Count of attached special effects. @behavior MUST stay within the limit. */
    s32 attachedSpecialEffectCount; /* +0x13E4: limited type 298/306 contact attachment */
    union { /* 0x13E8 */
        /** Nonzero to reset the score. @behavior MUST alias messageIndex13E8. */
        s32 scoreResetFlag;
        /** Next slot of kill messages. @behavior MUST alias scoreResetFlag. */
        s32 messageIndex13E8;
    };
    /** Ring of formatted source effect messages. @behavior Each message MUST fit its slot. */
    u8 effectPayload[100]; /* +0x13EC: formatted source-effect message */
    /** Nonzero for a computer player. @behavior Input MUST come from the AI when set. */
    s32 computer; /* 0x1450 */
    /** AI controller of a computer player. @behavior MUST be non null when computer is set. */
    struct AiController * controller; /* 0x1454 */
    /** Point the aim ray hit. @behavior The aim sweep MUST set it. */
    CVector3 aimPoint; /* +0x1458 */
    /** Second aim point. @behavior MUST follow the aim sweep. */
    CVector3 aimPoint2; /* +0x1464 */
    /** Normal at the aim point. @behavior MUST follow the aim sweep. */
    CVector3 aimNormal; /* +0x1470 */
    /** Actor the aim ray hit. @behavior MAY be null. */
    void *aimTarget; /* +0x147C */
    /** Beam matrices of each display buffer. @behavior Drawing MUST use the current buffer. */
    Matrix beams[2]; /* +0x1480 */
    /** Laser matrices of each display buffer. @behavior Drawing MUST use the current buffer. */
    Matrix lasers[2]; /* +0x1500 */
    /** Dot matrices of each display buffer. @behavior Drawing MUST use the current buffer. */
    Matrix dots[2]; /* +0x1580 */
    /** Extra transform of the player. @behavior Drawing MUST use it. */
    f32 transform1600[16]; /* +0x1600 */
    /** Aim marker or view matrix of each display buffer. @behavior Drawing MUST use the current buffer. */
    UnitMtx aimMarkers[2]; /* +0x1640: aim marker or view matrix of each display buffer */
    /** Accumulated turn. @behavior Turning MUST add to it. */
    f32 turnAccumulator; /* +0x16C0 */
    /** Position restored by a reset. @behavior A reset MUST place the player here. */
    CVector3 resetPosition; /* +0x16C4 */
    /** Parameter carried into the transition state. @behavior The state MUST consume it. */
    s32 transitionParameter; /* +0x16D0: parameter carried into the transition state */
    /** Toggle of the pickup effect. @behavior The pickup MUST flip it. */
    s32 pickupEffectToggle; /* +0x16D4: Pickup_ToggleEffectAndFlash */
    /** Bonus waiting for the camera. @behavior The camera MUST take it. */
    u16 pendingBonus; /* +0x16D8 */
    u8 pad16DC[4];
    /** Next player of the transient list. @behavior MAY be null. */
    struct Player *next; /* +0x16E0: g_transientPlayerList link */
};



typedef struct Player Player;

extern struct Player *g_playerSequenceActor;



#include "Common/screenmessagesubstitution.h"





struct CollisionQuery;
typedef struct CollisionQuery CollisionQuery;





/**
 * Camera text message node.
 * @behavior Camera text message node in a doubly linked pool. Holds timing, alpha, kind, text pointer, position and scale.
 */
typedef struct CCameraText_t {
    /** Previous message node. @behavior MAY be null. */
    struct CCameraText_t *prev; /* 0x00 */
    /** Next message node. @behavior Traversal MUST start at the pool head. */
    struct CCameraText_t *next; /* 0x04: traversal from the message pool head */
    /** Seconds the message has lived. @behavior The update MUST advance it. */
    f32 m_Time; /* 0x08 */
    /** Seconds the message stays. @behavior The message MUST end after it. */
    f32 m_DisplayTime;
    /** Opacity of the text. @behavior Drawing MUST apply it. */
    f32 alpha;
    /** Message kind. @behavior MUST select the draw style. */
    s32 kind;
    /** Integer opacity. @behavior MUST follow the fade. */
    s32 m_nAlpha;
    /** Target of the message. @behavior MUST select the receiving view. */
    s32 target;
    /** Forces the scaled text draw branch. @behavior Flagged posts MUST set it. */
    s32 forceScaledText; /* 0x20: flagged posts force the scaled-text draw branch. */
    /** Text to draw. @behavior MUST stay valid while the node is live. */
    u8 *text;
    /** Seconds spent in the current mode. @behavior A mode change MUST reset it. */
    f32 m_ModeTime;
    /* 0x2C: reset on posting; five-region census: four zero-store writer sites per region, no message-pointer read. */
    /** Word zeroed on posting. @behavior Posting MUST zero it. */
    s32 postResetWord;
    /** Screen position x. @behavior Drawing MUST use it. */
    f32 x;
    /** Screen position y. @behavior Drawing MUST use it. */
    f32 y;
    /** Horizontal text scale. @behavior Drawing MUST apply it. */
    f32 m_XScale;
    /** Vertical text scale. @behavior Drawing MUST apply it. */
    f32 m_YScale;
} CCameraText_t;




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
struct PlayerOptions;
struct Record;
struct Rider;
struct Settings;
struct Shared_PlayerSettingsRecord;
struct Shared_Body;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct StateInfo;
struct TeamInfo;
struct GameplayCamera;


extern int g_fragTagModelId;


typedef struct CCameraText_t CCameraText;
















struct AnimationEventHeader;
/**
 * Animation event section header.
 * @behavior Header of the event section of an animation resource. Holds the event count at offset 0x4, and the event entries start eight bytes in.
 */
struct AnimationEventHeader {
    /** Leading word of the event section. @behavior Animation code MUST NOT rely on it. */
    s32 leadingWord; /* 0x0: not read by the animation code */
    /** Number of events. @behavior The entries MUST start eight bytes into the section. */
    s32 eventCount; /* 0x4 */
};








extern int g_characterModelIds[];





struct CollisionQuery;
/**
 * Collision query words.
 * @behavior Collision query record made of seven 32 bit words.
 */
struct CollisionQuery {
    /** Seven query words. @behavior Copies MUST move all of them. */
    s32 w[7];
};


#endif
