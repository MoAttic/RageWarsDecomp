#include "Ui/Tsmos/TSMOS.h"
#include "Data/Ui/ribbon_blend_resource_data.h"

/* The timer state word also starts the resource header. */
struct StatePair g_frontendTimerState = { 0.0f, 1 };

#if defined(VERSION_US)
u8 g_ribbonHeaderBytes[8] = "_STONEeq";
#elif defined(VERSION_US_REV1)
u8 g_ribbonHeaderBytes[8] = "..\000\000Invi";
#elif defined(VERSION_EU_X)
u8 g_ribbonHeaderBytes[8] = "ampire..";
#elif defined(VERSION_DE) || defined(VERSION_EU)
u8 g_ribbonHeaderBytes[8] = { 0 };
#endif

RibbonBlendKeyData g_ribbonBlendKeys[20] = {
    { { 5.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { -5.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 5.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 1.5450846f, 4.7552824f, 0.0f }, { 0, 0 } },
    { { -4.04508448f, 2.93892598f, 0.0f }, { 0, 0 } },
    { { -4.04508448f, -2.93892598f, 0.0f }, { 0, 0 } },
    { { 1.5450846f, -4.7552824f, 0.0f }, { 0, 0 } },
    { { 5.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { -0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { -0.0f, -0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, -0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 1.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, -1.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, { 0, 0 } },
};
