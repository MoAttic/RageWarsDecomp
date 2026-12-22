#include "Data/rest_source_records.h"
#include "Menu/Build/earlier_menu.h"

/* Surviving portions of symbol names and records from the earlier image.
 * The two isolated words after return delay slots have no known consumer. */

#if defined(VERSION_EU)
struct { char tag[8]; unsigned short fields[2]; } g_earlierSymbolEnd = {
    "\004.eos", { 0x0094, 0x0f00 }
};

char g_earlierFirstEquTail[4] = "qu\004.";

unsigned short g_earlierSymbolPair[2] = { 0x0811, 0 };

char g_earlierSecondEquTail[4] = "qu\004.";

ResourceModelColorMasksLayout g_earlierModelMasks = {
    0xA0000000, 0xA0000000, { 0x00FF0000, 0x00FF0000 }
};

char g_earlierAiPrefix[4] = "\030AI_";

char g_earlierAlertEqu[12] = "LERT4equ";

char g_earlierAnimationPrefix[12] = "AI_ANIM_";

char g_earlierAnimationEqu[4] = "equ\004";

char g_earlierUnallocated[16] = "<unallocated>";

unsigned short g_earlierAllocationTag[2] = { 0x0096, 0x6600 };

unsigned char g_earlierColorTriples[4][3] = {
    { 127, 127, 0 }, { 0, 0, 127 }, { 41, 41, 41 }, { 0, 0, 0 }
};

unsigned short g_earlierAirFields[4] = { 0x0100, 0x0094, 0x1000, 0x0b00 };

char g_earlierVersionTail[8] = "VER5\004";

char g_earlierThirdEquTail[4] = "qu\004.";

struct { char tag[4]; unsigned short fields[2]; } g_earlierEquA = { "equA", { 0x0100, 0x0094 } };

/* Each entry selects a pair of five float rows. The repeated radius
 * of five describes the opposing points and the five sided pattern. */
typedef float EarlierPatternPair[2][5];
extern EarlierPatternPair g_earlierPatterns[];
EarlierPatternPair *g_earlierPatternPairs[6] = {
    &g_earlierPatterns[0], &g_earlierPatterns[1], &g_earlierPatterns[2],
    &g_earlierPatterns[5], &g_earlierPatterns[8], &g_earlierPatterns[9]
};

struct { char tag[4]; unsigned short fields[2]; } g_earlierPatternEqu = { "equ\374", { 0x0300, 0x0094 } };

typedef unsigned int ObjectTailEntry[4];
extern ObjectTailEntry g_objectTailEntries[];
struct { char suffix[8]; ObjectTailEntry *entry; } g_earlierAirTail = {
    "R_TO_AIR", &g_objectTailEntries[18]
};

char g_earlierSlowSuffix[8] = "_SLOW2\004";

/* This copy of the option records uses an older label pool. */
extern EarlierMenuLabel g_earlierPriorOptionName;
EarlierMenuLabel *g_earlierOptionName = &g_earlierPriorOptionName;

unsigned int g_earlierCodeEntryFlags = 0x00010201;

unsigned int g_earlierGameOverFlags = 0x00010041;

extern char addrLow_Setup_SetupNameSpinner_Objectdata[];
char *g_earlierNameSpinner = addrLow_Setup_SetupNameSpinner_Objectdata;

unsigned int g_earlierFirstFunctionGap = 0x000485D8;

unsigned int g_earlierSecondFunctionGap = 0x00220002;
#endif
