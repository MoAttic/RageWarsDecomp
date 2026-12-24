#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/navigation_graph.h"
#include "Common/particle_lighting.h"
#include "Menu/identifier.h"

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Resource range hook that does nothing.
 * @behavior Returns at once and changes nothing.
 */
void Menu_EmptyResourceRangeHookEuX(void) { }
#endif

#if defined(VERSION_US)
/**
 * Resource range hook that does nothing.
 * @behavior Returns at once and changes nothing.
 */
void Menu_EmptyResourceRangeHookUs(void) {
}
#endif

#if !(defined(VERSION_DE))
/**
 * Classifies a resource id into a range.
 * @param resourceId resource id.
 * @return zero for the last id of a thousand block, otherwise the range index of the id.
 * @behavior Groups ids by thousand and gives the block end ids their own answer.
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
