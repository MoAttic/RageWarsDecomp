#include "Common/menu_screen_setup.h"
#include "Render/material_color_and_fog_views.h"
#include "Render/rangenode.h"
#include "Frontend/controllerpak_message_pool.h"
#include "Engine/Audio/T2SoundElement.h"

/* unit MENU.CPP */
/* Enables mode 1 through Tsmos_SetMenuModelFlag, places the menu model at (17, -10, -50) with uniform scale 0.14, zero rotation and a (0, 5, 0) offset, then issues request 0xE78 through SoundElement_PlayFlatSound; returns zero. */

/**
 * Sets the scale, position, rotation and speed of the selection menu model preview and plays a sound.
 * @return always zero.
 * @behavior Places and spins the selection menu preview model at its fixed pose and plays the menu sound.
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
    Frontend_InitModelPreviewTransform(((FrontendPreviewMenuView *) g_profileStatisticsScreen)->model, 0, scale.words, position.words);
    Frontend_SetPreviewRotation(((FrontendPreviewMenuView *) g_profileStatisticsScreen)->model, rotation.words);
    Frontend_SetPreviewRotationSpeed(((FrontendPreviewMenuView *) g_profileStatisticsScreen)->model, offset.words);
    SoundElement_PlayFlatSound(3704);
    return 0;
}

#include "types.h"
#include "Preview/preview.h"
#include "menu.h"
/**
 * On draw event 1 in phase 3, draws the screen's model once in fill mode at alpha 210 with a full screen scissor, then restores the fill state.
 * @param window unused window.
 * @param item unused item.
 * @param event draw event, only 1 acts.
 * @return always zero.
 * @behavior Draws the screen's model behind the menu on the draw event, semi transparent and clipped to the full screen. Other events draw nothing.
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
 * On event 3 with value 0, advances the active slot, shows its unlocked entries, refreshes the statistics and focus label and clears the focus.
 * @param first unused.
 * @param second unused.
 * @param event event word whose high 16 bits give the event kind.
 * @param value event value, only 0 acts.
 * @return always zero.
 * @behavior Switches the menu to the next profile slot when the next control is pressed, then refreshes the unlocked entries, statistics and label.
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
 * Marks the event handled and puts the selection menu into its exit phase.
 * @return always zero.
 * @behavior Consumes the event and starts the selection menu's exit.
 */
s32 Menu_BeginSelectionMenuExit(void) {
    MarkMenuEventHandled();
    g_profileStatisticsScreen->menuPhase = 5;
    g_profileStatisticsScreen->reservedWord = 4;
    return 0;
}

/**
 * Marks the menu event as handled.
 * @return always zero.
 * @behavior Swallows the event so no other handler sees it.
 */
s32 Menu_ConsumeSelectionMenuEvent(void) {
    MarkMenuEventHandled();
    return 0;
}

/**
 * Calls the selection menu handler whose event matches and whose actor kind equals the widget's resource or the 30000 wildcard.
 * @param actor widget the event targets.
 * @param event event identifier to match.
 * @param eventValue first event argument passed to the handler.
 * @param eventData second event argument passed to the handler.
 * @param eventContext third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Routes a selection menu event to the first handler that matches it for this widget. Handlers that name the wildcard kind accept any widget.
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
