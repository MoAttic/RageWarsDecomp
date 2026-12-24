#ifndef ENGINE_INSTANCE_INSTHDR_LAYOUTS_H
#define ENGINE_INSTANCE_INSTHDR_LAYOUTS_H
#include "types.h"

/**
 * Definition record of an actor that the size measures read.
 *
 * @behavior Holds the actor kind and three measure values at offsets 0x18, 0x2C and 0xF0.
 */
typedef struct MeasureDefinition {
    s32 kind;
    char pad4[0x14];
    f32 kindFiveReach;
    char pad1C[0x10];
    f32 bodyReach;
    char pad30[0xC0];
    f32 collisionExtent;
} MeasureDefinition;
/**
 * Model resource that the size measures read.
 *
 * @behavior Holds the packed measure value at offset 0x14.
 */
typedef struct MeasureResource {
    char pad0[0x14];
    u16 packedValue;
} MeasureResource;
/**
 * Model of an actor that the size measures read.
 *
 * @behavior Holds the model resource pointer at offset 0x30.
 */
typedef struct MeasureModel {
    char pad0[0x30];
    MeasureResource *resource;
} MeasureModel;
/**
 * Owner of an actor that the size measures read.
 *
 * @behavior Holds the redirect actor that stands in for the owner at offset 0x80C.
 */
typedef struct MeasureOwner {
    char pad0[0x80C];
    MeasureObject *redirect;
} MeasureOwner;
/**
 * Actor record that the size measures read.
 *
 * @behavior Holds the actor kind, its definition, its flag word, its model and its owner.
 */
struct MeasureObject {
    u8 kind;
    char pad1[0x17];
    MeasureDefinition *definition;
    char pad1C[0xE4];
    u32 flags;
    char pad104[0x14];
    MeasureModel *model;
    char pad11C[0xBC];
    MeasureOwner *owner;
};
#endif
