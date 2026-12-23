#include "Engine/visdata.h"

/* VISDATA.CPP */

#if defined(VERSION_US)
/**
 * Visibility data initialize hook of the US build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyInitializeHookUs(void) {
}
#endif

#if defined(VERSION_US)
/**
 * Second visibility data initialize hook of the US build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyInitializeHookSecondUs(void) {
}
#endif


#if defined(VERSION_EU)
/**
 * Visibility data hook of the EU build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyHookEu(void) {}
#endif

#if defined(VERSION_EU_X)
/**
 * Visibility data hook of the EU X build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyHookEuX(void) {
}
#endif

#if defined(VERSION_US)
/**
 * Visibility data release hook of the US build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyReleaseHookUs(void) {
}
#endif

#if defined(VERSION_US)
/**
 * Second visibility data release hook of the US build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Visdata_EmptyReleaseHookSecondUs(void) {
}
#endif
