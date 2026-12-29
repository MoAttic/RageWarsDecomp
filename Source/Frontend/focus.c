#include "Engine/defs.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/playerprofiles.h"
#include "Common/runtime_declarations.h"
#include "Ui/XFiles/x_stdio.h"
#include "Frontend/focus.h"
#include "Achieve/match.h"
#include "Frontend/model.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"

/* unit FOCUS.CPP */
/**
 * Views the profile statistics screen block with its statistics fields.
 * @behavior Returns the global screen pointer retyped; no side effects. Callers MAY use the result only while the screen is allocated.
 * @return the block, or null when the screen is not allocated.
 */
static __inline__ ProfileStatisticsScreen *Focus_GetStatisticsScreen(void) {
    void *block = g_profileStatisticsScreen;
    return block;
}

/**
 * Gives the preview model record of the profile statistics screen.
 * @behavior Computes the address of the block's `record` member; no side effects.
 * @return the record address. The screen MUST be allocated.
 */
static __inline__ void *Focus_GetStatisticsRecord(void) { return &g_profileStatisticsScreen->record; }

#if defined(VERSION_DE)
enum { PROFILE_RESOURCE_498 = 494, PROFILE_RESOURCE_499 = 495, PROFILE_RESOURCE_500 = 496, PROFILE_RESOURCE_502 = 498, PROFILE_RESOURCE_505 = 501, PROFILE_RESOURCE_506 = 502, PROFILE_RESOURCE_509 = 505 };
#elif defined(VERSION_EU_X)
enum { PROFILE_RESOURCE_498 = 502, PROFILE_RESOURCE_499 = 503, PROFILE_RESOURCE_500 = 504, PROFILE_RESOURCE_502 = 507, PROFILE_RESOURCE_505 = 509, PROFILE_RESOURCE_506 = 511, PROFILE_RESOURCE_509 = 513 };
#else
enum { PROFILE_RESOURCE_498 = 498, PROFILE_RESOURCE_499 = 499, PROFILE_RESOURCE_500 = 500, PROFILE_RESOURCE_502 = 502, PROFILE_RESOURCE_505 = 505, PROFILE_RESOURCE_506 = 506, PROFILE_RESOURCE_509 = 509 };
#endif

#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
#elif defined(VERSION_EU) || defined(VERSION_EU_X)
#include "Achieve/achieve.h"
#include "types.h"
#include "Achieve/modelpreviewscreen.h"
#endif

/**
 * Shows the preview model of the focused achievement entry when the profile has unlocked it.
 * @behavior Clears the preview model when nothing is focused or the entry is locked. For an unlocked entry sets its model and render value and, if the resource cache is idle, sets it active. A focus outside the 50 entries changes nothing.
 * @note Entries 0-35 use model 3700 with the entry index as render value; entries 36-49 use models 3701-3714 with 0.
 */
void Focus_UpdateFocusCaption(void) {
    s32 index;
    s32 count;
    s32 text;
    if (Focus_GetStatisticsScreen()->focus == 0) {
        Model_SetPreviewModel(Focus_GetStatisticsRecord(), 0);
        return;
    }
    for (index = 0; index < 50; index++) {
        if (g_focusUnlockEntries[index].id == Focus_GetStatisticsScreen()->focus->resource) {
            if (Defs_TestBit(&g_profileUnlockFlagBase[Focus_GetStatisticsScreen()->index], index) == 1) {
                text = 0;
                count = 0;
                switch (index) {
                case 36: text = 3701; break;
                case 37: text = 3702; break;
                case 38: text = 3703; break;
                case 39: text = 3704; break;
                case 40: text = 3705; break;
                case 41: text = 3706; break;
                case 42: text = 3707; break;
                case 43: text = 3708; break;
                case 44: text = 3709; break;
                case 45: text = 3710; break;
                case 46: text = 3711; break;
                case 47: text = 3712; break;
                case 48: text = 3713; break;
                case 49: text = 3714; break;
                default: text = 3700; count = index; break;
                }
                Model_SetPreviewModel(Focus_GetStatisticsRecord(), text);
                Model_SetPreviewRenderFlags(Focus_GetStatisticsRecord(), count);
                if (Cache_GetResourceActivityState() == 0) Cache_SetResourceActivityState(1);
            } else {
                Model_SetPreviewModel(Focus_GetStatisticsRecord(), 0);
            }
            return;
        }
    }
}

