#include "Frontend/menuimage.h"
#include "Frontend/archivedata.h"
#include "Frontend/results_player_panels.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/menu_image.h"
#include "Frontend/equip.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit MENU_IMAGE.CPP */
/**
 * Rebuilds each player's owned weapons from the chosen character.
 * @behavior Clears all 22 weapon flags of the four players. For each enabled player, marks the weapons listed in the character model's eight slots (ids 1219 and up) and presets the equipment columns from them.
 * @hazard Slot ids are not bounded above; one of 1241 or more writes past the weapon flags.
 */
void Frontend_ResetEquipmentFromCharacter(void) {
    PlayerSettings *record;
    struct Character *model;
    s32 id;
    s32 i;
    s32 player;

    for (player = 0; player < 4; player++) {
        record = &g_playerSettings[player];
        for (i = 0; i < 22; i++) {
            record->weapons[i] = 0;
        }
        if (record->enabled == 1) {
            model = Scene_FindActorDefinition(&g_world, 11, record->character);
            for (i = 0; i < 8; i++) {
                id = model->loadout[i];
                if (id >= 1219) {
                    record->weapons[id - 1219] = 1;
                }
            }
            Equip_LoadEquipmentSelections(player);
        }
    }
}

/**
 * Counts the equipment panels still open for editing.
 * @behavior Reads the four panels of the equipment screen, which MUST be allocated.
 * @return 0 to 4 panels in state 1.
 */
s32 Frontend_CountActiveEquipmentPanels(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_equipmentAndResultsScreen->panels[i].state == 1) {
            count++;
        }
    }
    return count;
}

/**
 * Puts a player's equipment cursor on a column.
 * @behavior Shows the column's primary widget (column 5 has none), sets flag 0x40 and alpha 150 on its secondary widget, stores the column and redraws its choice.
 * @param player player index, 0 to 3.
 * @param column column to select, 0 to 5.
 */
void Frontend_SelectEquipmentColumn(s32 player, s32 column) {
    struct MenuWidget *item;

    if (column != 5) {
        item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPrimaryWidgetIds[player][column].value);
        Widget_SetWidgetFlag08(item, 1);
    }
    item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][column].value);
    Widget_SetWidgetFlag40(item, 1);
    item->alpha = 150;
    g_equipmentAndResultsScreen->panels[player].selection = column;
    Equip_ShowEquipChoice(player, column, g_equipmentAndResultsScreen->panels[player].values[column]);
}

/**
 * Releases the equipment screen and hands input back.
 * @behavior Frees the screen block, nulls the global pointer, activates controller handling and clears the menu model flag (by passing mode 2).
 * @return always 0.
 */
