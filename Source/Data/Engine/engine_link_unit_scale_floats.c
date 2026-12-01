#if defined(VERSION_US_REV1)































#include "Common/listheader.h"






#include "Common/navigation_node_and_route_views.h"
















































typedef void (*NavPrimaryFn)(NavigationPlatform *, void *, Trigger *);


typedef void (*NavSecondaryFn)(Trigger *);


typedef struct NavCallbackPair { NavPrimaryFn primary; NavSecondaryFn secondary; } NavCallbackPair;

float g_engineLinkUnitScaleFloats[3] = {
    1.0f, 1.0f, 1.0f,
};
#endif
