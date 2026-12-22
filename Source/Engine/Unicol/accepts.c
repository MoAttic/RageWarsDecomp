#include "Engine/Unicol/accepts.h"

/* ACCEPTS.CPP */

#if defined(VERSION_US)
void Collision_EmptyUsHook(void) {}
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
void Collision_EmptyEuXHook(void) { }
#endif

#if defined(VERSION_EU)
/** Perform no operation. */
void Collision_EmptyEuHook(void) {
}
#endif
