#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier engine messages. The screen capture path crosses two asset boundaries. */

const struct {
    char sourcePath[56];
    char pending[40];
    char currentRSP[16];
    char graphicsTask[28];
    char unreachable[8];
    char queueFull[16];
    char markers[4][4];
    char currentRDP[16];
    char rdpGraphics[44];
    char marker[4];
    char messageQueue[8];
    char taskType[44];
    char noRSP[20];
    char outputBuffer[24];
    char result[8];
    char currentGraphics[24];
} g_schedulerChecks = {
    "(AI_OBJECT_PC:/Projects/DM/n64/Source/Engine/sched.cpp",
    "(n_pending == 0) || (n_pending == 1)",
    "sc->curRSPTask",
    "t->list.t.type == M_GFXTASK",
    "FALSE",
    "-- MQ FULL --",
    { "It$", "It$", "It$", "It$" },
    "sc->curRDPTask",
    "sc->curRDPTask->list.t.type == M_GFXTASK",
    "It$",
    "t->msgQ",
    "(type == M_AUDTASK) || (type == M_GFXTASK)",
    "sc->curRSPTask == 0",
    "dp->list.t.output_buff",
    "rv == 0",
    "sc->curRDPTask == gfx",
};

const struct {
    char sourcePath[56];
    char blockLowerBound[12];
    char blockUpperBound[40];
    char length[8];
    char data[8];
    char size[8];
    char destination[8];
    char distinctTarget[24];
} g_setChecks = {
    "_AMMO_SPEARSC:/Projects/DM/n64/Source/Engine/SetN64.cpp",
    "nBlock >= 0",
    "nBlock < CISet__GetBlockCount(pISet)",
    "pLength",
    "ppData",
    "pSize",
    "pDest",
    "pDest != (void *)pThis",
};

const struct {
    f32 initialScales[5];
    char sourcePath[48];
    char displayLists[36];
    f32 displayScales[20];
    char player[8];
    f32 playerScales[9];
    char unreachable[8];
    char versionFormat[8];
    char date[12];
    char time[12];
    f32 bufferSize;
    char schedulerStack[32];
    char idleStack[36];
    char mainStack[36];
    char bootStack[28];
    char audioStack[28];
    char graphicsBuffer[32];
    f32 frameScales[29];
    char displayCapacity[52];
    char lineCapacity[52];
    char displayMarker[4];
    char lineMarker[4];
    f32 timeoutScales[10];
    char timeoutMode[20];
    f32 timeout;
    char buffer[12];
    char screenDirectory[8];
} g_engineDisplayChecks = {
    { 1.0f, 30.0f, 4.0f, 4.0f, 0.5f },
    "C:/Projects/DM/n64/Source/Engine/tengine.cpp",
    "nDisplayLists == MAX_DISPLAY_LISTS",
    {
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 30.0f, 675.0f, 1.0f, 1.0f,
        16.0f, 16.0f, 256.0f, 255.0f, 255.0f,
        0.800000012f, 284.0f, 222.0f, 10.0f, 222.0f,
    },
    "pPlayer",
    {
        1.0f, 0.5f, 10.0f, 222.0f, 10.0f,
        222.0f, 67.5f, 15.0f, 1.0f,
    },
    "FALSE",
    "%s %s",
    "Oct  8 1999",
    "09:42:03",
    1024.0f,
    "!((DWORD)schedule_stack & 0xf)",
    "!((DWORD)idle_thread_stack & 0xf)",
    "!((DWORD)main_thread_stack & 0xf)",
    "!((DWORD)boot_stack & 0xf)",
    "!((DWORD)audio_stack & 0xf)",
    "!((DWORD)gfx_yield_buf & 0xf)",
    {
        50.0f, 60.0f, 255.0f, 0.5f, 4.0f,
        4.0f, 0.5f, 0.5f, 0.100000001f, 0.100000001f,
        1.0f, -4.0f, 0.5f, 0.5f, 1.0f,
        1.0f, 1.0f, 255.0f, 1.0f, 4.0f,
        4.0f, 284.0f, 222.0f, 0.800000012f, 0.5f,
        0.850000024f, 0.5f, 1.0f, 1.0f,
    },
    "(pDList - pFrameData->m_pDisplayList) < GLIST_LEN",
    "(pDList - pFrameData->m_pLineList) < LINELIST_LEN",
    "It$",
    "It$",
    {
        15.0f, 15.0f, 15.0f, 1.0f, 60.0f,
        60.0f, 1.0f, 60.0f, 60.0f, 1.0f,
    },
    "TimeOutMode != -1",
    15.0f,
    "tmpbuffer",
    "C:\\TEMP\\",
};

/* The intervening section contains SCRE. */
const struct {
    char screenFileEnd[11];
    char symbolFragment[13];
    char texture[16];
    char frameWithName[24];
    char frame[20];
    char active[20];
    char inactive[20];
} g_textureSendMessages = {
    "EN%02d.RGB",
    "_OBJECT_PICKU",
    "Artsend Texture",
    "tex %d frm %d of %d, %s",
    "tex %d frm %d of %d",
    "Artsend Activated",
    "Artsend Deactivated",
};

const struct {
    char sourcePath[56];
    char self[8];
    char texture[8];
    char info[8];
    char bitmap[44];
    char palette[24];
    char area[76];
    char width[28];
    char height[28];
    char unreachable[8];
} g_textureLoadChecks = {
    "LETS_BOXC:/Projects/DM/n64/Source/Engine/textload.cpp",
    "pThis",
    "texture",
    "pInfo",
    "nBitmap < CISet__GetBlockCount(pisBitmaps)",
    "nPalette < nPalettes",
    "((1 << pFormat->m_WidthShift) * (1 << pFormat->m_HeightShift)) <= (64*64)",
    "pFormat->m_WidthShift <= 8",
    "pFormat->m_HeightShift <= 8",
    "FALSE",
};

const struct {
    char sourcePath[52];
    char fileHandle[12];
} g_virtualHandlerChecks = {
    "C:/Projects/DM/n64/Source/Engine/Virtual/vhandler.c",
    "fp != -1",
};
#endif
