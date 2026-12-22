#include "types.h"

#if defined(VERSION_EU)
/* Controller state and locking diagnostics from the earlier European build. */

const struct {
    char sourcePath[60];
    char state[12];
    char player[8];
    char options[12];
} g_controllerPadChecks = {
    "ECT_DEVICE_AC:/Projects/DM/n64/Source/Engine/contpad.cpp",
    "pContState",
    "pPlayer",
    "pOptions",
};

const struct {
    f32 inputScales[33];
    char sourcePath[60];
    char differentThread[44];
    char unlocked[24];
    char currentThread[44];
    char status[12];
    char queueEmpty[24];
    f32 weights[4];
    char controllerCount[36];
    f32 axisLimits[14];
    char controllerIndex[52];
} g_controllerLockChecks = {
    {
        4.65661287e-10f, 0.99000001f, 1.0f, 128.0f, 1.0f,
        0.75f, 1.0f, 0.100000001f, 1.0f, -1.0f,
        80.0f, 1.0f, -1.0f, 80.0f, 80.0f,
        1.0f, 1.0f, -1.0f, -1.0f, 80.0f,
        1.0f, -1.0f, 80.0f, 0.75f, 1.0f,
        1.0f, 0.75f, 0.75f, -1.0f, -1.0f,
        0.75f, 0.100000001f, 0.100000001f,
    },
    "ECT_DEVICE_AC:/Projects/DM/n64/Source/Engine/control.cpp",
    "ThreadHoldingLock != osGetThreadId(NULL)",
    "ThreadHoldingLock == -1",
    "ThreadHoldingLock == osGetThreadId(NULL)",
    "Status==0",
    "MQ_IS_EMPTY(&ContLockQ)",
    { 0.25f, 0.25f, 0.25f, 0.25f },
    "((DWORD) nNumber) < MAXCONTROLLERS",
    {
        -128.0f, -127.0f, -128.0f, -127.0f, -80.0f,
        -80.0f, 80.0f, 80.0f, -80.0f, -80.0f,
        80.0f, 80.0f, 1.0f, 1.0f,
    },
    "nController >= 0 && nController < MAXCONTROLLERS",
};
const char g_rumbleSymbolFragment[4] = "UNCH";
#elif defined(VERSION_EU_X)
const f32 g_rumbleScale = 4.0f;
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const struct {
    f32 rate;
    f32 zero;
    u8 record[8];
    f32 units[5];
    char sourcePath[44];
} g_rumbleLiterals = {
    30.0f, 0.0f,
    { 0x38, 0, 1, 0, 0x0B, 0, 0, 0 },
    { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    "C:/Projects/DM/n64/Source/Engine/rumble.cpp",
};

/* The scene construction messages follow the rumble path. */
const struct {
    char objectIndex[44];
    char simpleModelIndex[40];
    char simpleModel[36];
} g_sceneConstructionMessages = {
    "I_OBJECTCScene__ConstructMap: object index",
    "CScene__ConstructMap: simp models index",
    "CScene__ConstructMap: simple model",
};
#endif
