#include "Common/screen.h"
#include "types.h"
#include "Render/material_color_and_fog_views.h"
#include "Render/rangenode.h"
#include "Frontend/menu_image.h"
#include "Frontend/results_player_panels.h"
#include "Frontend/player.h"
#include "Common/player_join_requests.h"
#include "Frontend/controllerpak_message_pool.h"
#include "Engine/Audio/T2SoundElement.h"

/* unit PLAYER.CPP */
#include "Frontend/widget_findwidgetatpoint.h"
#include "Common/widget_tree.h"
#include "Frontend/frontend.h"
#include "Preview/preview.h"
#include "Frontend/frontend_drawmodelpreview.h"
#include "menu.h"
#include "Menu/menu.h"
#include "Common/self.h"
#include "Frontend/equip.h"
#include "Frontend/model.h"
#include "Frontend/node.h"
#include "Frontend/widget.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)

#endif

const float g_playerResultsRodataFloats[7] = {
    0.0035f, 5.0f, -1.0e+02f, 28.0f, 12.0f, -3.0f,
    -18.0f,
};



/**
 * Builds the four-player equipment and results screen with a panel per player and a model preview for each enabled one.
 * @behavior Allocates g_equipmentAndResultsScreen, creates its overlay, panels, title and message flicker, offsets both side arrows off screen for a four-frame slide, resets equipment from each character, activates enabled panels and deactivates controller input.
 * @param window root widget of the screen.
 * @return always 0.
 * @note Widget resource ids differ on the German and EU-X builds.
 */
