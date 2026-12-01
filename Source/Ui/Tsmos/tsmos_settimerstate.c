#include "Common/menu_screen_elements.h"
#include "Common/statepair.h"
#include "Ui/Tsmos/TSMOS.h"

/** Store the active value and reset its timer to sixty. */
void Tsmos_SetTimerState(int timerState) {
    g_frontendTimerState.state = timerState;
    g_frontendTransitionCountdown = 60;
}
