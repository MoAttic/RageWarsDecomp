#include "Menu/PlayerPreview/Achieve/achieve.h"

/* The three releases with a separate tick conversion constant retain
 * twelve bytes from other records immediately before it. */
#if defined(VERSION_US)
char g_resultTimePrefix[12] = "RAX_VICTORY_";
#elif defined(VERSION_DE)
char g_resultTimePrefix[12] = "%d\0\0%d%%";
#elif defined(VERSION_US_REV1)
unsigned int g_resultTimePrefix[3] = { 1, 4, 16 };
#endif

#if defined(VERSION_US) || defined(VERSION_DE) || defined(VERSION_US_REV1)
float g_resultTimeToSeconds = 0.06666667f;
#endif

const char g_resultPreviewNumberFormat[] = "%d";
