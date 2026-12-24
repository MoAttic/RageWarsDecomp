#ifndef COMMON_TRIGGER_AND_FLOAT_VALUE_OPERATIONS_H
#define COMMON_TRIGGER_AND_FLOAT_VALUE_OPERATIONS_H
#include "types.h"
#include "Common/runtime_declarations.h"
#include "Menu/floatconvert.h"
#include "Engine/trigger_links.h"


struct Trigger;
#if defined(VERSION_EU)
#else
#endif
/**
 * Expands a float stored as a high word menu value.
 * @param id Menu value id to expand.
 * @return The expanded float.
 */
static inline f32 recordValue(s32 id) {
#if defined(VERSION_EU)
    return Menu_ExpandFloatHighWord(id);
#else
    return Menu_ExpandFloatHighWord(id);
#endif
}

#endif
