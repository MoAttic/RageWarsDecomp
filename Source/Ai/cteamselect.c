#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Common/viewflags.h"
#include "Common/player_record_and_fragtag_views.h"
#include "Render/rangenode.h"
#include "Game/builddirectionmatrix.h"
#include "Weaponai/weaponai_drawredmarkerquad__weaponai.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "World/playerai_respawnfragtagplayer.h"
#include "Engine/Audio/channel.h"
#include "Cteamselect/player_resetplayerforround_data.h"
#include "Ai/Cteamselect/cteamselect_initteamchoices.h"
#include "Cteamselect/cteamselect_drawteamwheel.h"
#include "Ai/Weapon/weapon.h"
#include "Common/navigation_actor_search_views.h"
#include "Camera/camera.h"
#include "Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.h"
#include "Engine/Audio/T2SoundElement.h"

/**
 * Draws the weapon wheel icons at their view positions, highlighting the selected slot and dimming weapons without ammo.
 * @param menu Weapon wheel with the alpha, selection and glow.
 * @param items Icon items to draw.
 * @param count Number of items.
 * @param player Player whose camera view and ammo are used.
 * @behavior The weapon wheel shows its icons, with the chosen slot highlighted and empty weapons dimmed.
 */
void TeamSelect_DrawWeaponIcons(CBarrel *menu, Item *items, s32 count, Player *player) {
    s32 width;
    s32 height;
    f32 fade;
    s32 level;
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 alpha;
    s32 red;
    s16 green;
    s32 blue;
    GameplayCamera *view;
    f32 *viewport;
    Item *item;

    level = g_gameSettings.hudFade + 64;
    fade = menu->m_Alpha * (level < 256 ? level : 255.0f);
    item = items;
    while (--count != -1) {
        view = player->camera;
        scaleX = view->viewWidth * (1.0f / 320.0f);
        scaleY = view->viewHeight * (1.0f / 240.0f);
        viewport = &view->viewWidth;
        x = viewport[2] + viewport[0] * 0.5f + item->position.x * 0.5f * viewport[0];
        y = viewport[3] + viewport[1] * 0.5f + item->position.y * 0.5f * viewport[1];
        alpha = item->width;
        if (item->icon != 0) {
            OnScreen_GetImageDimensions(item->icon, 0, &width, &height);
            if (menu->m_Selected == item->slot) {
                blue = red = Math_Cosf(menu->m_Glow) * 63.0f + 192.0f;
                alpha = 1.0f;
                green = red;
            } else {
                red = Playerai_PlayerHasAmmoForWeapon(player, item->weapon);
                red = red == 0 ? 100 : 200;
                green = red;
                blue = red;
            }
            gDPSetEnvColor(g_displayListCursor++, red, green, blue, (u32)(alpha * fade));
            OnScreen_DrawSpriteResource(item->icon, 0, x - width * item->height * scaleX * 0.5f,
                             y - height * item->height * scaleY * 0.5f,
                             scaleX * item->height, scaleY * item->height, 1);
        }
        item++;
    }
}

/* Lays out a player's weapon menu when it is active: for each of the eight slots holding a
   weapon it eases the slot's scale toward its target (1.3 times larger under the cursor),
   turns an offset raised by the menu's opening by the slot's angle to place it, and lists it with its
   weapon's icon from g_weaponInfoByType (no icon for weapons outside 0 to 21), then passes the list to
   TeamSelect_DrawWeaponIcons. */


/**
 * Lays out the eight weapon slots of an open wheel, easing each slot's scale toward its target and placing it by its angle, then draws the icons.
 * @param menu Weapon wheel to lay out, ignored when closed.
 * @param unusedView View, unused.
 * @param viewPlayer Player the icons are drawn for.
 * @behavior An open weapon wheel spreads its eight slots around the screen, and each slot grows toward its target size.
 */
void TeamSelect_DrawWeaponWheel(CBarrel *menu, s32 unusedView, s32 viewPlayer) {
    Matrix matrix;
    CVector3 position;
    Item items[36];
    CVector3 offset;
    s32 count;
    s32 i;
    CBarrelWeapon *slot;
    Item *item;
    f32 target;
    f32 size;
    s32 weapon;

    if (menu->m_Mode != 0) {
        offset.x = 0.0f;
        item = items;
        count = 0;
        offset.y = -0.6f - (0.4f - menu->m_Alpha * 0.4f);
        offset.z = 0.0f;
        for (i = 0; i < 8; i++) {
            slot = &menu->m_WeaponList[i];
            if (menu->m_WeaponList[i].m_Weapon != -1) {
                if (i == menu->m_Selected) {
                    target = *(&g_weaponWheelScalePoolPrefix + 1) * 1.3f;
                } else {
                    target = *(&g_weaponWheelScalePoolPrefix + 1);
                }
                size = 1.0f;
                slot->m_Scale = Graphu64_ApproachValue(slot->m_Scale, target, *(&g_weaponWheelScalePoolPrefix + 1) * 0.1f);
                Graphu64_IdentityMatrix(&matrix);
                RollMatrix(&matrix, slot->m_Rot);
                Graphu64_TransformPoint(&matrix, &offset, &position);
                weapon = menu->m_WeaponList[i].m_Weapon;
                if (weapon < 0) {
                    goto no_icon;
                }
                if (weapon >= 22) {
                no_icon:
                    item->icon = item->width = 0;
                    item->slot = i;
                    item->weapon = menu->m_WeaponList[i].m_Weapon;
                    item->position = position;
                } else {
                    item->slot = i;
                    item->weapon = menu->m_WeaponList[i].m_Weapon;
                    item->position = position;
                    item->icon = ((WeaponInfo *)g_weaponInfoByType[weapon])->icon;
                    item->width = size;
                    item->height = size;
                }
                item++;
                count++;
            } else {
                item->icon = item->width = 0;
            }
        }
        TeamSelect_DrawWeaponIcons(menu, items, count, (Player *)viewPlayer);
    }
}

