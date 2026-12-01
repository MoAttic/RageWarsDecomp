#include "Common/game_session.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Resmgr/tsmos_setidletimer.h"

/** Return the global word at g_frontendActiveState. */




/** Store a scalar and clear its associated global state word. */
void Tsmos_SetIdleTimer(f32 value) {
    g_frontendTimerState.value = value;
    g_gameSession.transitionTime = 0;
}
