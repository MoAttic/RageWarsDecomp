#ifndef ENGINE_UNICOL_INSTCOL_LAYOUTS_H
#define ENGINE_UNICOL_INSTCOL_LAYOUTS_H
#include "types.h"
#include "Common/box_contact.h"

/**
 * The contact ray of a projectile, as InstCol_ProcessEntityContacts receives it from the collision dispatch.
 *
 * @behavior Holds one BoxContactRay whose projectile is a particle. The ray supplies the response settings, the
 *    bounds of the move and the fraction of the nearest hit so far.
 * @invariant Starts at the first byte of the BoxContactRay, so both pointers address the same record.
 */
typedef struct HitSelf {
    /** The ray being traced. @behavior Each recorded hit MUST lower its nearest fraction. */
    BoxContactRay ray;
} HitSelf;
#endif
