#include "Engine/Unicol/accepts.h"

/* ACCEPTS.CPP */

#if defined(VERSION_US)
/**
 * Collision acceptance hook of the US build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Collision_EmptyUsHook(void) {}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Collision acceptance hook of the EU X and US rev 1 builds, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Collision_EmptyEuXHook(void) { }
#endif

#if defined(VERSION_EU)
/**
 * Collision acceptance hook of the EU build, which has no work to do.
 *
 * @behavior Returns at once and touches no state.
 */
void Collision_EmptyEuHook(void) {
}
#endif
