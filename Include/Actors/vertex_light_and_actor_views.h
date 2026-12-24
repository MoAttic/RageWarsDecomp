#ifndef ACTORS_VERTEX_LIGHT_AND_ACTOR_VIEWS_H
#define ACTORS_VERTEX_LIGHT_AND_ACTOR_VIEWS_H
#include "types.h"
/**
 * One vertex of a 38 byte vertex table.
 * @behavior Level geometry reads each vertex's position, flags, texture coordinates, normal and alpha from this record.
 */
typedef struct Vertex38 {
    /** Position x. @behavior MUST be in model units. */
    s16 px;
    /** Position y. @behavior MUST be in model units. */
    s16 py;
    /** Position z. @behavior MUST be in model units. */
    s16 pz;
    /** Vertex flags. @behavior Bit 0x80 MUST keep the vertex colour; the high byte selects the matrix. */
    u16 flags;
    /** Texture coordinate s. @behavior Drawing MUST use it. */
    s16 s;
    /** Texture coordinate t. @behavior Drawing MUST use it. */
    s16 t;
    /** Normal x. @behavior Lighting MUST read it. */
    s8 x;
    /** Normal y. @behavior Lighting MUST read it. */
    s8 y;
    /** Normal z. @behavior Lighting MUST read it. */
    s8 z;
    /** Alpha. @behavior Drawing MUST use it. */
    u8 alpha;
} Vertex38;
/**
 * A vertex table with its stride and count.
 * @behavior Level geometry reads the vertex stride and count and then the vertices that follow.
 */
typedef struct Vertices38 {
    /** Byte stride of a vertex. @behavior Readers MUST step by it. */
    s32 stride;
    /** Number of vertices. @behavior Walks MUST stop at it. */
    s32 count;
    /** First vertex. @behavior MUST hold count vertices. */
    Vertex38 vertices[1];
} Vertices38;
/**
 * Light record with a direction.
 * @behavior Level lighting reads the direction bytes of a light from this layout.
 */
typedef struct Light38 {
    /** Light record bytes before the direction. @readers none. @behavior Layout unproven. */
    u8 pad0[0x11];
    /** Direction x. @behavior Lighting MUST normalize the direction. */
    s8 x;
    /** Direction y. @behavior Lighting MUST normalize the direction. */
    s8 y;
    /** Direction z. @behavior Lighting MUST normalize the direction. */
    s8 z;
} Light38;
#endif
