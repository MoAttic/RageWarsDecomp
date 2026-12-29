#include "Common/menu_screen_elements.h"
#include "Ui/ui_address_symbols.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/**
 * Turns frontend controller handling on.
 * @behavior When g_frontendControllerState is not 1, sets it to 1 and clears the held button flags of all devices.
 *   Otherwise does nothing.
 */
void Tsmos_ActivateControllerState(void) {
    s32 *controllerState;

    controllerState = &g_frontendControllerState;
    if (*controllerState != 1) {
        *controllerState = 1;
        /* The activation call passes the state pointer. The flag reset uses
         * the global controller event state. */
        Controller_ClearControllerFlags(controllerState);
    }
}

/**
 * Turns frontend controller handling off.
 * @behavior Sets g_frontendControllerState to 0.
 */
void Tsmos_DeactivateControllerState(void) {
    g_frontendControllerState = 0;
}

/**
 * Reports whether frontend controller handling is on.
 * @behavior Reads g_frontendControllerState.
 * @return The word: 1 when on, 0 when off.
 */
int Tsmos_IsControllerStateActive(void) {
    return g_frontendControllerState;
}

/**
 * Reports whether the frontend is running.
 * @behavior Reads g_frontendActiveState.
 * @return The word: 1 while the frontend is running, 0 after shutdown or before start.
 */
s32 Tsmos_IsFrontendActive(void) {
    return g_frontendActiveState;
}

/**
 * Turns the menu model flag on or off.
 * @behavior Writes g_frontendMenuModelFlag: 1 for mode 1, otherwise 0.
 * @param mode Only 1 sets the flag; any other value clears it.
 */
void Tsmos_SetMenuModelFlag(s32 mode) {
    if (mode == 1) {
        g_frontendMenuModelFlag = mode;
        return;
    }
    g_frontendMenuModelFlag = 0;
}

/**
 * Reads the menu model flag.
 * @behavior Reads g_frontendMenuModelFlag.
 * @return The flag word.
 */
int Tsmos_GetMenuModelFlag(void) {
    return g_frontendMenuModelFlag;
}
