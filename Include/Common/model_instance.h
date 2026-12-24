#ifndef COMMON_MODEL_INSTANCE_H
#define COMMON_MODEL_INSTANCE_H
#include "types.h"
typedef struct ObjectSceneChangeInstanceModel ObjectSceneChangeInstanceModel;
/**
 * @behavior Model instance record read on a scene change, exposing its 16-bit index and its id at offset 0xE4.
 */
struct ObjectSceneChangeInstanceModel {
    char pad0[4];
    s16 index;
    char pad6[0xDE];
    u16 id;
};
#endif
