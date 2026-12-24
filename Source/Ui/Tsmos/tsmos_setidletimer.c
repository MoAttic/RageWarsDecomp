#include "Common/game_session.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Resmgr/stream.h"

/**
 * Sets the frontend idle timer that starts the attract match.
 * @behavior Writes g_frontendTimerState.value and clears g_gameSession.transitionTime.
 * @param value New timer value, in the units of g_frameElapsedTime.
 */
void Tsmos_SetIdleTimer(f32 value) {
    g_frontendTimerState.value = value;
    g_gameSession.transitionTime = 0;
}