/**
 * Fills the statistics screen with the selected profile's record.
 * @behavior Makes visible and sets the text of the name, rank title, kills, wins, deaths, earned achievement count and profile `count` widgets, formatting numbers into the screen block's buffers.
 * @note Widget resource ids differ on DE and EU-X.
 */
void Focus_RefreshProfileStatistics(void) {
    SlotSelectionWidget *item;
    s32 score;

    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_499);
    Widget_SetWidgetFlag08(item, 1);
    ((MenuWidget *) item)->text = g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].name;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_498);
    Widget_SetWidgetFlag08(item, 1);
    ((MenuWidget *) item)->text = Match_UpdateRankText(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index);
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_509);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->kills, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.kills);
    ((MenuWidget *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->kills;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_500);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->wins, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.wins);
    ((MenuWidget *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->wins;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_502);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->deaths, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.deaths);
    ((MenuWidget *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->deaths;
    score = Achieve_CountEarnedAchievements(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index);
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_505);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->score, g_profileStatisticsNumberFormat, score);
    ((MenuWidget *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->score;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_506);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->count, g_profileStatisticsNumberFormat, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].count);
    ((MenuWidget *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->count;
}

/**
 * Labels the focused achievement entry, hiding the text of locked ones.
 * @behavior Sets the label to the entry's text when its unlock bit is set, otherwise to the default text; with nothing focused, sets the default text. A focus outside the 50 entries changes nothing.
 * @note EU and EU-X use the text of the current language.
 */
void Focus_RefreshUnlockedFocusLabel(void) {
    s32 i;
    if (((ProfileStatisticsScreen *) g_profileStatisticsScreen)->focus == 0) {
        ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->label->text = g_focusUnlockLabelText + 4;
        return;
    }
    for (i = 0; i < 50; i++) {
        if (g_focusUnlockEntries[i].id == ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->focus->resource) {
            if (Defs_TestBit(&g_profileUnlockFlagBase[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index], i) == 1) {
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
                ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->label->text = g_focusUnlockEntries[i].text[0];
#elif defined(VERSION_EU) || defined(VERSION_EU_X)
                ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->label->text = g_focusUnlockEntries[i].text[g_frontendScreenStatus.settings.language];
#endif
            } else {
                ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->label->text = g_focusUnlockLabelText + 4;
            }
            return;
        }
    }
}

/**
 * Shows only the achievement entries the active slot has unlocked.
 * @behavior For all 50 entries, makes an unlocked entry's widget visible with the given alpha and hides a locked one.
 * @param style alpha, 0 to 255, for the visible widgets.
 * @hazard The active slot MUST NOT be -1, and every entry's widget MUST exist under the screen root.
 */
void Focus_ShowUnlockedEntries(s32 style) {
    MenuWidget *node;
    s32 i;
    for (i = 0; i < 50; i++) {
        node = Node_FindWidgetByResourceId(g_profileStatisticsScreen->root, (u16)g_focusUnlockEntries[i].id);
        if (Defs_TestBit(&g_profileUnlockFlagBase[g_profileStatisticsScreen->activeSlot], i) == 1) {
            Widget_SetWidgetFlag08(node, 1);
            node->alpha = style;
        } else {
            Widget_SetWidgetFlag08(node, 0);
        }
    }
}

/**
 * Advances a profile slot cursor to the next slot that holds a profile.
 * @behavior Increments the cursor, wrapping 4 to 0, until its profile slot index is not negative.
 * @param cursor slot, -1 to 3, updated in place; MUST NOT be null.
 * @note The cursor becomes -1 on the sixth step when none of the five before it found a profile.
 */
void Focus_AdvanceActiveSlot(int *cursor) {
    int steps;

    steps = 0;
    do {
        (*cursor)++;
        if (*cursor >= 4) {
            *cursor = 0;
        }
        steps++;
        if (steps >= 6) {
            *cursor = -1;
            return;
        }
    } while (g_profileSlotIndices[*cursor][0] < 0);
}

/**
 * Releases the profile statistics screen.
 * @behavior Frees the screen block and nulls the global pointer to it.
 * @return always 0.
 */
s32 Focus_FreeMenuBlock(void) {
    Cache_FreeMemory(g_profileStatisticsScreen);
    g_profileStatisticsScreen = 0;
    return 0;
}

/* unit INTEGER_FORMAT_STRINGS.CPP */
const char g_longAndIntFormats[7] =
    "%ld\000%d\000";