/**
 * Returns which of eight directions the player's stick points in, or -1 inside the dead zone.
 * @param player Player view with the controller stick axes.
 * @return The direction slot from 0 to 7, or -1.
 * @behavior The caller learns which of eight directions the stick points to, or that it rests in the dead zone.
 */
s32 TeamSelect_GetEightWayStickSlot(TeamMenuPlayerControllerView *player) {
    ControllerAxesView *controller;
    s8 x;
    s8 y;
    controller = player->controller;
    x = controller->x;
    y = controller->y;
    if (x * x + y * y < 3600) {
        return -1;
    }
    if (RW_ABS(RW_ABS(x) - RW_ABS(y)) < 46 && x != 0 && y != 0) {
        if (x * y > 0) {
            if (x > 0) {
                return 1;
            }
            if (controller->x != 0) {
                return 5;
            }
            return 5;
        }
        return y > 0 ? 7 : 3;
    }
    if (RW_ABS(x) > RW_ABS(y)) {
        return x <= 0 ? 6 : 2;
    }
    if (y > 0) {
        return 0;
    }
    return 4;
}

/* Runs a player's weapon menu each frame: the menu button (0x8000 of the controller) counts
   only while Playerai_IsRoundEndState allows and the controller is not paused through g_resultExitPending, which instead
   closes the menu (state 3), as does holding the button while the value is positive; from a
   closed state holding it clears the pending weapon, rebuilds the menu through TeamSelect_InitWeaponChoices
   and opens it, while releasing it with a weapon pending outside category 8 rebuilds it and marks it
   open; with no category the slot under the cursor from TeamSelect_GetEightWayStickSlot, when it changes, plays sound
   0xD4D for an unowned weapon, forgets an empty slot, moves the cursor and requests the
   slot's weapon unless it is current, switching the slot to the weapon's alternate of
   its g_weaponInfoByType record when the player holds that one and input bit 0x1000 is clear. */

/**
 * Runs the weapon wheel input: opens or closes the wheel by the menu button and selects the weapon under the stick.
 * @param menu Weapon wheel being updated.
 * @param player Player whose controller and weapons are read.
 * @param selectionContext Selection context, unused.
 * @behavior The menu button opens and closes the wheel, and the stick picks the weapon in the chosen slot.
 */
void TeamSelect_UpdateWeaponWheelInput(CBarrel *menu, void *player, s32 selectionContext) {
    s32 held;
    s32 slot;
    s32 category;
    s16 weapon;
    s16 alternate;

    held = ((struct ControllerButtonFlagsView *) ((TeamWeaponSelectionPlayerView *) player)->controller)->buttons & 0x8000;
    if (Playerai_IsRoundEndState(player) != 0) {
        held = 0;
    }
    if (g_gameSettings.counters.m_bFragTagOn != 0
            && ((struct FragTagProfileFlagView *) ((TeamWeaponSelectionPlayerView *) player)->options)->fragTagEnabled == 1) {
        held = 0;
        menu->m_Mode = 3;
    }
    if (held && menu->m_Time > 0.0f) {
        menu->m_Mode = 3;
    }
    if (menu->m_Mode == 0 || menu->m_Mode == 3) {
        if (!held) {
            if (((TeamWeaponSelectionPlayerView *)(player))->pendingWeapon != -1 && menu->m_DisplaySlot != 8) {
                TeamSelect_InitWeaponChoices(menu, 0, player);
                menu->m_Mode = 1;
            }
            return;
        }
        ((TeamWeaponSelectionPlayerView *)(player))->pendingWeapon = -1;
        TeamSelect_InitWeaponChoices(menu, held, player);
        ((TeamWeaponSelectionPlayerView *)(player))->locked = 1;
        menu->m_Mode = 1;
    }
    category = menu->m_DisplaySlot;
    if (category != -1) {
        return;
    }
    slot = TeamSelect_GetEightWayStickSlot(player);
    if (slot == menu->m_WheelIndexLastFrame) {
        return;
    }
    if (slot != category) {
        weapon = menu->m_WeaponList[slot].m_Weapon;
        if (menu->m_WeaponList[slot].m_bEnabled == 0) {
            SoundElement_PlayFlatSound(3405);
            return;
        }
        if (weapon < 0) {
            menu->m_WheelIndexLastFrame = category;
            return;
        }
        if (slot != menu->m_Selected) {
            menu->m_Selected = slot;
        }
        if (weapon == ((TeamWeaponSelectionPlayerView *)(player))->selectedWeapon) {
            menu->m_WheelIndexLastFrame = slot;
            return;
        }
        ((TeamWeaponSelectionPlayerView *)(player))->requestedWeapon = weapon;
        if (!(((TeamWeaponSelectionPlayerView *)(player))->flags & 0x1000)) {
            alternate = ((WeaponInfo *)(g_weaponInfoByType[weapon]))->alternate;
            if (alternate != category && ((Player *)player)->weaponSlots[alternate].owned != 0) {
                menu->m_WeaponList[slot].m_Weapon = alternate;
            }
        }
    }
    menu->m_WheelIndexLastFrame = slot;
}