s32 Frontend_FreeEquipmentScreen(void) {
    Cache_FreeMemory(g_equipmentAndResultsScreen);
    g_equipmentAndResultsScreen = 0;
    Tsmos_ActivateControllerState();
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/**
 * Puts an open panel back to the weapons its player already owns.
 * @behavior On event kind 3 with value 0 for an open panel, marks the event handled, reloads the owned selections, redraws all six columns and then the selected one, and plays sound 3708.
 * @param first unused.
 * @param second unused.
 * @param event event word; low 16 bits are the player index, high 16 bits the event kind.
 * @param held event value; only 0 acts.
 * @return always 0.
 */
s32 Frontend_RestoreEquipmentSelections(void *first, void *second, u32 event, s32 held) {
    s32 index;
    s32 i;

    index = event & 0xFFFF;
    if (g_equipmentAndResultsScreen->panels[index].state != 1) {
        return 0;
    }
    if ((event >> 16) != 3) {
        return 0;
    }
    if (held != 0) {
        return 0;
    }
    MarkMenuEventHandled();
    Equip_LoadEquipmentSelections(index);
    for (i = 0; i < 6; i++) {
        Equip_ShowEquipChoice(index, i, g_equipmentAndResultsScreen->panels[index].values[i]);
    }
    Equip_ShowEquipChoice(index, g_equipmentAndResultsScreen->panels[index].selection,
                  g_equipmentAndResultsScreen->panels[index].values[g_equipmentAndResultsScreen->panels[index].selection]);
    SoundElement_PlayFlatSound(3708);
    return 0;
}

/**
 * Moves an open panel to the previous column.
 * @behavior Marks the event handled. When the value is 1 and the panel is open with a nonzero mode, plays sound 3707 and steps the cursor back.
 * @param first unused.
 * @param second unused.
 * @param slot player index; only the low 16 bits are used.
 * @param active event value; only 1 acts.
 * @return always 0.
 */
s32 Frontend_SelectPreviousEquipmentColumn(void *first, void *second, s32 slot, s32 active) {
    u16 index;

    MarkMenuEventHandled();
    if (active == 1) {
        index = slot;
        if (g_equipmentAndResultsScreen->panels[index].mode != 0 && g_equipmentAndResultsScreen->panels[index].state == active) {
            SoundElement_PlayFlatSound(3707);
            Equip_MoveEquipmentColumn(index, 1);
            return 0;
        }
    }
    return 0;
}

/**
 * Moves an open panel to the next column.
 * @behavior Marks the event handled. When the value is 1 and the panel is open with a nonzero mode, plays sound 3707 and steps the cursor forward.
 * @param first unused.
 * @param second unused.
 * @param slot player index; only the low 16 bits are used.
 * @param active event value; only 1 acts.
 * @return always 0.
 */
s32 Frontend_SelectNextEquipmentColumn(void *first, void *second, s32 slot, s32 active) {
    u16 index;

    MarkMenuEventHandled();
    if (active == 1) {
        index = slot;
        if (g_equipmentAndResultsScreen->panels[index].mode != 0 && g_equipmentAndResultsScreen->panels[index].state == active) {
            SoundElement_PlayFlatSound(3707);
            Equip_MoveEquipmentColumn(index, -1);
            return 0;
        }
    }
    return 0;
}

/**
 * Steps the selected column to its previous item.
 * @behavior Marks the event handled. When the value is 1 and the panel is open in mode 2, plays sound 3707 and cycles the choice by -1.
 * @param first unused.
 * @param second unused.
 * @param slot player index; only the low 16 bits are used.
 * @param active event value; only 1 acts.
 * @return always 0.
 */
s32 Frontend_SelectPreviousEquipmentChoice(void *first, void *second, s32 slot, s32 active) {
    u16 index;

    MarkMenuEventHandled();
    if (active == 1) {
        index = slot;
        if (g_equipmentAndResultsScreen->panels[index].mode == 2 && g_equipmentAndResultsScreen->panels[index].state == active) {
            SoundElement_PlayFlatSound(3707);
            Equip_CycleEquipmentChoice(index, -1);
            return 0;
        }
    }
    return 0;
}

/**
 * Steps the selected column to its next item.
 * @behavior Marks the event handled. When the value is 1 and the panel is open in mode 2, plays sound 3707 and cycles the choice by 1.
 * @param first unused.
 * @param second unused.
 * @param slot player index; only the low 16 bits are used.
 * @param active event value; only 1 acts.
 * @return always 0.
 */
s32 Frontend_SelectNextEquipmentChoice(void *first, void *second, s32 slot, s32 active) {
    u16 index;

    MarkMenuEventHandled();
    if (active == 1) {
        index = slot;
        if (g_equipmentAndResultsScreen->panels[index].mode == 2 && g_equipmentAndResultsScreen->panels[index].state == active) {
            SoundElement_PlayFlatSound(3707);
            Equip_CycleEquipmentChoice(index, 1);
            return 0;
        }
    }
    return 0;
}

/**
 * Backs out one step of a player's equipment selection.
 * @behavior Marks the event handled. An open panel sets the screen to leave (state 5, timer 4, next screen 7). A confirmed panel is unconfirmed, restarts its preview update and reopens.
 * @param a unused.
 * @param b unused.
 * @param player event word; the low 16 bits are the player index.
 * @return always 0.
 */
int Frontend_CancelEquipmentSelection(int a,int b,unsigned int player) {
 MarkMenuEventHandled();player &= 0xFFFF;
 switch(g_equipmentAndResultsScreen->panels[player].state) {
 case 1:g_equipmentAndResultsScreen->state=5;g_equipmentAndResultsScreen->timer=4;g_equipmentAndResultsScreen->next=7;break;
 case 2:g_equipmentAndResultsScreen->panels[player].state=0;SmpOverlay_SetSlotValue(g_equipmentAndResultsScreen->menu,player,0);Preview_SetPreviewTransformUpdate(g_equipmentAndResultsScreen->panels[player].previewTransform,1);Equip_ActivateEquipmentPanel(player);break;
 }
 return 0;
}

/**
 * Routes an equipment screen event to its handler from the equipment table.
 * @behavior Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A null handler ends the table.
 * @param eventTarget widget the event targets; MUST NOT be null when a row matches the event.
 * @param eventId event identifier to match.
 * @param eventCode first event argument, passed through.
 * @param eventValue second event argument, passed through.
 * @param repeatCount third event argument, passed through.
 * @return the handler's result, or 0 when no row matches or the table is empty.
 */
s32 Frontend_DispatchEquipmentEvent(void *eventTarget, s32 eventId, s32 eventCode, s32 eventValue, s32 repeatCount) {
    EquipmentEventHandler *entry;
    s32 index;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;
    MenuWidget *actor;

    if (g_equipmentEventHandlers != 0) {
        wildcard = 30000;
        entry = &g_equipmentEventHandlers;
        index = 0;
        do {
            if (g_equipmentEventIds[index][0] == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_equipmentEventActorKinds[index][0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*entry)(eventTarget, eventId, eventCode, eventValue, repeatCount);
                }
            }
            entry += 3;
            index++;
        } while (*entry != 0);
    }
    return 0;
}

