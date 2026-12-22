#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Screen manager and controller translation diagnostics. */

const struct {
    char maxMessages[32];
    char currentScreen[36];
    char parameter[12];
    char stackScreen[28];
    u32 padding;
    f64 stackScales[2];
    char depth[20];
    char unusedManager[16];
    char lookup[20];
    f64 controlScale;
    char control[4];
    char controlType[20];
    char scope[56];
    char callback[12];
    char slot[12];
    char typeLimit[16];
    char stackCapacity[44];
    char differentScreen[32];
    char stackTop[24];
    char self[8];
    f32 units[2];
    u32 reserved;
    f64 thresholdScale;
    char minimum[16];
    char maximum[32];
    char joyMin[24];
    char joyMax[44];
    char historyMin[16];
    char historyMax[32];
    f32 sentinels[2];
    char stream[8];
    char data[8];
    char size[8];
    char writeLimit[36];
    char streamData[24];
} __attribute__((packed)) g_earlyScreenChecks = {
    "MsgCounter < MAX_SAFE_MESSAGES",
    "CurScreenID == SM_GetCurScreen()",
    "Param1!=0",
    "Smos->pStack[i].CurScreen",
    0,
    { 1000.0, 1000.0 },
    "MaxScreenDepth > 0",
    "Smos == NULL",
    "Smos->ControlLookup",
    1000.0,
    "Ctl",
    "ControlType >= 0",
    "(Scope == SM_THIS_SCREEN) || (Scope == SM_ALL_SCREENS)",
    "Callback",
    "Slot != -1",
    "CtrlType >= 0",
    "Smos->ScreenStackTop+1 != Smos->MaxScreens",
    "SM_GetCurScreen() != ScreenID",
    "Smos->ScreenStackTop>=0",
    "This",
    { 1.0f, 1.0f },
    0,
    1000.0,
    "Threshold >= 0",
    "Threshold <= MAX_MOVEMENT_RANGE",
    "Smos->JoyThreshold >= 0",
    "Smos->JoyThreshold <= MAX_MOVEMENT_RANGE",
    "HowFarBack >= 0",
    "HowFarBack < Smos->MaxScreens",
    { -1.0f, -1.0f },
    "Stream",
    "Data",
    "Size>0",
    "Stream->WritePtr <= Stream->Size",
    "Stream->Data != NULL",
};

const struct {
    f32 rates[35];
    char symbol[8];
    char path[48];
    char manager[8];
    char upperBound[40];
    char lowerBound[28];
    char stack[16];
    char renderStart[24];
    char renderEnd[44];
    char currentScreen[48];
    char screenId[60];
    char accept[12];
    char cancel[12];
    char start[12];
    char backup[12];
    char up[8];
    char down[8];
    char left[8];
    char right[12];
    char buttonDown[16];
    char buttonDebounce[20];
    char buttonUp[16];
    char keyDown[12];
    char keyDebounce[16];
    char keyUp[12];
    char mouseMove[16];
    char gotFocus[16];
    char lostFocus[16];
    char systemMessage[16];
    char save[16];
    char restore[16];
    char destroy[12];
    char init[16];
    char kill[16];
    char create[12];
    char update[20];
    char sync[8];
    char decimal[4];
    char id[8];
    char emptyScreen[56];
    char screen[8];
    char failure[8];
    char sanity[32];
    u32 padding;
} g_earlyEventNames = {
    {
        0.0666666701f, 30.0f, 0.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 1.0f, 1.0f, 30.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 30.0f, 0.0f, 1.0f, 0.0f,
        30.0f, 0.0f, 30.0f, 0.0f, 30.0f,
        0.0f, 30.0f, 0.0f, 30.0f, 0.0f,
    },
    "CKUP_PLA", "C:/Projects/DM/n64/Source/Ui/Smos/SM_SMngr.cpp",
    "Smos",
    "Smos->ScreenStackTop < Smos->MaxScreens",
    "Smos->ScreenStackTop >= 0",
    "Smos->pStack",
    "Smos->RenderStart >= 0",
    "Smos->RenderStart <= Smos->ScreenStackTop",
    "Smos->pStack[ Smos->ScreenStackTop ].CurScreen",
    "Smos->pStack[i].CurScreen->ID == Smos->pStack[i].ScreenID",
    "SM_ACCEPT",
    "SM_CANCEL",
    "SM_START",
    "SM_BACKUP",
    "SM_UP",
    "SM_DOWN",
    "SM_LEFT",
    "SM_RIGHT",
    "SM_BUTTON_DOWN",
    "SM_BUTTON_DEBOUNCE",
    "SM_BUTTON_UP",
    "SM_KEY_DOWN",
    "SM_KEY_DEBOUNCE",
    "SM_KEY_UP",
    "SM_MOUSE_MOVE",
    "SM_GOT_FOCUS",
    "SM_LOST_FOCUS",
    "SM_SYSMESSAGE",
    "SM_SAVE_DATA",
    "SM_RESTORE_DATA",
    "SM_DESTROY",
    "SM_INIT_SYSTEM",
    "SM_KILL_SYSTEM",
    "SM_CREATE",
    "SM_INITIAL_UPDATE",
    "SM_SYNC",
    "%ld",
    "ID >= 0",
    "Smos->pStack[Smos->ScreenStackTop].CurScreen == NULL",
    "Screen",
    "FALSE",
    "SanityCheck() == ERR_SUCCESS",
    0,
};

