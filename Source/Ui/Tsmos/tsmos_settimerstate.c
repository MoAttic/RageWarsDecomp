#include "Common/menu_screen_elements.h"
#include "Common/statepair.h"
#include "Ui/Tsmos/TSMOS.h"
#include "types.h"

/**
 * Selects the frontend timer state and restarts the transition countdown.
 * @behavior Writes g_frontendTimerState.state and sets g_frontendTransitionCountdown to 60.
 * @param timerState New state; 1 makes Tsmos_UpdateFrontend run the countdown.
 */
void Tsmos_SetTimerState(int timerState) {
    g_frontendTimerState.state = timerState;
    g_frontendTransitionCountdown = 60;
}
