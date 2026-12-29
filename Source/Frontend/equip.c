#include "Frontend/menu_image.h"
#include "Frontend/results_player_panels.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Common/playerprofiles.h"
#include "World/playerprofile.h"
#include "Achieve/modelpreviewscreen.h"
#include "Pakinterfacescreen/ovl1_j.h"
#include "Common/player_join_requests.h"
#include "types.h"
#include "Frontend/frontend_drawmodelpreview.h"
#include "Frontend/equip.h"
#include "Frontend/model.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"

/* unit EQUIP_ACTIVATEEQUIPMENTPANEL.CPP */

/* Moves player p's column cursor on the screen g_equipmentAndResultsScreen: fades the shown item of the current
   column (g_equipmentSecondaryWidgetIds[p][column]) to alpha 0x23, calls Widget_SetWidgetFlag08_EquipActivateequipmentpanel(0) on the item g_equipmentPrimaryWidgetIds[p][column]
   unless the column is 5, then steps the column back for direction 1 (0 wraps to 5, and in mode 1
   at 0x4D4 anything above 2 becomes 2) or forward otherwise (5 wraps to 0, and in mode 1 anything
   past 2 becomes 5), and redraws through Frontend_SelectEquipmentColumn. */



/**
 * One choice of an equipment column: its item, resource, kind and label table.
 * @behavior The equipment screen shows the chosen entry's label in the panel widget.
 */
typedef struct EquipEntry {
    /** Item the entry stands for. @behavior MUST name an equipment item. */
    s32 item;
    /** Resource of the entry. @behavior MUST be kept with the item. */
    s32 resource;
    /** Kind of the entry. @behavior MUST be kept with the item. */
    s32 kind;
    /** Label of the entry per language. @behavior The first element MUST serve builds with one language. */
    s32 *label;
} EquipEntry;

/**
 * Moves a player's equipment cursor one column, wrapping at the ends.
 * @behavior Dims the old column to alpha 35, clears its flag 0x40 and hides its primary widget (none for column 5), then selects the next column through Frontend_SelectEquipmentColumn.
 * @param player player index, 0 to 3.
 * @param direction 1 steps back; any other value steps forward.
 * @note Columns run 0 to 5. In panel mode 1 columns 3 and 4 are skipped.
 */
void Equip_MoveEquipmentColumn(s32 player, s32 direction) {
    MenuWidget *item;
    s32 column;

    column = g_equipmentAndResultsScreen->panels[player].selection;
    item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][column].value);
    Widget_SetWidgetFlag40(item, 0);
    item->alpha = 35;
    if (column != 5) {
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPrimaryWidgetIds[player][column].value), 0);
    }
    if (direction == 1) {
        if (column == 0) {
            column = 5;
        } else {
            column--;
            if (g_equipmentAndResultsScreen->panels[player].mode == 1 && column >= 3) {
                column = 2;
            }
        }
    } else {
        if (column == 5) {
            column = 0;
        } else {
            column++;
            if (g_equipmentAndResultsScreen->panels[player].mode == 1 && column >= 3) {
                column = 5;
            }
        }
    }
    Frontend_SelectEquipmentColumn(player, column);
}

/**
 * Steps the item in the selected column to the next one that may be chosen.
 * @behavior Only in panel mode 2: wraps within the column's table, skips items held by another column of the same group, redraws the column and stores the new row. Column 5 does nothing.
 * @param player player index, 0 to 3.
 * @param step rows to move, negative to go back; MUST NOT be 0.
 * @note Columns 0-1 share 4 bonus weapons, columns 2-3 share 8 weapons and column 4 has 3 special weapons.
 * @note Weapon 15 in columns 2-3 is skipped unless game flag 0x10000000 is set or the player's profile has unlocked it.
 */
