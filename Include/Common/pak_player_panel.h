#ifndef COMMON_PAK_PLAYER_PANEL_H
#define COMMON_PAK_PLAYER_PANEL_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"









struct Triple;






struct LinkedProfileOwnerRecord;
/**
 * A 400 byte saved profile read from the profile's time word on, so it ends with the next profile's name.
 * @behavior Matches a profile to its owner by id and owner kind, and callers MUST step through records 400 bytes apart.
 */
struct LinkedProfileOwnerRecord {
    /** Time word of the profile, used as its id. @behavior Slot matching MUST compare it with the owner. */
    s32 id; /* +0x000 */
    /** Owner byte of the profile. @behavior Slot matching MUST compare it with the owner kind. */
    signed char kind; /* +0x004 */
    /** Player that holds the slot. @behavior MUST name the player the profile belongs to. */
    s8 player; /* +0x005 */
    /** Nonzero until the profile has been shown. @behavior MUST be cleared once shown. */
    s8 fresh; /* +0x006 */
    /** Slot byte of the profile. @behavior MUST be kept with the profile. */
    u8 slot; /* +0x007 */
    /** Overall progress of the profile. @behavior Player_SetProfileProgress MUST own its value. */
    s32 progress; /* +0x008 */
    /** Third bonus setting. @behavior MUST be kept with the profile. */
    u8 bonus2; /* +0x00C */
    /** First bonus setting. @behavior MUST be kept with the profile. */
    u8 bonus0; /* +0x00D */
    /** Second bonus setting. @behavior MUST be kept with the profile. */
    u8 bonus1; /* +0x00E */
    /** Count byte of the profile. @behavior MUST be kept with the profile. */
    u8 count; /* +0x00F */
    /** Completion counts of the levels and bonuses. @behavior MUST be indexed by level. */
    u8 levelProgress[13]; /* +0x010 */
    /** Rank of the profile. @behavior MUST be kept with the profile. */
    u8 rank; /* +0x01D */
    /** Match count per character. @behavior MUST be indexed by character. */
    u8 plays[36]; /* +0x01E */
    /** One bit per achievement. @behavior MUST be read and set bit by bit. */
    u8 achievementFlags[10]; /* +0x042 */
    /** One bit per character kind finished with. @behavior MUST be read and set bit by bit. */
    u8 kindFlags[24]; /* +0x04C */
    /** Match statistics totals. @behavior MUST be initialized together with the statistics. */
    s32 totals[3]; /* +0x064 */
    /** Byte cleared when the profile is initialized. @behavior Profile initialization MUST clear it. */
    u8 resetByte; /* +0x070 */
    /** Unlock bits of the profile. @behavior MUST be read and set bit by bit. */
    u8 unlockFlags[4]; /* +0x071 */
    /** Level count milestones. @behavior Bits 0 to 2 MUST mark the milestones. */
    u8 groupFlags; /* +0x075 */
    /** Levels finished in game modes 1 to 4. @behavior MUST hold one bit per level per mode. */
    u8 levelFlags[4][5]; /* +0x076 */
    /** Best time per level. @behavior MUST be indexed by level. */
    s32 times[36]; /* +0x08C */
    /** Completed milestones. @behavior Milestone awards MUST set it. */
    u8 trackFlags; /* +0x11C */
    /** Levels finished per save slot. @behavior MUST hold one bit per level. */
    u8 slotLevels[20][5]; /* +0x11D */
    /** Player setup bytes. @behavior MUST be kept with the profile. */
    u8 setting[5]; /* +0x181 */
    u8 pad186[2];                  /* +0x186 */
    /** Name of the profile that follows. @behavior Readers of this record MUST NOT treat it as their own name. */
    u8 nextName[8]; /* +0x188 */
};




struct Triple;









extern int g_pakProfileRequestedPhase;















extern float g_pakPanelPulseUnsignedThreshold;

struct Triple;






extern float g_pakPanelPulsePhaseScale;











extern void PAKInterface_LoadAllLinkedProfiles(void);
#endif
