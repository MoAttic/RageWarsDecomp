#ifndef COMMON_PLAYER_SETTINGS_H
#define COMMON_PLAYER_SETTINGS_H
#include "types.h"
/**
 * Settings and match statistics of one player.
 * @behavior A 0x96 byte record. The match settings, the player's profile pointer and the fallback record of the
 * settings screens MUST all be read through this layout.
 */
typedef struct PlayerSettings {
    /** Suicides of the round. @behavior A round reset MUST clear it. */
    s16 totalSuicide; /* +0x00 */
    /** Deaths of the round. @behavior A round reset MUST clear it. */
    s16 totalDeaths; /* +0x02 */
    /** Score of the round. @behavior Results ordering MUST read it. */
    s16 score; /* +0x04 */
    /** Second results ordering score. @behavior A round reset MUST clear it. */
    s16 resultScore; /* +0x06 */
    /** Third results ordering score. @behavior A round reset MUST clear it. */
    s16 resultAlternate; /* +0x08 */
    /** Snipes of the round. @behavior A round reset MUST clear it. */
    s16 totalSnipes; /* +0x0A */
    /** Times each player tagged this one. @behavior A round reset MUST clear it. */
    s16 whoTaggedMe[8]; /* +0x0C */
    /** Times this one tagged each player. @behavior A round reset MUST clear it. */
    s16 whoITagged[8]; /* +0x1C */
    /** Times each player killed this one. @behavior A round reset MUST clear it. */
    s16 whoKilledMe[8]; /* +0x2C */
    /** Times this one killed each player. @behavior A round reset MUST clear it. */
    s16 whoIKilled[8]; /* +0x3C */
    /** Owned flag of each weapon id. @behavior The results weapon menu MUST read it. */
    u8 weapons[22]; /* +0x4C */
    /** Level at which each owned item is equipped. @behavior The results weapon menu MUST read it. */
    u8 loadoutLevels[22]; /* +0x62 */
    /** Nonzero while the player takes a seat in the match. @behavior Match setup MUST skip a cleared record. */
    u8 enabled; /* +0x78 */
    /** Horizontal stick sensitivity. @behavior View angle updates MUST scale by it. */
    u8 horizAnalog; /* +0x79 */
    /** Vertical stick sensitivity. @behavior Controller state building MUST apply it. */
    u8 vertAnalog; /* +0x7A */
    /** Control type: 0 expert, 1 arcade. @behavior Controller state building MUST select the mapping by it. */
    s8 controlType; /* +0x7B */
    /** Control side: 0 right, 1 left. @behavior Controller state building MUST swap the mapping by it. */
    u8 controlSide; /* +0x7C */
    /** Look spring: 0 off, 1 on. @behavior MUST select how the stick drives the pitch. */
    u8 lookSpring; /* +0x7D */
    /** Auto aim: 0 off, 1 on. @behavior Fallback target lock MUST require it. */
    u8 autoAim; /* +0x7E */
    /** Controller slot of the player. @behavior Player tables MUST be indexed by it. */
    u8 slot; /* +0x7F */
    /** Chosen character. @behavior Model and definition lookup MUST use it. */
    s8 character; /* +0x80 */
    /** Chosen costume. @behavior Character drawing MUST apply it. */
    s8 variant; /* +0x81 */
    /** Quick weapon selection mode. @behavior The weapon wheel MUST follow it. */
    u8 weaponSelect; /* +0x82 */
    /** Handicap from 0 to 10. @behavior Its menu row MUST keep it in range. */
    u8 handicap; /* +0x83 */
    /** Player name. @behavior MUST be zero terminated within its nine bytes. */
    char name[9]; /* +0x84 */
    /** Flags of the round. @behavior A round reset MUST clear them; the second MUST mark an ended round. */
    u8 roundFlags[2]; /* +0x8D */
    /** Nonzero while the player carries the frag tag or flag. @behavior A round reset MUST clear it. */
    u8 bonus; /* +0x8F */
    /** Frag tag assigned flag. @behavior MUST be set once the player has had a tag. */
    u8 assigned; /* +0x90 */
    /** Nonzero for a computer player. @behavior Profile unlocks MUST NOT apply to one. */
    u8 computer; /* +0x91 */
    /** Team from 0 to 4, or 0xFF for none. @behavior Team play MUST read it. */
    u8 team; /* +0x92 */
    /** Difficulty of a computer player from 0 to 2. @behavior Navigation MUST read it. */
    u8 difficulty; /* +0x93 */
    /** Nonzero for a stage boss, as set by the opponent kind. @behavior Boss rules MUST test it. */
    u8 bossKind; /* +0x94 */
    /** Nonzero while the player takes part. @behavior Target selection MUST test it. */
    u8 active; /* +0x95 */
} PlayerSettings;

/* The four per-player records of the match being set up. */
extern PlayerSettings g_playerSettings[];
#endif