s32 Player_CreateFourPlayerResults(void *window) {
#if defined(VERSION_DE)
    /**
     * Widget resource ids of the four player results screen for this language build.
     * @behavior Screen creation MUST use them to look up its slot, arrow, title and message widgets.
     */
    enum { slotResource = 198, leftResource = 204, rightResource = 244,
           titleResource = 201, messageResource = 199 };
#elif defined(VERSION_EU_X)
    /**
     * Widget resource ids of the four player results screen for this language build.
     * @behavior Screen creation MUST use them to look up its slot, arrow, title and message widgets.
     */
    enum { slotResource = 204, leftResource = 210, rightResource = 250,
           titleResource = 207, messageResource = 205 };
#else
    /**
     * Widget resource ids of the four player results screen for this language build.
     * @behavior Screen creation MUST use them to look up its slot, arrow, title and message widgets.
     */
    enum { slotResource = 200, leftResource = 206, rightResource = 246,
           titleResource = 203, messageResource = 201 };
#endif
    s32 player;
    s32 delta;
    struct FourPlayerResultsScreen *screen;
    MenuWidget *widget;
    MenuWidget *bar;
    s32 row;
    SetupModelVector scale;
    PlayerSettings *config;

    g_equipmentAndResultsScreen = Cache_AllocateMemory(sizeof(struct FourPlayerResultsScreen));
    g_equipmentAndResultsScreen->window = window;
    g_equipmentAndResultsScreen->menu = SmpOverlay_CreateOverlayNode(window, 4);
    SmpOverlay_ShowSlotById(window, 0, slotResource);
    SmpOverlay_ShowSlotById(window, 1, slotResource);
    SmpOverlay_ShowSlotById(window, 2, slotResource);
    SmpOverlay_ShowSlotById(window, 3, slotResource);
    scale.value.x = g_fourPlayerBadgeScale;
    scale.value.y = g_fourPlayerBadgeScale;
    scale.value.z = g_fourPlayerBadgeScale;
    for (player = 0; player < 4; player++) {
        PlayerSettings *config;
        g_equipmentAndResultsScreen->panels[player].state = 0;
        g_equipmentAndResultsScreen->panels[player].selection = 5;
        bar = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPanelWidgetIds[player][1].value);
        g_equipmentAndResultsScreen->panels[player].item = bar;
        bar->alpha = 100;
        Widget_SetWidgetFlag08(bar, 0);
        widget = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPanelWidgetIds[player][0].value);
        widget->alpha = 110;
        config = &g_playerSettings[player];
        if (config->enabled == 1) {
            row = Key_FindKeyIndex(config->character);
            scale.value.x = g_characterPortraitRecords[row].scale[player];
            scale.value.y = g_characterPortraitRecords[row].scale[player];
            scale.value.z = g_characterPortraitRecords[row].scale[player];
            Preview_InitModelPreview(&g_equipmentAndResultsScreen->panels[player], 9, config->character + 911, 75, 24000, scale.value, g_characterPortraitRecords[row].position[player], g_characterPortraitRecords[row].distance[player], g_characterPortraitRecords[row].light[player]);
        }
    }
    g_equipmentAndResultsScreen->state = 1;
    g_equipmentAndResultsScreen->timer = 4;
    g_equipmentAndResultsScreen->leftArrow = Node_FindWidgetByResourceId(window, leftResource);
    g_equipmentAndResultsScreen->leftArrow->x = (u16)g_equipmentAndResultsScreen->leftArrow->x - (u16)g_equipmentAndResultsScreen->leftArrow->width;
    g_equipmentAndResultsScreen->leftStep = g_equipmentAndResultsScreen->leftArrow->width / 4;
    delta = g_equipmentAndResultsScreen->leftArrow->width - g_equipmentAndResultsScreen->leftStep * 4;
    g_equipmentAndResultsScreen->leftArrow->x = (u16)g_equipmentAndResultsScreen->leftArrow->x + delta;
    g_equipmentAndResultsScreen->rightArrow = Node_FindWidgetByResourceId(window, rightResource);
    g_equipmentAndResultsScreen->rightArrow->x = (u16)g_equipmentAndResultsScreen->rightArrow->x + (u16)g_equipmentAndResultsScreen->rightArrow->width;
    g_equipmentAndResultsScreen->rightStep = g_equipmentAndResultsScreen->rightArrow->width / 4;
    delta = g_equipmentAndResultsScreen->rightArrow->width - g_equipmentAndResultsScreen->rightStep * 4;
    g_equipmentAndResultsScreen->rightArrow->x = (u16)g_equipmentAndResultsScreen->rightArrow->x - delta;
    Node_FindWidgetByResourceId(window, titleResource)->alpha = 110;
    g_equipmentAndResultsScreen->resource = SmpFlicker_CreateFlickerWidget(messageResource, 0xFF);
    widget = Node_FindWidgetByResourceId(window, messageResource);
    g_equipmentAndResultsScreen->message = widget;
    Widget_SetWidgetFlag08(widget, 0);
    screen = g_equipmentAndResultsScreen;
    for (player = 0; player < 4; player++) {
        config = &g_playerSettings[player];
        if (config->enabled == 1) {
            switch (config->character) {
            case 14:
            case 17:
            case 18:
                screen->panels[player].mode = 0;
                break;
            default:
                screen->panels[player].mode = 2;
                break;
            }
        }
    }
    Frontend_ResetEquipmentFromCharacter();
    for (player = 0; player < 4; player++) {
        config = &g_playerSettings[player];
        if (config->enabled == 1) {
            Equip_ActivateEquipmentPanel(player);
        }
    }
    g_equipmentAndResultsScreen->next = -1;
    Tsmos_DeactivateControllerState();
    return 0;
}

/**
 * Sets up the four badge previews and reveals the widgets of every enabled player.
 * @behavior Sets the menu model flag to 1, initialises four badges with no model and a random starting yaw spun about Y, shows each enabled player's widget, selects its equipment column (5 for mode 0, else 0) and plays sound 3704.
 * @return always 0.
 */
