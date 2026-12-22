#include "Ui/XFiles/x_stdio.h"

/* Stream and frame heap state occupy the same 160 bytes in each image.
 * The unused bytes after the seed and the stream vary by version. */
int g_xplusRandomState = 1;
#if defined(VERSION_US)
char g_randomStateFill[12] = "ECOILT\0\0\004";
#elif defined(VERSION_US_REV1)
char g_randomStateFill[12] = "re\0\0Energy r";
#elif defined(VERSION_DE)
u32 g_randomStateFill[3] = { 0x12345678, 0, 0 };
#elif defined(VERSION_EU)
f32 g_randomStateFill[3] = { -0.70710677f, 0.0f, 0.70710677f };
#elif defined(VERSION_EU_X)
char g_randomStateFill[12] = "s\0\0\0Bullet r";
#endif

int g_stdioResourceOpenCount = 0;
int g_stdioResourceReadyCookie = 0x12345678;
int g_stdioFormattedLength = 0;
int g_stdioScratchCallback = 0;
int g_stdioArgumentWriteCallback = 0;
ResourceOpenCallback g_stdioOpenCallback = 0;
ResourceCloseCallback g_stdioCloseCallback = 0;
ResourceReadCallback g_stdioReadCallback = 0;
int g_stdioWriteCallback = 0;
ResourceSeekCallback g_stdioSeekCallback = 0;
FuncPtr g_stdioTellCallback = 0;
FuncPtr g_stdioEndCallback = 0;
MemoryStreamBuffer g_stdioResourceStream = { 0, 0, 0, 0, 0 };

#if defined(VERSION_US)
char g_resourceStreamFill[12] = "MPACT_FLESHe";
#elif defined(VERSION_US_REV1)
char g_resourceStreamFill[12] = "unds\0\0\0\0Expl";
#elif defined(VERSION_DE) || defined(VERSION_EU)
char g_resourceStreamFill[12] = { 0 };
#elif defined(VERSION_EU_X)
char g_resourceStreamFill[12] = " pack\0\0\0bull";
#endif

s32 g_frameHeapsAllocated = 0;
s32 g_frameHeapBuffers[2] = { 0, 0 };
/* Current value, minimum and maximum before the first allocation. */
f32 g_frameHeapFreeByteStats[3] = { 0.0f, 100000000.0f, -100000000.0f };
f32 g_frameHeapLowUsageStats[3] = { 0.0f, 100000000.0f, -100000000.0f };
f32 g_frameHeapHighUsageStats[3] = { 0.0f, 100000000.0f, -100000000.0f };

u32 g_numericWidgetClipLeft = 0;
u32 g_numericWidgetClipTop = 0;
u32 g_numericWidgetClipRight = 480;
u32 g_numericWidgetClipBottom = 360;
