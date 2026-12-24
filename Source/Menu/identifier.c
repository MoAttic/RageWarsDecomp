#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include "Menu/identifier.h"

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty function compiled into the EU-X and US rev 1 builds.
 * @behavior Has no side effects.
 */
void Menu_EmptyResourceRangeHookEuX(void) { }
#endif

#if defined(VERSION_US)
/**
 * Empty function compiled into the US build.
 * @behavior Has no side effects.
 */
void Menu_EmptyResourceRangeHookUs(void) {
}
#endif

#if !(defined(VERSION_DE))
/**
 * Maps a resource id to its thousands block, treating a few block-end ids as a separate class.
 * @param resourceId Resource id to classify.
 * @return 0 for 99, 1999, 2999, 3999, 4999, 5999 and 6999; otherwise 1 to 6 for ids in the matching thousand from
 * 1000 to 6999; -1 for every other value.
 * @behavior Pure calculation with no side effects.
 */
s32 Menu_ClassifyResourceRange(s32 resourceId) {
    if ((resourceId == 1999) || (resourceId == 2999) || (resourceId == 3999) ||
        (resourceId == 4999) || (resourceId == 5999) || (resourceId == 6999) ||
        (resourceId == 99)) {
        return 0;
    }
    if ((u32)(resourceId - 1000) < 1000) {
        return 1;
    }
    if ((u32)(resourceId - 2000) < 1000) {
        return 2;
    }
    if ((u32)(resourceId - 3000) < 1000) {
        return 3;
    }
    if ((u32)(resourceId - 4000) < 1000) {
        return 4;
    }
    if ((u32)(resourceId - 5000) < 1000) {
        return 5;
    }
    if ((u32)(resourceId - 6000) < 1000) {
        return 6;
    }
    return -1;
}
#endif

#if defined(VERSION_US_REV1)
unsigned int k_SystemZeroWords[1] = {
    0x00000000,
};
#endif
