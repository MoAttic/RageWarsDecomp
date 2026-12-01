#if defined(VERSION_US_REV1)































#include "Common/listheader.h"






#include "Common/navigation_node_and_route_views.h"
















































typedef void (*NavPrimaryFn)(NavigationPlatform *, void *, Trigger *);


typedef void (*NavSecondaryFn)(Trigger *);


typedef struct NavCallbackPair { NavPrimaryFn primary; NavSecondaryFn secondary; } NavCallbackPair;

s32 g_GMiniguntextWords[1] = {
    1,
};

u16 g_colorJitterSignedBytePairs[46] = {
    63481, 63733, 2062, 6412, 4631, 6670,
    64750, 62179, 55266, 58855, 58845, 58090,
    57829, 61426, 2, 65267, 62455, 1282,
    65033, 6175, 8733, 5400, 2573, 65018,
    275, 7975, 7454, 5140, 65521, 59116,
    59617, 58344, 59121, 61698, 4360, 1809,
    3593, 3084, 1036, 1290, 3333, 65022,
    63223, 63723, 60392, 22272,
};
#endif