void Equip_CycleEquipmentChoice(s32 player, s32 step) {
    s32 count;
    s32 low;
    s32 high;
    s32 category;
    s32 value;
    s32 valid;
    s32 i;

    if (g_equipmentAndResultsScreen->panels[player].mode == 2) {
        count = 0;
        low = 0;
        high = 0;
        category = g_equipmentAndResultsScreen->panels[player].selection;
        switch (category) {
        case 0:
        case 1:
            count = 4;
            low = 0;
            high = 1;
            break;
        case 2:
        case 3:
            count = 8;
            low = 2;
            high = 3;
            break;
        case 4:
            count = 3;
            low = 4;
            high = 4;
            break;
        case 5:
            return;
        }
        value = g_equipmentAndResultsScreen->panels[player].values[category];
        value += step;
        do {
            if (value >= count) {
                value = 0;
            }
            if (value < 0) {
                value = count - 1;
            }
            valid = 1;
            for (i = low; i < high + 1; i++) {
                if (valid != 1) {
                    break;
                }
                if (g_equipmentAndResultsScreen->panels[player].values[i] == value) {
                    value += step;
                    valid = 0;
                }
            }
            if (valid == 1 && (category == 2 || category == 3) &&
                g_loadoutWeaponItems[value].weapon == 15 &&
                !(g_gameSettings.flags & 0x10000000) &&
                !Player_HasProfileUnlockFlag((intptr_t)&g_localPlayerProfiles[player], 15)) {
                value += step;
                valid = 0;
            }
        } while (!valid);
        Equip_ShowEquipChoice(player, category, value);
        g_equipmentAndResultsScreen->panels[player].values[category] = value;
    }
}

/**
 * Opens a player's loadout panel for editing.
 * @behavior Sets the panel state to 1, hides the panel widget and the column widgets its mode uses, shows those columns dimmed with their current choices, resets the five primary widgets and highlights the stored column at alpha 150.
 * @param player player index, 0 to 3.
 * @note Mode 0 sets up only column 5, mode 1 columns 0-2 and 5 and also hides the item label, and any other mode all six.
 */
void Equip_ActivateEquipmentPanel(s32 player) {
    MenuWidget *item;
    s32 i;

    g_equipmentAndResultsScreen->panels[player].state = 1;
    Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPanelWidgetIds[player][0].value), 0);
    switch (g_equipmentAndResultsScreen->panels[player].mode) {
    case 0:
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentOptionWidgetIds[player][5].value), 0);
        item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][5].value);
        Widget_SetWidgetFlag08(item, 1);
        item->alpha = 35;
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentOptionWidgetIds[player][i].value), 0);
            item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][i].value);
            Widget_SetWidgetFlag08(item, 1);
            item->alpha = 35;
            Equip_ShowEquipChoice(player, i, g_equipmentAndResultsScreen->panels[player].values[i]);
        }
        Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentOptionWidgetIds[player][5].value), 0);
        item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][5].value);
        Widget_SetWidgetFlag08(item, 1);
        item->alpha = 35;
        Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->panels[player].item, 0);
        break;
    case 2:
    default:
        for (i = 0; i < 6; i++) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentOptionWidgetIds[player][i].value), 0);
            item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][i].value);
            Widget_SetWidgetFlag08(item, 1);
            item->alpha = 35;
            Equip_ShowEquipChoice(player, i, g_equipmentAndResultsScreen->panels[player].values[i]);
        }
        break;
    }
    for (i = 0; i < 5; i++) {
        item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPrimaryWidgetIds[player][i].value);
        Widget_SetWidgetFlag08(item, 0);
        item->alpha = 55;
    }
    item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window,
                         g_equipmentSecondaryWidgetIds[player][g_equipmentAndResultsScreen->panels[player].selection].value);
    Widget_SetWidgetFlag40(item, 1);
    item->alpha = 150;
}

/**
 * Shows the item held by one equipment column as a badge model and a text label.
 * @behavior Picks the weapon table by panel mode and column, writes the item image into the column widget's kind 3 child, sets the badge preview model and the panel's label text. A column with no table clears the model and hides the label. Mode 0 does nothing.
 * @param player player index, 0 to 3.
 * @param category column, 0 to 5, that selects the table.
 * @param choice row of that table; MUST be within it, as it is not checked.
 * @note EU and EU-X take the label of the current language.
 * @hazard The column widget MUST have a kind 3 child; otherwise the sibling walk runs off the list.
 */
