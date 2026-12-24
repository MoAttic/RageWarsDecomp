#ifndef ENGINE_INSTANCE_INSTHDR_LAYOUTS_H
#define ENGINE_INSTANCE_INSTHDR_LAYOUTS_H
#include "types.h"
#include "Common/level_actor.h"

/**
 * Model resource read for the reach of a kind 2 actor.
 * @behavior Consumers MUST expand packedValue as the high half of a float.
 */
typedef struct MeasureResource {
    char pad0[0x14]; /* bytes with no known use */
    u16 packedValue; /* reach: float stored as its high sixteen bits */
} MeasureResource;
/**
 * Model record of a kind 2 actor.
 * @behavior The resource pointer MUST be loaded before the reach is read.
 */
typedef struct MeasureModel {
    char pad0[0x30]; /* bytes with no known use */
    MeasureResource *resource; /* model resource */
} MeasureModel;
/**
 * Actor whose reach is measured.
 * @behavior The definition MUST NOT be null.
 */
struct MeasureObject {
    struct LevelActor actor; /* the whole actor record */
};
#endif
