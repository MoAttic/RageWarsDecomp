#ifndef COMMON_SHAREDPLAYER_H
#define COMMON_SHAREDPLAYER_H
struct LevelActor;
#include "types.h"
#include "Common/actor_definition.h"
#include "Cache/cache_allocresourceblock.h"
struct Player;
struct Box;
typedef struct Box Box;

#include "Common/vector.h"
#include "Common/small_records.h"
#include "Ai/Player/player_placeplayerforround.h"

struct Box;
/**
 * @behavior Axis-aligned bounding box stored as minimum and maximum corner vectors.
 */
struct Box {
    CVector3 min;
    CVector3 max;
};

struct MemoryUsageStats;
/**
 * @behavior Single integer counter reporting a memory usage value.
 */
struct MemoryUsageStats {
    int value;
};

struct Shared_Quad;
/**
 * @behavior Four-word value read either as integer transport words or as quaternion float coefficients.
 */
struct Shared_Quad {
    union { s32 w[4]; f32 f[4]; }; /* Integer transport or quaternion coefficients. */
};

struct Shared_Slot;
typedef struct Shared_Slot Shared_Slot;

struct Matrix;
typedef struct Matrix Matrix;

struct Profile;
/**
 * @behavior Saved player profile record holding name, progress, unlock and achievement flags, best times and per-slot level bits.
 */
struct Profile {
    /** Profile name. @behavior MUST fit eight bytes. */
    u8 name[8];
    /** Play time. @behavior Saving MUST keep it. */
    s32 time;
    /** Owning controller slot. @behavior -1 MUST mean none. */
    s8 owner;
    /** Player index using the profile. @behavior -1 MUST mean none. */
    s8 player;
    /** Nonzero until the profile has been shown. @behavior Showing it MUST clear it. */
    s8 fresh; /* +0xE: cleared once the profile has been shown */
    /** Save slot. @behavior MUST index the slot tables. */
    u8 slot;
    /** Progress word. @behavior Progress updates MUST write it. */
    s32 progress; /* +0x10: Player_SetProfileProgress */
    /** Third bonus count. @behavior Awards MUST raise it. */
    u8 bonus2;
    /** First bonus count. @behavior Awards MUST raise it. */
    u8 bonus0;
    /** Second bonus count. @behavior Awards MUST raise it. */
    u8 bonus1;
    /** Profile count byte. @behavior Saving MUST keep it. */
    u8 count;
    /** Completion count per level. @behavior Entries 0 to 10 MUST be levels, the rest bonuses 17 and 18. */
    u8 levelProgress[13]; /* +0x18: completion count for levels 0-10 and bonuses 17-18. */
    /** Rank of the profile. @behavior Ranking MUST set it. */
    u8 rank;
    /** Matches played per character. @behavior A finished match MUST add one. */
    u8 plays[36]; /* +0x26: per-character match count */
    /** One bit per achievement. @behavior Awards MUST set it. */
    u8 achievementFlags[0x54 - 0x4A]; /* +0x4A: one bit per achievement */
    /** One bit per character kind finished with. @behavior Finishing MUST set it. */
    u8 kindFlags[0x6C - 0x54]; /* +0x54: one bit per character kind finished with */
    union { /* +0x6C */
        /** Career totals. @behavior Profile initialization MUST set them with the statistics. */
        s32 totals[3];
        /** Career wins, kills and deaths. @behavior MUST alias totals. */
        struct { s32 wins, kills, deaths; } statistics;
    };
    /** Byte cleared on initialization. @behavior Profile initialization MUST clear it. */
    u8 resetByte; /* +0x78: explicitly cleared by Player_InitializeProfile */
    /** Unlock bits. @behavior Unlock checks MUST read them. */
    u8 unlockFlags[4]; /* +0x79: Player_HasProfileUnlockFlag / Player_SetAchievementFlag2F */
    /** Bits 0 to 2 for the level count milestones. @behavior Milestones MUST set them. */
    u8 groupFlags; /* +0x7D: bits 0-2 for the level-count milestones */
    /** One bit per level finished per game mode 1 to 4. @behavior Finishing a level MUST set it. */
    u8 levelFlags[4][5]; /* +0x7E: one bit per level finished, per game mode 1-4 (Achieve_MarkLevelPlayed) */
    /** Best time per level. @behavior A better time MUST replace it. */
    s32 times[(0x124 - 0x94) / 4]; /* +0x94: best time per level */
    /** Track milestone bits. @behavior Milestone awards MUST set them. */
    u8 trackFlags; /* +0x124: Achieve_AwardMilestoneCompletion */
    /** One bit per level per save slot. @behavior Finishing MUST set it. */
    u8 slotLevels[20][5]; /* +0x125: one bit per level, per save slot */
    /** Saved control settings. @behavior Loading a profile MUST apply them. */
    u8 setting[5];
};
typedef struct Profile Profile;

struct Matrix;
/**
 * @behavior Sixteen-float transform matrix stored as a flat array.
 */
struct Matrix {
    f32 m[16];
};

struct Shared_Quad;
typedef struct Shared_Quad Shared_Quad;

struct Shared_Model;

struct Shared_Shadow;

struct Shared_Slot;
/**
 * @behavior Powerup slot with an owned flag and an action id where -1 marks the slot free.
 */
