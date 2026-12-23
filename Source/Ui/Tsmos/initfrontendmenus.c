#include "types.h"
#include "Common/runtime_declarations.h"
#include "Common/resident_event_handler.h"
#include "Menu/Gfx/init.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Ui/Quag/N64_Eng.h"
#include "Menu/smpframeanim_registerframeanimclass.h"
#include "Menu/teammenu.h"
#include "Menu/smp_slider.h"
#include "Resmgr/frame_heap_lifetime.h"
#include "Ui/Tsmos/Smp/smp_flicker.h"
#include "Ui/Tsmos/TSMOS.h"
#include "Engine/Cache/decmprsr.h"
#include "Frontend/pakprofile.h"

#if defined(VERSION_US) || defined(VERSION_US_REV1) || defined(VERSION_DE) || defined(VERSION_EU_X)
#include "Resmgr/stream.h"
#include "Common/widget_texture_retention.h"
#include "Common/resourcelockstate.h"
#include "Ui/ui_address_symbols.h"
#include "types.h"
#include "Frontend/frontend_openresourcearchive.h"
#include "Ui/ui_address_symbols.h"

/**
 * Starts the frontend: waits for resource loads, creates the frame heaps and screen manager, opens the resource archive, registers the widget classes and sets the timers and controller state.
 * @behavior Brings the whole frontend menu system up so that screens can be opened afterwards.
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