/**
 * Advances a player's weapon wheel one frame: reads the wheel input, then opens, holds and fades the wheel by its mode.
 * @param wheel Weapon wheel being advanced.
 * @param player Player whose controller and weapons are read.
 * @param selectionContext Selection context passed to the input update.
 * @behavior Each frame the wheel reads the input, and then opens, stays open or fades out as it should.
 */
void TeamSelect_UpdateDraftPanel(CBarrel *wheel, Player *player, s32 selectionContext)
{
    if ((u32)(player->state - 17) < 2) return;
    if (((SharedPlayer *)player)->views5E8.viewCCC_164.teamWheel) return;
    if (player->cooldown > 0.0f) return;
    if (Cinema_IsSequenceActive()) return;
    wheel->m_QuickSelect = player->profile->weaponWheelMode == 1;
    if (player->state == 14) {
        if (!player->actorParts[1].animationMarker) return;
        if (((struct ControllerProfile *)player->weaponAnimation)->buttons & 0x8000) player->weapon = Weapon_PickRandomArmedWeapon(player);
    } else if ((((struct ControllerProfile *)player->weaponAnimation)->history[0] & 0x8000) && player->profile->weaponWheelMode) {
        player->weapon = Weaponai_NextAvailableWeapon(player);
    } else if (player->profile->weaponWheelMode != 1 || (player->pendingWeapon != -1 && wheel->m_DisplaySlot != 8)) {
        TeamSelect_UpdateWeaponWheelInput(wheel, player, selectionContext);
    }
    if (player->weapon != player->selectedAction) {
        if (player->deathCount) {
            Rumble_SetEffectOwnerSlot((s32)player->deathCount, 0);
            player->deathCount = 0;
        }
        player->weaponDraftHold = 0; player->fireFrame = -1;
    }
    switch (wheel->m_Mode) {
    case 1:
        wheel->m_Alpha += g_frameElapsedTime * 1.25f;
        if (wheel->m_DisplaySlot != -1) wheel->m_Time = 16.0f;
        else wheel->m_Time = 0.0f;
        if (wheel->m_Alpha >= 1.0f) {
            wheel->m_Mode = 2; wheel->m_Alpha = 1.0f;
            if (wheel->m_DisplaySlot != -1) wheel->m_DisplaySlot = 8;
        }
        break;
    case 2:
        if (!TeamSelect_TryCloseWeaponWheel(wheel, player)) break;
        wheel->m_DisplaySlot = -1; player->locked = 0; wheel->m_Mode = 3;
    case 3:
        wheel->m_Alpha -= g_frameElapsedTime * 0.25f;
        if (wheel->m_Alpha <= 0.0f) { wheel->m_Alpha = 0.0f; wheel->m_Mode = 0; }
        break;
    }
    if (wheel->m_Mode) wheel->m_Glow += g_frameElapsedTime * (RW_PI_F6 / 6);
    else player->locked = 0;
}

/* CPlayer_t as the weapon barrel reads it (debug catalog): m_Data (CPlayerLoadSaveData_t at 0x5E0) holds per weapon
   index whether the player holds it and its barrel slot (m_WeaponList, CWeapon_t at 0x602), then m_CurrentWeapon. */
typedef struct CWeapon_t {
    s8 m_bHolding;
    s8 m_nWeaponSlot;
} CWeapon;
#include "Ai/cteamselect_layouts.h"
/**
 * Fills the first eight wheel slots from the weapons the player holds in them, with their info, ammo state and rotation, and selects the current weapon.
 * @param barrel Weapon wheel to fill.
 * @param buttonAWheel Button A wheel flag stored in the wheel.
 * @param player Player whose weapon slots are read.
 * @behavior The wheel's first eight slots show the weapons the player holds, with their ammo state.
 */
