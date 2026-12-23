#include "Engine/defs.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/playerprofiles.h"
#include "Common/runtime_declarations.h"
#include "Ui/XFiles/x_stdio.h"

/* unit FOCUS.CPP */
/**
 * Views the shared profile statistics screen block as a focus label screen.
 * @return the screen block pointer retyped for the focus label fields.
 */
static __inline__ MenuFrontendRefreshUnlockedFocusLabel *Focus_GetStatisticsScreen(void) {
    void *block = g_profileStatisticsScreen;
    return block;
}

/**
 * Gives the record area inside the profile statistics screen block.
 * @return address of the screen's record member.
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
#include "Achieve/match_updateranktext.h"
#include "Achieve/modelpreviewscreen.h"
#endif

/**
 * Sets the preview model caption for the focused node when the current player has unlocked its entry, otherwise clears it.
 * @behavior Shows the caption of the focused entry when the current player has unlocked it. A locked entry shows no caption.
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
            if (Defs_TestBit(&g_profileUnlockFlagBase[Focus_GetStatisticsScreen()->player], index) == 1) {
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
 * Fills the player record screen for the selected profile with its name, rank text, kill, win, death, achievement and count values and makes each item visible.
 * @behavior Shows the selected profile's name, rank and match statistics on the player record screen.
 */
void Focus_RefreshProfileStatistics(void) {
    SlotSelectionWidget *item;
    s32 score;

    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_499);
    Widget_SetWidgetFlag08(item, 1);
    ((Label *) item)->text = g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].name;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_498);
    Widget_SetWidgetFlag08(item, 1);
    ((Label *) item)->text = Match_UpdateRankText(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index);
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_509);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->kills, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.kills);
    ((Label *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->kills;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_500);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->wins, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.wins);
    ((Label *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->wins;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_502);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->deaths, g_longAndIntFormats, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].statistics.deaths);
    ((Label *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->deaths;
    score = Achieve_CountEarnedAchievements(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index);
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_505);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->score, g_profileStatisticsNumberFormat, score);
    ((Label *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->score;
    item = Node_FindWidgetByResourceId(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->handle, PROFILE_RESOURCE_506);
    Widget_SetWidgetFlag08(item, 1);
    XStdio_FormatBuffer(((ProfileStatisticsScreen *) g_profileStatisticsScreen)->count, g_profileStatisticsNumberFormat, g_localPlayerProfiles[((ProfileStatisticsScreen *) g_profileStatisticsScreen)->index].count);
    ((Label *) item)->text = ((ProfileStatisticsScreen *) g_profileStatisticsScreen)->count;
}

/**
 * Sets the focus label text to the focused entry's text when its unlock bit is set, otherwise to the default text; European builds pick the entry text by current language.
 * @behavior Labels the focused entry with its own text once unlocked, and with the default text while it is locked.
 */
void Focus_RefreshUnlockedFocusLabel(void) {
    s32 i;
    if (((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->focus == 0) {
        ((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->label->text = g_focusUnlockLabelText + 4;
        return;
    }
    for (i = 0; i < 50; i++) {
        if (g_focusUnlockEntries[i].id == ((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->focus->resource) {
            if (Defs_TestBit(&g_profileUnlockFlagBase[((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->player], i) == 1) {
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
                ((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->label->text = g_focusUnlockEntries[i].text[0];
#elif defined(VERSION_EU) || defined(VERSION_EU_X)
                ((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->label->text = g_focusUnlockEntries[i].text[g_frontendScreenStatus.settings.language];
#endif
            } else {
                ((MenuFrontendRefreshUnlockedFocusLabel *) g_profileStatisticsScreen)->label->text = g_focusUnlockLabelText + 4;
            }
            return;
        }
    }
}

/**
 * Shows the node of each of the 50 unlock entries the active slot has unlocked, giving it the requested alpha, and hides the rest.
 * @param style alpha value stored on each visible node.
 * @behavior Makes visible only the entries the active slot has unlocked, drawn with the requested alpha. Every other entry is hidden.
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
 * Advances a slot cursor over four entries, wrapping to 0, until it reaches one whose flag byte is not negative, or sets it to -1 after six steps.
 * @param cursor slot cursor that is stepped in place.
 * @behavior Moves the slot cursor forward to the next usable slot, wrapping around. The cursor becomes -1 when no slot qualifies.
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
 * Releases the profile statistics screen block and clears the pointer to it.
 * @return always zero.
 * @behavior Releases the profile statistics screen memory. The screen pointer is cleared so it cannot be used again.
 */
s32 Focus_FreeMenuBlock(void) {
    Cache_FreeMemory(g_profileStatisticsScreen);
    g_profileStatisticsScreen = 0;
    return 0;
}

/* unit INTEGER_FORMAT_STRINGS.CPP */
const char g_longAndIntFormats[7] =
    "%ld\000%d\000";
