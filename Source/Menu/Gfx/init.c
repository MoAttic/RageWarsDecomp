#include "Math/xmath_evaluateexponentialdouble.h"
#include "Resmgr/resmgr_stream_io.h"
#include "Menu/Gfx/init.h"
#include "Common/texture.h"

/**
 * Starts the stream and math services used by the frontend.
 * @behavior Calls XStdio_InitializeStreams, then XMath_InitializeMath.
 */
void Gfx_InitializeFrontendServices(void) {
    XStdio_InitializeStreams();
    XMath_InitializeMath();
}

/**
 * Stops the math and stream services used by the frontend.
 * @behavior Calls XMath_ShutdownMath, then XStdio_ShutdownStreams.
 */
void Gfx_ShutdownFrontendServices(void) {
#if defined(VERSION_US)

#if defined(VERSION_US)
XMath_ShutdownMath
#else
XMath_ShutdownMath
#endif
();
#elif defined(VERSION_DE)
    XMath_ShutdownMath();
#elif defined(VERSION_EU)
    XMath_ShutdownMath();
#elif defined(VERSION_EU_X)
    XMath_ShutdownMath();
#else
    XMath_ShutdownMath();
#endif
    XStdio_ShutdownStreams();
}
