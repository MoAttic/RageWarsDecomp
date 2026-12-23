#ifndef COMMON_VECTOR_H
#define COMMON_VECTOR_H
#include "types.h"

struct CVector3_t;
typedef struct CVector3_t CVector3;

struct CVector3_t;
/**
 * @behavior Three-component float vector with x, y and z members.
 */
struct CVector3_t {
    f32 x;
    f32 y;
    f32 z;
};

#endif
