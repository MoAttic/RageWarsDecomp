#include "Ui/Tsmos/TSMOS.h"
#include "Common/archive_chunk_images.h"
#include "Frontend/frontend.h"
#include "Resmgr/stream.h"
#include "Ui/Quag/N64_Eng.h"
#include "Common/record.h"
#include "menu.h"
#include "Ui/ui_address_symbols.h"
#include "Resmgr/tsmos_updatefrontend.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Ui/Quag/E_SMem.h"
#include "Ui/Tsmos/tsmos_scalewidgettree.h"

/**
 * Runs one frame of the frontend, including the idle attract match and a requested shutdown.
 * @behavior Does nothing unless the frontend is active. Swaps the frame heap, sends event 3592, draws the screen
 *   stack, evicts expired images and advances the frame counter. When no transition is active and the idle timer
 *   exceeds 4500 on screen 3 or 300 on screen 24, sets up random teams, starts a match and resets the timer.
 *   Advances the timer; in timer state 1 sets g_controllerPakFrontendState to 1 every 60 calls. Shuts down when
 *   requested.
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
 * Starts the frontend if it is not running.
 * @behavior When g_frontendActiveState is 0, resets the join request entries and calls the frontend initialiser of
 *   the build. Otherwise does nothing.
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
