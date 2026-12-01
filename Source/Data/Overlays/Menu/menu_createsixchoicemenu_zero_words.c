#if defined(VERSION_DE)





#include "Menu/event.h"










#include "Frontend/frontend_handletaboptionsshortcut.h"






















































struct {
    void * g_pakActionMenuState;
} k_MenuCreatepakactionmenuZeroWords __attribute__((aligned(4))) = {
    0
};

struct {
    ResidentEventHandlerEntry handlers[6];
    u32 retainedRecordWords[1];
} g_menuCreateChoiceMenuRecord __attribute__((aligned(4))) = {
    { { 3592, 27, (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[404] }, { 3590, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[152] }, { 3587, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[356] }, { 2, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[828] }, { 1, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[656] }, { 0, 0,
    (ResidentEventHandler)0 } },
    { 0x004221F0 }
};
#endif

#if defined(VERSION_EU)















#include "Frontend/frontend_handletaboptionsshortcut.h"






















































struct {
    void * g_pakActionMenuState;
} k_MenuCreatepakactionmenuZeroWords __attribute__((aligned(4))) = {
    0
};

struct {
    ResidentEventHandlerEntry handlers[6];
    u32 retainedRecordWords[1];
} g_menuCreateChoiceMenuRecord __attribute__((aligned(4))) = {
    { { 3592, 27, (ResidentEventHandler)(void *)&addrLow_Menu_UpdatePakActionMenu }, { 3590, 27,
    (ResidentEventHandler)(void *)&addrLow_Menu_CreatePakActionMenu }, { 3587, 27,
    (ResidentEventHandler)(void *)&addrLow_Menu_DestroyPakActionMenu }, { 2, 27,
    (ResidentEventHandler)(void *)&addrLow_Menu_CancelPakActionMenu }, { 1, 27,
    (ResidentEventHandler)(void *)&addrLow_Menu_ChoosePakActionOption }, { 0, 0, (ResidentEventHandler)0 } },
    { 0x40013000 }
};
#endif

#if defined(VERSION_EU_X)





#include "Menu/event.h"










#include "Frontend/frontend_handletaboptionsshortcut.h"






















































struct {
    void * g_pakActionMenuState;
} k_MenuCreatepakactionmenuZeroWords __attribute__((aligned(4))) = {
    0
};

struct {
    ResidentEventHandlerEntry handlers[6];
    u32 retainedRecordWords[1];
} g_menuCreateChoiceMenuRecord __attribute__((aligned(4))) = {
    { { 3592, 27, (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[404] }, { 3590, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[152] }, { 3587, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[356] }, { 2, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[828] }, { 1, 27,
    (ResidentEventHandler)(void *)&g_Menu_DispatchExtraOptionsEventAddress[656] }, { 0, 0,
    (ResidentEventHandler)0 } },
    { 0x00000007 }
};
#endif