void Equip_ShowEquipChoice(s32 player, s32 category, s32 choice)
{
    EquipEntry *table;
    MenuWidget *node;
    s32 found;

    if (g_equipmentAndResultsScreen->panels[player].mode == 0) {
        return;
    }
    Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->panels[player].item, 1);
    if (g_equipmentAndResultsScreen->panels[player].mode == 1) {
        switch (category) {
        case 0:
            table = g_loadoutBonusWeaponItems;
            break;
        case 1:
            table = g_loadoutWeaponItems;
            break;
        case 2:
            table = g_loadoutSpecialWeaponItems;
            break;
        default:
            Model_SetPreviewModel(g_equipmentAndResultsScreen->badges[player], 0);
            Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->panels[player].item, 0);
            return;
        }
    } else {
        switch (category) {
        case 0:
        case 1:
            table = g_loadoutBonusWeaponItems;
            break;
        case 2:
        case 3:
            table = g_loadoutWeaponItems;
            break;
        case 4:
            table = g_loadoutSpecialWeaponItems;
            break;
        case 5:
        default:
            Model_SetPreviewModel(g_equipmentAndResultsScreen->badges[player], 0);
            Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->panels[player].item, 0);
            return;
        }
    }
    if (table) {
        node = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][category].value)->child;
        found = 0;
        do {
            if (node->kind == 3) {
                node->value = table[choice].item;
                found = 1;
            } else {
                node = node->sibling;
            }
        } while (!found);
        Model_SetPreviewModel(g_equipmentAndResultsScreen->badges[player], table[choice].resource);
#if defined(VERSION_EU) || defined(VERSION_EU_X)
        g_equipmentAndResultsScreen->panels[player].item->word38 = table[choice].label[g_languageIndex];
#else
        g_equipmentAndResultsScreen->panels[player].item->word38 = *table[choice].label;
#endif
    }
}

/* unit EQUIP.CPP */
/* Fills player p's column values on the screen g_equipmentAndResultsScreen from what the player owns: unless the
   entry's mode word (0x4D4) is 0, it scans the 4 rows of g_loadoutBonusWeaponItems for column 1, the 3 rows of
   g_loadoutSpecialWeaponItems for column 4 and the 8 rows of g_loadoutWeaponItems for column 5, and writes the index of each
   row whose item is marked owned in the weapons flags of the player's settings record into the
   entry's next value slot (0x4B8 plus four per slot), starting at slot 0, 4 and 2, or at 0, 2 and
   1 in mode 1. */


/**
 * Presets a player's columns from the weapons the player already owns.
 * @behavior For the bonus, special and main weapon tables, stores the index of each owned row in that group's consecutive columns. Columns with no owned row keep their value. Mode 0 does nothing.
 * @param player player index, 0 to 3.
 * @note Groups start at columns 0, 4 and 2 (bonus, special, main), or 0, 2 and 1 in mode 1.
 * @hazard The write index is not bounded: owning more rows than a group has columns spills into later columns and, past column 5, into the panel fields after `values`.
 */
void Equip_LoadEquipmentSelections(s32 player) {
    struct LoadoutWeaponItem *source;
    PlayerSettings *record;
    s32 column;
    s32 count;
    s32 slot;
    s32 i;

    if (g_equipmentAndResultsScreen->panels[player].mode == 0) {
        return;
    }
    record = &g_playerSettings[player];
    for (column = 0; column < 8; column++) {
        if (g_equipmentAndResultsScreen->panels[player].mode == 1) {
            switch (column) {
            case 1:
                source = g_loadoutBonusWeaponItems;
                count = 4;
                slot = 0;
                break;
            case 4:
                source = g_loadoutSpecialWeaponItems;
                count = 3;
                slot = 2;
                break;
            case 5:
                source = g_loadoutWeaponItems;
                count = 8;
                slot = 1;
                break;
            default:
                continue;
            }
        } else {
            switch (column) {
            case 1:
                source = g_loadoutBonusWeaponItems;
                count = 4;
                slot = 0;
                break;
            case 4:
                source = g_loadoutSpecialWeaponItems;
                count = 3;
                slot = 4;
                break;
            case 5:
                source = g_loadoutWeaponItems;
                count = 8;
                slot = 2;
                break;
            default:
                continue;
            }
        }
        for (i = 0; i < count; i++) {
            if (record->weapons[source[i].weapon] == 1) {
                g_equipmentAndResultsScreen->panels[player].values[slot++] = i;
            }
        }
    }
}


/**
 * Turns the column choices of every mode 2 player into owned weapons and loadout levels.
 * @behavior For each of the four players that is enabled and in mode 2, clears all 22 weapon flags and levels, marks the weapon of columns 0-4 owned at levels 1 to 5 by rising column, then marks weapon 0 owned at level 0.
 */
