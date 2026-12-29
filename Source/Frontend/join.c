#include "Common/menulistscreen.h"
#include "Common/player_join_requests.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "XFiles/x_plus.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ui/XFiles/x_plus.h"
#include "Frontend/join.h"
#include "Frontend/node.h"
#include "Frontend/random.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit JOIN_CYCLEJOINREQUESTRANK.CPP */
#if defined(VERSION_DE)
enum { MENU_RESOURCE = 908 };
#elif defined(VERSION_EU_X)
enum { MENU_RESOURCE = 918 };
#else
enum { MENU_RESOURCE = 914 };
#endif

#if !(defined(VERSION_US))

/**
 * Steps the character of the selected join request to the previous one in the reward item table.
 * @behavior On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the previous existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 acts.
 * @return Always zero.
 * @bug The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.
 */
s32 Frontend_SelectPreviousJoinModel(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 variant;
    s32 model;
    s32 id;

    if (event != 1) {
        return 0;
    }
    MarkMenuEventHandled();
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        return 0;
    }
    variant = g_joinRequestEntries[g_courseOptionsScreen->selection].variant;
    model = Join_FindJoinModelIndex(variant, g_joinRequestEntries[g_courseOptionsScreen->selection].id);
    do {
        variant--;
        if (variant < 0) {
            variant = 2;
            model--;
            if (model < 0) {
                model = 16;
            }
        }
        id = g_rewardItemTiers[variant][model].id;
    } while (id == -1);
    g_joinRequestEntries[g_courseOptionsScreen->selection].variant = variant;
    g_joinRequestEntries[g_courseOptionsScreen->selection].id = id;
    XPlus_CopyString(g_joinRequestEntries[g_courseOptionsScreen->selection].name,
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        g_rewardItemTiers[variant][id].text[g_languageIndex]
#else
        *g_rewardItemTiers[variant][id].text
#endif
    );
    g_joinRequestEntries[g_courseOptionsScreen->selection].seatVariant = variant;
    Join_UpdateJoinRequestDisplay(g_courseOptionsScreen->selection);
    SoundElement_PlayFlatSound(3713);
    return 0;
}

/**
 * Steps the character of the selected join request to the next one in the reward item table.
 * @behavior On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the next existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 acts.
 * @return Always zero.
 * @bug The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.
 */
s32 Frontend_SelectNextJoinModel(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 variant;
    s32 model;
    s32 id;

    if (event != 1) {
        return 0;
    }
    MarkMenuEventHandled();
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        return 0;
    }
    variant = g_joinRequestEntries[g_courseOptionsScreen->selection].variant;
    model = Join_FindJoinModelIndex(variant, g_joinRequestEntries[g_courseOptionsScreen->selection].id);
    do {
        variant++;
        if (variant >= 3) {
            variant = 0;
            model++;
            if (model >= 17) {
                model = 0;
            }
        }
        id = g_rewardItemTiers[variant][model].id;
    } while (id == -1);
    g_joinRequestEntries[g_courseOptionsScreen->selection].variant = variant;
    g_joinRequestEntries[g_courseOptionsScreen->selection].id = id;
    XPlus_CopyString(g_joinRequestEntries[g_courseOptionsScreen->selection].name,
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        g_rewardItemTiers[variant][id].text[g_languageIndex]
#else
        *g_rewardItemTiers[variant][id].text
#endif
    );
    g_joinRequestEntries[g_courseOptionsScreen->selection].seatVariant = variant;
    id = g_courseOptionsScreen->selection;
    Join_UpdateJoinRequestDisplay(id);
    SoundElement_PlayFlatSound(3713);
    return 0;
}
#endif

/* unit JOIN_UPDATEJOINREQUESTDISPLAY.CPP */
#if defined(VERSION_EU_X)
enum { DRAW_ICON=913, DRAW_NAME=915, DRAW_VARIANT=914, DRAW_FIRST=916, DRAW_SECOND=917 };
#elif defined(VERSION_DE)
enum { DRAW_ICON=903, DRAW_NAME=905, DRAW_VARIANT=904, DRAW_FIRST=906, DRAW_SECOND=907 };
#else
enum { DRAW_ICON=909, DRAW_NAME=911, DRAW_VARIANT=910, DRAW_FIRST=912, DRAW_SECOND=913 };
#endif
/**
 * Draws one join request row from its entry.
 * @behavior Hides the row when the index is above the used count or the entry id is negative. Otherwise it rewrites the entry name from the reward table and sets the portrait, name, tier text and the two rank images, each at alpha 125.
 * @param index Join request entry and row, 0 to 2.
 * @invariant g_courseOptionsScreen MUST be valid with its three row widgets set.
 * @note A hidden row is not shown again here: the visible path never sets the row visible flag.
 */
void Join_UpdateJoinRequestDisplay(s32 index) {
    void *window;
    struct CourseOptionsScreen *screen;
    MenuWidget *widget;
    s32 model;
    char *name;
    Shared_Game *game;
    void *widgetObject;
    void *variantObject;
    char ***variantSlot;
    screen = g_courseOptionsScreen;
    window = screen->rows[index];
    if (screen->step < index || g_joinRequestEntries[index].id < 0) {
        Widget_SetWidgetFlag08(window, 0);
    } else {
        widgetObject = Node_FindWidgetByResourceId(window, DRAW_ICON);
        widget = widgetObject;
        widget->alpha = 125;
        model = Key_FindKeyIndex(g_joinRequestEntries[index].id);
        widget->value = g_characterPortraitRecords[model].portrait;
        widgetObject = Node_FindWidgetByResourceId(window, DRAW_NAME);
        widget = widgetObject;
        widget->alpha = 125;
        model = Join_FindJoinModelIndex(g_joinRequestEntries[index].variant, g_joinRequestEntries[index].id);
    name = g_joinRequestEntries[index].name;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        game = &g_gameSettings;
        XPlus_CopyString((u8 *)name, g_joinPlayerNamesLocalized[g_joinRequestEntries[index].variant * 17 + model].names[game->language]);
#else
        XPlus_CopyString((u8 *)name,
          (u8 *)*g_rewardItemTiers[g_joinRequestEntries[index].variant][model].text
        );
#endif
        widget->text = name;
        widgetObject = Node_FindWidgetByResourceId(window, DRAW_VARIANT);
        widget = widgetObject;
        widget->alpha = 125;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        widget->text = g_resultsRankTexts[g_joinRequestEntries[index].variant][game->language];
#else
        variantObject = &g_resultsRankTexts[g_joinRequestEntries[index].variant];
        variantSlot = variantObject;
        widget->text = **variantSlot;
#endif
        widgetObject = Node_FindWidgetByResourceId(window, DRAW_FIRST);
        widget = widgetObject;
        widget->alpha = 125;
        widget->value = g_joinRequestDrawPairs[g_joinRequestEntries[index].rank].first;
        widgetObject = Node_FindWidgetByResourceId(window, DRAW_SECOND);
        widget = widgetObject;
        widget->alpha = 125;
        widget->value = g_joinRequestDrawPairs[g_joinRequestEntries[index].rank].second;
    }
}