#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Common/weapon_marker_and_profile_views.h"
/**
 * Draws a menu's sprite at its current animation frame while it is animating.
 * @behavior When `state` is 1, sets up text rendering and geometry preset 21, sets the tint as environment colour and draws the sprite at the position held in g_fallbackScreenMessageEmitter, scaled for the video mode. Otherwise draws nothing.
 * @param menu menu image state; MUST NOT be null.
 * @note The 9 by 4 sprite scale is widened for video modes 1 and 2.
 */
void Frontend_DrawMenuImage(MenuImageState *menu) {
    s32 frame;
    float b, a;
    float *screen;
    if (menu->state == 1) {
        frame = menu->frame;
        screen = g_fallbackScreenMessageEmitter;
        OnScreen_SetupTextRendering();
        Geometry_SetModePreset(21);
        b = 1.0f;
        a = b;
        switch (g_frontendCurrentVideoModeIndex) {
        case 0:
            a = b;
            break;
        case 1:
            a = 1.6901408f;
            b = 1.6216216f;
            break;
        case 2:
            a = 1.6901408f;
            b = 1.0810812f;
            break;
        }
        gDPSetEnvColor(g_displayListCursor++, (u8)menu->color[0], (u8)menu->color[1], (u8)menu->color[2], 0xFF);
        gDPSetPrimColor(g_displayListCursor++, 0, 0, 0xE0, 0, 0, 0xFF);
        OnScreen_DrawSpriteResource(menu->resource, frame, (s16)(s32)screen[169], (s16)(s32)screen[170],
                         a * 9.0f, b * 4.0f, 1);
    }
}

#if defined(VERSION_EU_X)
unsigned int k_menuImageFragment[3] = {
    0x000000FF, 0x00000000, 0x00000010,
};
#endif

#if defined(VERSION_DE)
unsigned int k_MenuImageEncodedWords[3] = {
    0x3FD85689, 0x3FCF914C, 0x3FD85689,
};
#endif