void TeamSelect_InitWeaponChoices(CBarrel *barrel, s32 buttonAWheel, Player *player) {
    s32 choice;
    s32 weapon;
    s32 displaySlot;
    s32 accepted;
    barrel->m_UnderwaterWhenSetup = 0;
    barrel->m_ButtonAWheel = buttonAWheel;
    barrel->m_Selected = -1;
    choice = 0;
    do {
        for (weapon = 0; weapon < 22; weapon++) {
            if (choice == player->weaponSlots[weapon].action) break;
        }
        if (weapon >= 22) {
            barrel->m_WeaponList[choice].m_Weapon = -1;
            barrel->m_WeaponList[choice].m_bEnabled = 0;
        } else {
            displaySlot = barrel->m_DisplaySlot;
            if (displaySlot == -1) accepted = 1;
            else if (displaySlot == 3 || displaySlot == 7) accepted = choice == displaySlot;
            else if (displaySlot == 4) accepted = choice == 4;
            else {
                accepted = 0;
                if (choice == displaySlot || choice == displaySlot + 1) accepted = 1;
            }
            if (!accepted) {
                barrel->m_WeaponList[choice].m_Weapon = -1;
                barrel->m_WeaponList[choice].m_bEnabled = 0;
            } else {
                barrel->m_WeaponList[choice].m_Weapon = weapon;
                if (player->selectedAction == weapon) barrel->m_Selected = choice;
                barrel->m_WeaponList[choice].m_pInfo = g_weaponInfoByType[weapon];
                if (Playerai_PlayerHasAmmoForWeapon(player, weapon) != 0) barrel->m_WeaponList[choice].m_bEnabled = 1;
                else barrel->m_WeaponList[choice].m_bEnabled = 0;
                barrel->m_WeaponList[choice].m_Spin = 0.0f;
                barrel->m_WeaponList[choice].m_Scale = g_weaponWheelInitialSlotScale;
                barrel->m_WeaponList[choice].m_Rot = (f32)choice * 0.785398245f;
            }
        }
        choice++;
    } while (choice < 8);
    barrel->m_QuickSelect = 1;
}

/**
 * Resets the weapon wheel to closed with no cursor and fans its 36 slots apart by the reset step.
 * @param menu Weapon wheel to reset.
 * @behavior The weapon wheel closes with no cursor and its slots sit folded together, ready to fan out again.
 */
void TeamSelect_ResetWeaponWheel(CBarrel *menu) {
    s32 i;

    menu->m_Mode = 0;
    menu->m_Time = 0;
    menu->m_Alpha = 0;
    menu->m_Rot = 0;
    menu->m_Glow = 0;
    menu->m_Selected = -1;
    menu->m_QuickSelect = 1;
    menu->m_DisplaySlot = -1;
    menu->CurrentWeaponListSize = 0;
    menu->m_UnderwaterWhenSetup = 0;
    menu->m_WheelIndexLastFrame = -1;
    for (i = 0; i < 36; i++) {
        menu->m_WeaponList[i].m_Rot = -(i * g_weaponWheelResetAngleStep);
        menu->m_WeaponList[i].m_Spin = 0;
        menu->m_WeaponList[i].m_Scale = g_weaponWheelInitialSlotScale;
    }
}

/**
 * Sets up the sprite mode and texture filter and draws the weapon wheel.
 * @param menu Address of the weapon wheel.
 * @param unusedView View, unused.
 * @param player Address of the player the wheel is drawn for.
 * @behavior The weapon wheel appears on screen drawn as sprites with smooth texture filtering.
 */
void TeamSelect_DrawWeaponWheelSprites(s32 menu, s32 unusedView, s32 player) {
    Gfx *cmd;

    Onscrn_SetupSpriteMode(0xFF);
    gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
    TeamSelect_DrawWeaponWheel((CBarrel *)menu, unusedView, player);
}

/**
 * Empty hook that ignores the state address it is given.
 * @param weaponWheelState State address, unused.
 * @behavior Does nothing, so a wheel step that uses it has no effect.
 */
void TeamSelect_EmptyWeaponWheelHook(void *weaponWheelState) {
}

/**
 * Counts the close delay down and reports whether the wheel may close once the delay has elapsed and the wheel button is released.
 * @param wheel Weapon wheel with the close delay.
 * @param player Player whose controller button is read.
 * @return 1 when the wheel may close, otherwise 0.
 * @behavior The wheel closes only after a short delay and once the wheel button is released. A nonzero result means it may close.
 */
s32 TeamSelect_TryCloseWeaponWheel(CBarrel *wheel, Player *player) {
    f32 closeDelay;

    closeDelay = ((ResetTimerStorage *)(wheel))->closeDelay;
    if (closeDelay > 0.0f) {
        ((ResetTimerStorage *)(wheel))->closeDelay = closeDelay - g_frameElapsedTime;
        return 0;
    }
    if (((ResetFlagsStorage *)((((ResetOwnerStorage *)(player))->controller)))->buttons & 0x8000) {
        return 0;
    }
    ((ResetTimerStorage *)(wheel))->selectedIndex = -1;
    return 1;
}

/**
 * Computes the angle step toward a target angle in a given turn direction, limited to the remaining difference.
 * @param currentAngle Current angle.
 * @param targetAngle Target angle.
 * @param turnDirection Turn direction, positive goes forward.
 * @param approachRate Rate of approach per unit of frame time.
 * @return The angle step to apply this frame.
 * @behavior A wheel slot turns toward its target angle in the chosen direction at a limited rate.
 */
