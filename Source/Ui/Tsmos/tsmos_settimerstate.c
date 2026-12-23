#include "Common/menu_screen_elements.h"
#include "Common/statepair.h"
#include "Ui/Tsmos/TSMOS.h"

/**
 * Stores the timer state and resets the transition countdown to 60.
 * @param timerState state to store.
 * @behavior Selects the frontend timer state and restarts the transition countdown at 60.
 */
void Tsmos_SetTimerState(int timerState) {
    g_frontendTimerState.state = timerState;
    g_frontendTransitionCountdown = 60;
}
