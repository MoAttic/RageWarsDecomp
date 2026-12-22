/* Assertions in the earlier images sometimes share their last word with
 * the next label. Keep those characters after the terminator. */

#if defined(VERSION_EU)
char g_controlPthisText[8] = "pThis\0(A";

struct { float values[3]; char suffix[4]; } g_geometryThreeFloats = { { 1.0f, 0.4f, 0.4f }, "s" };

unsigned short g_geometryRecordBytes[4] = { 0x0094, 0x0f00, 0x0a00, 0x0400 };

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
float g_gregionFloats[52] = {
    -3.1415927f, 6.2831855f, 3.1415927f, 6.2831855f,
    -1023.0f, 1023.0f, 1023.0f, 3.1415927f,
    3.1415927f, 1.5f, 1.5f, 1.0f,
    -3.1415927f, 6.2831855f, 3.1415927f, 6.2831855f,
    9999.0f, 1.0f, 1.0f, 1.0f,
    1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f,
    1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f,
    1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f,
    1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f, 1e10f
};

struct { float unit, half; char label[8]; } g_lightingFloats = { 1.0f, 0.5f, "FALSE\0CE" };

#endif

#if defined(VERSION_EU)
struct { char tag[4]; unsigned short fields[4]; } g_lightingRecordBytes = {
    "equl", { 0x0700, 0x0094, 0x1000, 0x0b00 }
};

char g_stringSpace2[4] = ")\n";

char g_stringSpace3[4] = " ";

float g_rumbleFloats = 4.0f;

char g_rumblePthisText[8] = "pThis\0\067A";

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
float g_textloadFloats[5] = { 1.0f, 1.0f, 1.0f, 1.0f, 0.0f };

#endif

#if defined(VERSION_EU)
char g_pathfindTextNnodecolsortsMaxNodeColSortsS[36] = "nNodeColSorts < MAX_NODE_COL_SORTS\0S";

char g_planeTextAnimObjectInfoCt[20] = "anim object info\0CT_";

char g_listTextPthisPfreeheadPblockU[28] = "pThis->pFreeHead != pBlock\0U";

char g_audiomgrTextPthisThreadidOsgetthreadidNullR[40] = "pThis->ThreadId == osGetThreadId(NULL)\0R";

#endif

#if defined(VERSION_EU_X)
char g_earlyGetBlockPrefix[4] = "GetB";

char g_earlyFreeHeadLabel[8] = "FreeHead";
#endif
