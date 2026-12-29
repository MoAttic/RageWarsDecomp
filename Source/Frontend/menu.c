#include "Common/menu_screen_setup.h"
#include "Render/material_color_and_fog_views.h"
#include "Render/rangenode.h"
#include "Frontend/controllerpak_message_pool.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Frontend/focus.h"
#include "Frontend/model.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* unit MENU.CPP */
/* Enables mode 1 through Tsmos_SetMenuModelFlag, places the menu model at (17, -10, -50) with uniform scale 0.14, zero rotation and a (0, 5, 0) offset, then issues request 0xE78 through SoundElement_PlayFlatSound; returns zero. */

/**
 * Poses the selection menu's preview model and plays its sound.
 * @behavior Sets the menu model flag to 1; gives the preview scale 0.14, position (17, -10, -50), zero rotation and rotation speed (0, 5, 0); then plays flat sound 3704.
 * @return always 0.
 */
s32 Menu_PositionSelectionMenuModel(void) {
    SetupModelVector scale;
    SetupModelVector position;
    SetupModelVector rotation;
    SetupModelVector offset;

    Tsmos_SetMenuModelFlag(1);
    scale.value.x = 0.14f;
    scale.value.y = 0.14f;
    scale.value.z = 0.14f;
    rotation.value.x = 0.0f;
    rotation.value.y = 0.0f;
    rotation.value.z = 0.0f;
    offset.value.x = 0.0f;
    offset.value.y = 5.0f;
    offset.value.z = 0.0f;
    position.value.x = 17.0f;
    position.value.y = -10.0f;
    position.value.z = -50.0f;
    Frontend_InitModelPreviewTransform(((StridedTable *) g_profileStatisticsScreen)->data, 0, scale.words, position.words);
    Frontend_SetPreviewRotation(((StridedTable *) g_profileStatisticsScreen)->data, rotation.words);
    Frontend_SetPreviewRotationSpeed(((StridedTable *) g_profileStatisticsScreen)->data, offset.words);
    SoundElement_PlayFlatSound(3704);
    return 0;
}

#include "types.h"
#include "Preview/preview.h"
#include "menu.h"
/**
 * Draws the selection menu's preview model on the draw event once the menu reaches phase 3.
 * @behavior On event 1 in menu phase 3, turns model fill off, sets the fill colour to opaque white and appends a full screen scissor to the display list. If the preview holds a model, draws it with fill on at alpha 210, then turns fill off and restores alpha 255.
 * @param window unused.
 * @param item unused.
 * @param event event number; only 1 draws.
 * @return always 0.
 * @note The full screen scissor is set even when there is no model, and is not restored.
 */
s32 Menu_DrawMenuBlockModel(void *window, void *item, s32 event) {
    if (event == 1 && g_profileStatisticsScreen->menuPhase == 3) {
        g_menuModelFillEnabled = 0;
        g_menuModelFillColor[0] = 255.0f;
        g_menuModelFillColor[1] = 255.0f;
        g_menuModelFillColor[2] = 255.0f;
        g_menuModelFillColor[3] = 255.0f;
        gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WD - 1, SCREEN_HT - 1);
        if (Model_GetModelRecordCount(&g_profileStatisticsScreen->record) != 0) {
            g_menuModelFillEnabled = 1;
            g_menuModelFillColor[3] = 210.0f;
            Preview_DrawMenuModelItem(&g_profileStatisticsScreen->record);
            g_menuModelFillEnabled = 0;
            g_menuModelFillColor[3] = 255.0f;
        }
    }
    return 0;
}

/**
 * Switches the selection menu to the next profile slot and redraws the profile's data.
 * @behavior When the event kind is 3 and the value is 0, marks the event handled, advances the active slot, shows its unlocked entries at alpha 110, refreshes the statistics and focus label and clears the focus. Otherwise does nothing.
 * @param first unused.
 * @param second unused.
 * @param event event word; the high 16 bits are the event kind.
 * @param value event value; only 0 acts.
 * @return always 0.
 */
s32 Menu_HandleNextProfileEvent(void *first, void *second, u32 event, s32 value) {
    if ((event >> 16) == 3 && value == 0) {
        MarkMenuEventHandled();
        Focus_AdvanceActiveSlot(&g_profileStatisticsScreen->activeSlot);
        Focus_ShowUnlockedEntries(110);
        Focus_RefreshProfileStatistics();
        Focus_RefreshUnlockedFocusLabel();
        g_profileStatisticsScreen->focus = 0;
    }
    return 0;
}

/**
 * Starts the selection menu's exit.
 * @behavior Marks the event handled, sets the menu phase to 5 and the transition timer to 4.
 * @return always 0.
 */
s32 Menu_BeginSelectionMenuExit(void) {
    MarkMenuEventHandled();
    g_profileStatisticsScreen->menuPhase = 5;
    g_profileStatisticsScreen->reservedWord = 4;
    return 0;
}

/**
 * Swallows a selection menu event.
 * @behavior Marks the menu event handled and changes nothing else.
 * @return always 0.
 */
s32 Menu_ConsumeSelectionMenuEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Routes a selection menu event to its handler from the selection menu handler table.
 * @behavior Calls the first handler whose row matches the event and has the widget's resource id or the 30000 wildcard; the handler's side effects apply. A row with a null handler ends the table.
 * @param actor widget the event targets; its `resource` is compared. MUST NOT be null when a row matches the event.
 * @param event event identifier to match.
 * @param eventValue first event argument, passed through.
 * @param eventData second event argument, passed through.
 * @param eventContext third event argument, passed through.
 * @return the handler's result, or 0 when no row matches or the table is empty.
 */
s32 Menu_DispatchSelectionMenuEvent(void *actor, s32 event, s32 eventValue, s32 eventData, s32 eventContext) {
    char *entry;
    s32 offset;
    s32 wildcard;
    s32 actor_kind;
    s32 table_kind;

    if (g_selectionMenuHandlers != 0) {
        wildcard = 30000;
        entry = (char *)&g_selectionMenuHandlers;
        offset = 0;
        do {
            if (((s32 *) (((char *) (&g_selectionMenuHandlerEvents)) + offset))[0] == event) {
                actor_kind = ((struct MenuWidget *) ((char *) actor))->resource;
                table_kind = ((s32 *) (((char *) (&g_selectionMenuHandlerKinds)) + offset))[0];
                if ((table_kind == actor_kind) || (table_kind == wildcard)) {
                    return (*(WidgetEventHandler *)entry)(actor, event, eventValue, eventData, eventContext);
                }
            }
            entry += sizeof(ResidentEventHandlerEntry);
            offset += 12;
        } while (*(WidgetEventHandler *)entry != 0);
    }
    return 0;
}