/**
 * Seats the used join requests as players in free settings slots, from slot 7 downwards.
 * @behavior For each of the three entries with an id, takes the next slot down that is not enabled, marks it computer and enabled and copies the character, difficulty, team, variant and name into its player settings.
 * @bug The free slot search stops at slot 0 without testing it, so when slots 1 to 7 are all enabled an enabled slot 0 is overwritten.
 */
void Join_SeatJoinRequests(void) {
    PlayerSettings *player;
    s32 slot = 7;
    s32 i = 0;
    Shared_Game *g = &g_gameSettings;
    PlayerSettings *settings = g->playerSettings;
    do {
        if (slot <= 0) return;
        if (g_joinRequestEntries[i].id >= 0) {
            while (slot > 0 && g->playerSettings[slot].enabled == 1) {
                slot--;
            }
            if (slot >= 0) {
                player = &settings[slot];
                player->computer = 1;
                player->enabled = 1;
                player->slot = slot;
                player->character = g_joinRequestEntries[i].id;
                player->difficulty = g_joinRequestEntries[i].variant;
                player->team = g_joinRequestEntries[i].rank;
                player->variant = g_joinRequestEntries[i].seatVariant;
                XPlus_CopyString((u8 *)player->name, (u8 *)g_joinRequestEntries[i].name);
                slot--;
            }
        }
        i++;
    } while (i < 3);
}

/* unit JOIN_GETJOINREQUESTRANK.CPP */
/**
 * Totals the points of the used join request entries.
 * @behavior Adds 5, 10 or 20 for tier 0, 1 or 2 of each entry with an id. No state changes.
 * @return The total score.
 * @note An entry with another tier repeats the previous award, or adds zero when there is none.
 */
static inline s32 entryScore(void) {
    s32 score;
    s32 points;
    s32 i;

    score = 0;
    points = 0;
    for (i = 0; i < 3; i++) {
        if (g_joinRequestEntries[i].id >= 0) {
            switch (g_joinRequestEntries[i].variant) {
            case 0:
                points = 5;
                break;
            case 1:
                points = 10;
                break;
            case 2:
                points = 20;
                break;
            }
            score += points;
        }
    }
    return score;
}


/**
 * Counts the used join request entries.
 * @behavior Counts entries with a non negative id. No state changes.
 * @return The number of used entries, 0 to 3.
 */
static inline s32 activeCount(void) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < 3; i++) {
        if (g_joinRequestEntries[i].id >= 0) {
            count++;
        }
    }
    return count;
}

/**
 * Rates the current join request line-up against the score budget table.
 * @behavior Finds the first of five budget rows whose threshold for the used entry count is at least the entry score. No state changes.
 * @return The row index 0 to 4, 4 when no row reaches the score, or zero with no used entry.
 */
s32 Join_GetJoinRequestRank(void) {
    s32 score;
    s32 i;
    s32 count;
    s32 rank;

    score = entryScore();
    count = activeCount();
    rank = 4;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (g_rewardScoreBudgets[i].thresholds[count - 1] >= score) {
            rank = i;
            break;
        }
    }
    return rank;
}

/* unit JOIN_RANDOMIZEJOINREQUESTENTRIES.CPP */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#include "Frontend/join_randomizejoinrequestentries.h"

/**
 * Fills join request entries with random opponents worth up to a score budget.
 * @behavior Does nothing when count is not positive. Otherwise gives each entry 5 points, doubles random entries up to 20 while the budget of the level and count lasts, at most 10001 picks, then sets rank 4 and tier points / 10 and draws one of 17 items of that tier until the id is not -1, copying its localized name. Advances the random generator.
 * @param count Number of entries to fill, 1 to 3; it MUST NOT exceed 3.
 * @param level Row of the score budget table, 0 to 4.
 * @hazard A count above 3 overruns the three element points array and the entry table.
 */
void Join_RandomizeJoinRequestEntries(s32 count, s32 level) {
    Shared_Game *game;
    char *name;
    s32 points[3];
    s32 *p;
    s32 budget;
    s32 i;
    s32 *entry;
    s32 tier;
    s32 value;
    s32 pick;
    s32 last;

    if (count <= 0) {
        return;
    }
    for (i = 2, p = points + i; i >= 0; i--) {
        *p-- = 0;
    }
    last = count - 1;
    if (count <= 0) {
        budget = 0;
    } else {
        budget = g_rewardScoreBudgets[level].thresholds[last];
    }
    for (i = 0; i < count; i++) {
        points[i] = 5;
        budget -= 5;
    }
    i = 0;
    while (budget > 0) {
        entry = &points[Graphu64_NextRandom() % count];
        value = *entry;
        if (value < 20 && budget >= value) {
            *entry = value * 2;
            budget -= value;
        }
        if (++i >= 10001) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        tier = points[i] / 10;
        g_joinRequestEntries[i].rank = 4;
        g_joinRequestEntries[i].variant = tier;
        g_joinRequestEntries[i].seatVariant = tier;
        do {
            pick = Graphu64_NextRandom() % 17;
            g_joinRequestEntries[i].id = g_rewardItemTiers[tier][pick].id;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
            name = g_joinRequestEntries[i].name;
            game = &g_gameSettings;
            XPlus_CopyString(name, g_rewardItemTiers[tier][pick].text[game->language]);
#else
            XPlus_CopyString(g_joinRequestEntries[i].name, *g_rewardItemTiers[tier][pick].text);
#endif
        } while (g_joinRequestEntries[i].id == -1);
    }
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/* Deals out random rewards for count entries at difficulty level: starts every entry at 5 points
   from the level's budget in g_rewardScoreBudgets, then for up to 10001 random picks doubles an entry below
   20 points while the budget covers it; each entry then records mode 4 and its tier (points / 10)
   in g_joinRequestEntries's 0x1C-byte records and draws random tier items from the seventeen per tier in
   g_rewardItemTiers, copying the item's name, until it gets one that exists. */

/**
 * Fills join request entries with random opponents worth up to a score budget.
 * @behavior Does nothing when count is not positive. Otherwise gives each entry 5 points, doubles random entries up to 20 while the budget of the level and count lasts, at most 10001 picks, then sets rank 4 and tier points / 10 and draws one of 17 items of that tier until the id is not -1, copying its name. Advances the random generator.
 * @param count Number of entries to fill, 1 to 3; it MUST NOT exceed 3.
 * @param level Row of the score budget table, 0 to 4.
 * @hazard A count above 3 overruns the three element points array and the entry table.
 */
void Join_RandomizeJoinRequestEntries(s32 count, s32 level) {
    s32 points[3];
    s32 *p;
    s32 budget;
    s32 i;
    s32 *entry;
    s32 tier;
    s32 value;
    s32 pick;
    s32 last;

    if (count <= 0) {
        return;
    }
    for (i = 2, p = points + i; i >= 0; i--) {
        *p-- = 0;
    }
    last = count - 1;
    if (count <= 0) {
        budget = 0;
    } else {
        budget = g_rewardScoreBudgets[level].thresholds[last];
    }
    for (i = 0; i < count; i++) {
        points[i] = 5;
        budget -= 5;
    }
    i = 0;
    while (budget > 0) {
        entry = &points[Graphu64_NextRandom() % count];
        value = *entry;
        if (value < 20 && budget >= value) {
            *entry = value * 2;
            budget -= value;
        }
        if (++i >= 10001) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        tier = points[i] / 10;
        g_joinRequestEntries[i].rank = 4;
        g_joinRequestEntries[i].variant = tier;
        g_joinRequestEntries[i].seatVariant = tier;
        do {
            pick = Graphu64_NextRandom() % 17;
            g_joinRequestEntries[i].id = g_rewardItemTiers[tier][pick].id;
            XPlus_CopyString(g_joinRequestEntries[i].name, *g_rewardItemTiers[tier][pick].text);
        } while (g_joinRequestEntries[i].id == -1);
    }
}
#endif

/**
 * Empties the three join request entries.
 * @behavior Sets each id to -1 and clears the tier, rank and variant words. The names are left as they are.
 */
void Join_ResetJoinRequestEntries(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        g_joinRequestEntries[i].id = -1;
        g_joinRequestEntries[i].variant = 0;
        g_joinRequestEntries[i].rank = 0;
        g_joinRequestEntries[i].seatVariant = 0;
    }
}
/**
 * Counts the places left beside the players of the first four slots.
 * @behavior Counts enabled players among the first four settings slots. No state changes.
 * @return Four minus that count for one to three enabled players, otherwise zero, including when none is enabled.
 */
