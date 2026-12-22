#include "Common/game_session.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Resmgr/stream.h"

/** Return the global word at g_frontendActiveState. */




/**
 * Stores the idle timer value and clears the game session transition time.
 * @param value idle timer value.
 */
void Tsmos_SetIdleTimer(f32 value) {
    g_frontendTimerState.value = value;
    g_gameSession.transitionTime = 0;
}
