#include "Engine/Unicol/accepts.h"

/* ACCEPTS.CPP */

#if defined(VERSION_US)
/**
 * Empty function of the accepts unit, compiled in the US build only.
 *
 * @behavior Returns at once and touches no state. No C code in the tree calls it.
 */
void Collision_EmptyUsHook(void) {}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Empty function of the accepts unit, compiled in the EU X and US rev 1 builds only.
 *
 * @behavior Returns at once and touches no state. No C code in the tree calls it.
 */
void Collision_EmptyEuXHook(void) { }
#endif

#if defined(VERSION_EU)
/**
 * Empty function of the accepts unit, compiled in the EU build only.
 *
 * @behavior Returns at once and touches no state. No C code in the tree calls it.
 */
void Collision_EmptyEuHook(void) {
}
#endif