f32 CTeamSelect_ComputeDirectedAngleStep(f32 currentAngle, f32 targetAngle, s32 turnDirection, f32 approachRate) {
    f32 angleStep;
    f32 stepMagnitude;
    f32 angleDifference;

    Graphu64_WrapPeriodicValue(&currentAngle);
    Graphu64_WrapPeriodicValue(&targetAngle);
    if (turnDirection > 0) {
        if (targetAngle < currentAngle) {
            targetAngle += g_weaponWheelPositiveAnglePeriod;
        }
    } else if (targetAngle > currentAngle) {
        targetAngle -= g_weaponWheelNegativeAnglePeriod;
    }
    angleDifference = targetAngle - currentAngle;
    angleStep = angleDifference * approachRate * g_frameElapsedTime;
    stepMagnitude = angleStep;
    if (angleStep < 0.0f) {
        stepMagnitude = -angleStep;
    }
    if (angleDifference < 0.0f) {
        if (-angleDifference < stepMagnitude) {
            goto clamp;
        }
    } else if (angleDifference < stepMagnitude) {
clamp:
        angleStep = angleDifference;
    }
    return angleStep;
}

/* Fill before "Select Team" comes from different pools in each build. */
#if defined(VERSION_EU_X)
/* Matches the two degree bob blend rate and unit in Camera_UpdateViewProjectionAndEffects. */
const f32 g_teamLabelCameraFill[2] = { 0.03490659f, 1.0f };
#elif defined(VERSION_EU)
/* Copy of osUnmapTLBAll + 0x28, five 4 KiB pages earlier. */
const u32 g_teamLabelTlbFill[2] = { 0, 0x2129FFFF };
#endif

#if defined(VERSION_DE)
unsigned int k_CteamselectData[2] = {
    0x65616D00, 0x437F0000,
};
#endif

 /* "Select Team" */


/**
 * Draws the four team icons with the selected one highlighted and the select team text.
 * @param menu Team menu with the cursor and opening amount.
 * @param items Icon items to draw.
 * @param count Number of items.
 * @param player Player whose view is used.
 * @behavior The team menu shows four team icons with the chosen one highlighted and a select team label.
 */
void Cteamselect_DrawTeamIcons(struct TeamMenu *menu, TeamMenuIconView *items, s32 count, SharedPlayer *player) {
    s32 width;
    s32 height;
    f32 fade;
    s32 level;
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 alpha;
    s32 red;
    s32 green;
    s32 blue;
    GameplayCamera *view;
    GameplayCamera *titleView;
    f32 *viewport;
    TeamMenuIconView *item;

    titleView = (GameplayCamera *)player->views5DC.view5DC_1.view;
    level = g_gameSettings.hudFade + 64;
    fade = menu->open * (level < 256 ? level : 255.0f);
    item = items;
    while (--count != -1) {
        view = (GameplayCamera *)player->views5DC.view5DC_1.view;
        scaleX = view->viewWidth * (1.0f / 320.0f);
        scaleY = view->viewHeight * (1.0f / 240.0f);
        viewport = &view->viewWidth;
        x = viewport[2] + viewport[0] * 0.5f + item->position.x * 0.5f * viewport[0];
        y = viewport[3] + viewport[1] * 0.5f + item->position.y * 0.5f * viewport[1];
        alpha = item->width;
        if (item->icon != 0) {
            OnScreen_GetImageDimensions(item->icon, 0, &width, &height);
            if (menu->cursor == item->slot) {
                red = Math_Cosf(menu->spin) * 63.0f + 192.0f;
                alpha = 1.0f;
                green = red;
                blue = red;
            } else {
                red = 150;
                green = red;
                blue = red;
                alpha *= 0.75f;
            }
            gDPSetEnvColor(g_displayListCursor++, red, green, blue, alpha * fade);
            OnScreen_DrawSpriteResource(item->icon, 0, x - width * item->height * scaleX * 0.5f,
                          y - height * item->height * scaleY * 0.5f,
                          scaleX * item->height, scaleY * item->height, 1);
        }
        item++;
    }
    scaleY = titleView->viewHeight / g_hudReferenceViewportHeight;
    scaleX = titleView->viewWidth / g_hudReferenceViewportWidth;
    OnScreen_SetupTextRendering();
    OnScreen_SetTextScale(0.6f, 0.6f);
    OnScreen_SetTextColors(0xFF, 0xFF, 0xFF, 200, 200, 200);
    x = viewport[2] + viewport[0] * 0.5f;
    y = viewport[3] + viewport[1] * 0.5f;
    Onscrn_DrawText(s_selectTeamText, x, y, 200, 1, 1, scaleX, scaleY);
}

/**
 * Returns the cardinal team menu slot of the stick, or -1 inside the dead zone or on a diagonal.
 * @param object Player with the stick input.
 * @return The slot from 0 to 3, or -1.
 * @behavior The caller learns which of four directions the stick points to, or that it rests in the dead zone or points diagonally.
 */
s32 Cteamselect_GetFourWayStickSlot(void *object) {
    StickPlayer *player = object;
    StickInput *input = player->input;
    s8 x = input->x;
    s8 y = input->y;
    if (x*x + y*y < 3600) return -1;
    if (((f32)(((f32)x < 0.0f ? -x : x) - ((f32)y < 0.0f ? -y : y)) < 0.0f ? -(((f32)x < 0.0f ? -x : x) - ((f32)y < 0.0f ? -y : y))
        : (((f32)x < 0.0f ? -x : x) - ((f32)y < 0.0f ? -y : y))) < 46
            && x && y) goto diagonal;

    if (((f32)x < 0.0f ? -x : x) > ((f32)y < 0.0f ? -y : y)) { s32 r = 1; if (x <= 0) r = 3; return r; }
    return (y <= 0) << 1;

diagonal:
    return -1;
}

