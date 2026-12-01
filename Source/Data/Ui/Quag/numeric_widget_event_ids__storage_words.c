#if defined(VERSION_US_REV1)

































#include "Common/runtime_declarations.h"


























#include "Ui/ui_address_symbols.h"








EventHandlerRecord g_numericWidgetEventIds_StorageWords[9] = {
    { 3591, 30000, N64Eng_SetLinkedCommand100_Address },
    { 15, 30000, N64Eng_SetLinkedCommand200_Address },
    { 16, 30000, N64Eng_SetLinkedCommand100WithSound_Address },
    { 8, 30000, N64Eng_HandleNumericIncrement_Address },
    { 7, 30000, N64Eng_HandleNumericDecrement_Address },
    { 3587, 30000, N64Eng_FreeNumericWidget_Address },
    { 11, 30000, N64Eng_CancelSelectionRepeat_Address },
    { 3592, 30000, TickSelectionRepeat_Address },
    { 0, 0, 0 },
};

char s_petrText[4] =
    "Petr";
#endif
