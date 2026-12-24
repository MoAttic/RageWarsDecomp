#include "Common/rg.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ovlgame/scene_dispatchandrecyclequeuedtriggers.h"
#include "Menu/teammenu.h"
#include "Menu/menu_createmenufromparameters.h"
#include "Menu/Items/Character/character_symbols.h"
#include "Control/control.h"
#include "Menu/built_menu.h"
#include "Menu/Items/character.h"

#if defined(VERSION_DE)
/**
 * Handles input on the character selection row with preview model (German build).
 * @param widget Menu entry of the preview row, as an address.
 * @param menuContext Menu state holding the player and the controller input. MUST be valid, with a player that has
 * a profile.
 * @param owner Message list address that receives the next menu.
 * @return 1 when A confirms the choice, otherwise 0.
 * @behavior On A it starts the player's animation for the chosen character, plays its sound and opens
 * g_characterPreviewMenuRomResource. Otherwise left or right steps profile->character in 0 to 18 with wrap, remaps
 * it through the left or right choice table, updates the player and shows the preview model for selection 11 and
 * the chosen character.
 * @note The A test in the right choice remap can never be true, because A has already returned.
 */
s32 Items_HandleCharacterPreviewSelectionGerman(s32 widget, MenuBuildState *menuContext, s32 owner) {
    Player *rec = (Player *)menuContext->player;
    AiProfile *slot = rec->profile;
    if (Control_IsAButtonPressed(menuContext->input) != 0) {
        Player_StartPlayerAnimation(rec, slot->character);
        SoundElement_PlayFlatSound(g_characterPreviewStyleSounds[rec->state][0]);
        Menu_AllocateMenu(owner, menuContext, g_characterPreviewMenuRomResource);
        return 1;
    }
    slot->character = Menu_StepValue(menuContext, slot->character, 1, 0, 18, 1);
    if (Control_IsLeftPressed(menuContext->input) != 0) {
        slot->character = g_characterPreviewLeftChoices[slot->character][0];
    }
    if (Control_IsRightPressed(menuContext->input) != 0 || Control_IsAButtonPressed(menuContext->input) != 0) {
        slot->character = g_characterPreviewRightChoices[slot->character][0];
    }
    Player_StartPlayerAnimation(rec, slot->character);
    Menu_SelectPreviewModel(widget, 11, slot->character);
    return 0;
}
#endif
#if defined(VERSION_DE) || defined(VERSION_US)
#if defined(VERSION_DE)
/**
 * Shows the enabled or disabled label of a weapon toggle row (German build).
 * @param textRow Row whose entry index (value) names the toggle: 2 to 9. MUST be valid.
 * @return Always 0.
 * @behavior Reads g_gameSettings.menuToggles[0..6] for rows 2 to 8 and menuToggles[8] for row 9 (other rows act as
 * row 2) and points the row text at that weapon's enabled or disabled label.
 */
s32 Items_SelectToggleRowTextGerman(TextBoundsText *textRow) {
    s32 toggleRow;

    toggleRow = textRow->value;
    switch (toggleRow) {
    case 2:
    default:
        if (g_gameSettings.menuToggles[0] != 0) {
            textRow->text = &g_menuToggleChargeDartRifleEnabledText;
        } else {
            textRow->text = &g_menuToggleChargeDartRifleDisabledText;
        }
        break;
    case 3:
        if (g_gameSettings.menuToggles[1] != 0) {
            textRow->text = &g_menuToggleFirestormEnabledText;
        } else {
            textRow->text = &g_menuToggleFirestormDisabledText;
        }
        break;
    case 4:
        if (g_gameSettings.menuToggles[2] != 0) {
            textRow->text = &g_menuToggleAssaultRifleEnabledText;
        } else {
            textRow->text = &g_menuToggleAssaultRifleDisabledText;
        }
        break;
    case 5:
        if (g_gameSettings.menuToggles[3] != 0) {
            textRow->text = &g_menuTogglePlasmaRifleEnabledText;
        } else {
            textRow->text = &g_menuTogglePlasmaRifleDisabledText;
        }
        break;
    case 6:
        if (g_gameSettings.menuToggles[4] != 0) {
            textRow->text = &g_menuToggleCerebralBoreEnabledText;
        } else {
            textRow->text = &g_menuToggleCerebralBoreDisabledText;
        }
        break;
    case 7:
        if (g_gameSettings.menuToggles[5] != 0) {
            textRow->text = &g_menuToggleGrenadeLauncherEnabledText;
        } else {
            textRow->text = &g_menuToggleGrenadeLauncherDisabledText;
        }
        break;
    case 8:
        if (g_gameSettings.menuToggles[6] != 0) {
            textRow->text = &g_menuToggleScorpionLauncherEnabledText;
        } else {
            textRow->text = &g_menuToggleScorpionLauncherDisabledText;
        }
        break;
    case 9:
        if (g_gameSettings.menuToggles[8] != 0) {
            textRow->text = &g_menuToggleTorpedoLauncherEnabledText;
        } else {
            textRow->text = &g_menuToggleTorpedoLauncherDisabledText;
        }
        break;
    }
    return 0;
}
#endif
#endif
