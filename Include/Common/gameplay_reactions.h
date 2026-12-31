#ifndef COMMON_GAMEPLAY_REACTIONS_H
#define COMMON_GAMEPLAY_REACTIONS_H
#include "Common/player_settings.h"
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/vector.h"
#include "Render/shared_reactioninteraction.h"

struct AiController;
struct Shield;

typedef struct Shared_ReactionActor Shared_ReactionActor;
typedef struct Shared_ReactionPlayer Shared_ReactionPlayer;
typedef struct Shared_ReactionFlags Shared_ReactionFlags;
typedef struct Shared_ReactionObjectKind Shared_ReactionObjectKind;

/**
 * Damage request handed to a damage hook.
 * @behavior Damage events fill it and the victim hook reads the target, hits, radius, flags and shield.
 */
typedef struct CDamageInfo_t {
    /** Actor recorded as the damage source. */
    struct Shared_ReactionActor *target;
    /** Damage amount. */
    s32 m_Hits;
    /** Damage radius. */
    f32 m_Radius;
    /** Damage flags. */
    s32 flags;
    /** Shield that covers the hit, or null. */
    struct Shield *m_pNode;
} CDamageInfo;

/**
 * Leading bytes of a level actor that classify it.
 * @behavior Damage code reads category (1 player, 2 effect) and the type of the actor.
 */
struct Shared_ReactionObjectKind {
    /** Actor kind. */
    u8 category;
    char pad0[3];
    /** Model index, which names the projectile type of an effect. */
    u16 type;
};

/**
 * Level actor as seen by damage and reaction code.
 * @behavior Damage events read its kind, position, heading, height and owner, and store health and flags.
 */
struct Shared_ReactionActor {
    union {
        struct {
            /** Actor kind. */
            u8 category;
            char pad1[3];
            /** Model index, which names the projectile type of an effect. */
            u16 type;
        };
        /** The classifying bytes as one record. */
        Shared_ReactionObjectKind objectKind;
    };
    /** World position. */
    CVector3 position;
    char pad14[0x58];
    /** Yaw of the actor. */
    f32 heading;
    /** Eye height of the actor. */
    f32 height;
    char pad74[0x70];
    /** Object type id of the actor. */
    u16 team;
    char padE6[0x1A];
    /** Actor flags; 0x300000 marks a player actor. */
    s32 flags;
    char pad104[0x28];
    /** Actor that fired a projectile. */
    struct Shared_ReactionActor *owner;
    char pad130[0x40];
    /** First word of the damage state handed to the damage hook. */
    s32 damageState;
    /** Remaining health of the actor. */
    s32 health;
    char pad178[0x60];
    /** Player record this actor links to. */
    struct Shared_ReactionPlayer *player;
};

/**
 * Player record as seen by damage and reaction code.
 * @behavior Damage and kill handling reads and updates health, timers, kill history and messages.
 */
struct Shared_ReactionPlayer {
    /** Actor kind. */
    u8 category;
    char pad0[0x7];
    union {
        /** World position. */
        CVector3 position;
        struct {
            /** World X. */
            f32 positionX;
            /** World Y. */
            f32 positionY;
            /** World Z. */
            f32 positionZ;
        };
    };
    /** Model handles of the surface under the player. */
    u16* sourceModelHandles;
    char pad14[0xCC];
    /** Object type id of the player actor. */
    u16 type;
    char padE4[0x1A];
    /** Actor flags; 0x300000 marks a player actor. */
    s32 flags;
    char pad104[0x6C];
    /** First word of the damage state handed to the damage hook. */
    s32 damageState;
    /** Health mirrored on the first actor. */
    s32 actorHealth;
    char pad178[0x60];
    /** Player the first actor links to. */
    struct Shared_ReactionPlayer *player;
    char pad1DC[0x10C];
    /** Second actor of the player, the weapon. */
    Shared_ReactionActor actor2E8;
    char pad4C4[0x110];
    /** Player slot. */
    s32 profileIndex;
    /** Profile that holds the match statistics. */
    PlayerSettings * statistics;
    /** Actor that shows the reaction text. */
    void *owner; 
    char pad5E0[0x4];
    /** Remaining health. */
    s32 health;
    char pad5E8[0x46];
    /** Selected weapon. */
    s16 weaponIndex;
    char pad630[0x20];
    /** Current pose. */
    s16 action;
    char pad652[0xB86];
    /** Time left of the current reaction. */
    f32 reactionTimer;
    char pad11DC[4];
    /** Accumulated stun. */
    f32 stun;
    char pad11E4[0x34];
    /** Flips on every hit the player lands. */
    s32 damageToggle;
    char pad121C[0x10];
    /** Power and reaction flags. */
    s32 reactionFlags;
    char pad1230[0x90];
    /** Reaction reserve. */
    f32 reserve; 
    /** Last victim scored under frag tag. */
    struct Shared_ReactionPlayer *lastCountRuleVictim;
    /** Last victim under capture the flag. */
    struct Shared_ReactionPlayer *lastSquadVictim;
    /** Ring of recent victims. */
    struct Shared_ReactionPlayer *killHistory[8];
    /** Player that last killed this one. */
    struct Shared_ReactionPlayer *lastKiller;
    /** Random death reaction, 0 to 6. */
    s32 deathReactionVariant;
    /** Display timer of each kill history entry. */
    s32 killHistoryTimers[8];
    char pad1314[0x24];
    /** Newest entry of the kill history. */
    s32 killHistoryIndex;
    char pad1338[0x88];
    /** Side of the last projectile hit: 0 none, 1 rear, 2 front. */
    s8 hitDirection;
    char pad13C5[0x23];
    /** Next slot of messages. */
    s32 messageNext; 
    /** Ring of kill messages. */
    char messages[4][25]; 
    /** Nonzero for a computer player. */
    s32 isBot;
    /** Controller of a computer player. */
    struct AiController * botRecord;
};

/**
 * Attributes of a level model record.
 * @behavior Sky effects read height, flags and mask; damage code reads flags52.
 */
struct Shared_ReactionFlags {
    char pad0[0x20];
    /** Surface height. */
    f32 height; 
    char pad24[0x44 - 0x24];
    /** Attribute flags. */
    u32 flags; 
    char unread48[0x52 - 0x48]; /* @unread */
    /** Second attribute flags; 0x40 marks a damaging surface. */
    u16 flags52;
    char pad54[2];
    /** Effect objects enabled for this record. */
    u16 mask; 
};

extern f32 gReactionReserveMaximum;
extern void Player_PostKillMessages(struct Shared_ReactionPlayer *, struct Shared_ReactionPlayer *, struct Shared_ReactionInteraction *);
#endif