s32 Join_CountOpenPlayerSlots(void) {
    s32 count;
    s32 i;
    s32 result;
    PlayerSettings *players;

    count = 0;
    players = g_playerSettings;
    for (i = 0; i < 4; i++) {
        if (players[i].enabled == 1) {
            count++;
        }
    }
    result = 0;
    switch (count) {
    case 1:
        result = 3;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 1;
        break;
    }
    return result;
}
/**
 * Counts the used join request entries.
 * @behavior Counts entries with a non negative id. No state changes.
 * @return The number of used entries, 0 to 3.
 */
s32 Join_CountUsedSlots(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (g_joinRequestEntries[i].id >= 0) {
            count++;
        }
    }
    return count;
}
/**
 * Reads one score threshold of the reward budget table.
 * @behavior Indexes the table by row and one based column. No state changes.
 * @param column One based threshold column, normally the entry count 1 to 3.
 * @param row Budget row, 0 to 4; it is not range checked.
 * @return The threshold, or zero when the column is not positive.
 */
s32 Join_GetJoinRankThreshold(s32 column, s32 row) {
    s32 previous = column - 1;

    if (column <= 0) {
        return 0;
    }
    return g_rewardScoreBudgets[row].thresholds[previous];
}
/**
 * Totals the points of the used join request entries.
 * @behavior Adds 5, 10 or 20 for tier 0, 1 or 2 of each entry with an id. No state changes.
 * @return The total score.
 * @note An entry with another tier repeats the previous award, or adds zero when there is none.
 */
s32 Join_ScoreJoinRequestEntries(void) {
    s32 score;
    s32 points;
    s32 i;

    score = 0;
    points = 0;
    for (i = 0; i < 3; i++) {
        if (g_joinRequestEntries[i].id >= 0) {
            switch (g_joinRequestEntries[i].variant) {
            case 0:
                points = 5;
                break;
            case 1:
                points = 10;
                break;
            case 2:
                points = 20;
                break;
            }
            score += points;
        }
    }
    return score;
}
/**
 * Finds the column of a character id within one tier of the reward item table.
 * @behavior Searches the 17 entries of the row. No state changes.
 * @param row Tier row, 0 to 2; it is not range checked.
 * @param id Character id to find.
 * @return The column of the first match, or zero when none matches.
 * @note Zero is also a valid column, so a miss cannot be told apart from it.
 */
s32 Join_FindJoinModelIndex(s32 row, s32 id) {
    s32 i;

    for (i = 0; i < 17; i++) {
        if (g_rewardItemTiers[row][i].id == id) {
            return i;
        }
    }
    return 0;
}
/**
 * Tears the join request screen down.
 * @behavior Frees the screen block and clears g_courseOptionsScreen.
 * @return Always zero.
 * @hazard Handlers of this screen MUST NOT run afterwards: the screen pointer is null.
 */
s32 Join_DestroyJoinOptionsMenu(void) {
    Cache_FreeMemory(g_courseOptionsScreen);
    g_courseOptionsScreen = 0;
    return 0;
}
/**
 * Pulses the highlight of the selected join request row.
 * @behavior Adds delta to the screen timer and sets the highlight alpha of the selected row to 150 plus 100 times the cosine of the scaled timer, a range of 50 to 250.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param delta Ticks added to the pulse timer.
 * @return Always zero.
 */
s32 Join_PulseJoinSelectionHighlight(void *element, void *eventId, s32 delta) {
    MenuWidget *node;
    g_courseOptionsScreen->timer += delta;
    node = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[g_courseOptionsScreen->selection], MENU_RESOURCE);
    node->alpha = (u32)(Math_Cosf(g_courseOptionsScreen->timer * 0.0033333334f) * 100.0f + 150.0f);
    return 0;
}
/**
 * Leaves the join request screen with a result chosen by the screen below it.
 * @behavior Marks the event handled, sends menu choice result -1 when the screen below is owner 22 and 21 otherwise, and returns to the previous screen.
 * @return Always zero.
 */
s32 Join_RequestJoinOptionsExit(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 21);
    Menu_ReturnToPreviousScreen();
    return 0;
}
/**
 * Leaves the join request screen through the alternate event binding.
 * @behavior Marks the event handled, sends menu choice result -1 when the screen below is owner 22 and 21 otherwise, and returns to the previous screen.
 * @return Always zero.
 */
s32 Join_RequestJoinOptionsExitAlternate(void) {
    MarkMenuEventHandled();
    Random_SetMenuChoiceResult(Menu_GetPreviousScreenOwner(0) == 22 ? -1 : 21);
    Menu_ReturnToPreviousScreen();
    return 0;
}
/**
 * Moves the highlight to the previous join request row.
 * @behavior On value 1 marks the event handled, hides the old row highlight and shows the previous one at alpha 255, wrapping from the first to the last used row, restarts the pulse timer and plays sound 3712.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param eventValue Event value; only 1 acts.
 * @return Always zero.
 */