/* Runs a player's team selection menu each frame unless a menu is paused (Cinema_IsSequenceActive): while the
   game is ending (g_matchEndingTeamWheelClose) an open menu is closed through TeamSelect_CloseTeamWheel; a closed menu opens through
   Cteamselect_InitTeamChoices when team selection g_teamScoringEnabled is on and the player has no team yet (0xFF of its
   controls); while it is open the player is held (0x11B4, 0x11B8) and shielded for 2, and the team slot
   under the stick (Cteamselect_GetFourWayStickSlot) becomes the hovered entry, moving the cursor and
   choosing the entry's team for the player unless the entry is disabled or flagged 0x8000; the menu
   then slides open at 0.25 per frame, and once Cteamselect_TryConfirmTeamChoice confirms a choice it releases the player,
   announces the chosen team with its message and sound, and slides closed, the menu's spin
   turning while it is shown. */




/**
 * Runs a player's team selection menu each frame: opens it for a player without a team, tracks the stick, confirms the choice, announces it and closes the menu.
 * @param menu Team menu being updated.
 * @param player Player whose team is chosen.
 * @param selectionContext Selection context, unused.
 * @behavior A player without a team sees the team menu open and can pick a team with the stick.
 */
void Cteamselect_UpdateTeamWheel(TeamMenu *menu, SharedPlayer *player, void *selectionContext) {
    s32 held;
    s32 slot;
    Entry *entry;
    u16 team;

    if (Cinema_IsSequenceActive() != 0) {
        return;
    }
    if (g_matchEndingTeamWheelClose.head != 0 && menu->state != 0) {
        TeamSelect_CloseTeamWheel(menu);
        return;
    }
    held = player->views5E8.view698_35.controller->rawButtons & 0x8000;
    if (menu->state == 0 || menu->state == 3) {
        if (g_gameSettings.counters.teams == 0 || player->views5D8.view5D8_1.record->team != 0xFF) {
            goto run;
        }
        Cteamselect_InitTeamChoices((Shared_MenuItemList *)menu, held, player);
        menu->state = 1;
    }
    player->views5E8.view11B4_136.locked = 1;
    player->views5E8.view11B8_138.frozen = 1;
    player->views5E8.view670_31.shield = 2.0f;
    slot = Cteamselect_GetFourWayStickSlot(player);
    if (slot != menu->hover) {
        if (slot != -1) {
            entry = (Entry *) ((char *) menu + slot * sizeof(TeamMenuSlotView));
            team = entry->team;
            if (entry->enabled == 0) {
                goto run;
            }
            if ((s16) team < 0) {
                menu->hover = -1;
                goto run;
            }
            if (slot != menu->cursor) {
                menu->cursor = slot;
            }
            player->views5D8.view5D8_1.record->team = team;
        }
        menu->hover = slot;
    }
run:
    switch (menu->state) {
    case 1:
        menu->open += g_frameElapsedTime * 0.25f;
        if (1.0f <= menu->open) {
            menu->open = 1.0f;
            menu->state = 2;
        }
        break;
    case 2:
        if (Cteamselect_TryConfirmTeamChoice(menu, player) == 0) {
            break;
        }
        menu->state = 3;
        player->views5E8.view11B4_136.locked = 0;
        player->views5E8.view11B8_138.frozen = 0;
        switch (player->views5D8.view5D8_1.record->team) {
        case 0:
#ifdef VERSION_EU
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEu[0][g_frontendScreenStatus.settings.language]);
#elif defined(VERSION_EU_X)
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEuX[0][g_frontendScreenStatus.settings.language]);
#else
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view, g_teamSelectedNotice[0]);
#endif
            SoundElement_PlayFlatSound(742);
            break;
        case 1:
#ifdef VERSION_EU
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEu[1][g_frontendScreenStatus.settings.language]);
#elif defined(VERSION_EU_X)
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEuX[1][g_frontendScreenStatus.settings.language]);
#else
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view, g_teamSelectedNotice[1]);
#endif
            SoundElement_PlayFlatSound(740);
            break;
        case 2:
#ifdef VERSION_EU
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEu[2][g_frontendScreenStatus.settings.language]);
#elif defined(VERSION_EU_X)
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEuX[2][g_frontendScreenStatus.settings.language]);
#else
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view, g_teamSelectedNotice[2]);
#endif
            SoundElement_PlayFlatSound(744);
            break;
        case 3:
#ifdef VERSION_EU
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEu[3][g_frontendScreenStatus.settings.language]);
#elif defined(VERSION_EU_X)
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view,
                g_teamSelectedNoticesEuX[3][g_frontendScreenStatus.settings.language]);
#else
            Camera_PostScreenMessage(&g_frontendScreenStatus, player->views5DC.view5DC_1.view, g_teamSelectedNotice[3]);
#endif
            SoundElement_PlayFlatSound(748);
            break;
        }
        /* fall through */
    case 3:
        menu->open -= g_frameElapsedTime * 0.25f;
        if (menu->open <= 0.0f) {
            menu->open = 0.0f;
            menu->state = 0;
        }
        break;
    }
    if (menu->state != 0) {
        menu->spin += g_frameElapsedTime * 0.52359885f;
    }
}

