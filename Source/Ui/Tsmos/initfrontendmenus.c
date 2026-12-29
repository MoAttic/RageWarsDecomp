#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/init.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Quag/N64_Eng.h"
#include "Menu/smpframeanim_registerframeanimclass.h"
#include "Menu/teammenu.h"
#include "Menu/smp_slider.h"
#include "Common/record.h"
#include "Ui/Tsmos/Smp/smp_flicker.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Engine/Cache/decmprsr.h"
#include "Frontend/pakprofile.h"
#include "Frontend/node.h"
#include "Ui/Quag/E_SMem.h"
#include "Ui/Tsmos/Smp/smp_fade.h"
#include "Ui/Tsmos/Smp/smp_list.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

#if defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_DE) || defined(VERSION_EU_X)
#include "Resmgr/stream.h"
#include "Common/widget_texture_retention.h"
#include "Common/resourcelockstate.h"
#include "Ui/ui_address_symbols.h"
#include "types.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Ui/ui_address_symbols.h"

/**
 * Starts the frontend so that menu screens can be opened.
 * @behavior Waits for resource loads, compacts the resource cache, starts the frontend graphics services, frame
 *   heaps (0x3000) and screen manager, opens the resource archive and registers the widget classes. Resets the idle
 *   timer and timer state, marks the frontend and controller state active, clears the shutdown request and the menu
 *   model flag. The DE and EU-X builds also load language strings.
 */
void InitFrontendMenus(void) {
    Cache_WaitForResourceLoads(&g_resourceCacheWorker);
    Cache_DrainAndCompactResources(0);
    Gfx_InitializeFrontendServices();
    ESmem_InitializeFrameHeaps(0x3000);
    SmSmngr_InitializeScreenManager(35, (s32)g_Level_GetScreenEventTableAddress);
    Node_OpenResourceArchive(s_frontendResourceArchiveNameEuX);
    SmpOverlay_RegisterOverlayClass();
    SmpFrameAnim_RegisterFrameAnimClass();
    SmpFade_RegisterFadeClass();
    SmpButton_RegisterButtonClass();
    SmpFlicker_RegisterFlickerClass();
    SmpSlider_RegisterSliderClass();
    SmpList_RegisterListClass();
    N64Eng_RegisterNumericWidgetClass();
    g_frontendTransitionCountdown = 60;
    Tsmos_SetIdleTimer(0.0f);
    Tsmos_SetTimerState(1);
    g_frontendShutdownState.z = 1;
    Tsmos_ActivateControllerState();
    g_frontendShutdownState.x = 0;
    Tsmos_SetMenuModelFlag(2);
#if defined(VERSION_DE)
    Node_LoadLanguageStringsIfAny(0);
#elif defined(VERSION_EU_X)
    Node_LoadLanguageStringsIfAny(g_languageIndex);
#endif
}
#endif
