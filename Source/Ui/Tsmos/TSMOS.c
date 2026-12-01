#include "Common/statepair.h"
#include "Ui/g_frontendshutdownstate.h"
#include "Common/record.h"

/** Set g_frontendShutdownState to one. */


s32 GetMenuScreenOwner(void);


void Tsmos_RequestFrontendShutdown(void) {
    g_frontendShutdownState.x = 1;
}

void Tsmos_ScaleCurrentScreen(void) {
    if (g_frontendCurrentVideoModeIndex == 1) {
        Tsmos_ScaleWidgetTree(Node_GetScreenData(GetMenuScreenOwner()), 0);
    }
}