/**
 * Resets the team menu to closed with no cursor or hover and fans its four slots apart by the reset step.
 * @param menu Team menu to reset.
 * @behavior The team menu closes with no cursor and its four slots sit folded together.
 */
void TeamSelect_ResetTeamWheel(TeamMenu *menu) {
    s32 i;

    menu->state = 0;
    menu->subState = 0;
    menu->open = 0;
    menu->reset = 0;
    menu->spin = 0;
    menu->cursor = -1;
    menu->count = 4;
    menu->hover = -1;
    for (i = 0; i < 4; i++) {
        menu->slots[i].angle = -(i * g_teamWheelResetAngleStep);
        menu->slots[i].angleVelocity = 0;
        menu->slots[i].scale = g_teamWheelInitialSlotScale;
    }
}


/**
 * Sets up the sprite mode and texture filter and draws the team wheel.
 * @param menu Address of the team menu.
 * @param viewContext View context passed to the draw.
 * @param player Address of the player the menu is drawn for.
 * @behavior The team wheel appears on screen drawn as sprites with smooth texture filtering.
 */
void TeamSelect_DrawTeamWheelSprites(s32 menu, s32 viewContext, s32 player) {
    Gfx *cmd;

    Onscrn_SetupSpriteMode(0xFF);
    gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
    Cteamselect_DrawTeamWheel(menu, viewContext, player);
}

/**
 * Resets the team menu state, cursor and opening amount.
 * @param record Team menu to close.
 * @behavior The team menu closes and forgets its cursor and how far it was open.
 */
void TeamSelect_CloseTeamWheel(void *record) {
    TeamMenu *menu = record;
    menu->state = 0;
    menu->subState = 0;
    menu->cursor = -1;
    menu->open = 0;
}

/* Lays out the four team choices around the open menu and draws their icons. */


/**
 * Lays out the four team choices around the open menu, easing their scales, and draws their icons.
 * @param menu Team menu to lay out, ignored when inactive.
 * @param viewContext View context, unused.
 * @param player Player the icons are drawn for.
 * @behavior An open team menu spreads its four choices around the screen, and each grows toward its target size.
 */
void Cteamselect_DrawTeamWheel(MenuCteamselectDrawTeamWheel *menu, s32 viewContext, void *player) {
    Matrix matrix;
    CVector3 position;
    TeamMenuIconView items[4];
    CVector3 offset;
    s32 i;
    TeamMenuSlotView *slot;
    TeamMenuIconView *item;
    f32 target;

    if (menu->active != 0) {
        offset.x = 0.0f;
        item = items;
        offset.y = -0.6f - (0.4f - menu->open * 0.4f);
        offset.z = 0.0f;
        for (i = 0; i < 4; i++) {
            slot = &menu->slots[i];
            if (i == menu->cursor) {
                target = g_teamWheelInitialSlotScale * 1.3f;
            } else {
                target = g_teamWheelInitialSlotScale;
            }
            slot->scale = Graphu64_ApproachValue(slot->scale, target, g_teamWheelInitialSlotScale * 0.1f);
            Graphu64_IdentityMatrix(&matrix);
            RollMatrix(&matrix, slot->angle);
            Graphu64_TransformPoint(&matrix, &offset, &position);
            item->slot = i;
            item->position = position;
            item->icon = i + 3100;
            item->width = 1.0f;
            item->height = 1.0f;
            item++;
        }
        Cteamselect_DrawTeamIcons(menu, items, 4, player);
    }
}

/**
 * Initializes the four team menu slots and clears the selection.
 * @param list Menu item list with the four records.
 * @param heldButtons Held buttons, unused.
 * @param player Player, unused.
 * @behavior The team menu starts with its four slots set and nothing chosen.
 */
void Cteamselect_InitTeamChoices(Shared_MenuItemList *list, s32 heldButtons, void *player) {
    s32 i;
    f32 scale = g_teamWheelChoiceScale;
    f32 value = g_teamWheelInitialSlotScale;

    list->selection = -1;
    for (i = 0; i < 4; i++) {
        list->records[i].index = i;
        list->records[i].enabled = 1;
        list->records[i].image = 0;
        list->records[i].value = value;
        list->records[i].angle = i * scale;
    }
}

/**
 * Confirms the team choice when the confirm button is held and the player has a team, and clears the menu value.
 * @param menu Menu whose value is cleared.
 * @param player Player with the controller and options.
 * @return 1 when confirmed, otherwise 0.
 * @behavior The player's team is confirmed when the confirm button is held, and the menu choice clears.
 */
s32 Cteamselect_TryConfirmTeamChoice(void *menu, void *player) {
    if (((((struct ControllerButtonFlagsView *) (((struct TeamMenuPlayerLinksView *) player)->controller))->buttons) & 0x8000)
            && ((((struct Record *) (((struct TeamMenuPlayerLinksView *) player)->options))->team) != 0xFF)) {
        (((struct Object6C *) menu)->value) = -1;
        return 1;
    }
    return 0;
}
/**
 * Opens the team menu for a player without a team, locks the player and moves the cursor to the slot under the stick, choosing its team.
 * @param menu Team menu state.
 * @param player Player with the controller and options.
 * @behavior A player without a team gets the team menu, cannot do anything else, and picks a team with the stick.
 */