s32 Join_SelectPreviousJoinRow(s32 element, s32 eventId, s32 eventPayload, s32 eventValue) {
    s32 prevSelection;
    s32 idx;
    MenuWidget *oldItem;
    MenuWidget *newItem;
    if (eventValue == 1) {
        MarkMenuEventHandled();
        idx = g_courseOptionsScreen->selection;
        oldItem = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[idx], MENU_RESOURCE);
        oldItem->alpha = 0xFF;
        Widget_SetWidgetFlag08(oldItem, 0);
        prevSelection = g_courseOptionsScreen->selection - 1;
        g_courseOptionsScreen->selection = prevSelection;
        if (prevSelection < 0) {
            g_courseOptionsScreen->selection = g_courseOptionsScreen->step - 1;
        }
        idx = g_courseOptionsScreen->selection;
        newItem = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[idx], MENU_RESOURCE);
        newItem->alpha = 0xFF;
        Widget_SetWidgetFlag08(newItem, 1);
        g_courseOptionsScreen->timer = 0;
        SoundElement_PlayFlatSound(3712);
        return 0;
    }
    return 0;
}
/**
 * Moves the highlight to the next join request row.
 * @behavior On value 1 marks the event handled, hides the old row highlight and shows the next one at alpha 255, wrapping after the last used row, restarts the pulse timer and plays sound 3712.
 * @param unusedObject Unused menu element.
 * @param unusedEvent Unused event identifier.
 * @param unusedEventData Unused event data.
 * @param eventValue Event value; only 1 acts.
 * @return Always zero.
 * @hazard The used row count MUST NOT be zero: it is the divisor of the wrap.
 */
s32 Join_SelectNextJoinRow(s32 unusedObject, s32 unusedEvent, s32 unusedEventData, s32 eventValue) {
    s32 nextSelection;
    s32 followingRow;
    s32 rowCount;
    MenuWidget *oldItem;
    MenuWidget *newItem;

    if (eventValue == 1) {
        MarkMenuEventHandled();
        oldItem = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[g_courseOptionsScreen->selection], MENU_RESOURCE);
        oldItem->alpha = 0xFF;
        Widget_SetWidgetFlag08(oldItem, 0);
        rowCount = g_courseOptionsScreen->step;
        followingRow = g_courseOptionsScreen->selection + 1;
        nextSelection = followingRow % rowCount;
        g_courseOptionsScreen->selection = nextSelection;
        newItem = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[nextSelection], MENU_RESOURCE);
        newItem->alpha = 0xFF;
        Widget_SetWidgetFlag08(newItem, 1);
        g_courseOptionsScreen->timer = 0;
        SoundElement_PlayFlatSound(3712);
        return 0;
    }
    return 0;
}
/**
 * Advances the rank of the selected join request.
 * @behavior For event kind 3 with value 0 marks the event handled, steps the entry rank through 0 to 4 with wrap and redraws the row. When the screen below is owner 22 it also copies the rank into player settings slot 7 minus the row.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param eventData Event word whose high 16 bits give the event kind.
 * @param eventValue Event value; only 0 acts.
 * @return Always zero.
 */
s32 Join_CycleJoinRequestRank(s32 element, s32 eventId, u32 eventData, s32 eventValue) {
    struct PlayerJoinRequestEntry *selectedEntry;
    s32 selectedRow;
    u32 eventKind;

    eventKind = eventData >> 16;
    if ((eventKind == 3) && (eventValue == 0)) {
        MarkMenuEventHandled();
        selectedEntry = &g_joinRequestRanks[g_courseOptionsScreen->selection];
        selectedEntry->id = (g_joinRequestRanks[g_courseOptionsScreen->selection].id + 1) % 5;
        Join_UpdateJoinRequestDisplay(g_courseOptionsScreen->selection);
        if (Menu_GetPreviousScreenOwner(0) == 22) {
            selectedRow = g_courseOptionsScreen->selection;
            g_gameSettings.playerSettings[7 - selectedRow].team = g_joinRequestRankBytes[selectedRow * sizeof(struct PlayerJoinRequestEntry)];
        }
    }
    return 0;
}
#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/**
 * Routes a join options event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the widget resource id or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param object Widget the event targets; MUST be non null when a row has the event id.
 * @param event Event identifier to match.
 * @param eventData First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventContext Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 Join_DispatchJoinOptionsEvent(MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    s32 i = 0;
    while (g_joinOptionsEventHandlers[i].handler != 0) {
        if (g_joinOptionsEventHandlers[i].event == event &&
            (g_joinOptionsEventHandlers[i].actorKind == object->resource || g_joinOptionsEventHandlers[i].actorKind == 30000)) {
            return g_joinOptionsEventHandlers[i].handler(object, event, eventData, eventValue, eventContext);
        }
        i++;
    }
    return 0;
}
#endif

