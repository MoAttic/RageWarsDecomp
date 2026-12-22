#include "Common/menu_screen_elements.h"
#include "Ui/ui_address_symbols.h"

/** Marks the controller state active and clears the controller flags when it was not active yet. */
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

/** Marks the controller state inactive. */
void Tsmos_DeactivateControllerState(void) {
    g_frontendControllerState = 0;
}

/**
 * Reads the controller state word.
 * @return nonzero while the controller state is active.
 */
int Tsmos_IsControllerStateActive(void) {
    return g_frontendControllerState;
}

/**
 * Reads the frontend active state word.
 * @return the frontend active state.
 */
s32 Tsmos_IsFrontendActive(void) {
    return g_frontendActiveState;
}

/**
 * Sets the menu model flag to 1 when the mode is 1, otherwise clears it.
 * @param mode requested mode.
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
 * @return the flag.
 */
int Tsmos_GetMenuModelFlag(void) {
    return g_frontendMenuModelFlag;
}
