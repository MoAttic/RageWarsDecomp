#ifndef ACTORS_VERTEX_LIGHT_AND_ACTOR_VIEWS_H
#define ACTORS_VERTEX_LIGHT_AND_ACTOR_VIEWS_H
#include "types.h"
/**
 * Captured target position and heading of a trigger.
 * @behavior A trigger stores the target's captured position and yaw through this layout.
 */
struct TriggerTargetTransformView {
    unsigned char padding_0[72];
    f32 capturedPositionX;
    f32 capturedPositionY;
    f32 capturedPositionZ;
    unsigned char padding_54[12];
    f32 capturedYaw;
};
typedef struct TriggerTargetTransformView TriggerTargetTransformView;
/**
 * One vertex of a 38 byte vertex table.
 * @behavior Level geometry reads each vertex's position, flags, texture coordinates, normal and alpha from this record.
 */
typedef struct Vertex38 { s16 px, py, pz; u16 flags; s16 s, t; s8 x, y, z; u8 alpha; } Vertex38;
/**
 * A vertex table with its stride and count.
 * @behavior Level geometry reads the vertex stride and count and then the vertices that follow.
 */
typedef struct Vertices38 { s32 stride, count; Vertex38 vertices[1]; } Vertices38;
/**
 * Light record with a direction.
 * @behavior Level lighting reads the direction bytes of a light from this layout.
 */
typedef struct Light38 { u8 pad0[0x11]; s8 x,y,z; } Light38;
#endif