/* unit CHARACTER_PREVIEW_VERTICAL_OFFSET.CPP */
/* unit CHARACTER_PREVIEW_DEFINITIONS.CPP */
#if !(defined(VERSION_DE))
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
float g_characterPreviewPositionTail[11] = {
    -60.0f, -100.0f, -40.0f, -60.0f,
    -100.0f, 29.0f, -95.0f, -70.0f,
    -29.0f, -95.0f, -70.0f,
};
#endif
#endif
#if defined(VERSION_EU_X)
CharacterPreviewDefinitionsEuXLayout g_characterPreviewDefinitionsEuX = {
    { 0, 0, -20, -20 },
    {
        { (void *)&g_characterNamesLocalized[3], 138, 1, 22,
            { 0.11f, 0.11f, 0.11f, 0.11f, 1.6e+02f, 2e+02f, 1.6e+02f, 2.1e+02f },
            { 41.0f, -37.0f, -1e+02f, -38.0f, -37.0f, -1e+02f, 34.0f, -74.0f, -8e+01f, -3e+01f, -74.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_characterNamesLocalized[6], 149, 2, 29,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 195.0f, 1.6e+02f, 195.0f },
            { 4e+01f, -53.0f, -1e+02f, -4e+01f, -53.0f, -1e+02f, 32.0f, -91.0f, -8e+01f, -35.0f, -91.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x4], 136, 3, 26,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -35.0f, -1e+02f, -39.0f, -35.0f, -1e+02f, 32.0f, -72.0f, -8e+01f, -32.0f, -72.0f, -8e+01f },
            { 20, 20, 0, 0 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x10], 139, 4, 20,
            { 0.055f, 0.055f, 0.055f, 0.055f, 155.0f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -35.0f, -1e+02f, -4e+01f, -35.0f, -1e+02f, 3e+01f, -72.0f, -8e+01f, -33.0f, -72.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x1C], 144, 5, 32,
            { 0.17f, 0.17f, 0.17f, 0.17f, 1.8e+02f, 2.2e+02f, 1.8e+02f, 2.2e+02f },
            { 41.0f, -79.0f, -1e+02f, -39.0f, -79.0f, -1e+02f, 4e+01f, -115.0f, -7e+01f, -17.0f, -115.0f, -7e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x28], 146, 6, 23,
            { 0.08f, 0.08f, 0.08f, 0.08f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -45.0f, -1e+02f, -38.0f, -45.0f, -1e+02f, 38.0f, -81.0f, -88.0f, -33.0f, -81.0f, -88.0f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x34], 145, 7, 27,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -36.0f, -1e+02f, -4e+01f, -36.0f, -1e+02f, 33.0f, -71.0f, -8e+01f, -33.0f, -71.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x40], 141, 8, 25,
            { 0.13f, 0.13f, 0.13f, 0.13f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -95.0f, -8e+01f, -34.0f, -95.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x4C], 134, 9, 24,
            { 0.06f, 0.06f, 0.06f, 0.06f, 1.6e+02f, 205.0f, 1.6e+02f, 205.0f },
            { 39.0f, -2e+01f, -1e+02f, -41.0f, -2e+01f, -1e+02f, 31.0f, -55.0f, -8e+01f, -33.0f, -55.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x58], 148, 10, 28,
            { 0.13f, 0.13f, 0.13f, 0.13f, 2e+02f, 245.0f, 2e+02f, 245.0f },
            { 4e+01f, -6e+01f, -1e+02f, -4e+01f, -6e+01f, -1e+02f, 43.0f, -95.0f, -8e+01f, -21.0f, -95.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_joinCharacterPreviewLabelText[0x64], 140, 11, 33,
            { 0.21f, 0.21f, 0.21f, 0.21f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -62.0f, -1e+02f, -41.0f, -62.0f, -1e+02f, 36.0f, -103.0f, -8e+01f, -36.0f, -103.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_bastilleNameLocalized, 142, 12, 34,
            { 0.19f, 0.19f, 0.19f, 0.19f, 2.2e+02f, 2.6e+02f, 2.2e+02f, 2.6e+02f },
            { 45.0f, -58.0f, -1e+02f, -34.0f, -6e+01f, -1e+02f, 53.0f, -97.0f, -8e+01f, -13.0f, -97.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_syraNameLocalized, 147, 13, 31,
            { 0.14f, 0.14f, 0.14f, 0.14f, 2.2e+02f, 2.7e+02f, 2.2e+02f, 275.0f },
            { 48.0f, -55.0f, -1e+02f, -33.0f, -58.0f, -1e+02f, 54.0f, -92.0f, -8e+01f, -11.0f, -91.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_symbiontNameLocalized, 132, 14, 21,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -96.0f, -8e+01f, -33.0f, -96.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_talSetRaptorMantidMitesNamesLocalized, 143, 17, 30,
            { 0.085f, 0.085f, 0.085f, 0.085f, 143.0f, 215.0f, 143.0f, 215.0f },
            { 45.0f, -36.0f, -1e+02f, -56.0f, -34.0f, -1e+02f, 37.0f, -71.0f, -9e+01f, -48.0f, -71.0f, -9e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_joinCharacterPreviewLabelText[0xA0], 137, 18, 36,
            { 0.09f, 0.09f, 0.09f, 0.09f, 1.7e+02f, 2.1e+02f, 1.7e+02f, 2.1e+02f },
            { 4e+01f, 2.0f, -1e+02f, -4e+01f, 2.0f, -1e+02f, 32.0f, -33.0f, -8e+01f, -31.0f, -33.0f, -8e+01f },
            { 0, 0, -15, -15 } },
    },
    (void *)&g_joinCharacterPreviewLabelText[0xAC],
    { 18, 15, 52, 94, 232, 15, 267, 94, 18, 128, 52, 206, 232, 128, 267, 206, 107, 108, 109, 110, 102, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 111, 146, 147, 148, 106, 104, 105, 103, 150, 151, 149, 145, 3590, 20 },
};
#endif
#if defined(VERSION_EU)
CharacterPreviewDefinitionsEuLayout g_characterPreviewDefinitionsEu = {
    { 0, 0, -20, -20 },
    {
        { (void *)&g_characterNamesLocalized[4], 134, 1, 22,
            { 0.11f, 0.11f, 0.11f, 0.11f, 1.6e+02f, 2e+02f, 1.6e+02f, 2.1e+02f },
            { 41.0f, -37.0f, -1e+02f, -38.0f, -37.0f, -1e+02f, 34.0f, -74.0f, -8e+01f, -3e+01f, -74.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_characterNamesLocalized[8], 145, 2, 29,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 195.0f, 1.6e+02f, 195.0f },
            { 4e+01f, -53.0f, -1e+02f, -4e+01f, -53.0f, -1e+02f, 32.0f, -91.0f, -8e+01f, -35.0f, -91.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_characterNamesLocalized[12], 132, 3, 26,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -35.0f, -1e+02f, -39.0f, -35.0f, -1e+02f, 32.0f, -72.0f, -8e+01f, -32.0f, -72.0f, -8e+01f },
            { 20, 20, 0, 0 } },
        { (void *)&g_characterNamesLocalized[16], 135, 4, 20,
            { 0.055f, 0.055f, 0.055f, 0.055f, 155.0f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -35.0f, -1e+02f, -4e+01f, -35.0f, -1e+02f, 3e+01f, -72.0f, -8e+01f, -33.0f, -72.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x4], 140, 5, 32,
            { 0.17f, 0.17f, 0.17f, 0.17f, 1.8e+02f, 2.2e+02f, 1.8e+02f, 2.2e+02f },
            { 41.0f, -79.0f, -1e+02f, -39.0f, -79.0f, -1e+02f, 4e+01f, -115.0f, -7e+01f, -17.0f, -115.0f, -7e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x14], 142, 6, 23,
            { 0.08f, 0.08f, 0.08f, 0.08f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -45.0f, -1e+02f, -38.0f, -45.0f, -1e+02f, 38.0f, -81.0f, -88.0f, -33.0f, -81.0f, -88.0f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x24], 141, 7, 27,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -36.0f, -1e+02f, -4e+01f, -36.0f, -1e+02f, 33.0f, -71.0f, -8e+01f, -33.0f, -71.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x34], 137, 8, 25,
            { 0.13f, 0.13f, 0.13f, 0.13f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -95.0f, -8e+01f, -34.0f, -95.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x44], 130, 9, 24,
            { 0.06f, 0.06f, 0.06f, 0.06f, 1.6e+02f, 205.0f, 1.6e+02f, 205.0f },
            { 39.0f, -2e+01f, -1e+02f, -41.0f, -2e+01f, -1e+02f, 31.0f, -55.0f, -8e+01f, -33.0f, -55.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_setupNameCursorLabelText[0x54], 144, 10, 28,
            { 0.13f, 0.13f, 0.13f, 0.13f, 2e+02f, 245.0f, 2e+02f, 245.0f },
            { 4e+01f, -6e+01f, -1e+02f, -4e+01f, -6e+01f, -1e+02f, 43.0f, -95.0f, -8e+01f, -21.0f, -95.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_setupNameCursorLabelText[0x64], 136, 11, 33,
            { 0.21f, 0.21f, 0.21f, 0.21f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -62.0f, -1e+02f, -41.0f, -62.0f, -1e+02f, 36.0f, -103.0f, -8e+01f, -36.0f, -103.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_bastilleNameLocalized, 138, 12, 34,
            { 0.19f, 0.19f, 0.19f, 0.19f, 2.2e+02f, 2.6e+02f, 2.2e+02f, 2.6e+02f },
            { 45.0f, -58.0f, -1e+02f, -34.0f, -6e+01f, -1e+02f, 53.0f, -97.0f, -8e+01f, -13.0f, -97.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_syraNameLocalized, 143, 13, 31,
            { 0.14f, 0.14f, 0.14f, 0.14f, 2.2e+02f, 2.7e+02f, 2.2e+02f, 275.0f },
            { 48.0f, -55.0f, -1e+02f, -33.0f, -58.0f, -1e+02f, 54.0f, -92.0f, -8e+01f, -11.0f, -91.0f, -8e+01f },
            { 0, 0, -10, -10 } },
        { (void *)&g_symbiontNameLocalized, 128, 14, 21,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -96.0f, -8e+01f, -33.0f, -96.0f, -8e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_talSetRaptorMantidMitesNamesLocalized, 139, 17, 30,
            { 0.085f, 0.085f, 0.085f, 0.085f, 143.0f, 215.0f, 143.0f, 215.0f },
            { 45.0f, -36.0f, -1e+02f, -56.0f, -34.0f, -1e+02f, 37.0f, -71.0f, -9e+01f, -48.0f, -71.0f, -9e+01f },
            { 0, 0, -15, -15 } },
        { (void *)&g_talSetRaptorMantidMitesNamesLocalized[4], 133, 18, 36,
            { 0.09f, 0.09f, 0.09f, 0.09f, 1.7e+02f, 2.1e+02f, 1.7e+02f, 2.1e+02f },
            { 4e+01f, 2.0f, -1e+02f, -4e+01f, 2.0f, -1e+02f, 32.0f, -33.0f, -8e+01f, -31.0f, -33.0f, -8e+01f },
            { 0, 0, -15, -15 } },
    },
    (void *)&g_talSetRaptorMantidMitesNamesLocalized[8],
    { 18, 15, 52, 94, 232, 15, 267, 94, 18, 128, 52, 206, 232, 128, 267, 206, 107, 108, 109, 110, 102, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 111, 146, 147, 148, 106, 104, 105, 103, 150, 151, 149, 145 },
    0x8FB90004,
    1707458,
};
#endif

/* unit G_SELECTIONSTATEANDFIRSTKIND.CPP */
#if defined(VERSION_EU)
struct {
    void * screen;
    s32 firstKind;
} g_selectionScreenAndInitialKind __attribute__((aligned(4))) = {
    0,
    146
};
typedef char g_selectionScreenAndInitialKindSizeCheck[(sizeof(g_selectionScreenAndInitialKind) == 8) ? 1 : -1];
#endif
#if defined(VERSION_EU_X)
struct {
    void * screen;
    s32 firstKind;
} g_selectionScreenAndInitialKind __attribute__((aligned(4))) = {
    0,
    150
};
typedef char g_selectionScreenAndInitialKindSizeCheck[(sizeof(g_selectionScreenAndInitialKind) == 8) ? 1 : -1];
#endif
#if defined(VERSION_US)
struct {
    void * screen;
    s32 firstKind;
} g_selectionScreenAndInitialKind __attribute__((aligned(4))) = {
    0,
    146
};
typedef char g_selectionScreenAndInitialKindSizeCheck[(sizeof(g_selectionScreenAndInitialKind) == 8) ? 1 : -1];
#endif

/* unit OVL1_I.CPP */
#if defined(VERSION_US) || defined(VERSION_US_REV1)
#if defined(VERSION_US)
CharacterUnlocksPreviewConstantWordsRecord g_characterUnlocksPreviewConstantWords = {
    { 0, 0, -20, -20 },
};
#endif
#endif
#if defined(VERSION_US)
CharacterPreviewRecordWordsUsLayout g_characterPreviewRecordWordsUs = {
    {
        { (void *)&g_characterNames[0x4], 134, 1, 22,
            { 0.11f, 0.11f, 0.11f, 0.11f, 1.6e+02f, 2e+02f, 1.6e+02f, 2.1e+02f },
            { 41.0f, -37.0f, -1e+02f, -38.0f, -37.0f, -1e+02f, 34.0f, -74.0f, -8e+01f, -3e+01f, -74.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x8], 145, 2, 29,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 195.0f, 1.6e+02f, 195.0f },
            { 4e+01f, -53.0f, -1e+02f, -4e+01f, -53.0f, -1e+02f, 32.0f, -91.0f, -8e+01f, -35.0f, -91.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0xC], 132, 3, 26,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -35.0f, -1e+02f, -39.0f, -35.0f, -1e+02f, 32.0f, -72.0f, -8e+01f, -32.0f, -72.0f, -8e+01f },
            { 20, 20, 0, 0 } },
        { (void *)&g_characterNames[0x10], 135, 4, 20,
            { 0.055f, 0.055f, 0.055f, 0.055f, 155.0f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -35.0f, -1e+02f, -4e+01f, -35.0f, -1e+02f, 3e+01f, -72.0f, -8e+01f, -33.0f, -72.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x14], 140, 5, 32,
            { 0.17f, 0.17f, 0.17f, 0.17f, 1.8e+02f, 2.2e+02f, 1.8e+02f, 2.2e+02f },
            { 41.0f, -79.0f, -1e+02f, -39.0f, -79.0f, -1e+02f, 4e+01f, -115.0f, -7e+01f, -17.0f, -115.0f, -7e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x18], 142, 6, 23,
            { 0.08f, 0.08f, 0.08f, 0.08f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -45.0f, -1e+02f, -38.0f, -45.0f, -1e+02f, 38.0f, -81.0f, -88.0f, -33.0f, -81.0f, -88.0f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x1C], 141, 7, 27,
            { 0.065f, 0.065f, 0.065f, 0.065f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -36.0f, -1e+02f, -4e+01f, -36.0f, -1e+02f, 33.0f, -71.0f, -8e+01f, -33.0f, -71.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x20], 137, 8, 25,
            { 0.13f, 0.13f, 0.13f, 0.13f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 39.0f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -95.0f, -8e+01f, -34.0f, -95.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x24], 130, 9, 24,
            { 0.06f, 0.06f, 0.06f, 0.06f, 1.6e+02f, 205.0f, 1.6e+02f, 205.0f },
            { 39.0f, -2e+01f, -1e+02f, -41.0f, -2e+01f, -1e+02f, 31.0f, -55.0f, -8e+01f, -33.0f, -55.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x28], 144, 10, 28,
            { 0.13f, 0.13f, 0.13f, 0.13f, 2e+02f, 245.0f, 2e+02f, 245.0f },
            { 4e+01f, -6e+01f, -1e+02f, -4e+01f, -6e+01f, -1e+02f, 43.0f, -95.0f, -8e+01f, -21.0f, -95.0f, -8e+01f },
            { 0.0f, 0.0f, -10, -10 } },
        { (void *)&g_characterNames[0x2C], 136, 11, 33,
            { 0.21f, 0.21f, 0.21f, 0.21f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 42.0f, -62.0f, -1e+02f, -41.0f, -62.0f, -1e+02f, 36.0f, -103.0f, -8e+01f, -36.0f, -103.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x30], 138, 12, 34,
            { 0.19f, 0.19f, 0.19f, 0.19f, 2.2e+02f, 2.6e+02f, 2.2e+02f, 2.6e+02f },
            { 45.0f, -58.0f, -1e+02f, -34.0f, -6e+01f, -1e+02f, 53.0f, -97.0f, -8e+01f, -13.0f, -97.0f, -8e+01f },
            { 0.0f, 0.0f, -10, -10 } },
        { (void *)&g_characterNames[0x34], 143, 13, 31,
            { 0.14f, 0.14f, 0.14f, 0.14f, 2.2e+02f, 2.7e+02f, 2.2e+02f, 275.0f },
            { 48.0f, -55.0f, -1e+02f, -33.0f, -58.0f, -1e+02f, 54.0f, -92.0f, -8e+01f, -11.0f, -91.0f, -8e+01f },
            { 0.0f, 0.0f, -10, -10 } },
        { (void *)&g_characterNames[0x38], 128, 14, 21,
            { 0.14f, 0.14f, 0.14f, 0.14f, 1.6e+02f, 2e+02f, 1.6e+02f, 2e+02f },
            { 4e+01f, -58.0f, -1e+02f, -41.0f, -58.0f, -1e+02f, 32.0f, -96.0f, -8e+01f, -33.0f, -96.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x3C], 139, 17, 30,
            { 0.085f, 0.085f, 0.085f, 0.085f, 143.0f, 215.0f, 143.0f, 215.0f },
            { 45.0f, -36.0f, -1e+02f, -56.0f, -34.0f, -1e+02f, 37.0f, -71.0f, -9e+01f, -48.0f, -71.0f, -9e+01f },
            { 0.0f, 0.0f, -15, -15 } },
        { (void *)&g_characterNames[0x40], 133, 18, 36,
            { 0.09f, 0.09f, 0.09f, 0.09f, 1.7e+02f, 2.1e+02f, 1.7e+02f, 2.1e+02f },
            { 4e+01f, 2.0f, -1e+02f, -4e+01f, 2.0f, -1e+02f, 32.0f, -33.0f, -8e+01f, -31.0f, -33.0f, -8e+01f },
            { 0.0f, 0.0f, -15, -15 } },
    },
    (void *)&g_characterNames[0x44],
    { 18, 15, 52, 94, 232, 15, 267, 94, 18, 128, 52, 206, 232, 128, 267, 206, 107, 108, 109, 110, 102, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 111, 146, 147, 148, 106, 104, 105, 103, 150, 151, 149, 145 },
    "ON_MPLAY"
};
#endif

/* unit G_MENUPLAYERSCISSORRECTS.CPP */
#if defined(VERSION_US_REV1)
void *g_GMenuplayerscissorrectsEncodedWords[1] = {
    (void *)&g_characterNames[0x44],
};
#endif

/* unit FRONTEND_SELECTNEXTJOINMODEL.CPP */
#if defined(VERSION_US)

/**
 * Routes a join options event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the target character field or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param actor Widget the event targets; MUST be non null when a row has the event id.
 * @param event Event identifier to match.
 * @param eventData First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventContext Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 Frontend_DispatchUsJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    s32 index;
    index = 0;
    if (g_joinOptionsEventHandlers[index].handler != 0) {
        do {
            if (g_joinOptionsEventHandlers[index].event == event) {
                if (g_joinOptionsEventHandlers[index].actorKind == actor->character || g_joinOptionsEventHandlers[index].actorKind == 30000) {
                    return g_joinOptionsEventHandlers[index].handler(actor, event, eventData, eventValue, eventContext);
                }
            }
            index++;
        } while (g_joinOptionsEventHandlers[index].handler != 0);
    }
    return 0;
}
#endif

/* unit JOIN.CPP */
#if defined(VERSION_EU)

/**
 * Routes a join options event to the first handler registered for it and this widget.
 * @behavior Walks the handler table until a null handler. A row matches when its event id equals event and its kind is the target character field or the wildcard 30000; the matching handler receives all five arguments. Any side effects are those of the handler.
 * @param actor Widget the event targets; MUST be non null when a row has the event id.
 * @param event Event identifier to match.
 * @param eventData First event argument, passed through.
 * @param eventValue Second event argument, passed through.
 * @param eventContext Third event argument, passed through.
 * @return The result of the handler, or zero when no row matches.
 */
s32 Join_DispatchEuJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext) {
    s32 index;
    index = 0;
    if (g_joinOptionsEventHandlers[index].handler != 0) {
        do {
            if (g_joinOptionsEventHandlers[index].event == event) {
                if (g_joinOptionsEventHandlers[index].actorKind == actor->character || g_joinOptionsEventHandlers[index].actorKind == 30000) {
                    return g_joinOptionsEventHandlers[index].handler(actor, event, eventData, eventValue, eventContext);
                }
            }
            index++;
        } while (g_joinOptionsEventHandlers[index].handler != 0);
    }
    return 0;
}
#endif

/* unit JOIN_CREATEUSJOINOPTIONSMENU.CPP */
#if defined(VERSION_US)

/**
 * Builds the join request screen with its three request rows and highlights the first one.
 * @behavior Allocates g_courseOptionsScreen, creates the overlay node, shows resource 905 in its four slots, dims item 907 and hides it when the screen below is owner 22, records the three row widgets and the used entry count, redraws every row, activates the controller state and shows the highlight of the selected row.
 * @param root Root widget of the join menu; it MUST contain the resources looked up here.
 * @return Always zero.
 * @hazard The allocation and the widget lookups are not checked for null.
 */
s32 Join_CreateUsJoinOptionsMenu(void *root) {
    MenuWidget *item;
    s32 row;

    { void *memory = Cache_AllocateMemory(32); g_courseOptionsScreen = memory; }
    g_courseOptionsScreen->handle = root;
    g_courseOptionsScreen->mode = SmpOverlay_CreateOverlayNode((s32) root, 4);
    SmpOverlay_ShowSlotById((s32) root, 0, 905);
    SmpOverlay_ShowSlotById((s32) root, 1, 905);
    SmpOverlay_ShowSlotById((s32) root, 2, 905);
    SmpOverlay_ShowSlotById((s32) root, 3, 905);

    item = Node_FindWidgetByResourceId(root, 907);
    item->alpha = 140;
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        Widget_SetWidgetFlag08(item, 0);
    }

    g_courseOptionsScreen->timer = 0;
    g_courseOptionsScreen->selection = 0;
    item = Node_FindWidgetByResourceId(root, 908);
    g_courseOptionsScreen->rows[0] = item;
    item = Node_FindWidgetByResourceId(root, 917);
    g_courseOptionsScreen->rows[1] = item;
    item = Node_FindWidgetByResourceId(root, 918);
    g_courseOptionsScreen->rows[2] = item;
    g_courseOptionsScreen->step = Join_CountUsedSlots();

    for (row = 0; row < 3; row++) {
        Join_UpdateJoinRequestDisplay(row);
        item = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[row], 914);
        Widget_SetWidgetFlag08(item, 0);
    }

    Tsmos_ActivateControllerState();

    item = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[g_courseOptionsScreen->selection], 914);
    Widget_SetWidgetFlag08(item, 1);
    return 0;
}
#endif

