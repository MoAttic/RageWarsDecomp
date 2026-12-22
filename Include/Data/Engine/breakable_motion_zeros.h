#ifndef DATA_ENGINE_BREAKABLE_MOTION_ZEROS_H
#define DATA_ENGINE_BREAKABLE_MOTION_ZEROS_H
#include "types.h"
#if defined(VERSION_DE) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
extern unsigned int g_breakableMotionZeros[8];
#endif
#if defined(VERSION_EU_X)
extern unsigned short g_actionInitBreakableMotionRecordTable_eu_x[678];
#endif
#if defined(VERSION_DE)
extern unsigned int g_actionInitBreakableMotionRecordTable_de[339];
#endif
#endif