s32 Player_StartFourPlayerResults(void) {
    SetupModelVector scale;
    SetupModelVector position;
    SetupModelVector rotation;
    SetupModelVector angularVelocity;
    struct FourPlayerResultsScreen *screen;
    MenuWidget *widget;
    s32 i;
    s32 baseAngle;
    s32 badgeOffset;
    PlayerSettings *config;
    Tsmos_SetMenuModelFlag(1);
    i = 0;
    badgeOffset = ((char *)&((struct FourPlayerResultsScreen *)0)->badges - (char *)0);
#if defined(VERSION_EU)
    scale.value.x = g_playerResultsRodataFloats[0];
    scale.value.y = g_playerResultsRodataFloats[0];
    scale.value.z = g_playerResultsRodataFloats[0];
#else
    scale.value.x = g_fourPlayerBadgeCardScale;
    scale.value.y = g_fourPlayerBadgeCardScale;
    scale.value.z = g_fourPlayerBadgeCardScale;
#endif
    rotation.value.x = 0;
    rotation.value.y = 0;
    rotation.value.z = 0;
    angularVelocity.value.x = 0;
    angularVelocity.value.z = 0;
    position.value.x = 0;
    position.value.y = 0;
    angularVelocity.value.y = g_fourPlayerBadgeAngularVelocity;
    position.value.z = g_fourPlayerBadgeDepth;
    baseAngle = i;
    for (; i < 4; i++) {
        switch (i) {
        case 0:
            position.value.y = g_fourPlayerBadgeBaseY;
            break;
        case 1:
#if defined(VERSION_EU)
            position.value.y = g_playerResultsRodataFloats[4];
#else
            position.value.y = g_fourPlayerBadgeLowerRowY;
#endif
            break;
        case 2:
            position.value.y = g_fourPlayerBadgeUpperY;
            break;
        case 3:
            position.value.y = g_fourPlayerBadgeLowerY;
            break;
        }
        rotation.value.y = (f32)(baseAngle + Graphu64_NextRandom() % 10);
        baseAngle += 45;
        Frontend_InitModelPreviewTransform((u8 *)g_equipmentAndResultsScreen + badgeOffset, 0, scale.words, position.words);
        Frontend_SetPreviewRotation((u8 *)g_equipmentAndResultsScreen + badgeOffset, rotation.words);
        Frontend_SetPreviewRotationSpeed((u8 *)g_equipmentAndResultsScreen + badgeOffset, angularVelocity.words);
        badgeOffset += sizeof(g_equipmentAndResultsScreen->badges[0]);
    }
    for (i = 0; i < 4; i++) {
        config = &g_playerSettings[i];
        if (config->enabled == 1) {
            widget = Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_fourPlayerResultsWidgetIds[i * 38]);
            Widget_SetWidgetFlag40(widget, 0);
            widget->alpha = 35;
            screen = g_equipmentAndResultsScreen;
            switch (screen->panels[i].mode) {
            case 0:
                Frontend_SelectEquipmentColumn(i, screen->panels[i].selection = 5);
                break;
            case 1:
                screen->panels[i].selection = 0;
                Frontend_SelectEquipmentColumn(i, 0);
                break;
            case 2:
                screen->panels[i].selection = 0;
                Frontend_SelectEquipmentColumn(i, 0);
                break;
            }
        }
    }
    SoundElement_PlayFlatSound(3704);
    return 0;
}

/**
 * Advances the four-player results screen state machine by one frame.
 * @behavior State 1 slides the arrows in, then starts the message flicker; 4 waits for it to finish; 3 activates controller input; 5 hides the panels; 2 slides the arrows out, then switches to the screen stored in next. Plays sounds 3704 and 3705.
 * @return always 0.
 */
s32 Player_UpdateFourPlayerResults(void) {
    s32 i;
    s32 player;
    s32 left;
    s32 timer;
    struct FourPlayerResultsScreen *screen;
    switch (g_equipmentAndResultsScreen->state) {
    case 1:
        g_equipmentAndResultsScreen->leftArrow->x = (u16)g_equipmentAndResultsScreen->leftArrow->x + (u16)g_equipmentAndResultsScreen->leftStep;
        g_equipmentAndResultsScreen->rightArrow->x = (u16)g_equipmentAndResultsScreen->rightArrow->x - (u16)g_equipmentAndResultsScreen->rightStep;
        g_equipmentAndResultsScreen->timer--;
        if (g_equipmentAndResultsScreen->timer <= 0) {
            SoundElement_PlayFlatSound(3705);
            Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->message, 1);
            SmpFlicker_StartFlicker(g_equipmentAndResultsScreen->resource, 4);
            g_equipmentAndResultsScreen->state = 4;
            g_equipmentAndResultsScreen->timer = 4;
        }
        break;
    case 2:
        g_equipmentAndResultsScreen->leftArrow->x = (u16)g_equipmentAndResultsScreen->leftArrow->x - (u16)g_equipmentAndResultsScreen->leftStep;
        g_equipmentAndResultsScreen->rightArrow->x = (u16)g_equipmentAndResultsScreen->rightArrow->x + (u16)g_equipmentAndResultsScreen->rightStep;
        g_equipmentAndResultsScreen->timer--;
        if (g_equipmentAndResultsScreen->timer <= 0) {
            g_equipmentAndResultsScreen->state = 3;
            MarkMenuEventHandled();
            SmXlate_SwitchScreen(g_equipmentAndResultsScreen->next);
            return 0;
        }
        break;
    case 3:
        Tsmos_ActivateControllerState();
        return 0;
    case 4:
        screen = g_equipmentAndResultsScreen;
        timer = screen->timer;
        left = timer - 1;
        if (left >= 0) {
            left = timer - (timer < left ^ 1);
        } else {
            left = 0;
        }
        screen->timer = left;
        if (g_equipmentAndResultsScreen->timer <= 0) {
            if (SmpFlicker_IsFlickerIdle(g_equipmentAndResultsScreen->resource)) {
                SmpFlicker_RestoreFlickerValue(g_equipmentAndResultsScreen->resource);
                g_equipmentAndResultsScreen->state = 3;
            }
        }
        return 0;
    case 5:
        SoundElement_PlayFlatSound(3704);
        g_equipmentAndResultsScreen->state = 2;
        g_equipmentAndResultsScreen->timer = 4;
        Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->message, 0);
        for (player = 0; player < 4; player++) {
            for (i = 0; i < 5; i++) {
                Widget_SetWidgetFlag08(Node_FindWidgetByResourceId(g_equipmentAndResultsScreen->window, g_equipmentPrimaryWidgetIds[player][i].value), 0);
            }
            Widget_SetWidgetFlag08(g_equipmentAndResultsScreen->panels[player].item, 0);
        }
        break;
    case 6:
    case 7:
        break;
    }
    return 0;
}