#if defined(VERSION_US)

/**
 * Steps the character of the selected join request to the previous one in the reward item table.
 * @behavior On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the previous existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.
 * @param sender Unused menu element.
 * @param context Unused event identifier.
 * @param argument Unused event data.
 * @param event Event value; only 1 acts.
 * @return Always zero.
 * @bug The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.
 */
s32 Join_SelectPreviousUsJoinModel(void *sender, void *context, void *argument, s32 event) {
    s32 variant;
    s32 model;
    s32 id;

    if (event != 1) return 0;
    MarkMenuEventHandled();
    if (Menu_GetPreviousScreenOwner(0) == 22) return 0;
    variant = g_joinRequestEntries[g_courseOptionsScreen->selection].variant;
    model = Join_FindJoinModelIndex(variant, g_joinRequestEntries[g_courseOptionsScreen->selection].id);
    do {
        variant--;
        if (variant < 0) {
            variant = 2;
            model--;
            if (model < 0) model = 16;
        }
        id = g_rewardItemTiers[variant][model].id;
    } while (id == -1);
    g_joinRequestEntries[g_courseOptionsScreen->selection].variant = variant;
    g_joinRequestEntries[g_courseOptionsScreen->selection].id = id;
    XPlus_CopyString(g_joinRequestEntries[g_courseOptionsScreen->selection].name,
                    *g_rewardItemTiers[variant][id].text);
    g_joinRequestEntries[g_courseOptionsScreen->selection].seatVariant = variant;
    Join_UpdateJoinRequestDisplay(g_courseOptionsScreen->selection);
    SoundElement_PlayFlatSound(3713);
    return 0;
}
#endif

