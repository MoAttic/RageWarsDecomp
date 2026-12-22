#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* X files diagnostics and decimal conversion parameters. */

const struct {
    f32 scales[7];
    char tag[4];
    char path[48];
    char destination[8];
    char source[8];
    char signedCount[32];
    char mainString[8];
    char substring[8];
    char string[4];
    char dst[4];
    char src[4];
    char front[8];
    char back[8];
    char positiveCount[28];
    char firstSource[8];
    char secondSource[8];
    char nonnegativeCount[12];
    char startInMemory[44];
    char maxBytes[20];
    char endInMemory[52];
    char disjoint[128];
    char text[4];
    u32 padding;
    f64 conversion[16];
    char buffer[8];
    char readBuffer[8];
    char count[12];
    char itemSize[16];
    char firstItem[12];
    char desiredItem[12];
    char compare[8];
} __attribute__((packed)) g_earlyStringChecks = {
    {
        1.0f, 1.0f, 9.99999975e-05f, 1.0f, 1.0f,
        1.0f, 1.0f,
    },
    "LDER",
    "C:/Projects/DM/n64/Source/Ui/X_files/x_plus.cpp",
    "dest",
    "source",
    "(count < 1024) && (count>=0)",
    "MainStr",
    "SubStr",
    "str",
    "dst",
    "src",
    "front",
    "back",
    "(count>0) && (count<1024)",
    "src0",
    "src1",
    "count >= 0",
    "(((u32)dest) & 0x00FFFFFF) < 8*1024*1024",
    "count < 2*1024*1024",
    "(((u32)dest) & 0x00FFFFFF)+count-1 < 8*1024*1024",
    "((dest < src) && ((&((byte*)dest)[count]) <= ((byte*)src) )) || ((dest > src) && ( ((byte*)dest) >= (&((byte*)src)[count])))",
    "Str",
    0,
    {
        1.0, 1.0, -1.0, 10.0, 10.0,
        10.0, 1.0, -1.0, 10.0, 30.0,
        1.0, 0.0, 10.0, 1.0, 10.0,
        0.0,
    },
    "buf1",
    "buf2",
    "count > 0",
    "ItemSize > 0",
    "FirstItem",
    "DesiredItem",
    "Compare",
};

const struct {
    char path[52];
    char buffer[24];
    char noWrite[16];
    char noAppend[16];
    char read[16];
    char closed[28];
    char readLimit[48];
    char open[28];
    char failure[8];
    char seekLimit[48];
    char offset[32];
    char length[40];
    char mode[16];
    char safety[32];
    char capacity[28];
    char initialized[12];
    char printAt[8];
} g_earlyFileChecks = {
    "C:/Projects/DM/n64/Source/Ui/X_files/x_stdio.cpp",
    "SmosIO.m_pFileBuffer",
    "Write == FALSE",
    "Append == FALSE",
    "Read == TRUE",
    "SmosIO.m_bFileOpen == FALSE",
    "SmosIO.m_nFilePos + Bytes <= SmosIO.m_nFileLen",
    "SmosIO.m_bFileOpen == TRUE",
    "FALSE",
    "SmosIO.m_nFilePos + Offset <= SmosIO.m_nFileLen",
    "SmosIO.m_nFilePos + Offset >= 0",
    "SmosIO.m_nFilePos <= SmosIO.m_nFileLen",
    "Read || Write",
    "Safety == MAGIC_SAFETY_NUMBER",
    "StrLen <= STATIC_BUF_SIZE",
    "Initialized",
    "PrintAt",
};
#if defined(VERSION_EU)
const u8 g_earlyFileRecordFlags[4] = { 0, 0x94, 0x10, 0 };
const u8 g_earlyFileRecordTag[4] = { 13, 0, 'B', 'J' };
#endif
#endif