/**
 * Draws every player's preview and badge inside that player's quarter of the screen.
 * @behavior Acts only on event 1 in screen state 3. Appends scissor commands to the display list, draws the preview of each panel in state 1 or 2, restores the full scissor, then draws the badges of state 1 panels with the menu model fill at alpha 150.
 * @param window unused.
 * @param item unused.
 * @param event menu event; only 1 draws.
 * @return always 0.
 */
s32 Player_DrawFourPlayerResults(void *window, void *item, s32 event) {
    s32 i;
    if (event == 1 && g_equipmentAndResultsScreen->state == 3) {
        g_menuModelFillEnabled = 0;
        g_menuModelFillColor[0] = 255.0f;
        g_menuModelFillColor[1] = 255.0f;
        g_menuModelFillColor[2] = 255.0f;
        g_menuModelFillColor[3] = 255.0f;
        for (i = 0; i < 4; i++) {
            if (g_equipmentAndResultsScreen->panels[i].state == 1 || g_equipmentAndResultsScreen->panels[i].state == 2) {
                gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, g_menuPlayerScissorRects[i].left, g_menuPlayerScissorRects[i].top, g_menuPlayerScissorRects[i].right, g_menuPlayerScissorRects[i].bottom);
                Preview_DrawModelPreview(&g_equipmentAndResultsScreen->panels[i]);
            }
        }
        gDPSetScissor(g_displayListCursor++, G_SC_NON_INTERLACE, 0, 0, SCREEN_WD - 1, SCREEN_HT - 1);
        for (i = 0; i < 4; i++) {
            if (g_equipmentAndResultsScreen->panels[i].state == 1 && Model_GetModelRecordCount(g_equipmentAndResultsScreen->badges[i]) != 0) {
                g_menuModelFillEnabled = 1;
                g_menuModelFillColor[3] = 150.0f;
#if defined(VERSION_DE)
                Frontend_DrawResultModelPreviewDe(g_equipmentAndResultsScreen->badges[i]);
#else
                Preview_DrawMenuModelItem(g_equipmentAndResultsScreen->badges[i]);
#endif
                g_menuModelFillEnabled = 0;
                g_menuModelFillColor[3] = 255.0f;
            }
        }
    }
    return 0;
}

#if defined(VERSION_US)
/**
 * Retained US data holding a text fragment and two words.
 * @behavior No code of this unit reads it; its bytes MUST stay in place.
 */
struct {
    /** Retained text fragment. @behavior MUST stay in place. */
    char text0[8];
    /** Retained run of US data. @behavior Its bytes MUST keep their place. */
    unsigned int words1[2];
} s_mitetText = {
    "RY_MITET",
    {
        0x00000400, 0x3F800000,
    },
};
#endif

/* Retained data for this translation unit. */
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US_REV1)
const float g_playerResultsRodataUnitFloat[1] = {
    1.0f,
};
#endif
