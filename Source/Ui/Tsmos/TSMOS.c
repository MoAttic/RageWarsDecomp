#include "Common/statepair.h"
#include "Ui/ui_address_symbols.h"
#include "Common/record.h"
#include "Ui/Tsmos/TSMOS.h"

/** Set g_frontendShutdownState to one. */


s32 GetMenuScreenOwner(void);


/**
 * Requests the frontend to shut down at the next update.
 * @behavior Asks the frontend to close down on its next update instead of stopping it immediately.
 */
void Tsmos_RequestFrontendShutdown(void) {
    g_frontendShutdownState.x = 1;
}

/**
 * Scales the widget tree of the current screen when the frontend video mode is 1.
 * @behavior Resizes the widgets of the current screen to the active frontend video mode.
 */
void Tsmos_ScaleCurrentScreen(void) {
    if (g_frontendCurrentVideoModeIndex == 1) {
        Tsmos_ScaleWidgetTree(Node_GetScreenData(GetMenuScreenOwner()), 0);
    }
}
