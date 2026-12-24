#ifndef AI_PLAYERAI_H
#define AI_PLAYERAI_H
#include "types.h"
#include "Common/gameplay_reactions.h"
#include "Common/approachlocation.h"
#include "Common/globals.h"
#include "Common/shared_debugfield.h"
#include "Ui/Tsmos/Screens/pakinterfacescreen.h"
#include "Common/menu_ui_providers.h"
typedef struct Shared_ReactionObjectStatistics Shared_ReactionObjectStatistics;
typedef struct Shared_ReactionAttribution Shared_ReactionAttribution;
typedef struct Shared_ReactionSource Shared_ReactionSource;
struct Shared_ReactionPlayer;
struct Shared_ReactionPlayerIndex;
/**
 * The source of a reaction, such as a hit, with its kind, type and position.
 * @behavior A hit reaction reads where the source stands and what kind it is through this layout.
 */
struct Shared_ReactionSource {
    u8 kind;
    char pad0[0x3];
    u16 type;
    char pad4[0x2];
    f32 positionX;
    char pad8[0x4];
    f32 positionZ;
    char pad10[0xEC];
    s32 flags;
    char pad100[0x28];
    struct Shared_ReactionPlayer *projectileOwner;
    char pad12C[0xA8];
    struct Shared_ReactionPlayer *player;
};
/**
 * Who a reaction is credited to, with its kind, type and flags.
 * @behavior Credit for a hit is worked out from the kind, type and flags stored here.
 */
struct Shared_ReactionAttribution {
    u8 kind;
    char pad0[0x3];
    u16 type;
    char pad4[0xFA];
    s32 flags;
    char pad100[0xD4];
    struct Shared_ReactionPlayerIndex * creditedPlayer;
};
/**
 * Counts of the reactions an object has caused.
 * @behavior Scoring reads how many primary and secondary reactions an object caused through this layout.
 */
struct Shared_ReactionObjectStatistics {
    char pad0[0x38];
    s32 primaryReactionCount;
    s32 secondaryReactionCount;
};

extern const float g_playerDamageStunIncrement[4];
#endif