void Equip_ApplySelectedPlayerLoadouts(void) {
    PlayerSettings *record;
    struct LoadoutWeaponItem *source;
    struct LoadoutWeaponItem *row;
    s32 level;
    s32 item;
    s32 i;
    s32 column;

    for (i = 0; i < 4; i++) {
        record = &g_playerSettings[i];
        if (record->enabled != 1) {
            continue;
        }
        if (g_equipmentAndResultsScreen->panels[i].mode != 2) {
            continue;
        }
        for (column = 0; column < 22; column++) {
            record->weapons[column] = 0;
            record->loadoutLevels[column] = 0;
        }
        for (column = 0; column < 6; column++) {
            switch (column) {
            case 0:
            case 1:
                source = g_loadoutBonusWeaponItems;
                level = column + 1;
                break;
            case 4:
                source = g_loadoutSpecialWeaponItems;
                level = 4;
                break;
            case 2:
            case 3:
                source = g_loadoutWeaponItems;
                level = column + 3;
                break;
            default:
                continue;
            }
            item = source[g_equipmentAndResultsScreen->panels[i].values[column]].weapon;
            row = source + g_equipmentAndResultsScreen->panels[i].values[column];
            record->weapons[item] = 1;
            record->loadoutLevels[row->weapon] = level;
        }
        record->weapons[0] = 1;
        record->loadoutLevels[0] = 0;
    }
}

/* unit G_EQUIPMENTSELECTIONRETAINEDDATA.CPP */
#if defined(VERSION_US_REV1)
unsigned int g_GEquipmentselectionretaineddataWords[3] = {
    0x00000000, 0x00000010, 0x00000008,
};
#endif

#ifdef VERSION_EU
const unsigned int g_equipmentSelectionRetainedData[3] = {
    0x4B6A5B31, 0x4B005B72, 0x4A0A6744,
};
#endif
#ifdef VERSION_US
const unsigned int g_equipmentSelectionRetainedData[3] = {
    0x73520000, 0x00000000, 0x0F000A00,
};
#endif

/* unit FRONTEND_CONFIRMEQUIPMENTSELECTION.CPP */
/**
 * Locks in one player's equipment and, when no panel is still open, starts leaving the screen.
 * @behavior Acts only on an open panel with column 5 selected: sets it confirmed, marks its overlay slot, shows its column widgets and stops the preview update. Once no panel is open, applies all loadouts and sets the screen to state 5 with timer 4.
 * @param element unused.
 * @param eventId unused.
 * @param event event word; the low 16 bits are the player index.
 * @return always 0.
 * @note The next screen is 20, 15 or 10 for controller modes 0, 2 and 3.
 * @note In other controller modes the next screen value is left unchanged.
 */
s32 Frontend_ConfirmEquipmentSelection(void *element, void *eventId, s32 event) {
    u8 *settings;
    s32 player;
    s32 i;
    s32 delay;
    FourPlayerResultsScreen *screen;
    player = event & 0xFFFF;
    MarkMenuEventHandled();
    if (g_equipmentAndResultsScreen->panels[player].state != 1) return 0;
    if (g_equipmentAndResultsScreen->panels[player].selection != 5) return 0;
    {
        g_equipmentAndResultsScreen->panels[player].state = 2;
        SmpOverlay_SetSlotValue(g_equipmentAndResultsScreen->menu, player, 1);
        for (i = 0; i < 6; i++) {
            Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentOptionWidgetIds[player][i].value), 1);
        }
        Key_FindKeyIndex(g_gameSettings.playerSettings[player].character);
        settings = (u8 *)&g_equipmentAndResultsScreen->panels[player].previewTransform;
        {
            void *panel = settings;
            settings = (u8 *)g_playerSettings;
            Preview_SetPreviewTransformUpdate(panel, 0);
        }
        if (Frontend_CountActiveEquipmentPanels() != 0) return 0;
        {
            Equip_ApplySelectedPlayerLoadouts();
            screen = g_equipmentAndResultsScreen;
            screen->state = 5;
            screen->timer = 4;
            switch (settings[(u8 *)&g_gameSettings.controllerMode -
                             (u8 *)g_gameSettings.playerSettings]) {
            case 0: delay = 20; break;
            case 3: delay = 10; break;
            case 2: delay = 15; break;
            default: return 0;
            }
            screen->next = delay;
        }
    }
    return 0;
}