#if defined(VERSION_US)

/**
 * Steps the character of the selected join request to the next one in the reward item table.
 * @behavior On value 1 marks the event handled. Unless the screen below is owner 22, moves the entry to the next existing item, running through the three tiers of each of the 17 columns and wrapping, stores its tier and id, copies its name, redraws the row and plays sound 3713.
 * @param element Unused menu element.
 * @param eventId Unused event identifier.
 * @param eventPayload Unused event data.
 * @param event Event value; only 1 acts.
 * @return Always zero.
 * @bug The name copy indexes the tier row with the character id instead of the column; the redraw that follows overwrites the name from the correct column.
 */
s32 CJoinCharacter_CycleModelSelection(void *element, void *eventId, void *eventPayload, s32 event) {
    s32 variant;
    s32 model;
    s32 id;

    if (event != 1) {
        return 0;
    }
    MarkMenuEventHandled();
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        return 0;
    }
    variant = g_joinRequestEntries[g_courseOptionsScreen->selection].variant;
    model = Join_FindJoinModelIndex(variant, g_joinRequestEntries[g_courseOptionsScreen->selection].id);
    do {
        variant++;
        if (variant >= 3) {
            variant = 0;
            model++;
            if (model >= 17) {
                model = 0;
            }
        }
        id = g_rewardItemTiers[variant][model].id;
    } while (id == -1);
    g_joinRequestEntries[g_courseOptionsScreen->selection].variant = variant;
    g_joinRequestEntries[g_courseOptionsScreen->selection].id = id;
    XPlus_CopyString(g_joinRequestEntries[g_courseOptionsScreen->selection].name, *g_rewardItemTiers[variant][id].text);
    g_joinRequestEntries[g_courseOptionsScreen->selection].seatVariant = variant;
    id = g_courseOptionsScreen->selection;
    Join_UpdateJoinRequestDisplay(id);
    SoundElement_PlayFlatSound(3713);
    return 0;
}
#endif

