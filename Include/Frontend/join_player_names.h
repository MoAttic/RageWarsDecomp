#ifndef FRONTEND_JOIN_PLAYER_NAMES_H
#define FRONTEND_JOIN_PLAYER_NAMES_H
#include "Data/CharacterPreview/character_preview.h"
#include "types.h"
#include "Common/packed_callback_symbols.h"
struct JoinNameEntry;
/**
 * One join screen name entry pointing at the list of name strings for a team.
 * @behavior Lets the join screen pick the team name text for a slot, one string per language in the PAL builds.
 */
typedef struct JoinNameEntry { u8 **names; s32 pad; } JoinNameEntry;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern u8 *g_characterNamesLocalized[], *g_slotRankNamePointers_Symbiont[];
extern struct JoinNameEntry g_joinPlayerNamesLocalized[];
#else
extern struct JoinNameEntry g_joinPlayerNamesDefault[];
extern char g_playerNamesSymbiontToClaw[];
#endif
/**
 * Returns the name text of join slot 15, localized by language in the PAL builds.
 * @return The name text.
 */
static inline u8 *joinName15(void) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_characterNamesLocalized[g_languageIndex];
#else
    return *(u8 **)g_characterNames;
#endif
}
/**
 * Returns the name text of join slot 16, localized by language in the PAL builds.
 * @return The name text.
 */
static inline u8 *joinName16(void) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_slotRankNamePointers_Symbiont[g_languageIndex];
#else
    return *(u8 **)g_playerNamesSymbiontToClaw;
#endif
}
/**
 * Returns the name of a join team entry, picked by language in the PAL builds.
 * @param index Join team entry index.
 * @return The team name text.
 */
static inline u8 *joinTeamName(s32 index) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_joinPlayerNamesLocalized[index].names[g_languageIndex];
#else
    return *g_joinPlayerNamesDefault[index].names;
#endif
}
#endif
