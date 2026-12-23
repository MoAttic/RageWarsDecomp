#ifndef COMMON_SMALL_RECORDS_H
#define COMMON_SMALL_RECORDS_H
#include "types.h"
#include "Common/audio_callbacks.h"
#include "Common/vector.h"

/**
 * @behavior Weighted spawn table entry pairing a spawn id with its selection weight.
 */
typedef struct { s16 id, weight; } SpawnChoice;

/**
 * @behavior Doubly linked list node holding next and previous pointers.
 */
struct ListLink {
    struct ListLink *next;
    struct ListLink *prev;
};
typedef struct ListLink ListLink;

/**
 * @behavior Resource manager status with an active flag and an item count.
 */
struct ResourceManagerState {
    s32 active;
    s32 count;
};
typedef struct ResourceManagerState ResourceManagerState;

/**
 * @behavior Pair of floats named first and second.
 */
struct ScalarPair {
    f32 first;
    f32 second;
};
typedef struct ScalarPair ScalarPair;

/**
 * @behavior Quantization range for Polytrak2 data holding a raw value, a start float and a delta float.
 */
struct Polytrak2QuantizationRange {
    u32 value;
    f32 start;
    f32 delta;
};
typedef struct Polytrak2QuantizationRange Polytrak2QuantizationRange;

/**
 * @behavior Three-component vector stored as raw 32-bit words.
 */
struct Vec3Words {
    s32 w[3];
};
typedef struct Vec3Words Vec3Words;

/**
 * @behavior Pair of integers named first and second, a leaf record that larger records hold by value.
 */
struct IntPair {
    int first;
    int second;
};

/**
 * @behavior Image table entry holding a data offset and a four byte tag.
 */
struct ImageTableEntry {
    s32 offset;
    u8 tag[4];
};
typedef struct ImageTableEntry ImageTableEntry;

/**
 * @behavior Sixteen-word matrix stored as signed integers.
 */
struct UnitMtx {
    s32 m[16];
};
typedef struct UnitMtx UnitMtx;

/**
 * @behavior Opaque 24 byte block stored as six signed words.
 */
struct Block24 {
    s32 words[6];
};
typedef struct Block24 Block24;

/**
 * @behavior Fixed point matrix split into eight upper integer words and eight lower fraction words.
 */
struct FixedPointMatrix {
    u32 upper[8];
    u32 lower[8];
};
typedef struct FixedPointMatrix FixedPointMatrix;
/**
 * @behavior Link slot read either as a generic pointer or as a byte pointer.
 */
union ObjectLinks4_3 {
    void * pointer;
    char * bytes;
};
typedef union ObjectLinks4_3 ObjectLinks4_3;

/**
 * @behavior Four byte value read either as a signed word or as a float.
 */
union WordOrFloat {
    s32 word;
    f32 value;
};
typedef union WordOrFloat WordOrFloat;
/**
 * @behavior Audio filter node with a source filter link, command handler, parameter setter, input and output ids and a type.
 */
struct ALFilter_s14 {
    struct ALFilter_s14 *source;
    ALCmdHandler handler;
    void *setParam;
    s16 inp;
    s16 outp;
    s32 type;
};
typedef struct ALFilter_s14 ALFilter_s14;
/**
 * @behavior Integer triple with x, y and z components.
 */
struct Triple {
    s32 x;
    s32 y;
    s32 z;
};
typedef struct Triple Triple;
/**
 * @behavior Approach target holding a world position and the room it lies in.
 */
typedef struct { CVector3 pos; s32 room; } ApproachLocation;

/**
 * @behavior View of a record whose only field is a single float value.
 */
struct ScalarFloatView {
    f32 value;
};

typedef struct ScalarFloatView ScalarFloatView;

#endif
