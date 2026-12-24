#include "Ui/Tsmos/TSMOS.h"
#include "Frontend/node_getimagetexture.h"
#include "Frontend/frontend.h"
#include "Resmgr/stream.h"
#include "Ui/Quag/N64_Eng.h"
#include "Resmgr/frame_heap_marks.h"
#include "menu.h"
#include "Ui/ui_address_symbols.h"
#include "Resmgr/tsmos_updatefrontend.h"

/**
 * Runs one frontend frame: swaps the frame heap, sends the tick event, draws the screen stack, advances timers, starts an attract match after idling on the title screens and shuts down on request.
 * @behavior Runs one frame of the frontend, drawing the screens and handling the idle attract match and shutdown requests.
 */
void Tsmos_UpdateFrontend(void) {
    s32 mode;
    s32 value;
    s32 active;
    s32 state;
    if (g_frontendActiveState == 1) {
        ESmem_SwapFrameHeap();
        mode = GetMenuScreenOwner();
        Menu_RouteElementEvent(mode, 3592, 0, 0, 0);
        Menu_DrawScreenStack();
        Node_EvictExpiredImages();
        N64Eng_AdvanceFrameCounter();
        mode = GetMenuScreenOwner();
        active = 1;
        value = 0;
        if (mode == 3) {
            goto mode_three;
        }
        if (mode != 24) {
            goto mode_inactive;
        }
        value = 20;
        goto mode_done;
mode_three:
        value = 300;
        goto mode_done;
mode_inactive:
        active = 0;
mode_done:
        if ((g_gameSettings.counters.transitionActive == 0) && (active == 1) && ((f32)(value * 15) < g_frontendTimerState.value)) {
            Random_SetupRandomTeams();
            Stage_StartConfiguredMatch();
            Tsmos_SetIdleTimer(0.0f);
        }
        g_frontendTimerState.value += g_frameElapsedTime;
        state = g_frontendTimerState.state;
        if (state == 1) {
            g_frontendTransitionCountdown--;
            if (g_frontendTransitionCountdown <= 0) {
                g_frontendTransitionCountdown = 60;
                g_controllerPakFrontendState = state;
            }
        }
        if (g_frontendShutdownState.x == 1) {
            Tsmos_ShutdownFrontend();
        }
    }
}
#if defined(VERSION_EU)
void Tsmos_InitializeEuropeanFrontend(void);
#else
void InitFrontendMenus(void);
#endif
void Join_ResetJoinRequestEntries(void);
/**
 * Resets the join requests and starts the frontend when it is not yet active.
 * @behavior Starts the frontend if it is not running yet and clears pending join requests. Calling it again while active changes nothing.
 */
void Tsmos_InitFrontendOnce(void) {
    if (g_frontendActiveState == 0) {
        Join_ResetJoinRequestEntries();
#if defined(VERSION_EU)
        Tsmos_InitializeEuropeanFrontend();
#else
        InitFrontendMenus();
#endif
    }
}