/* unit FRONTEND_CREATECOURSEOPTIONSMENU.CPP */
#if defined(VERSION_US_REV1)
/**
 * Builds the join request screen with its three request rows and highlights the first one.
 * @behavior Allocates g_courseOptionsScreen, creates the overlay node, shows resource 905 in its four slots, dims item 907 and hides it when the screen below is owner 22, records the three row widgets and the used entry count, redraws every row, activates the controller state and shows the highlight of the selected row.
 * @param root Root widget of the join menu; it MUST contain the resources looked up here.
 * @return Always zero.
 * @hazard The allocation and the widget lookups are not checked for null.
 */
s32 Frontend_CreateCourseOptionsMenu(void *root) {
    SlotSelectionWidget *item;
    s32 row;

    { void *memory = Cache_AllocateMemory(32); g_courseOptionsScreen = memory; }
    g_courseOptionsScreen->handle = root;
    g_courseOptionsScreen->mode = SmpOverlay_CreateOverlayNode((s32) root, 4);
    SmpOverlay_ShowSlotById((s32) root, 0, 905);
    SmpOverlay_ShowSlotById((s32) root, 1, 905);
    SmpOverlay_ShowSlotById((s32) root, 2, 905);
    SmpOverlay_ShowSlotById((s32) root, 3, 905);

    item = Node_FindWidgetByResourceId(root, 907);
    item->alpha = 140;
    if (Menu_GetPreviousScreenOwner(0) == 22) {
        Widget_SetWidgetFlag08(item, 0);
    }

    g_courseOptionsScreen->timer = 0;
    g_courseOptionsScreen->selection = 0;
    item = Node_FindWidgetByResourceId(root, 908);
    g_courseOptionsScreen->rows[0] = item;
    item = Node_FindWidgetByResourceId(root, 917);
    g_courseOptionsScreen->rows[1] = item;
    item = Node_FindWidgetByResourceId(root, 918);
    g_courseOptionsScreen->rows[2] = item;
    g_courseOptionsScreen->step = Join_CountUsedSlots();

    for (row = 0; row < 3; row++) {
        Join_UpdateJoinRequestDisplay(row);
        item = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[row], 914);
        Widget_SetWidgetFlag08(item, 0);
    }

    Tsmos_ActivateControllerState();

    item = Node_FindWidgetByResourceId(g_courseOptionsScreen->rows[g_courseOptionsScreen->selection], 914);
    Widget_SetWidgetFlag08(item, 1);
    return 0;
}
#endif
#if defined(VERSION_EU_X)
#endif

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
#if defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US)
const unsigned char g_characterPreviewVerticalOffset[3] = {
    0x42, 0x20, 0x00,
};
#endif
#endif
#if defined(VERSION_US_REV1)
const float g_characterPreviewVerticalOffset = 40.0f;
#endif
