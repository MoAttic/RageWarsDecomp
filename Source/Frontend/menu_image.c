#include "Frontend/menuimage.h"
#include "Frontend/archivedata.h"
#include "Frontend/equip_activateequipmentpanel.h"
#include "Frontend/widget_findwidgetatpoint.h"
#include "Render/rangenode.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/menu_image.h"

/* unit MENU_IMAGE.CPP */
/**
 * Clears the owned weapon flags of the four players and, for each enabled player, marks the weapons their character model carries and loads their selections.
 * @behavior Gives each enabled player the weapons their character carries and presets their equipment columns. Weapons of disabled players are cleared.
 */
void Frontend_ResetEquipmentFromCharacter(void) {
    Shared_PlayerSettingsRecord *record;
    struct Model *model;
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
                id = model->slots[i];
                if (id >= 1219) {
                    record->weapons[id - 1219] = 1;
                }
            }
            Equip_LoadEquipmentSelections(player);
        }
    }
}

/**
 * Counts the equipment panels that are in state 1.
 * @return the number of active panels.
 * @behavior Returns how many equipment panels are currently open for editing.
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
 * Moves a player's cursor to a column: shows its widgets, highlights its label, stores the selection and redraws the column's choice.
 * @param player index of the player whose cursor moves.
 * @param column column to select, 5 skips the primary widget.
 * @behavior Moves the player's cursor to the given equipment column, highlights it and shows its current choice.
 */
void Frontend_SelectEquipmentColumn(s32 player, s32 column) {
    struct ResourceSmpFlickerCreateFlickerWidget *item;

    if (column != 5) {
        item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPrimaryWidgetIds[player][column].value);
        Widget_SetWidgetFlag08(item, 1);
    }
    item = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentSecondaryWidgetIds[player][column].value);
    Widget_SetWidgetFlag40(item, 1);
    item->value = 150;
    g_equipmentAndResultsScreen->panels[player].selection = column;
    Equip_ShowEquipChoice(player, column, g_equipmentAndResultsScreen->panels[player].values[column]);
}

/**
 * Frees the equipment screen, reactivates the controller state and sets the menu model flag to 2.
 * @return always zero.
 * @behavior Closes the equipment screen, releases its memory and returns control to the menu.
 */
s32 Frontend_FreeEquipmentScreen(void) {
    Cache_FreeMemory(g_equipmentAndResultsScreen);
    g_equipmentAndResultsScreen = 0;
    Tsmos_ActivateControllerState();
    Tsmos_SetMenuModelFlag(2);
    return 0;
}

/**
 * For an active panel on event type 3 with value 0, reloads the player's owned selections, redraws all six columns and plays a sound.
 * @param first unused.
 * @param second unused.
 * @param event event word, low 16 bits the player index and high 16 bits the event kind.
 * @param held event value, only 0 acts.
 * @return always zero.
 * @behavior Puts an open panel back to the weapons its player owns, redraws every column and plays a sound.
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
 * When the event value is 1 and the panel has a mode and is active, plays a sound and moves its column cursor back.
 * @param first unused.
 * @param second unused.
 * @param slot player index.
 * @param active event value, only 1 acts.
 * @return always zero.
 * @behavior Moves an active panel's cursor to the previous column with a sound. Inactive panels ignore the press.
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
 * When the event value is 1 and the panel has a mode and is active, plays a sound and moves its column cursor forward.
 * @param first unused.
 * @param second unused.
 * @param slot player index.
 * @param active event value, only 1 acts.
 * @return always zero.
 * @behavior Moves an active panel's cursor to the next column with a sound. Inactive panels ignore the press.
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
 * When the event value is 1 and the panel is active in mode 2, plays a sound and steps its choice back.
 * @param first unused.
 * @param second unused.
 * @param slot player index.
 * @param active event value, only 1 acts.
 * @return always zero.
 * @behavior Steps the highlighted column back to its previous item with a sound. It only acts on an active panel in loadout mode.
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
 * When the event value is 1 and the panel is active in mode 2, plays a sound and steps its choice forward.
 * @param first unused.
 * @param second unused.
 * @param slot player index.
 * @param active event value, only 1 acts.
 * @return always zero.
 * @behavior Steps the highlighted column to its next item with a sound. It only acts on an active panel in loadout mode.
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
 * Cancels a player's equipment step: from the active state it schedules the screen exit, from the confirmed state it reopens the player's panel.
 * @param a unused.
 * @param b unused.
 * @param player event word whose low 16 bits give the player index.
 * @return always zero.
 * @behavior Backs out of a player's equipment step. An open panel starts leaving the screen and a confirmed panel opens again for editing.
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
 * Calls the equipment handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param eventTarget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventCode first event argument passed to the handler.
 * @param eventValue second event argument passed to the handler.
 * @param repeatCount third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes an equipment screen event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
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
            if (g_equipmentEventIds[index].value == eventId) {
                actor = eventTarget;
                actor_kind = actor->resource;
                table_kind = g_equipmentEventActorKinds[index].value;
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
 * Draws a menu's title sprite at its animation frame with the menu's tint, scaled for the current video mode, while the menu image state is 1.
 * @param menu menu image state to draw.
 * @behavior Draws the menu's title sprite at the current animation frame, tinted and scaled for the video mode. Nothing is drawn unless the menu image is showing.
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
