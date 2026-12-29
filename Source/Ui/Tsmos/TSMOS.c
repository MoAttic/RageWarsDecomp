#include "Common/statepair.h"
#include "Ui/ui_address_symbols.h"
#include "Common/record.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Frontend/node.h"
#include "Ui/Tsmos/tsmos_scalewidgettree.h"

s32 GetMenuScreenOwner(void);


/**
 * Requests that the frontend shut down at the end of its next update.
 * @behavior Sets g_frontendShutdownState.x to 1; Tsmos_UpdateFrontend acts on it.
 */
void Tsmos_RequestFrontendShutdown(void) {
    g_frontendShutdownState.x = 1;
}

/**
 * Applies the frontend widget scale to the current screen in video mode 1.
 * @behavior When g_frontendCurrentVideoModeIndex is 1, calls Tsmos_ScaleWidgetTree on the current screen's widget
 *   tree; otherwise does nothing.
 */
void Tsmos_ScaleCurrentScreen(void) {
    if (g_frontendCurrentVideoModeIndex == 1) {
        Tsmos_ScaleWidgetTree(Node_GetScreenData(GetMenuScreenOwner()), 0);
    }
}