void Cteamselect_UpdateTeamChoiceInput(char *menu, void *player) {
    s32 flags;
    s32 state;
    s32 result;
    s32 value;
    char *entry;
    flags = ((struct ControllerButtonFlagsView *) ((TeamWeaponRuntimePlayerView *) player)->controller)->buttons & 0x8000;
    state = *(s32 *)menu;
    if ((state == 0) || (state == 3)) {
        if ((g_gameSettings.counters.teams != 0) &&
            (((struct Record *) ((TeamWeaponRuntimePlayerView *) player)->options)->team == 0xFF)) {
            Cteamselect_InitTeamChoices((void *)menu, flags, player);
            *(s32 *)menu = 1;
        } else {
            return;
        }
    }
    ((TeamWeaponRuntimePlayerView *)(player))->shieldDuration = g_teamWheelPlayerShieldDuration;
    ((TeamWeaponRuntimePlayerView *)(player))->locked = 1;
    ((TeamWeaponRuntimePlayerView *)(player))->lockState = 1;
    result = Cteamselect_GetFourWayStickSlot(player);
    if (result != ((TeamMenuSelectionPairView *)(menu))->hover) {
        if (result != -1) {
            entry = (char *)menu + result * sizeof(TeamMenuSlotView);
            value = ((Entry *)(entry))->team;
            if (((Entry *)(entry))->enabled != 0) {
                if ((s16)value < 0) {
                    ((TeamMenuSelectionPairView *)(menu))->hover = -1;
                    return;
                }
                if (result != ((TeamMenuSelectionPairView *)(menu))->cursor) {
                    ((TeamMenuSelectionPairView *)(menu))->cursor = result;
                }
                ((struct Record *) ((TeamWeaponRuntimePlayerView *) player)->options)->team = value;
            } else {
                return;
            }
        }
        ((TeamMenuSelectionPairView *)(menu))->hover = result;
    }
}

extern const char s_selectTeamText[12];

/* Both copies of these fractions flank the selected slot scale and its table.
 * The fourth word varies with the image and is outside the three floats. */
const f32 g_teamWheelTuningFloats[3] = { 0.09f, 0.05f, 0.5f };
#if defined(VERSION_DE)
const u32 g_teamWheelTuningStaleWord = 0x000C0000;
#elif defined(VERSION_US)
const char g_teamWheelTuningStaleWord[4] = ".eos";
#elif defined(VERSION_EU)
const char g_teamWheelTuningStaleWord[4] = "0";
#elif defined(VERSION_US_REV1) || defined(VERSION_EU_X)
const u32 g_teamWheelTuningStaleWord = 0;
#endif

const u16 g_teamWheelSlotOrder[8][2] = {
    { 1, 0 }, { 5, 0 }, { 4, 0 }, { 12, 0 },
    { 8, 0 }, { 10, 0 }, { 2, 0 }, { 3, 0 },
};
const f32 g_teamWheelScaleLiterals[3] = { 30.0f, 48.0f, 130.0f };
f32 g_teamWheelInitialSlotScale = 0.25f;

const f32 g_teamWheelTrailingFractions[3] = { 0.09f, 0.05f, 0.5f };
#if defined(VERSION_DE)
const u32 g_teamWheelTrailingWord = 50;
#elif defined(VERSION_US)
const char g_teamWheelTrailingWord[4] = "GART";
#elif defined(VERSION_EU)
const f32 g_teamWheelTrailingWord = 64.0f;
#elif defined(VERSION_US_REV1) || defined(VERSION_EU_X)
const u32 g_teamWheelTrailingWord = 0;
#endif

#if defined(VERSION_US)
PlayerControllerStateAndTuningWordsUsLayout g_playerControllerStateAndTuningWordsUs = {
    { 0, 0, 1, 2200, 0, 0 },
    "quR\000",
    { 15073792, 65536, 327680, 262144, 786432, 524288, 655360, 131072, 196608 },
    { 3e+01f, 48.0f, 1.3e+02f }
};
#endif

#if defined(VERSION_US_REV1)
f32 g_teamSelectFloatLimits[2] = {
    1.0f, 2.14748365e+09f
};
#endif

/* Retained data for this translation unit. */

const float g_weaponWheelResetAngleStepBits[1] = {
    0.17453295f,
};

const float g_weaponWheelAnglePeriodBits[2] = {
    6.283186f, 6.283186f,
};

const float g_teamWheelResetAngleStep_StorageWords[1] = {
    1.5707965f,
};

const float g_teamWheelChoiceScale_StorageWords[1] = {
    1.5707965f,
};

const float g_teamWheelPlayerShieldDuration_StorageWords[1] = {
    2.0f,
};
#if defined(VERSION_EU_X)
const unsigned int k_CteamselectUpdateteamchoiceinputQuarterWords[1] = {
    0x3E800000,
};
#endif
#if defined(VERSION_EU)
const unsigned int k_cteamselectUpdateteamchoiceinputFragment[1] = {
    0x2529FFF0,
};
#endif
#if defined(VERSION_DE)
const unsigned int k_CteamselectUpdateteamchoiceinputData[1] = {
    0xBF350481,
};
#endif

const char s_selectTeamText[12] = "Select Team";
