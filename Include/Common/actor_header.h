#ifndef COMMON_ACTOR_HEADER_H
#define COMMON_ACTOR_HEADER_H
#include "types.h"
struct ModelBlend;
/**
 * @behavior Effect object view of the common actor header. Exposes the owning model blend pointer at 0x18 and the effect byte at 0x740.
 */
struct EffectOwnerObject {
    char pad[0x18];
    struct ModelBlend *owner;
    u8 padBeforeEffect[0x740 - 0x1C];
    u8 effect740;
};
#endif