struct Shared_Slot {
    s8 owned;
    s8 action; /* Shared_Slot: -1 is free; 3 and 7 are mutually exclusive powerups. */
};

struct RibbonSegment;

/**
 * @behavior Action-resource physics header carrying the player movement gravity, independent of allocated ribbon segments.
 */
struct PlayerActionPhysics {
    u8 header[8];
    f32 gravity; /* +0x8: vertical acceleration in player movement */
};
struct Profile;
/**
 * @behavior Character definition record behind a player's definition pointer: the common actor header, then the player intelligence settings named as in the retail CPlayerIntelligence_t record.
 */
struct Character {
    /** Common definition header. @behavior Its kind, character id and flags MUST describe a character. */
    ActorDefinitionHeader header; /* 0x00 */
    /** Starting health. @behavior Spawning MUST shift it into health units. */
    s32 startHealth; /* 0x18 */
    /** Movement speed scale of the character. @behavior MUST match the intelligence record. */
    f32 speedScaler; /* 0x1C */
    /** Jump scale of the character. @behavior MUST match the intelligence record. */
    f32 jumpScaler; /* 0x20 */
    /** Health regained over time. @behavior Regeneration MUST scale by it. */
    f32 healHealth; /* 0x24 */
    /** Aggressiveness of a computer player. @behavior MUST be scaled by difficulty before use. */
    f32 aggressiveness; /* 0x28 */
    /** Accuracy of a computer player. @behavior MUST be scaled by difficulty before use. */
    f32 accuracy; /* 0x2C */
    /** Awareness of a computer player. @behavior MUST be scaled by difficulty before use. */
    f32 awareness; /* 0x30 */
    /** Evasiveness of a computer player. @behavior MUST be scaled by difficulty before use. */
    f32 evasiveness; /* 0x34 */
    /** Kill zone seeking of a computer player. @behavior MUST match the intelligence record. */
    f32 seekKillZone; /* 0x38 */
    /** Death zone avoidance of a computer player. @behavior MUST match the intelligence record. */
    f32 avoidDeathZone; /* 0x3C */
    /** Comfort at close attack range. @behavior MUST match the intelligence record. */
    f32 closeAttackComfort; /* 0x40 */
    union {
        /** Comfort at medium attack range. @behavior MUST match the intelligence record. */
        f32 mediumAttackComfort;
        /** The same word read as flag bits from a model record. @behavior Sequence starts MUST test them. */
        u32 resourceFlagBits;
    }; /* 0x44 */
    /** Comfort at far attack range. @behavior MUST match the intelligence record. */
    f32 farAttackComfort; /* 0x48 */
    /** Item ids the character starts with. @behavior Ids from 1219 up MUST name weapons. */
    s32 loadout[8]; /* 0x4C */
    /** Accuracy with each listed weapon. @behavior MUST follow the order of loadout. */
    f32 weaponAccuracy[8]; /* 0x6C */
    /** Preferred weapon slots for close, medium and far range. @behavior A negative entry MUST be skipped. */
    s32 ammoGroups[3][8]; /* 0x8C */
    /** Collision radius of the character. @behavior MUST match the intelligence record. */
    f32 collisionRadius; /* 0xEC */
    /** Collision radius against walls. @behavior MUST match the intelligence record. */
    f32 collisionWallRadius; /* 0xF0 */
    /** Height of the character. @behavior View and ceiling checks MUST scale from it. */
    f32 height; /* 0xF4 */
    /** Collision height once dead. @behavior MUST match the intelligence record. */
    f32 collisionDeadHeight; /* 0xF8 */
    /** Model scale on x. @behavior Spawning MUST copy it to the actor. */
    f32 scaleX; /* 0xFC */
    /** Model scale on y. @behavior Spawning MUST copy it to the actor. */
    f32 scaleY; /* 0x100 */
    /** Model scale on z. @behavior Spawning MUST copy it to the actor. */
    f32 scaleZ; /* 0x104 */
    /** Ammo capacity per ammo type. @behavior Pickups MUST NOT exceed it. */
    s32 caps[4]; /* 0x108 */
};
typedef struct Character Character;
struct Shared_Hud;
struct Shared_Model;
struct Shared_Profile;
struct Shared_StateInfo;
struct Shared_Voice;
struct TeamInfo;
struct GameplayCamera;

extern float g_particleSimulationTimeScale;

struct Saved;
/**
 * @behavior Saved status record with four word values, a flag, eight bytes and a checksum over the preceding 20 bytes.
 */
struct Saved {
    /** Four status words. @behavior The checksum MUST cover them. */
    u16 values[4];
    /** Flag byte of the record. @behavior The checksum MUST cover it. */
    u8 flag; /* 0x08 */
    /** Three bytes cleared when settings are staged; no reader is known. @behavior Capture MUST zero them. */
    u8 clearedBytes[3]; /* 0x09 */
    /** Eight payload bytes. @behavior The checksum MUST cover them. */
    u8 bytes[8]; /* 0x0C */
    /** Checksum of the record. @behavior MUST match the preceding 20 bytes. */
    u32 checksum; /* 0x14 */
};

extern int g_pakStartButtonLatched;

#endif
