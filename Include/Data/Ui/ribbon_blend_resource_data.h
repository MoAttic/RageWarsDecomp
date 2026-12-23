#ifndef DATA_UI_RIBBON_BLEND_RESOURCE_DATA_H
#define DATA_UI_RIBBON_BLEND_RESOURCE_DATA_H
#include "types.h"
#include "Graphu64/graphu64_getangledistance.h"

/**
 * Morph indexes Key with stride 20. Graphu64_ScaleVector reads XYZ; the two remaining words are retained by the resource, not pointers.
 * @behavior A ribbon blend reads the key position from three floats of this record.
 */
typedef struct RibbonBlendKeyData {
    f32 position[3];
    u32 retainedWords[2];
} RibbonBlendKeyData;

typedef char RibbonBlendKeyDataSize[(sizeof(RibbonBlendKeyData) == 20) ? 1 : -1];
extern RibbonBlendKeyData g_ribbonBlendKeys[20];
extern int g_ribbonBlendResourceTable[6];
#endif
