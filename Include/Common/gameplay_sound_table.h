#ifndef COMMON_GAMEPLAY_SOUND_TABLE_H
#define COMMON_GAMEPLAY_SOUND_TABLE_H
#include "types.h"
#include "Common/menu_match_globals.h"
struct GameplaySoundEntry;
/**
 * @behavior Sound table entry pairing a pointer to the sound value with a hook value for one gameplay event.
 */
typedef struct GameplaySoundEntry { s32 *sound; s32 hook; } GameplaySoundEntry;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
extern struct GameplaySoundEntry g_gameplayEventMessageTable[];
extern f32 g_gameplaySoundTable, g_triggerSoundWeightEu;
#else
extern struct GameplaySoundEntry g_gameplaySoundTable[];
extern f32 k_gameplaySoundWeight_de, k_triggerSoundWeight_de;
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define gameplaySoundValue(index) (g_gameplayEventMessageTable[index].sound[g_frontendScreenStatus.settings.language])
#else
#define gameplaySoundValue(index) (*g_gameplaySoundTable[index].sound)
#endif
/**
 * Returns the hook value of a gameplay sound entry, from the message table in the PAL builds and the sound table elsewhere.
 * @param index Sound entry index.
 * @return The hook value of the entry.
 */
static inline s32 gameplaySoundHook(s32 index) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_gameplayEventMessageTable[index].hook;
#else
    return g_gameplaySoundTable[index].hook;
#endif
}
/**
 * Returns the gameplay sound weight, a table value in the PAL builds and a fixed constant elsewhere.
 * @return The gameplay sound weight.
 */
static inline f32 gameplaySoundWeight(void) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_gameplaySoundTable;
#else
    return k_gameplaySoundWeight_de;
#endif
}
/**
 * Returns the trigger sound weight, a PAL table value or the fixed constant of the other builds.
 * @return The trigger sound weight.
 */
static inline f32 triggerSoundWeight(void) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    return g_triggerSoundWeightEu;
#else
    return k_triggerSoundWeight_de;
#endif
}
#endif