const struct {
    char failure[8];
    char event[8];
    char minimum[12];
    char maximum[24];
    char idMinimum[8];
    char idMaximum[28];
} g_earlyLocatorChecks = {
    "FALSE",
    "Event",
    "Num >= 0",
    "Num <= MAX_JOYSTICKS",
    "ID >= 0",
    "ID <= MAX_JOYSTICK_LOCATORS",
};

const struct {
    char path[48];
    char data[12];
    char deviceMin[16];
    char deviceMax[28];
    char buttonRange[52];
    char validData[20];
    char buttonLimit[52];
    char eventMin[24];
    char eventMax[36];
    char buttonMin[12];
    char buttonMax[32];
    u32 padding;
} g_earlyTranslationChecks = {
    "C:/Projects/DM/n64/Source/Ui/Smos/SM_Xlate.cpp",
    "TransData",
    "DeviceNum >= 0",
    "DeviceNum < MAX_JOYSTICKS",
    "(Button <= MAX_JOYSTICK_BUTTONS) && (Button >= 0)",
    "TransData != NULL",
    "(Button <= MAX_JOYSTICK_BUTTONS ) && (Button >= 0)",
    "Event->DeviceNum >= 0",
    "Event->DeviceNum <= MAX_JOYSTICKS",
    "ButID >= 0",
    "ButID <= MAX_JOYSTICK_BUTTONS",
    0,
};
#if defined(VERSION_EU)
const char g_earlyStreamCheck[16] = "BytesToAdd>0\0EHO";
#else
const char g_earlyStreamCheck[4] = "Byte";
#endif

/* Default element actions for events 1 through 16. */
extern const u32 g_earlyScreenAccept[];
extern const u32 g_earlyScreenCancel[];
extern const u32 g_earlyScreenDefault[];
extern const u32 g_earlyMoveFocus[];
extern const u32 g_earlyGainFocus[];
extern const u32 g_earlyLoseFocus[];

const u32 *const g_earlyScreenDispatch[16] = {
    g_earlyScreenAccept,
    g_earlyScreenCancel,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyMoveFocus,
    g_earlyMoveFocus,
    g_earlyMoveFocus,
    g_earlyMoveFocus,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyScreenDefault,
    g_earlyGainFocus,
    g_earlyLoseFocus,
};

/* DispatchControllerButtonEvent indexes controls 4 through 12. */
extern const u32 g_earlyButtonUp[];
extern const u32 g_earlyButtonDown[];
extern const u32 g_earlyButtonLeft[];
extern const u32 g_earlyButtonRight[];
extern const u32 g_earlyButtonDefault[];
extern const u32 g_earlyButtonAccept[];
extern const u32 g_earlyButtonCancel[];

const u32 *const g_earlyButtonDispatch[9] = {
    g_earlyButtonUp,
    g_earlyButtonDown,
    g_earlyButtonLeft,
    g_earlyButtonRight,
    g_earlyButtonDefault,
    g_earlyButtonDefault,
    g_earlyButtonDefault,
    g_earlyButtonAccept,
    g_earlyButtonCancel,
};
#endif
