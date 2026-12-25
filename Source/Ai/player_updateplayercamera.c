#include "Ai/player_layouts.h"
#include "Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.h"
#include "Common/game_session.h"
#include "Common/gameplay_camera.h"
#include "Scene/cache_allocateresourceat.h"
#include "Common/font_style_and_glyph_operations.h"
#include "../../Sdk/Include/Audio/sprintf.H"
#include "Weapons/player_movement_interfaces.h"
#include "Render/player_spawn_placement.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Common/player_action_and_pose_views.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Ai/Nav/nav_updatecomputerplayerstatus.h"
#include "Ai/playerai_updatedelayeddamage__player.h"
#include "Ai/player_motion_state_transitions.h"
#include "Pickup/pickup_applypowerup.h"
#include "Common/player_sequence_state.h"
#include "Common/playerprofiles.h"
#include "Ai/player_drawtintedplayer.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Actor/nav_applysupportingplatformmotion.h"
#include "Ai/cteamselect.h"
#include "Ai/Player/scaled_updatetargetpitch.h"
#include "Ai/Player/playerai_drawammocounters.h"
#include "Ai/Player/playerai_updateaimandlockmarker.h"
#include "Ai/Player/player_updateplayereffectlights.h"
#include "Camera/camera.h"
#include "Cteamselect/cteamselect_updateteamwheel.h"
#include "Engine/gregion.h"
#include "Gobjinst/gameobject_loadmodel.h"
#include "Gobjinst/gameobject_movetoxzkeepheight.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Gsky/gsky_setplayerviewinputs.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "itemmenu.h"
#include "Ai/player_symbols.h"
#include "Engine/trigger_links.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Playerai/playerai__playerai.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Engine/Instance/Gobjinst/gobjinst_drawteammaskedmodel.h"
#include "Engine/Unicol/PLTFMCOL.h"
#include "Ai/shared_pickupgoalnode.h"
#include "Engine/Unicol/instcol.h"
#include "Ai/player_updateplayercamera.h"
#include "Ai/Weapon/weapon.h"
#include "Ai/weaponselect.h"
#include "Frontend/player.h"
#include "Engine/trigger_links.h"
#include "Ai/ai_functions.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Engine/Instance/insthdr.h"

/* Draws a player's HUD for one frame unless the game state is 8 or 11: ticks the HUD animations,
   draws the health counter and its hurt flash (four corner sprites in an environment colour that
   fades with the flash), the lives or trial counter, the score counter with its animated icon and
   the ticker of fading player names, the second counter (count rule) or the squad score, the
   power-up icon and status sprite, the zoom gauge, the ammo pips for weapon 12, and finally the
   team and squad overlays. */



/**
 * Player record as the display's prototype names it.
 * @behavior Player_DrawHeadsUpDisplay reads and updates the viewer's state through record.
 */
struct Shared_HudPlayer {
    /** The player record. */
    Player record;
};

/**
 * Gives the HUD short access to the active game rule and status counters.
 * @behavior Returns the address of g_gameSettings.counters; no side effects.
 * @return Pointer to the counters, never null.
 */
static inline CGameStatus *hudRules(void) {
    return &g_gameSettings.counters;
}
/**
 * Draws and animates one player's on screen display for the current frame.
 * @behavior Does nothing in game states 8 and 11. Draws the aim HUD, both selection wheels, item menu, health,
 *    hurt flash, lives, score and name ticker, frag tag or capture counts, status icons, zoom gauge, weapon 12
 *    ammo pips and team markers, gated by game settings. Also advances mover scripts, flash alpha, icon frames,
 *    name fades and the related HUD record fields, and appends to the display list.
 * @param player Player record of the viewer; animation and counter fields are updated.
 * @param view Camera whose viewport rectangle places and scales the display.
 * @note When the status icon fades out, the code clears iconState rather than statusState.
 */
void Player_DrawHeadsUpDisplay(Shared_HudPlayer *player, GameplayCamera *view) {
    char text[16];
    f32 sx;
    f32 sy;
    f32 kx;
    f32 ky;
    f32 scaleX;
    f32 scaleY;
    f32 x;
    f32 y;
    f32 flashFade;
    f32 fade;
    f32 flashFade2;
    f32 fade2;
    f32 textScale;
    f32 nameZoom;
    f32 iconFade;
    f32 icon;
    f32 status;
    f32 zoom;
    f32 step;
    f32 stepOut;
    f32 limit;
    s32 n;
    s32 i;
    s32 cornerIndex;
    s32 ammo;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    s32 score;
    s32 frames;
    s16 **effectResource;
    s32 indent;
    s32 left;
    s32 top;
    s32 lineWidth;
    s32 width;
    s32 level;
    if (g_gameSettings.state != 11 && g_gameSettings.state != 8) {
        OnScreen_UpdateMoverScript(&player->record.hudMovers[0]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[1]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[2]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[3]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[4]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[5]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[9]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[10]);
        OnScreen_UpdateMoverScript(&player->record.hudMovers[11]);
        Playerai_DrawAimHud(player, view);
        if (view->bobSuppressed == 0) {
            Playerai_DrawAnimatedSprite(&player->record.hud, view);
        }
        TeamSelect_DrawWeaponWheelSprites(&player->record.weaponWheel, view, player);
        TeamSelect_DrawTeamWheelSprites(&player->record.teamWheel, view, player);
        ItemMenu_DrawEntries(&player->record.itemMenu, player);
        Onscrn_SetupSpriteMode(g_gameSettings.hudFade);
        sx = view->viewWidth / (f32) g_hudReferenceViewportWidth;
        sy = view->viewHeight / (f32) g_hudReferenceViewportHeight;
        if (g_frontendCurrentVideoModeIndex == 0) {
            kx = ky = 1.0f;
        } else {
            kx = ky = 1.5f;
        }
        scaleX = sx * kx;
        scaleY = sy * ky;
        if (hudRules()->state == 0) {
            Playerai_DrawAmmoCounters(player, view);
        }
        n = (player->record.health + 0xFF) >> 8;
        x = player->record.hudMovers[3].x * scaleX + view->viewLeft;
        y = player->record.hudMovers[3].y * scaleY + view->viewTop + view->viewHeight;
        if (hudRules()->state == 0) {
            OnScreen_DrawSpriteNumber(n, x - scaleX * 3.0f, y - scaleY * 4.0f, scaleX, scaleY, 1, 0, 0);
        }
        n = player->record.health;
        if (n != player->record.hudMovers[12].handle) {
            if (n < player->record.hudMovers[12].handle) {
                player->record.hudMovers[12].alpha += ((player->record.hudMovers[12].handle - n) >> 8) * 5;
                if (n == 0) {
                    player->record.hudMovers[12].alpha = 255.0f;
                }
                if (player->record.hudMovers[12].alpha < 50.0f) {
                    player->record.hudMovers[12].alpha = 50.0f;
                }
                if (player->record.hudMovers[12].alpha > 255.0f) {
                    player->record.hudMovers[12].alpha = 255.0f;
                }
                player->record.hudMovers[12].state = 2;
            }
            player->record.hudMovers[12].handle = n;
        }
        /* The two flash blocks keep the centre's x in y and its y in x. */
        if (player->record.cooldown > 0.0f) {
            flashFade = player->record.hudMovers[12].alpha - 12.0f;
            fade = (flashFade < 0.0f) ? 0.0f : flashFade;
            player->record.hudMovers[12].alpha = fade;
            if (player->record.reactionFlags & 0x4000) {
                if (fade != 0.0f) {
                    r = 253.0f - (128.0f - fade * 0.512f);
                    g = 198.0f - fade * 0.792f;
                    b = 34.0f - fade * 0.136f;
                } else {
                    r = 125;
                    g = 198;
                    b = 34;
                }
            } else {
                if (fade != 0.0f) {
                    r = fade * 1.012f;
                    g = 105.0f - fade * 0.42f;
                    b = 179.0f - fade * 0.716f;
                } else {
                    r = 0;
                    g = 105;
                    b = 179;
                }
            }
            y = view->viewLeft + view->viewWidth * 0.5f;
            x = view->viewTop + view->viewHeight * 0.5f;
            Onscrn_SetupSpriteMode(250);
            gDPSetEnvColor(g_displayListCursor++, (r), (g), (b), 250);
            for (cornerIndex = 0; cornerIndex < 4; cornerIndex++) {
                OnScreen_DrawSpriteResource(520, cornerIndex, y + scaleX * g_hudSpriteVerticalOffsets[cornerIndex + 4],
                    x + scaleY * g_hudSpriteHorizontalOffsets[cornerIndex + 4], sx,
                              scaleY * 1.5f, 1);
            }
            player->record.hudMovers[12].state = 0;
        }
        if (player->record.hudMovers[12].state == 2) {
            flashFade2 = player->record.hudMovers[12].alpha - 12.0f;
            fade2 = (flashFade2 < 0.0f) ? 0.0f : flashFade2;
            player->record.hudMovers[12].alpha = fade2;
            if (fade2 > 0.0f) {
                y = view->viewLeft + view->viewWidth * 0.5f;
                x = view->viewTop + view->viewHeight * 0.5f;
                r = 253;
                g = 0;
                b = 0;
                gDPSetEnvColor(g_displayListCursor++, (r), (g), (b), (player->record.hudMovers[12].alpha));
                for (cornerIndex = 0; cornerIndex < 4; cornerIndex++) {
                    OnScreen_DrawSpriteResource(520, cornerIndex, y + scaleX * g_hudSpriteVerticalOffsets[cornerIndex + 4],
                        x + scaleY * g_hudSpriteHorizontalOffsets[cornerIndex + 4], sx,
                                  scaleY * 1.5f, 1);
                }
            } else {
                player->record.hudMovers[12].state = 0;
            }
        }
        if (g_frontendCurrentVideoModeIndex == 0) {
            kx = ky = 0.75f;
        } else {
            kx = ky = 1.0f;
        }
        scaleX = sx * kx;
        scaleY = sy * ky;
        if (g_gameSettings.local == 0) {
            n = player->record.respawnHealth;
            if (player->record.hudMovers[4].handle != n) {
                OnScreen_StartMoverScript(&player->record.hudMovers[4], &g_hudLivesMoverScript);
                player->record.hudMovers[4].handle = n;
            }
            if (player->record.hudMovers[4].active != 0 && player->record.hudMovers[4].state != 0) {
                x = player->record.hudMovers[4].x * sx + view->viewLeft;
                y = player->record.hudMovers[4].y * sy + view->viewTop;
                OnScreen_DrawSpriteResource(300, 0, x + sx * 18.0f, y + sy * 28.0f, sx, sy, 1);
                OnScreen_DrawSpriteResource(502, 0, x, y, sx, sy, 1);
                OnScreen_DrawSpriteNumber(player->record.respawnHealth, x + sx * 30.0f, y + sy * 24.0f, sx, sy, 1, 0, 0);
            }
        } else if ((g_gameSettings.controllerMode == 1 || g_gameSettings.controllerMode == 4) && player->record.computer == 0) {
            n = player->record.countdown - 1;
            if (n < 0) {
                n = 0;
            }
            x = player->record.hudMovers[4].x * scaleX + view->viewLeft;
            y = player->record.hudMovers[4].y * scaleY + view->viewTop;
            Onscrn_SetupSpriteMode(player->record.hudMovers[9].alpha);
            OnScreen_DrawSpriteNumber(n, x, y + scaleY * 22.0f, scaleX, scaleY, 1, 0, 0);
            OnScreen_DrawSpriteResource(502, 0, x + scaleX * 20.0f, y + scaleY * 16.0f, scaleX, scaleY * 1.5f, 1);
            if (g_gameSettings.counters.enabled != 0) {
                OnScreen_DrawSpriteResource(515, 0, x + scaleX * 40.0f, y + scaleY * 11.0f, scaleX, scaleY * 1.5f, 1);
            }
        }
        if (hudRules()->state == 0 && g_gameSettings.local != 0) {
            if (hudRules()->teams != 0) {
                if (player->record.profile->team != 0xFF) {
                    score = hudRules()->scores[player->record.profile->team];
                } else {
                    score = 0;
                }
            } else {
                score = player->record.profile->roundTotals[2];
            }
            if (score < -99) {
                score = -99;
            }
            if (player->record.hudMovers[9].handle != score) {
                OnScreen_StartMoverScript(&player->record.hudMovers[9], &g_hudScoreMoverScript);
                player->record.hudMovers[9].handle = score;
                player->record.scoreSpriteFrame = 0;
            }
            if (player->record.hudMovers[9].state == 0) {
                player->record.hudMovers[9].state = 1;
            }
            player->record.hudMovers[9].active = 1;
            player->record.hudMovers[9].alpha = 255.0f;
            if (player->record.hudMovers[9].active != 0 && player->record.hudMovers[9].state != 0) {
                frames = 1;
                if (g_gameSettings.counters.teams != 0) {
                    effectResource = Scene_StartWorldEffect(&g_world, 516, 0, 1);
                } else {
                    effectResource = Scene_StartWorldEffect(&g_world, 506, 0, 1);
                }
                if (effectResource != NULL) {
                    frames = (*effectResource != NULL) ? **effectResource : 1;
                    Cache_UnlockResource(0, effectResource);
                }
                x = player->record.hudMovers[9].x * scaleX + view->viewLeft + view->viewWidth;
                y = player->record.hudMovers[9].y * scaleY + view->viewTop;
                if (x > 200.0f) {
                    x -= 12.0f;
                }
                Onscrn_SetupSpriteMode(player->record.hudMovers[9].alpha);
                OnScreen_DrawSpriteNumber(player->record.hudMovers[9].handle, x + scaleX * 48.0f, y + scaleY * 22.0f, scaleX, scaleY, 1, 0, 0);
                if ((u32)player->record.hudMovers[9].state < 2) {
                    if (hudRules()->enabled != 0) {
                        OnScreen_DrawSpriteResource(514, 0, x, y + scaleY * 11.0f, scaleX, scaleY * 1.5f, 1);
                    }
                    if (hudRules()->teams != 0) {
                        OnScreen_DrawSpriteResource(516, 0, x + scaleX * 8.0f, y + scaleY * 16.0f, scaleX, scaleY * 1.5f, 1);
                    } else {
                        OnScreen_DrawSpriteResource(506, 0, x + scaleX * 8.0f, y + scaleY * 16.0f, scaleX, scaleY * 1.5f, 1);
                    }
                    player->record.killHistoryIndex = 0;
                    player->record.killHistoryOldest = 0;
                    for (i = 0; i < 8; i++) {
                        player->record.killHistory[i] = 0;
                        player->record.killHistoryTimers[i] = 0xFF;
                    }
                } else {
                    if (++player->record.scoreSpriteFrame >= frames * 4) {
                        player->record.scoreSpriteFrame = 0;
                        player->record.hudMovers[9].state = 1;
                        player->record.killHistoryIndex = 0;
                        player->record.killHistoryOldest = 0;
                        for (i = 0; i < 8; i++) {
                            player->record.killHistory[i] = 0;
                            player->record.killHistoryTimers[i] = 0xFF;
                        }
                    }
                    if (hudRules()->enabled != 0) {
                        OnScreen_DrawSpriteResource(514, 0, x, y + scaleY * 11.0f, scaleX, scaleY * 1.5f, 1);
                    }
                    if (hudRules()->teams != 0) {
                        OnScreen_DrawSpriteResource(516, player->record.scoreSpriteFrame % frames, x + scaleX * 8.0f, y + scaleY * 16.0f,
                                      scaleX, scaleY * 1.5f, 1);
                    } else {
                        OnScreen_DrawSpriteResource(506, player->record.scoreSpriteFrame % frames, x + scaleX * 8.0f, y + scaleY * 16.0f,
                                      scaleX, scaleY * 1.5f, 1);
                    }
                    OnScreen_SetupTextRendering();
                    OnScreen_SetTextScale(1.0f, 1.0f);
                    if (g_gameSettings.counters.enabled == 0) {
                        /* Names scroll right to left, each fading out in steps of 6. */
                        for (i = player->record.killHistoryIndex; i >= player->record.killHistoryOldest; i--) {
                            if (player->record.killHistory[i] != NULL) {
                                if (g_frontendCurrentVideoModeIndex == 0 && g_playerWeaponClassMode == 1) {
                                    nameZoom = 0.75f;
                                    indent = 15;
                                } else {
                                    nameZoom = 1.0f;
                                    indent = 0;
                                }
                                scaleX *= nameZoom;
                                Libc_FormatString(text, s_hudPlayerNameFormat, player->record.killHistory[i]->profile->name);
                                OnScreen_SetTextColors(0, 0, 0, 1, 1, 1);
                                textScale = g_gameSession.hud.width * 0.5f * scaleX * OnScreen_GetGlyphWidth();
                                scaleY *= nameZoom;
                                lineWidth = Menu_MeasureLine(text, textScale, OnScreen_GetGlyphWidth());
                                player->record.killNameWidths[i] = lineWidth;
                                width = lineWidth;
                                for (j = player->record.killHistoryIndex; i < j; j--) {
                                    width += player->record.killNameWidths[j] + 8;
                                }
                                left = (x - 12.0f) + indent;
                                top = y + 4.0f;
                                Onscrn_DrawText(text, left - width + 2, (top + 2) + scaleY * 16.0f,
                                              player->record.killHistoryTimers[i], 0, 0, scaleX * 0.5f, scaleY);
                                if (player->record.killHistory[i] == (Player *)player) {
                                    OnScreen_SetTextColors(0xFF, 0, 0, 1, 1, 1);
                                } else {
                                    OnScreen_SetTextColors(0xFF, 0xFF, 0xFF, 1, 1, 1);
                                }
                                Onscrn_DrawText(text, left - width, top + scaleY * 16.0f, player->record.killHistoryTimers[i], 0, 0,
                                              scaleX * 0.5f, scaleY);
                                player->record.killHistoryTimers[i] -= 6;
                                if (player->record.killHistoryTimers[i] < 0) {
                                    player->record.killHistoryTimers[i] = 0;
                                    player->record.killHistoryOldest = (player->record.killHistoryOldest + 1) % 8;
                                }
                                scaleX /= nameZoom;
                                scaleY /= nameZoom;
                            }
                        }
                    }
                }
            }
            if (hudRules()->m_bFragTagOn != 0) {
                n = player->record.profile->roundTotals[3];
                if (player->record.hudMovers[10].handle != n) {
                    OnScreen_StartMoverScript(&player->record.hudMovers[10], &g_hudCountMoverScript);
                    if (player->record.hudMovers[10].handle == -1) {
                        player->record.hudMovers[10].state = 1;
                    }
                    player->record.hudMovers[10].handle = n;
                }
                if (player->record.hudMovers[10].state == 0) {
                    player->record.hudMovers[10].state = 1;
                }
                player->record.hudMovers[10].active = 1;
                if (player->record.hudMovers[10].state != 0) {
                    n = 1;
                    effectResource = Scene_StartWorldEffect(&g_world, 509, 0, 1);
                    if (effectResource != NULL) {
                        if (*effectResource != NULL) {
                            n = **effectResource;
                        }
                        Cache_UnlockResource(0, effectResource);
                    }
                    x = player->record.hudMovers[10].x * scaleX + view->viewLeft + view->viewWidth;
                    y = player->record.hudMovers[10].y * scaleY + view->viewTop;
                    if (x > 200.0f) {
                        x -= 12.0f;
                    }
                    Onscrn_SetupSpriteMode(player->record.hudMovers[9].alpha);
                    OnScreen_DrawSpriteNumber(player->record.profile->roundTotals[3], x + scaleX * 48.0f, y + scaleY * 20.0f, scaleX, scaleY, 1,
                                  0, 0);
                    if ((u32)player->record.hudMovers[10].state < 2) {
                        OnScreen_DrawSpriteResource(509, 0, x + scaleX * 8.0f, y + scaleY * 16.0f, scaleX, scaleY, 1);
                    } else {
                        if (++player->record.fragTagIconFrame >= n * 4) {
                            player->record.fragTagIconFrame = 0;
                            player->record.hudMovers[10].state = 1;
                        }
                        OnScreen_DrawSpriteResource(509, player->record.fragTagIconFrame % n, x + scaleX * 8.0f, y + scaleY * 16.0f, scaleX,
                                      scaleY, 1);
                    }
                }
            } else if (hudRules()->m_bCTFOn != 0) {
                if (player->record.profile->team != 0xFF) {
                    score = hudRules()->counts[player->record.profile->team];
                } else {
                    score = 0;
                }
                if (player->record.hudMovers[11].handle != score) {
                    OnScreen_StartMoverScript(&player->record.hudMovers[11], &g_hudSquadMoverScript);
                    if (player->record.hudMovers[11].handle == -1) {
                        player->record.hudMovers[11].state = 1;
                    }
                    player->record.hudMovers[11].handle = score;
                }
                if (player->record.hudMovers[11].state == 0) {
                    player->record.hudMovers[11].state = 1;
                }
                player->record.hudMovers[11].active = 1;
                if (player->record.hudMovers[11].state != 0) {
                    frames = 1;
                    effectResource = Scene_StartWorldEffect(&g_world, 513, 0, 1);
                    if (effectResource != NULL) {
                        if (*effectResource != NULL) {
                            frames = **effectResource;
                        }
                        Cache_UnlockResource(0, effectResource);
                    }
                    x = player->record.hudMovers[11].x * scaleX + view->viewLeft + view->viewWidth;
                    y = player->record.hudMovers[11].y * scaleY + view->viewTop;
                    if (x > 200.0f) {
                        x -= 12.0f;
                    }
                    Onscrn_SetupSpriteMode(player->record.hudMovers[9].alpha);
                    OnScreen_DrawSpriteNumber(score, x + scaleX * 48.0f, y + scaleY * 20.0f, scaleX, scaleY, 1, 0, 0);
                    if ((u32)player->record.hudMovers[11].state < 2) {
                        OnScreen_DrawSpriteResource(513, 0, x + scaleX * 8.0f, y + scaleY * 16.0f, scaleX, scaleY * 1.5f, 1);
                    } else {
                        if (++player->record.captureIconFrame >= frames * 4) {
                            player->record.captureIconFrame = 0;
                            player->record.hudMovers[11].state = 1;
                        }
                        OnScreen_DrawSpriteResource(513, player->record.captureIconFrame % frames, x + scaleX * 8.0f, y + scaleY * 16.0f,
                                      scaleX, scaleY * 1.5f, 1);
                    }
                }
            }
        }
        if (player->record.reactionFlags & 0x10000) {
            level = player->record.fxTime;
            if (level != player->record.hudMovers[13].handle) {
                player->record.hudMovers[13].state = 2;
                player->record.hudMovers[13].handle = level;
            }
            if (player->record.hudMovers[13].state == 2) {
                iconFade = player->record.fxTime * 5.0f;
                icon = (iconFade > 255.0f) ? 255.0f : iconFade;
                player->record.hudMovers[13].alpha = icon;
                if (icon > 0.0f) {
                    x = view->viewLeft + view->viewWidth * 0.5f;
                    y = view->viewTop + view->viewHeight * 0.5f;
                    Onscrn_SetupSpriteMode(icon);
                    OnScreen_DrawSpriteResource(521, 0, x - scaleX * 31.0f, y - scaleY * 32.0f, scaleX, scaleY, 1);
                } else {
                    player->record.hudMovers[13].state = 0;
                }
            }
        }
        if ((player->record.reactionFlags != 0 && player->record.reactionFlags < 0x2000) || player->record.pending > 0.0f) {
            level = player->record.fxTime;
            if (level != player->record.hudMovers[14].handle || player->record.pending > 0.0f) {
                player->record.hudMovers[14].state = 2;
                player->record.hudMovers[14].handle = level;
            }
            if (player->record.hudMovers[14].state == 2) {
                if (player->record.reactionFlags & 0x20) {
                    if (player->record.fxStage == 2) {
                        status = 255.0f - player->record.fxTime * 1.7f;
                        if (status < 0.0f) {
                            status = 0.0f;
                        }
                        player->record.hudMovers[14].alpha = status;
                    } else if (player->record.fxStage == 3) {
                        player->record.hudMovers[14].alpha = 0.0f;
                    } else {
                        player->record.hudMovers[14].alpha = 255.0f;
                    }
                } else if (player->record.fxTime > 0.0f) {
                    player->record.hudMovers[14].alpha = (player->record.fxTime * 5.0f > 255.0f) ? 255.0f : player->record.fxTime * 5.0f;
                } else if (player->record.pending > 0.0f) {
                    player->record.hudMovers[14].alpha = 255.0f;
                }
                if (player->record.hudMovers[14].alpha > 0.0f) {
                    x = view->viewLeft + view->viewWidth;
                    y = view->viewTop + view->viewHeight;
                    level = 0;
                    if (player->record.pending > 0.0f) {
                        level = 1;
                    }
                    Onscrn_SetupSpriteMode(player->record.hudMovers[14].alpha);
                    OnScreen_DrawSpriteResource(524, level, x - scaleX * 70.0f, y - scaleY * 140.0f, scaleX, scaleY, 1);
                } else {
                    /* Clears the icon state, not the status state. */
                    player->record.hudMovers[13].state = 0;
                }
            }
        }
        zoom = player->record.reserve;
        if (zoom < 1.0f) {
            step = (1.0f - g_playerReserveBounds_de[1]) * 0.25f;
            y = view->viewTop + view->viewHeight;
            x = view->viewLeft;
            limit = g_playerReserveBounds_de[1] + step;
            if (zoom < limit) {
                level = 3;
            } else if (zoom < (limit += step)) {
                level = 2;
            } else if (zoom < limit + step) {
                level = 1;
            } else {
                level = 0;
            }
            Onscrn_SetupSpriteMode(0xFF);
            OnScreen_DrawSpriteResource(523, level, x + scaleX * 10.0f, y - scaleY * 140.0f, scaleX, scaleY, 1);
        } else if (zoom > 1.0f) {
            stepOut = (g_playerReserveBounds_de[0] - 1.0f) * 0.25f;
            y = view->viewTop + view->viewHeight;
            x = view->viewLeft;
            if (g_playerReserveBounds_de[0] - stepOut < zoom) {
                level = 3;
            } else if (g_playerReserveBounds_de[0] - (stepOut + stepOut) < zoom) {
                level = 2;
            } else if (g_playerReserveBounds_de[0] - (stepOut + stepOut + stepOut) < zoom) {
                level = 1;
            } else {
                level = 0;
            }
            Onscrn_SetupSpriteMode(0xFF);
            OnScreen_DrawSpriteResource(522, level, x + scaleX * 10.0f, y - scaleY * 140.0f, scaleX, scaleY, 1);
        }
        if (player->record.selectedAction == 12 && player->record.objectId != g_fragTagModelId) {
            ammo = 3 - Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem[0], player);
            if (player->record.ammo[2] < ammo) {
                ammo = player->record.ammo[2];
            }
            x = view->viewLeft + view->viewWidth * 0.5f;
            y = view->viewTop + view->viewHeight * 0.5f;
            for (i = 0; i < 3; i++, ammo--) {
                Onscrn_SetupSpriteMode(ammo > 0 ? 0xFF : 64);
                OnScreen_DrawSpriteResource(756, 0, x + g_hudPlayerMarkerHorizontalOffsets[i] * scaleX, y + scaleY * 64.0f, scaleX, scaleY, 1);
            }
        }
        if (hudRules()->state == 0) {
            if (player->record.profile->bonus == 1 && hudRules()->m_bFragTagOn != 0) {
                Playerai_DrawHudSprite1FC(player, view);
            }
            if (hudRules()->state == 0 && hudRules()->m_bCTFOn != 0 && player->record.profile->bonus != 0) {
                Playerai_DrawHudSprite201(player, view);
            }
        }
    }
}
/* Aims a player's view camera and updates the player: with a view, camera mode 1
   looks from the player's eye (the body position plus the eye offset, raised at least 40.96)
   along the body heading with the player's angles and sway and the aim zoom, and mode 2 orbits the player at the angle
   g_playerDebugThrowHeadingOffset and distance g_playerDebugThrowDistance, which input bits 0x200 and 0x100 turn and 0x800 and 0x400 pull
   in and push out; the camera is set through Gsky_SetPlayerViewInputs and the view refreshed through
   Camera_UpdateViewProjectionAndEffects before the player is updated through Playerai_UpdateAimAndLockMarker. */


/**
 * Positions a player's view camera for this frame and refreshes aim and lock-on display state.
 * @behavior With a view and camera mode 1, passes the eye position (height at least 40.96), heading, angles plus
 *    sway and zoom to Gsky_SetPlayerViewInputs. Mode 2 orbits the body, adjusting the debug orbit globals from
 *    input bits 0x100, 0x200, 0x400 and 0x800. Then updates the view projection. Always calls
 *    Playerai_UpdateAimAndLockMarker.
 * @param playerView Player record with camera mode, view, angles, sway, eye offsets and input.
 * @param bodyView Player record supplying position, heading, rotation and room.
 */
void Player_UpdatePlayerCamera(PlayerWeaponsUpdatePlayerCamera *playerView, BodyWeaponsUpdatePlayerCamera *bodyView) {
    Player *player = (Player *)playerView;
    Player *body = (Player *)bodyView;
    void *view;
    f32 angle;
    f32 x;
    view = player->view;
    if (view != 0) {
        if (player->actorState == 1) {
            Gsky_SetPlayerViewInputs(view, 0, body->heading, player->pitchOffset + player->sway[0] - player->pitchBias,
                          player->kickYaw + player->sway[1], player->lean + player->sway[2],
                          body->pos.x + player->sideOffset, body->pos.y, body->pos.z + player->forwardOffset,
                          ((player->baseHeight + player->cameraOffset - player->crouchDepth - player->eyeOffset) < (40.96f) ? (40.96f)
                              : (player->baseHeight + player->cameraOffset - player->crouchDepth - player->eyeOffset)),
                              *(Shared_Quad *)&body->orientation, (s32)body->model14, player->chargeBlend,
                          3.0f);
        } else if (player->actorState == 2) {
            if (player->inputFlags & 0x200) {
                g_playerDebugThrowHeadingOffset += 0.06981318f;
            } else if (player->inputFlags & 0x100) {
                g_playerDebugThrowHeadingOffset -= 0.06981318f;
            } else if (player->inputFlags & 0x800) {
                g_playerDebugThrowDistance -= 4.096f;
            } else if (player->inputFlags & 0x400) {
                g_playerDebugThrowDistance += 4.096f;
            }
            angle = body->heading + g_playerDebugThrowHeadingOffset;
            x = body->pos.x + g_playerDebugThrowDistance * Gu_Sinf(angle);
            Gsky_SetPlayerViewInputs(view, 1, angle, 0.0f, 0.0f, 0.0f, x, body->pos.y + 81.92f,
                          body->pos.z + g_playerDebugThrowDistance * Math_Cosf(angle), 0.0f, *(Shared_Quad *)&body->orientation, (s32)body->model14,
                          0.0f, 3.0f);
        }
        Camera_UpdateViewProjectionAndEffects(view);
    }
    Playerai_UpdateAimAndLockMarker(player);
}
/**
 * Restores some of a living player's health each frame when the regeneration conditions hold.
 * @behavior With flags bit 4 and positive health, adds elapsed time times the fast rate, caps at maximum and also
 *    writes the actor and mirrored health. Otherwise, only when settings.local is set, a definition speed at or
 *    above the threshold and nonzero health add an amount proportional to that speed, capped at maximum; this is
 *    skipped when the control flag and tag mode are both set.
 * @param player Player whose health is raised.
 * @note The slow path tests the speed stored in the definition, not the current movement speed.
 */
void Player_UpdateHealthRegeneration(Player *player) {
    f32 limitedHealth;
    f32 regenValue;
    f32 currentValue;
    s32 maxHealth;
    s32 newHealth;
    if ((player->flags & 4) && player->health > 0) {
        maxHealth = Player_GetMaxHealth(player);
        regenValue = player->health + g_frameElapsedTime * g_fastHealthRegenerationTuning.second;
        limitedHealth = maxHealth;
        if (!(limitedHealth <= regenValue)) {
            limitedHealth = regenValue;
        }
        newHealth = limitedHealth;
        player->health = newHealth; player->actorParts[0].active = newHealth; player->actorParts[1].active =
            player->health;
        return;
    }
    regenValue = (*(struct Body * *)&player->definition)->speed;
    if (g_frontendScreenStatus.settings.local == 0) return;
    if (regenValue < g_movementHealthRegenerationSpeedThreshold) return;
    currentValue = player->health;
    if (currentValue == 0.0f) return;
    if (player->ctrl->flag != 0 && g_frontendScreenStatus.modes.tag != 0) return;
    regenValue = currentValue + (s32)(regenValue * g_movementHealthRegenerationSpeedScale) * (g_frameElapsedTime * g_movementHealthRegenerationTuning.first);
    player->health = RW_MIN_LT(regenValue, Player_GetMaxHealth(player));
}





struct CCollisionInfo2_t;


#if !(defined(VERSION_US_REV1))

#endif
#if !(defined(VERSION_US_REV1))

#endif
#if defined(VERSION_US_REV1)

#endif
#if defined(VERSION_US_REV1)

#endif
/**
 * Runs a player's per-frame simulation from timers and movement through world interaction and state upkeep.
 * @behavior Scales g_frameElapsedTime by the player's time effects (restoring it after movement), updates health
 *    and damage, runs the pose handler, moves with collision, applies surface damage, links, triggers, pickups
 *    and teleports, and handles falling out of the level. It then updates animation, models, cheats, weapon and
 *    team wheels, the item menu and the timed reaction effects.
 * @param player Player to simulate; its actor record, input, timers, weapons and effects are updated.
 * @note Input "pressed" words are cleared for the movement step, then the saved input is restored.
 */
void Player_UpdateBodyMovementAndActions(Player *player)
{
  CVector3 prev;
  struct Shared_Input saved;
  CVector3 diff;
  struct Shared_Placed found;
  struct Shared_Scratch scratch;
  f32 depth;
  f32 swim;
  Player *actor;
  s32 linkFlags;
  s32 soundFlags;
  s32 human;
  f32 scale;
  f32 remaining;
  f32 moved;
  f32 rise;
  f32 floor;
  f32 amount;
  f32 actorReach;
  f32 actorRadius;
  f32 actorHeight;
  f32 actorBaseOffset;
  struct Shared_Model *model;
  CVector3 *pos;
  struct RegionSet *material;
  struct RegionSet *before;
  struct RegionSet *after;
  struct Shared_Model *oldModel;
  struct Shared_Model *newModel;
  struct Shared_Pickup *entry;
  struct Shared_PickupDef *def;
  s32 *stateFlags;
  s32 ground;
  s32 flag;
  s32 hit;
  s32 sound;
  s32 first;
  s32 second;
  s32 low;
  s32 i;
  s32 enable;
  s32 offset;
  s32 count;
  s32 drain;
  s32 flags;
  void (*update)(void *, void *);
  s32 cur;
  s32 held;
  f32 goal;
  f32 change;
  WeaponInfo *slotInfo;
  struct Shared_Effect *effect;
  f32 lo;
  struct RegionSet *under;
  s32 slot;
  struct Shared_Game *game;
  CGameStatus *net;
  struct Shared_World *world;
  s16 next770;
  u16 next770u;
  linkFlags = 0;
  soundFlags = 0;
  scale = g_frameElapsedTime;
  if (player->reactionFlags & 0x2000)
  {
    g_frameElapsedTime = scale * g_playerMovementTimeScale;
  }
  else
    if (player->reactionFlags & 0x80)
  {
    g_frameElapsedTime = scale * g_playerAlternateMovementTimeScale;
  }
  else
    if (player->timeScale > 0.0f)
  {
    g_frameElapsedTime = scale * player->timeScale;
  }
  human = player->actorState == 2;
  actor = player;
  if (Cinema_IsSequenceInWindow() != 0)
  {
    human = 1;
  }
  game = &g_gameSettings;
  if (game->local != 0)
  {
    human = 1;
  }
  Portal_UpdateActorCurrentNode(&g_navigationGraph, player);
  if (player->computer != 0)
  {
    Nav_UpdateComputerPlayerStatus((struct Brain *)player->controller);
  }
  if (game->local != 0)
  {
    Cache_SetResourceActivityState(8);
  }
  enable = 0;
  player->actorParts[0].controller = player;
  player->actorParts[1].controller = player;
  if ((player->movementFlags & 0x1000) && (game->local == 0))
  {
    enable = (game - 1)->flags == 0;
  }
  SoundElement_SetMusicGainScalingEnabled(enable);
  if (g_frontendScreenStatus.settings.local == 0)
  {
    if ((!((g_playerAlternateActionModifierEnabled != 0) && ((*(Shared_Input *)&player->tuning).held & 0x20)))
            && ((*(Shared_Input *)&player->tuning).pressed & 0x800))
    {
      if (player->toggleState != 0)
      {
        player->toggleState = 0;
      }
      else
      {
        player->toggleState = 1;
      }
    }
    if ((((g_frontendScreenStatus.settings.local == 0) && (!((player->weaponWheel.m_QuickSelect != 0)
            && (player->weaponWheel.m_Mode != 0)))) && (!((g_playerAlternateActionModifierEnabled != 0)
            && ((*(Shared_Input *)&player->tuning).held & 0x20))))
            && ((*(Shared_Input *)&player->tuning).pressed & 0x200))
    {
      slotInfo = (WeaponInfo *)g_weaponInfoByType[player->weapon];
      next770 = slotInfo->alternate;
      next770u = (u16)slotInfo->alternate;
      if (next770 != (-1))
      {
        if (player->weaponSlots[next770].owned != 0)
        {
          player->weapon = next770u;
        }
      }
    }
  }
  Player_UpdateHealthRegeneration(player);
  Playerai_UpdateDamageTimers(player);
  Playerai_UpdateReactionReserve(player);
  Playerai_UpdateDelayedDamage(player);
  actor->actorParts[0].flags &= ~0x20000;
  if (human && (player->cooldown <= 0.0f))
  {
    Gobjinst_UpdateActorRootDisplacement(actor);
  }
  if (((u16) player->pose) >= 2)
  {
    Actor_ApplySupportingPlatformMotion(actor, &actor->actorParts[0].behaviorFlags);
  }
  net = &g_gameSettings.counters;
  if (((net->m_bFragTagOn != 0) && (net->m_FragTagFlipTimer == 0)) && (player->profile->bonus == 1))
  {
    linkFlags |= 0x2000;
    soundFlags |= 0x400000;
  }
  if ((g_gameSettings.counters.m_bCTFOn != 0) && (player->profile->bonus == 1))
  {
    linkFlags |= 0x2000;
  }
  if (player->rideLiftTimer > 0.0f)
  {
    f32 left = player->rideLiftTimer - g_frameElapsedTime;
    if (left < 0.0f)
    {
      left = 0.0f;
    }
    player->rideLiftTimer = left;
  }
  if (player->damageCooldown > 0.0f)
  {
    f32 left = player->damageCooldown - g_frameElapsedTime;
    if (left < 0.0f)
    {
      left = 0.0f;
    }
    player->damageCooldown = left;
  }
  saved = (*(Shared_Input *)&player->tuning);
  for (remaining = g_frameElapsedTime; remaining > 0.0f;)
  {
    remaining = 0.0f;
    player->prevState = (u16) player->pose;
    player->savedStateTimer = player->sequenceFlags;
    model = actor->model14;
    Player_UpdateMovementSpeedFactor(player, actor, InstHdr_FindActorModelEntry(actor));
    if (g_frontendScreenStatus.settings.local == 0)
    {
      pos = &player->pos;
      if (((model != 0) && (pos != 0)) && (model->flags & 0x40))
      {
        amount = (f32) ((s32) (Graphu64_GetTrianglePlaneHeight(model, pos->x, pos->z) - Region_GetPolygonHeight(model, pos->x, pos->z)));
        if (amount < 1024.0f)
        {
          SoundElement_SetClampedAudioLevel(1.0f - (amount * 0.0009765625f));
          goto rumbled;
        }
      }
      SoundElement_SetClampedAudioLevel(0.0f);
      rumbled:
      ;

      ;
      ;
    }
    player->movementTimeScale = g_frameElapsedTime * player->cameraScale;
    Playerai_UpdateModelBlend(player, actor);
    player->landing =
        Gu_Sqrtf((player->stick * player->stick) + (player->lateralSpeed * player->lateralSpeed));
    player->bobSpeed += player->landing * 0.021000001579523087f;
    player->bobStrength += player->landing * 0.00010000000474974513f;
    player->previousPosition = actor->pos;
    player->poseTimer += g_frameElapsedTime;
    ground = InstHdr_GetActorMotionState(actor);
    if (((ground != 0) && (player->active == 0)) && (player->lastVelY < (-51.19999694824219f)))
    {
      Gobjinst_ReadActorMotionIndex(actor);
    }
    player->active = ground;
    player->lastVelY = actor->actorParts[0].position1.y;
    if (((ground == 0) && (player->pose != 15)) && (!(actor->movementFlags & 0x2000)))
    {
      player->jumpDelay += g_frameElapsedTime;
    }
    else
    {
      player->jumpDelay = 0.0f;
    }
    if ((((u16) player->pose) >= 2) && (player->health != 0))
    {
      f32 target;
      Player_TryEnterHitReactionState(player, actor);
      Playerai_TryEnterMotionFlagState(player, actor);
      if (((Playerai_TryEnterBodyFlagState(player, actor) == 0) && (player->kickYaw != 0.0f))
              && (!(actor->movementFlags & 0x100)))
      {
        if (((f32) XMath_AbsoluteInteger((s32) player->kickYaw)) < 0.7853982448577881f)
        {
          actor->heading += player->kickYaw;
        }
        player->kickYaw = 0.0f;
      }
      target = 0.0f;
      if (((((WeaponInfo *)g_weaponInfoByType[player->selectedAction])->capacity <= 0)
              || (player->chargeEnabled == 0)) || ((g_gameSettings.counters.m_bFragTagOn != 0)
              && (player->profile->bonus != 0)))
      {
        effect = &player->effect;
        player->chargeEnabled = 0;
        cur = effect->state;
        if ((cur != 0) && (cur != 3))
        {
          effect->state = 3;
        }
      }
      if ((player->health != 0) && (player->chargeEnabled != 0))
      {
        target = 0.7f;
        player->chargeEnabled = 1;
      }
      player->chargeBlendTarget = target;
      Playerai_EmptyWeaponEffectHook(&player->effect, player);
      Graphu64_EaseValueToward(&player->chargeBlend, target, 0.5f);
      if ((target == 0.0f) && (player->chargeBlend < 0.01f))
      {
        player->chargeBlend = 0.0f;
      }
    }
    if ((Cinema_IsSequenceInWindow() == 0) || (((u32) (((u16) player->pose) - 22)) < 12))
    {
      update = player->states[player->pose].update;
      if (update != 0)
      {
        update(player, actor);
      }
    }
    material = InstHdr_FindActorModelEntry(actor);
    if (material != 0)
    {
      GameObject_ApplyMaterialCurrents(actor, (struct RegionSet *)material, &player->previousPosition, 1);
      if ((material->flags & 0x4000) && (player->health > 0))
      {
        Player_SetPlayerState(player, player, 32);
        Barrel_FillDamagePacket(scratch.views0.view0_0.damage, 0, 0x3E700, 25.599998f, 128, 0);
        Playerai_ApplyDamagePacket(player, &player->actorParts[0].behaviorFlags,scratch.views0.view0_0.damage);
      }
      if (material->flags & 0x80000)
      {
        player->effectCountdown -= g_frameElapsedTime;
        if (player->effectCountdown <= 0.0f)
        {
          if (player->health > 0)
          {
            Barrel_FillDamagePacket(scratch.views0.view0_0.damage, 0, material->deathHitPoints << 8, 25.599998f, 128, 0);
            Playerai_ApplyDamagePacket(player, &player->actorParts[0].behaviorFlags, scratch.views0.view0_0.damage);
  }
          player->effectCountdown = material->deathTimeDelay;
        }
        player->partner = 0;
      }
    }
    held = actor->movementFlags & 0xC0000;
    flag = held != 0;
    stateFlags = player->states[player->pose].flags;
    if (player->forceCrouch != 0)
    {
      flag = 1;
      if (player->pose != 4)
      {
        Player_SetPlayerState(player, actor, 4);
      }
    }
    goal = 0.0f;
    if (flag)
    {
      goal = 40.96f;
    }
    depth = player->crouchDepth;
    Graphu64_EaseValueToward(&depth, goal, 0.25f);
    do
    {
      change = depth - player->crouchDepth;
      if (change < 0.0f)
      {
        if ((-change) < 0.001f)
        {
          goto still;
        }
      }
      else
        if (change < 0.001f)
      {
        still:
        change = 0.0f;

      }
      moved = player->crouchDepth + change;
      change = 40.96f - moved;
      lo = -10.24f;
    }
    while (0);
    player->crouchDepth = moved;
    if ((lo <= change) && (change <= 10.24f))
    {
      *stateFlags |= 0x80;
    }
    else
    {
      *stateFlags &= ~0x80;
    }
    {
      f32 target = 0.0f;
      f32 step;
      if (((u32) (((u16) player->pose) - 9)) < 4)
      {
        target = 66.56f;
      }
      swim = player->eyeOffset;
      Graphu64_EaseValueToward(&swim, target, 0.25f);
      step = swim - player->eyeOffset;
      if (step < 0.0f)
      {
        if ((-step) < 0.001f)
        {
          goto calm;
        }
      }
      else
        if (step < 0.001f)
      {
        calm:
        step = 0.0f;

      }
      player->eyeOffset += step;
    }
    rise = ((((*(struct Shared_Body * *)&player->definition)->ceiling - player->cameraOffset) - player->crouchDepth)
        - player->eyeOffset) - player->heightDelta;
    if (rise > 0.0f)
    {
      actorReach = InstHdr_GetActorReach(actor);
      actorRadius = Gobjinst_GetActorRadius(actor);
      actorHeight = Gobjinst_GetActorHeight(actor);
      actorBaseOffset = InstHdr_GetActorBaseOffset(actor);
      scratch.views0.view0_1.to.x = actor->pos.x;
      scratch.views0.view0_1.to.y = actor->pos.y + rise;
      scratch.views0.view0_1.to.z = actor->pos.z;
      if (Unicol_SweepActorMotion(actor, actor->pos, scratch.views0.view0_1.to, &g_playerCollisionProbe, actorReach, actorRadius, actorHeight,
          actorBaseOffset) != 0)
      {
        floor = (*(CVector3 *)&g_collisionCurrentActor->vecE4).y - actor->pos.y;
        player->previousPosition.y -= rise - floor;
        rise = floor;
      }
    }
    player->heightDelta += rise;
    Playerai_SetInheritedMotionFlags(player, actor, material);
    if (player->rangeTimer > 0.0f)
    {
      player->rangeTimer -= g_frameElapsedTime;
      if (player->rangeTimer < 0.0f)
      {
        player->rangeTimer = 0.0f;
      }
    }
    Player_UpdatePlayerEffectLights(player, actor);
    oldModel = actor->model14;
    prev = actor->pos;
    before = InstHdr_FindActorModelEntry(actor);
    if (player->respawnHealth != 0)
    {
      actor->actorParts[0].flags |= 0x10000;
      if (player->cooldown > 0.0f)
      {
        player->previousPosition = player->pos;
      }
      hit = Unicol_MoveActorWithCollision(actor, player->previousPosition, stateFlags);
      actor->actorParts[0].flags &= ~0x10000;
    }
    else
    {
      hit = 0;
    }
    newModel = actor->model14;
    after = InstHdr_FindActorModelEntry(actor);
    if (before != after)
    {
      Link_DispatchObjectLinks(oldModel, linkFlags | 2, actor);
      Link_DispatchObjectLinks(newModel, linkFlags | 1, actor);
      if ((after != 0) && (after->flags & 0x80000))
      {
        player->effectCountdown = after->deathTimeDelay;
      }
    }
    Scene_UpdateMovementTriggers(&g_world, actor, &prev, &actor->pos);
    if (hit != 0)
    {
      if ((g_currentActorInstance.instance0 != 0) && ((*(u8 *)g_currentActorInstance.instance0) == 1))
      {
        Link_DispatchActorLinks(g_currentActorInstance.instance0, soundFlags | 2, actor);
      }
      if (g_collisionProbePrimaryActor != 0)
      {
        Link_DispatchObjectLinks(g_collisionProbePrimaryActor, linkFlags | 4, actor);
      }
      Player_TryThrowSelectedActor(player, actor, stateFlags);
      Player_ReturnZeroStub(player, actor, stateFlags);
      if ((g_playerMovementRuleMode == 2) && (((u32) (((u16) player->pose) - 5)) < 2))
      {
        if (actor->actorParts[0].position1.y > 0.0f)
        {
          actor->actorParts[0].position1.y = 0.0f;
        }
        player->pose = 6;
        player->lateralSpeed *= 0.001f;
        player->stick *= 0.001f;
      }
    }
    if ((g_currentActorInstance.instance0 != 0) && ((*(u8 *)g_currentActorInstance.instance0) == 3))
    {
      Pickup_TryCollectActor(player, g_currentActorInstance.instance0);
    }
    if ((before != 0) && (after != 0))
    {
      if (after->flags & 0x4000000)
      {
        if (after->saveCheckpointId != player->model)
        {
          player->model = after->saveCheckpointId;
        }
      }
      if (after->flags & 0x8000000)
      {
        player->model = after->saveCheckpointId;
        player->saveCheckpointId = after->saveCheckpointId;
        g_world.selectionValues[3] = after->saveCheckpointId;
      }
    }
    world = &g_world;
    for (i = 0; i < world->count; i++)
    {
      entry = (Shared_Pickup *)world->objects[i];
      if (entry != 0)
      {
        if ((!(((struct Shared_PickupDef *)entry->actor.definition)->flags & 4)) && ((def = (struct Shared_PickupDef *)entry->actor.definition) != 0))
        {
          diff.x = player->pos.x - entry->actor.position0.x;
          diff.y = player->pos.y - entry->actor.position0.y;
          diff.z = player->pos.z - entry->actor.position0.z;
          if (((f32) ((s32) Gu_Sqrtf(((diff.x * diff.x) + (diff.y * diff.y)) + (diff.z * diff.z)))) < def->radius)
          {
            if (Scene_FindPlacedObjectsByKey(&g_world, -1, def->item, &found, 1) != 0)
            {
              world->offset.x = player->pos.x - found.pos.x;
              world->offset.y = player->pos.y - found.pos.y;
              world->offset.z = player->pos.z - found.pos.z;
            }
            else
            {
              world->offset = diff;
            }
            SoundElement_PlaySoundAtPosition(560, player->pos, 0, -1);
            Player_PlacePlayerAtSpawnPoint(player, def->item, 0, 0);
            break;
          }
        }
      }
    }

    (*(Shared_Input *)&player->tuning).pressed = 0;
    (*(Shared_Input *)&player->tuning).reservedWord = 0;
    (*(Shared_Input *)&player->tuning).reservedWord1 = 0;
    (*(Shared_Input *)&player->tuning).reservedWord2 = 0;
  }

  (*(Shared_Input *)&player->tuning) = saved;
  {
    f32 fade = player->timeScale;
    g_frameElapsedTime = scale;
    if (fade != 0.0f)
    {
      f32 left = fade - (scale * 0.042857144f);
      if (left < 0.0f)
      {
        left = 0.0f;
      }
      if (player->rangeTimer)
      {
        fade = left;
      }
      else
      {
        fade = left;
      }
      player->timeScale = fade;
    }
  }
  under = InstHdr_FindActorModelEntry(actor);
  if ((under != 0) && (under->flags & 0x4000))
  {
    actor->actorParts[0].position1.y = 0.0f;
  }
  else
    if (actor->pos.y < (g_sceneMinimumActorHeight - 5120.0f))
  {
    Player_PlacePlayerAtSpawnPoint(player, player->model, 0, 0);
  }
  if (InstHdr_GetActorMotionState(actor) != 0)
  {
    player->previousTarget = actor->pos;
  }
  if (human)
  {
    sound = 102;
    if (g_frontendScreenStatus.settings.local != 0)
    {
      if ((g_gameSettings.counters.m_bFragTagOn != 0) && (player->profile->bonus != 0))
      {
        sound = g_fragTagModelId;
      }
      else
      {
        sound = g_characterModelIds[(*(struct Shared_Body * *)&player->definition)->kind];
        player->playerId = player->profile->variant;
      }
    }
    ((void (*)(void *, void *, s32, s32))Scene_ChangeInstanceModel)(&g_world, player, sound, player->animation);
    if (player->secondEffectId != player->animation)
    {
      if ((Gobjinst_RequestAnimationKind(actor, player->animation, 0) == 0) && (Cinema_IsSequenceInWindow() != 0))
      {
        Gobjinst_RequestAnimationKind(actor, 7000, 0);
      }
    }
    first = Gobjinst_ChooseAnimationVariant(actor, player->animation, -1);
    second = Gobjinst_ChooseAnimationVariant(actor, player->animation, first);
    low = second;
    if (second > first)
    {
      low = first;
    }
    flag = second;
    if (flag < first)
    {
      flag = first;
    }
    if (actor->actorParts[0].animationPending != 0)
    {
      if (actor->actorParts[0].animation == low)
      {
        if (Graphu64_RandomFloat(100.0f) < 0.4f)
        {
          Gobjinst_RequestAnimationIndex(actor, flag, 0);
          actor->actorParts[0].animationPending = 0;
        }
      }
      else
      {
        Gobjinst_RequestAnimationIndex(actor, low, 0);
        actor->actorParts[0].animationPending = 0;
      }
    }
  }
  if (!human)
  {
    Gobjinst_UpdateActorGroundRotation(actor);
  }
  (*(Shared_Emitter *)&player->actorParts[1]).pos = player->pos;
  (*(Shared_Emitter *)&player->actorParts[1]).model = player->model14;
  (*(Shared_Emitter *)&player->actorParts[1]).reservedFloat = player->emitterFloat;
  (*(Shared_Emitter *)&player->actorParts[1]).yaw = player->heading;
  (*(Shared_Emitter *)&player->actorParts[1]).rotation = (*(Shared_Quad *)&player->orientation);
  player->requestedPosition = player->pos;
  if ((g_gameSettings.flags & 8) || ((g_gameSettings.counters.enabled != 0) && (player->profile->enabled != 0)))
  {
    player->ammo[0] = Player_GetAmmoCapacity(player, 0, 0);
    player->ammo[1] = Player_GetAmmoCapacity(player, 1, 0);
    player->ammo[2] = Player_GetAmmoCapacity(player, 2, 0);
  }
  if (g_gameSettings.flags & 4)
  {
    for (slot = 21; slot >= 0; slot--)
    {
      player->weaponSlots[slot].owned = 1;
    }

  }
  if (player->camera != 0)
  {
    player->camera->monochrome = player->pickupEffectToggle;
    player->camera->effectArgument = player->pendingBonus;
  }
  if (player->pendingBonus != 0)
  {
    count = player->pendingBonus;
    drain = (count * 2) / 3;
    if (drain < 5)
    {
      drain = 5;
    }
    if (count < drain)
    {
      player->pendingBonus = 0;
    }
    else
    {
      player->pendingBonus = count - drain;
    }
  }
  TeamSelect_UpdateDraftPanel(&player->weaponWheel, player, &player->actorParts[1].behaviorFlags);
  Cteamselect_UpdateTeamWheel(&player->teamWheel, player, &player->actorParts[1].behaviorFlags);
  if (player->selectedAction == 0)
  {
    player->states = (void *)&g_playerSpecialAnimationTable;
  }
  else
  {
    player->states = g_playerActionStateHandlers;
  }
  ItemMenu_UpdateToggleMenu(&player->itemMenu, player);
  if (player->cooldown > 0.0f)
  {
    player->cooldown -= g_frameElapsedTime;
    if (player->cooldown <= 0.0f)
    {
      player->actorParts[0].flags |= 0x1000000;
    }
  }
  if (player->impulse > 0.0f)
  {
    player->impulse -= scale;
    if (player->impulse <= 0.0f)
    {
      player->impulse = 0.0f;
      player->reactionFlags &= ~0x2000;
    }
  }
  if (player->glow > 0.0f)
  {
    f32 left = player->glow - g_frameElapsedTime;
    if (!(left >= 0.0f))
    {
      left = 0.0f;
    }
    player->glow = left;
  }
  ((LevelActor *)(*(Shared_Input *)&player->tuning).shadow)->position0 = player->pos;
  if ((player->computer != 0) && (g_gameSettings.counters.transitionActive == 0))
  {
    offset = 23;
  }
  else
  {
    offset = 0;
    if (g_playerWeaponClassMode != 1)
    {
      offset = 23;
    }
  }
  ((void (*)(void *, void *, s32, s32))Scene_ChangeInstanceModel)(&g_world, &(*(Shared_Emitter *)&player->actorParts[1]),
      ((WeaponInfo *)g_weaponInfoByType[player->selectedAction])->model + offset,
      player->actorParts[1].animationTable->defaultAnimation);
  if (!(player->actorParts[0].flags & 0x400))
  {
    player->secondEffectId = player->animation;
  }
  if (player->reactionFlags & 0x4000)
  {
    if (player->cooldown <= 0.0f)
    {
      player->reactionFlags &= ~0x4000;
    }
  }
  if (player->reactionFlags & 0x2000)
  {
    if (player->impulse <= 0.0f)
    {
      player->reactionFlags &= ~0x2000;
    }
  }
  if ((!(player->reactionFlags & 0x10020)) && (player->reactionFlags != 0))
  {
    player->fxTime -= g_frameElapsedTime;
    if (player->fxTime <= 0.0f)
    {
      player->fxLevel = 0.0f;
      player->fxStage = -1;
      player->fxTime = 0.0f;
      player->fxSpeed = 0.0f;
      player->reactionFlags &= 0xFFFF6000;
    }
    else
    {

      f32 right;
      f32 prior;
      f32 left;
      prior = player->fxLevel;
      right = player->rightAxisValue;
      left = prior - right;
      if (left < 0.0f)
      {
        left = 0.0f;
      }

      if (player->rangeTimer)
      {
        right = left;
      }
      else
      {
        right = left;
      }
      player->fxLevel = right;
    }
  }
  else
    if (player->reactionFlags & 0x10000)
  {
    player->fxTime = ((player->fxTime--) < 0.0f) ? (0.0f) : (player->fxTime--);
    player->ammo[1] = ((player->ammo[1]--) < 0) ? (0) : (player->ammo[1]--);
    if ((player->ammo[1] == 0) || (player->fxTime == 0.0f))
    {
      player->fxTime = 0.0f;
      player->reactionFlags &= ~0x18400;
    }
  }
  else
    if (player->reactionFlags & 0x20)
  {
    if (player->fxStage == (-1))
    {
      player->fxTime = 0.0f;
      player->fxStage = 0;
      player->fxSpeed = 75.0f;
    }
    if (player->fxStage == 0)
    {
      player->fxTime += g_frameElapsedTime;
      if ((player->fxTime > 15.0f) || (player->fxTime < 0.0f))
      {
        player->fxSpeed = -player->fxSpeed;
      }
      if (player->fxTime > 30.0f)
      {
        player->fxTime = 0.0f;
        player->fxStage = 1;
        player->fxSpeed = 20.0f;
      }
    }
    else
      if (player->fxStage == 1)
    {
      player->fxTime += g_frameElapsedTime;
      if (player->fxTime > 75.0f)
      {
        player->fxStage = 2;
        player->fxTime = 0.0f;
      }
    }
    else
      if (player->fxStage == 2)
    {
      player->fxTime += g_frameElapsedTime;
      if (player->fxTime >= 150.0f)
      {
        player->fxStage = 3;
        player->fxTime = 0.0f;
      }
    }
    else
      if (player->fxStage == 3)
    {
      player->fxTime += player->fxSpeed;
      if (player->fxTime > 600.0f)
      {
        player->fxStage = -1;
        player->fxTime = 0.0f;
        player->reactionFlags &= ~0x20;
      }
    }
  }
}

/* Switches a player to a new state unless option g_gameSettings.local is on, Playerai_IsRoundEndState refuses and the
   state is not 0x13 to 0x15: keeps the previous state and timer, clears flag 0x800000, runs the new
   state's entry handler from the player's state table, loads the state's timer and its
   nonzero parameter, and returns 1 with the counter cleared when the handler left
   the state in place, otherwise 0. */


/**
 * Moves a player into a new pose state and runs that state's entry handler.
 * @behavior Refuses (when g_gameSettings.local is set and the round is ending) all but states 19 to 21.
 *    Otherwise saves the previous pose and timer, clears weapon flag 0x800000, stores the state, calls its enter
 *    handler, loads the resulting state's timer and nonzero animation parameter, and clears poseTimer when the
 *    handler did not change the state.
 * @param player Player to change.
 * @param stateContext Context passed to the enter handler.
 * @param state Index into the player's state table.
 * @return 1 when the player is left in the requested state, otherwise 0.
 * @hazard state is not range checked before indexing the state table.
 */
s32 Player_SetPlayerState(Player *player, void *stateContext, s32 state) {
    void (*enter)(void *, void *);
    s32 parameter;

    if (g_gameSettings.local != 0 && Playerai_IsRoundEndState(player) != 0 && state != 21 && state != 19 && state != 20) {
        return 0;
    }
    player->previous = player->pose;
    player->flags660 = player->sequenceFlags;
    player->pose = state;
    player->actorParts[0].flags &= ~0x800000;
    enter = player->states13B4[state].enter;
    if (enter != 0) {
        enter(player, stateContext);
    }
    player->sequenceFlags = player->states13B4[player->pose].timer;
    parameter = player->states13B4[player->pose].parameter;
    if (parameter != 0) {
        player->animation = parameter;
    }
    if (player->pose == state) {
        player->poseTimer = 0;
        return 1;
    }
    return 0;
}

/* Sets a player's movement speed factor: g_playerBaseAndEasyMovementFactors[0] in states 0 and 1, otherwise the
   character's speed of its descriptor, which for a computer player (0x1450) is scaled twice by
   its skill byte (g_playerBaseAndEasyMovementFactors[1] then g_playerMediumAndHardMovementFactors[1] for skill 0,
       g_playerMediumAndHardMovementFactors[0] then g_playerGroundMovementSpeedLimits
   for skill 1, unchanged for skill 2, other values reset to 0), then by the game option factor
   of g_gameSettings when enabled, and by the ground's factor when state bits 3 are
   clear, there is ground, and InstHdr_GetActorMotionState reports true or the ground is flagged 0x800. */


/**
 * Recomputes how strongly a player's velocity translates into movement this frame.
 * @behavior Writes cameraScale: a base factor for poses 0 and 1, otherwise the definition speed, scaled twice by
 *    computer difficulty (0 or 1; 2 is unscaled), by the g_gameSettings speed factor when enabled, and by the
 *    ground speed factor when motion state bits 3 are clear and the actor is grounded or the ground has 0x800.
 * @param actorView Player whose factor is written.
 * @param bodyActor LevelActor supplying the definition speed and motion state.
 * @param ground Model record under the actor, or null.
 * @note A computer difficulty outside 0 to 2 is overwritten with 0 in the profile.
 */
void Player_UpdateMovementSpeedFactor(void *actorView, void *bodyActor, struct RegionSet *ground) {
    u8 *options;

    if ((u16)((Player *)actorView)->pose < 2) {
        ((Player *)actorView)->cameraScale = g_playerBaseAndEasyMovementFactors[0];
        return;
    }
    ((Player *)actorView)->cameraScale = ((MovementDescriptor *)(((LevelActor *)bodyActor)->definition))->speed;
    if (((Player *)actorView)->computer != 0) {
        switch (((Player *)actorView)->profile->difficulty) {
        default:
            ((Player *)actorView)->profile->difficulty = 0;
        case 0:
            ((Player *)actorView)->cameraScale *= g_playerBaseAndEasyMovementFactors[1];
            break;
        case 1:
            ((Player *)actorView)->cameraScale *= g_playerMediumAndHardMovementFactors[0];
            break;
        case 2:
            break;
        }
        if (((Player *)actorView)->computer != 0) {
            switch (((Player *)actorView)->profile->difficulty) {
            default:
                ((Player *)actorView)->profile->difficulty = 0;
            case 0:
                ((Player *)actorView)->cameraScale *= g_playerMediumAndHardMovementFactors[1];
                break;
            case 1:
                ((Player *)actorView)->cameraScale *= g_playerGroundMovementSpeedLimits[0];
                break;
            case 2:
                break;
            }
        }
    }
    options = (u8 *)&g_gameSettings;
    if (options[29] != 0) {
        ((Player *)actorView)->cameraScale *= ((Shared_Game *)options)->speedFactor;
    }
    if (!(((LevelActor *)(bodyActor))->motionState & 3) && ground != 0
        && (InstHdr_GetActorMotionState(bodyActor) != 0 || (ground->flags2 & 0x800))) {
        ((Player *)actorView)->cameraScale *= ground->cameraMovementScaler;
    }
}


/**
 * Tests whether a player can afford one shot of a weapon in the current fire mode.
 * @behavior Picks the ammo slot from the weapon class for fire mode 1, else the alternate class. Weapon 3 needs 3
 *    or 25 rounds (modes 1 and 2) and weapon 4 needs 5 or 48; others need the cost in the class record.
 * @param object Player whose ammo and fire mode (gear) are read.
 * @param weaponNumber Index into g_weaponInfoByType.
 * @return 1 when there is enough ammo, 0 when not, -1 when there is no ammo slot or cost or the mode is not 1 or 2.
 * @hazard weaponNumber is not range checked.
 */
s32 Player_HasAmmoForMode(void *object, s32 weaponNumber)
{
    Player *player = object;
    s32 weapon = weaponNumber;
    s32 slot;
    WeaponInfo *definition;
    s16 *condition;

    definition = g_weaponInfoByType[weapon];
    if (player->actorParts[1].gear == 1) {
        condition = definition->weaponClass;
    } else {
        condition = definition->alternateClass;
    }
    slot = condition != 0 ? condition[0] : -1;
    if (slot != -1) {
        if (player->actorParts[1].gear == 2) {
            switch (weapon) {
            default: {
                s16 *alternate = ((WeaponInfo *)g_weaponInfoByType[weapon])->alternateClass;
                if (alternate != 0) {
                    return player->ammo[slot] >= alternate[3];
                }
                return -1;
            }
            case 4:
                return player->ammo[slot] >= 48;
            case 3:
                return player->ammo[slot] >= 25;
            }
        }
        if (player->actorParts[1].gear == 1) {
            switch (weapon) {
            default: {
                s16 *primary = ((WeaponInfo *)g_weaponInfoByType[weapon])->weaponClass;
                if (primary != 0) {
                    return player->ammo[slot] >= primary[3];
                }
                return -1;
            }
            case 4:
                return player->ammo[slot] >= 5;
            case 3:
                return player->ammo[slot] >= 3;
            }
        }
    }
    return -1;
}


/* Uses the same capacity rule as Player_IsAmmoPickupBelowCapacity. If the slot has room,
   a positive addition to an empty slot queues weapon 1, 5 or 4 for slots 0, 1 or 2.
   The sum is narrowed to s16 before the upper clamp. Returns whether the slot had room. */


/**
 * Grants ammo to one of a player's slots without exceeding its capacity.
 * @behavior Takes capacity from the definition, or, when controllerMode is 1, the base table plus a profile bonus
 *    for human players. Below capacity, adds amount and clamps; filling an empty slot 0, 1 or 2 also sets
 *    weaponWheel.m_DisplaySlot to 1, 5 or 4.
 * @param player Player receiving ammo.
 * @param slot Ammo slot index, or -1 for none.
 * @param amount Rounds to add.
 * @return 1 when the slot was below capacity, otherwise 0.
 * @hazard Slot -1 still reads ammo[-1], and writes it if its value is negative.
 */
s32 Player_AddAmmo(void *player, s32 slot, s32 amount) {
    s16 *count;
    s32 cap;
    s32 room;
    s32 total;
    s32 have;

    count = (&((Player *)(player))->ammo[0] + slot);
    if (slot == -1) {
        cap = 0;
    } else if (g_gameSettings.controllerMode != 1) {
        cap = ((Desc *)((Player *)(player))->definition)->intelligence.ammoMax[slot];
    } else {
        cap = g_baseAmmoCapacities[slot];
        if (((Player *)(player))->computer == 0) {
            if (slot == 0) {
                cap += g_localPlayerProfiles[((Player *)(player))->slot].bonus0;
            } else if (slot == 1) {
                cap += g_localPlayerProfiles[((Player *)(player))->slot].bonus1;
            } else if (slot == 2) {
                cap += g_localPlayerProfiles[((Player *)(player))->slot].bonus2;
            }
        }
    }
    have = *count;
    room = have < cap;
    if (room) {
        if (have == 0 && amount > 0) {
            switch (slot) {
            case 0:
                ((Player *)(player))->weaponWheel.m_DisplaySlot = 1;
                break;
            case 1:
                ((Player *)(player))->weaponWheel.m_DisplaySlot = 5;
                break;
            case 2:
                ((Player *)(player))->weaponWheel.m_DisplaySlot = 4;
                break;
            }
        }
        total = (s16) (*count += amount);
        if (total > cap) {
            total = cap;
        }
        *count = total;
    }
    return room;
}

/* An unknown pickup returns zero. Otherwise compares the signed ammo count
   indexed from player offset 0x5F4 against the capacity. The cap is zero for slot -1, comes from
   the player's definition when g_gameSettings.controllerMode != 1, and otherwise comes from
   g_baseAmmoCapacities with a profile bonus for slots 0 through 2 when the player's computer flag is zero. */

/**
 * Tells whether a player still has room for the ammo a pickup type would give.
 * @behavior Looks up the pickup with Pickup_FindAmmoEntry and compares its slot's ammo with the capacity rule
 *    used by Player_AddAmmo. Writes nothing.
 * @param context Player whose ammo is checked.
 * @param pickupType Pickup type id.
 * @return 1 when below capacity, 0 when full or the type is not an ammo pickup.
 * @hazard For a slot of -1 it reads ammo[-1] and compares it with 0.
 */
s32 Player_IsAmmoPickupBelowCapacity(void *context, s32 pickupType) {
    void *pickup;
    s32 slot;
    s16 *count;
    s32 cap;
    s32 base;

    pickup = Pickup_FindAmmoEntry(pickupType);
    if (pickup == 0) {
        return 0;
    }
    slot = ((AmmoPickupDefinition *)(pickup))->effect.index;
    count = (&((Player *)(context))->ammo[0] + slot);
    if (slot == -1) {
        cap = 0;
    } else {
        if (g_gameSettings.controllerMode != 1) {
            base = ((Desc *)((Player *)(context))->definition)->intelligence.ammoMax[slot];
        } else {
            base = g_baseAmmoCapacities[slot];
            if (((Player *)(context))->computer == 0) {
                if (slot == 0) {
                    base += g_localPlayerProfiles[((Player *)(context))->slot].bonus0;
                } else if (slot == 1) {
                    base += g_localPlayerProfiles[((Player *)(context))->slot].bonus1;
                } else if (slot == 2) {
                    base += g_localPlayerProfiles[((Player *)(context))->slot].bonus2;
                }
            }
        }
        cap = base;
    }
    return *count < cap;
}

/* Starts a player's ducking states from input: with button 0x1000 held and the player not already
   down (states 9 to 0xC or 0x26) it enters state 0xC, or while being hit (states 0x13 to 0x15) keeps
   the button latched instead; otherwise, when not being hit, holding direction bits 0x2000
   without 0x3, on the ground or descending no faster than g_playerGroundMovementSpeedLimits[1] and not already down, it
   enters state 0xA. Returns whether a state was entered. */


/**
 * Starts a ducking pose when the player's input or downward motion calls for one.
 * @behavior Unless already in pose 9 to 12 or 38: motion bit 0x1000 enters pose 12, or in poses 19 to 21 latches
 *    bit 0x1000 in movementFlags. Otherwise, outside poses 19 to 21, motion bits 0x2003 equal to 0x2000 with
 *    vertical velocity at most 0 and above the limit enter pose 10. Uses Player_SetPlayerState.
 * @param player Player whose pose is read and changed.
 * @param bodyActor LevelActor supplying input flags and vertical velocity.
 * @return 1 when a change to pose 10 or 12 was requested, otherwise 0.
 */
s32 Player_TryEnterHitReactionState(void *player, void *bodyActor) {
    s16 state;
    s32 hit;

    if (((LevelActor *)(bodyActor))->motionState & 0x1000) {
        state = ((Player *)(player))->pose;
        if (state != 11) {
            if (state != 12) {
                if (state != 9) {
                    if (state != 10) {
                        if (state != 38) {
                            if (state == 21 || state == 19 || state == 20) {
                                hit = 1;
                            } else {
                                hit = 0;
                            }
                            if (hit) {
                                ((Player *)(player))->movementFlags |= 0x1000;
                                return 0;
                            }
                            Player_SetPlayerState(player, bodyActor, 12);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    state = ((Player *)(player))->pose;
    if (state == 21 || state == 19 || state == 20) {
        hit = 1;
    } else {
        hit = 0;
    }
    if (hit) {
        return 0;
    }
    if ((((LevelActor *)(bodyActor))->motionState & 0x2003) != 0x2000) {
        return 0;
    }
    if (!(((LevelActor *)(bodyActor))->position1.y <= 0.0f)) {
        return 0;
    }
    if (!(g_playerGroundMovementSpeedLimits[1] < ((LevelActor *)(bodyActor))->position1.y)) {
        return 0;
    }
    state = ((Player *)(player))->pose;
    if (state == 11) {
        return 0;
    }
    if (state == 12) {
        return 0;
    }
    if (state == 9) {
        return 0;
    }
    if (state == 10) {
        return 0;
    }
    if (state == 38) {
        return 0;
    }
    Player_SetPlayerState(player, bodyActor, 10);
    return 1;
}

/**
 * Handles a flagged player colliding with an enemy, flinging the enemy or only shaking the player's view.
 * @behavior Requires player flag 0x8000 and a touched instance that is a kind 1 actor with definition kind 1,
 *    other than the selected actor, which must be set. An active actor gets velocity from the player's speed and
 *    angle, timer -1 and state 52 (flag 0x200 too if the selected actor's kind is 46), with a heavy shake;
 *    otherwise only a light shake starts.
 * @param playerObject Player record of the thrower.
 * @param positionObject Position and facing angle of the player.
 * @param stateFlags Unused.
 * @return 1 when the contact was handled, otherwise 0.
 */
s32 Player_TryThrowSelectedActor(void *playerObject, void *positionObject, s32 *stateFlags) {
    Player *player = playerObject;
    LevelActor *position = positionObject;
    LevelActor *actor, *selected;
    s32 kind;
    f32 offset, scale, xSpeed, angle;
    { void *object = g_currentActorInstance.instance0; actor = object; }
    if (!(player->sequenceFlags & 0x8000)) goto invalid;
    if (!actor) return 0;
    selected = (LevelActor *)player->mount;
    if (actor == selected) goto invalid;
    if (actor->kind != 1) return 0;
    kind = actor->definition->kind;
    if (kind != 1 || !selected) return 0;
    if (actor->active) {
        angle = position->yaw;
        offset = g_playerThrowHeightOffset;
        xSpeed = player->stick * Gu_Sinf(angle + offset);
        scale = g_playerThrowForwardScale;
        actor->position1.x = xSpeed * scale;
        actor->position1.y = player->stick * g_playerThrowVerticalSpeedScale;
        actor->position1.z = player->stick * Math_Cosf(position->yaw + offset) * scale;
        if (player->camera)
            Gsky_StartScaledShake(player->camera, g_playerHeavyThrowShakeStrength, 100.0f, g_playerHeavyThrowShakeStrength,
                g_playerHeavyThrowShakeDuration, kind, position->position0);
        if (selected->animationMarker == 46) actor->behaviorFlags |= 0x200;
        actor->animationState = -1;
        Actor_RequestActorState(actor, &actor->behaviorFlags, 52);
    } else if (player->camera)
        Gsky_StartScaledShake(player->camera, g_playerLightThrowShakeStrength, 60.0f, g_playerLightThrowShakeStrength,
            g_playerLightThrowShakeDuration, kind, position->position0);
    return 1;
invalid:
    return 0;
}

/* A turn-rate table (g_playerAirViewAngleParameters and its siblings): yawScale gates and scales stick yaw, yawRate and
   pitchRate are the base smoothing rates, pitchScale scales pitchRate, downScale/upScale scale the
   look-down and look-up stick. */
typedef struct ViewTuning {
    f32 yawScale;
    f32 yawRate;
    f32 pitchRate;
    f32 pitchScale;
    f32 downScale;
    f32 upScale;
} ViewTuning;
/* The ground model's surface word: bits 0x6000 == 0x2000 mark ground that stops the view turning. */
/* Smooths a player's view: the turn and look rates are the tuning table's rates damped by the state
   and scaled by the profile's yaw and pitch sensitivities (128 = centre); control mode 1
   locks the look rate at 0.5 and mode 0 without the pitch option at 0.8. Unless the body stands on
   a surface that stops turning, the heading eases toward the stick yaw, then the pitch offset eases
   toward the stick pitch (degrees to radians). */
#if !(defined(VERSION_US_REV1))

#endif
#if !(defined(VERSION_US_REV1))

#endif
#if !(defined(VERSION_US_REV1))

#endif
#if defined(VERSION_US_REV1)

#endif
#if defined(VERSION_US_REV1)

#endif
#if defined(VERSION_US_REV1)

#endif
/**
 * Turns the player toward the stick yaw and eases the view pitch, using profile sensitivity and state damping.
 * @behavior Does nothing while locked or in cooldown. Eases body heading toward the steer input unless the surface
 *    bits 0x6000 equal 0x2000 or yawScale is 0, and eases pitchOffset toward the scaled pitch input. Rates shrink
 *    with chargeBlend; control settings can fix the pitch rate at 0.5 or 0.8.
 * @param player Player supplying input and profile; pitchOffset is updated.
 * @param body Actor whose heading is turned.
 * @param tuning Yaw and pitch rates and scales for the current movement mode.
 */
void Player_UpdateViewAngles(Player *player, Player *body, ViewTuning *tuning) {
    f32 sens, decay, damp, yawSens, yawValue, yawRate, pitchSens, pitchValue, pitchRate, input, value, yawDelta;
    AiProfile *profile;
    struct RegionSet *surface;
    if (player->locked != 0 || 0.0f < player->cooldown) return;
    decay = player->chargeBlend * 0.99f;
    profile = player->profile;
    sens = (f32)profile->yawSensitivity * 0.0078125f - 1.0f;
    yawSens = sens * 0.5f;
    damp = 1.0f - decay;
    yawValue = damp * tuning->yawRate;
    yawRate = yawSens + 0.875f;
    yawRate *= yawValue;
    sens = (f32)profile->sensitivity * 0.0078125f - 1.0f;
    pitchSens = sens * 0.4f;
    pitchValue = damp * tuning->pitchRate * tuning->pitchScale;
    pitchRate = pitchSens + 0.6f;
    pitchRate *= pitchValue;
    if (profile->controlMode != 0) {
        if (profile->controlMode == 1) pitchRate = 0.5f;
    } else if (profile->pitchMode == 0) pitchRate = 0.8f;
    surface = InstHdr_FindActorModelEntry(body);
    if (surface == 0 || (((RegionDamageWord *)&surface->deathHitPoints)->word & 0x6000) != 0x2000) {
        if (tuning->yawScale != 0.0f) {
            yawDelta = player->steer;
            yawDelta *= 80.0f;
            yawDelta = yawDelta * tuning->yawScale;
            yawDelta = yawDelta * 0.017453294f;
            Graphu64_EaseValueToward(&body->heading, body->heading + yawDelta, yawRate);
        }
    }
    input = -player->pitch * 80.0f;
    if (input < 0.0f) value = input * -0.71619713f * tuning->downScale;
    else value = input * 0.71619713f * tuning->upScale;
    value = value * 0.017453294f;
    Graphu64_EaseValueToward(&player->pitchOffset, value, pitchRate);
}

/* Updates player forward, strafe and impulse velocities, accumulates movement and plays the impulse sound. */


/**
 * Integrates a walking player's forward, strafe and boost speeds into this frame's movement.
 * @behavior Does nothing during a cinema sequence or while lockState is set. Accelerates or decays stick and
 *    lateralSpeed, clamps their combined motion, adds forward and side boosts (actionFlags 8 and 4, buttonHistory[1] 1 and
 *    2) and adds the result times movementTimeScale to previousPosition. A boost adds 7.5 cooldown and plays the
 *    boost sound.
 * @param player Player whose speeds, cooldown and movement target are updated.
 * @param body Actor supplying heading and sound position.
 * @param movementProfile Limits, accelerations, decays and boost sound.
 */
void Player_UpdateGroundThrustAndBoost(Player *player, Player *body, SharedMovement *movementProfile) {
    CVector3 motion;
    f32 forwardSpeed;
    f32 updatedForwardSpeed;
    f32 boostCooldown;
    f32 forwardSpeedLimit;
    f32 unusedBoostFloat1;
    f32 forwardMotionX;
    f32 strafeSpeed;
    f32 unusedFloat;
    f32 unusedBoostFloat2;
    f32 strafeSpeedLimit;
    f32 unusedBoostFloat3;
    f32 unusedFloat1;
    f32 unusedBoostFloat4;
    f32 unusedBoostFloat5;
    f32 forwardBoostSpeed;
    f32 unusedBoostFloat6;
    f32 unusedBoostFloat7;
    f32 unusedBoostFloat8;
    f32 strafeSpeedMagnitude;
    s32 boostButtons;
    s32 unusedBoostStatus;
    s32 boostApplied;
    s32 boostReady;
    CVector3 *movementOutput;

    if (Cinema_IsSequenceActive() == 0) {
        boostApplied = 0;
        if (player->lockState == 0) {
            boostCooldown = player->boostCooldown;
            boostReady = 1;
            if (!(boostCooldown <= 0.0f)) {
                boostReady = 0;
                player->boostCooldown = (f32) (boostCooldown - (&g_frameElapsedTime)[0]);
            }
            forwardSpeed = player->stick; forwardSpeedLimit = movementProfile->speedLimit;
            if (forwardSpeed < 0.0f ? forwardSpeedLimit < -forwardSpeed : forwardSpeedLimit < forwardSpeed) {
                player->stick = Graphu64_DecayToZero(player->stick, movementProfile->speedDecay*0.5f);
            } else if (player->forward != 0.0f && player->chargeEnabled != 2) {
                player->stick = Graphu64_IntegrateBoundedValue(player->stick,
                    player->forward*movementProfile->acceleration,
                        (player->forward<0.0f?-player->forward:player->forward)*movementProfile->speedLimit);
            } else {
                player->stick = Graphu64_DecayToZero(player->stick, movementProfile->speedDecay);
            }
            forwardMotionX = player->stick * Gu_Sinf(body->heading + 3.1415927f);
            motion.y = 0;
            motion.x = forwardMotionX;
            motion.z = player->stick * Math_Cosf(body->heading + 3.1415927f);
            strafeSpeed = player->lateralSpeed; strafeSpeedLimit = movementProfile->strafeLimitOrBoostDecay;
            if (strafeSpeed < 0.0f ? strafeSpeedLimit < -strafeSpeed : strafeSpeedLimit < strafeSpeed) {
                player->lateralSpeed = Graphu64_DecayToZero(player->lateralSpeed,
                    movementProfile->strafeDecayOrLiftAcceleration*0.5f);
            } else if (player->strafe != 0.0f) {
                player->lateralSpeed = Graphu64_IntegrateBoundedValue(player->lateralSpeed,
                    player->strafe*movementProfile->strafeAccelerationOrBoostSpeed,
                        (player->strafe<0.0f?-player->strafe:player->strafe)
                            *movementProfile->strafeLimitOrBoostDecay);
            } else {
                player->lateralSpeed = Graphu64_DecayToZero(player->lateralSpeed,
                    movementProfile->strafeDecayOrLiftAcceleration);
            }
            motion.x += player->lateralSpeed * Gu_Sinf(body->heading - 1.5707964f);
            motion.z += player->lateralSpeed * Math_Cosf(body->heading - 1.5707964f);
            strafeSpeedMagnitude = player->lateralSpeed;
            if (strafeSpeedMagnitude < 0.0f) {
                strafeSpeedMagnitude = -strafeSpeedMagnitude;
            }
            updatedForwardSpeed = player->stick;
            if (updatedForwardSpeed < 0.0f) {
                if (-updatedForwardSpeed < strafeSpeedMagnitude) {
                    goto block_35;
                }
                goto block_36;
            }
            if (updatedForwardSpeed < strafeSpeedMagnitude) {
block_35:
                Graphu64_ClampMotionLength(&motion, movementProfile->strafeLimitOrBoostDecay);
            } else {
block_36:
                Graphu64_ClampMotionLength(&motion, movementProfile->speedLimit);
            }
            if (boostReady != 0) {
                boostButtons = player->actionFlags;
                if (boostButtons & 8) {
                    forwardBoostSpeed = movementProfile->boostSpeedOrLiftLimit;
                    boostApplied = 1;
                } else if (boostButtons & 4) {
                    forwardBoostSpeed = -movementProfile->boostSpeedOrLiftLimit * 0.5f;
                    boostApplied = 1;
                } else {
                    goto block_42;
                }
            } else {
block_42:
                forwardBoostSpeed = Graphu64_DecayToZero(player->forwardBoostSpeed, movementProfile->boostDecayOrLiftImpulse);
            }
            player->forwardBoostSpeed = forwardBoostSpeed;
            motion.x += player->forwardBoostSpeed * Gu_Sinf(body->heading + 3.1415927f);
            motion.z += player->forwardBoostSpeed * Math_Cosf(body->heading + 3.1415927f);
            if (boostReady && (player->buttonHistory[1] & 1)) {
                player->boostStrength = movementProfile->boostSpeedOrLiftLimit;
                player->boostStrength *= 0.75f;
                boostApplied = 1;
            } else if (boostReady && (player->buttonHistory[1] & 2)) {
                player->boostStrength = -movementProfile->boostSpeedOrLiftLimit*0.75f;
                boostApplied = 1;
            } else {
                player->boostStrength = Graphu64_DecayToZero(player->boostStrength,
                    movementProfile->boostDecayOrLiftImpulse*0.75f);
            }
            motion.x += player->boostStrength * Gu_Sinf(body->heading - 1.5707964f);
            motion.z += player->boostStrength * Math_Cosf(body->heading - 1.5707964f);
            Graphu64_ScaleVector(&motion, &motion, player->movementTimeScale);
            movementOutput = &player->previousPosition.x;
            Graphu64_AddVec3(movementOutput, movementOutput, &motion);
            if (boostApplied != 0) {
                player->boostCooldown = (f32) (player->boostCooldown + 7.5f);
                SoundElement_PlaySoundAtPosition(movementProfile->boostSoundId, body->pos, 0, -1);
            }
        }
    }
}

/* Updates flying-player thrust and impulses, transforms movement into world space and applies descent and roll. */


/**
 * Integrates aim-relative movement for a player in free flight or swimming, including boosts and lift.
 * @behavior Accelerates or decays stick and lateralSpeed, applies boosts, rotates the result by the aim
 *    quaternion and adds it times movementTimeScale to previousPosition. Lift inputs raise the body's vertical
 *    velocity; while it is negative, a speed-scaled gravity term is subtracted. Eases lean, and a boost adds 7.5
 *    cooldown and plays the boost sound.
 * @param player Player whose speeds, cooldown, lean and movement target are updated.
 * @param body Actor whose vertical velocity is changed and whose aim orients movement.
 * @param movementProfile Limits, accelerations, decays, lift values and boost sound.
 */
void Player_UpdateFlyingThrustAndBoost(Player *player, LevelActor *body,SharedMovement *movementProfile) {
    CVector3 v18, v28, v38, v48, v58;
    MatrixF rotationMatrix;
    CQuatern bodyRotation;
    f32 forwardSpeed;
    f32 upwardSpeedLimit;
    f32 verticalSpeed;
    f32 boostCooldown;
    f32 forwardSpeedLimit;
    f32 unusedBoostFloat1;
    f32 strafeSpeed;
    f32 unusedFloat2;
    f32 unusedBoostFloat2;
    f32 strafeSpeedLimit;
    f32 unusedBoostFloat3;
    f32 unusedBoostFloat4;
    f32 unusedBoostFloat5;
    f32 forwardBoostSpeed;
    f32 unusedBoostFloat6;
    f32 unusedBoostFloat7;
    f32 unusedBoostFloat8;
    f32 unusedFloat3;
    s32 boostButtons;
    s32 unusedBoostStatus;
    s32 boostReady;
    s32 boostApplied;

    boostApplied = 0;
    boostCooldown = player->boostCooldown;
    boostReady = 1;
    if (!(boostCooldown <= 0.0f)) {
        boostReady = 0;
        player->boostCooldown = (f32) (boostCooldown - (&g_frameElapsedTime)[0]);
    }
    forwardSpeed = player->stick; forwardSpeedLimit = movementProfile->speedLimit;
    if (forwardSpeed<0.0f ? forwardSpeedLimit < -forwardSpeed : forwardSpeedLimit < forwardSpeed) {
        player->stick = Graphu64_DecayToZero(player->stick, movementProfile->speedDecay*0.5f);
    } else if (player->forward != 0.0f) {
        player->stick = Graphu64_IntegrateBoundedValue(player->stick,
            player->forward*movementProfile->acceleration,
                (player->forward<0.0f?-player->forward:player->forward)*movementProfile->speedLimit);
    } else {
        player->stick = Graphu64_DecayToZero(player->stick, movementProfile->speedDecay);
    }
    strafeSpeed = player->lateralSpeed; strafeSpeedLimit = movementProfile->speedLimit;
    if (strafeSpeed<0.0f ? strafeSpeedLimit < -strafeSpeed : strafeSpeedLimit < strafeSpeed) {
        player->lateralSpeed = Graphu64_DecayToZero(player->lateralSpeed, movementProfile->speedDecay*0.5f);
    } else if (player->strafe != 0.0f) {
        player->lateralSpeed = Graphu64_IntegrateBoundedValue(player->lateralSpeed,
            player->strafe*movementProfile->acceleration,
                (player->strafe<0.0f?-player->strafe:player->strafe)
                    *movementProfile->speedLimit*0.75f);
    } else {
        player->lateralSpeed = Graphu64_DecayToZero(player->lateralSpeed, movementProfile->speedDecay);
    }
    if (boostReady != 0) {
        boostButtons = player->actionFlags;
        if (boostButtons & 8) {
            forwardBoostSpeed = movementProfile->strafeAccelerationOrBoostSpeed;
            boostApplied = 1;
        } else if (boostButtons & 4) {
            forwardBoostSpeed = -movementProfile->strafeAccelerationOrBoostSpeed * 0.5f;
            boostApplied = 1;
        } else {
            goto block_31;
        }
    } else {
block_31:
        forwardBoostSpeed = Graphu64_DecayToZero(player->forwardBoostSpeed, movementProfile->strafeLimitOrBoostDecay);
    }
    player->forwardBoostSpeed = forwardBoostSpeed;
    if (boostReady && (player->buttonHistory[1] & 1)) {
        player->boostStrength = movementProfile->strafeAccelerationOrBoostSpeed;
        player->boostStrength *= 0.75f;
        boostApplied = 1;
    } else if (boostReady && (player->buttonHistory[1] & 2)) {
        player->boostStrength = -movementProfile->strafeAccelerationOrBoostSpeed*0.75f;
        boostApplied = 1;
    } else {
        player->boostStrength = Graphu64_DecayToZero(player->boostStrength,
            movementProfile->strafeLimitOrBoostDecay*0.75f);
    }
    if ((boostReady != 0) && (player->actionFlags & 0x10)) {
        boostApplied = 1;
        body->position1.y = (f32) (body->position1.y + movementProfile->boostDecayOrLiftImpulse);
    }
    if (player->inputFlags & 0x10) {
        verticalSpeed = body->position1.y;
        upwardSpeedLimit = movementProfile->boostSpeedOrLiftLimit;
        if (verticalSpeed < upwardSpeedLimit) {
            body->position1.y =Graphu64_IntegrateBoundedValue(verticalSpeed, movementProfile->strafeDecayOrLiftAcceleration, upwardSpeedLimit);
        }
    }
    v18.x = 0.0f;
    v18.y = 0;
    v18.z = player->stick + player->forwardBoostSpeed;
    v28.x = player->lateralSpeed + player->boostStrength;
    v28.y = 0;
    v28.z = 0;
    bodyRotation = Gobjinst_BuildActorAimQuaternion((char *)body);
    MatrixFromQuaternion(&bodyRotation, &rotationMatrix);
    Graphu64_TransformPoint(&rotationMatrix, &v18, &v38);
    Graphu64_TransformPoint(&rotationMatrix, &v28, &v48);
    player->previousPosition.x = (f32) (player->previousPosition.x + ((v38.x + v48.x) * player->movementTimeScale));
    player->previousPosition.y = (f32) (player->previousPosition.y + ((v38.y + v48.y) * player->movementTimeScale));
    player->previousPosition.z = (f32) (player->previousPosition.z + ((v38.z + v48.z) * player->movementTimeScale));
    if (body->position1.y < 0.0f) {
        Graphu64_AddVec3(&v58, &v38, &v48);
        body->position1.y = (f32) (body->position1.y -(player->actionDefinitions[player->pose].physics->gravity * (Gu_Sqrtf((v58.x * v58.x) + (v58.y * v58.y) + (v58.z * v58.z)) / (movementProfile->speedLimit * 4.0f)) * player->movementTimeScale));
    }
    Graphu64_EaseValueToward(&player->lean, ((player->lateralSpeed * 1.8f) + (player->steer * 16.0f)) * 0.01745329424738884f, 0.04f);
    if (boostApplied != 0) {
        player->boostCooldown = (f32) (player->boostCooldown + 7.5f);
        SoundElement_PlaySoundAtPosition(movementProfile->boostSoundId, body->position0, 0, -1);
    }
}

/* Settles a player's weapon sway and applies its walking bob unless the player is recoiling:
   eases the kick angles and the three sway angles back to rest,
   caps the bob speed and bob strength and decays both, clearing them once the
   strength falls below 0.06, then advances the bob phase from the stride and eases the
   weapon height (from the model's height or a default) and its side and forward
   offsets along the camera's heading. */

/**
 * Lets view sway settle and applies the walking bob to the eye height and offsets.
 * @behavior Skipped while cooldown is positive. Eases lean, kickYaw and sway to 0, caps and decays bobSpeed and
 *    bobStrength (both cleared below strength 0.06), then eases baseHeight toward 0.9 of the definition height
 *    (82.944 without one) plus the bob, and sideOffset and forwardOffset along the camera yaw.
 * @param player Player whose sway and bob fields are updated.
 * @param camera Actor whose yaw orients the offsets.
 */
void Player_UpdateWeaponSwayAndBob(Player *player, LevelActor *camera) {
    f32 step;
    f32 phase;
    f32 height;
    f32 rate;
    f32 amount;

    if (!(player->cooldown > 0.0f)) {
        Graphu64_EaseValueToward(&player->lean, 0.0f, 0.25f);
        Graphu64_EaseValueToward(&player->kickYaw, 0.0f, 0.5f);
        step = 0.08726647496f;
        player->sway[0] = Graphu64_DecayToZero(player->sway[0], step);
        player->sway[1] = Graphu64_DecayToZero(player->sway[1], step);
        player->sway[2] = Graphu64_DecayToZero(player->sway[2], step);
        if (21.0f < player->bobSpeed) {
            player->bobSpeed = 21.0f;
        }
        if (0.1f < player->bobStrength) {
            player->bobStrength = 0.1f;
        }
        player->bobSpeed = Graphu64_DecayToZero(player->bobSpeed, 0.11666667f);
        player->bobStrength = Graphu64_DecayToZero(player->bobStrength, 0.00055555557f);
        if (player->bobStrength < 0.06f) {
            player->bobSpeed = player->bobStrength = 0.0f;
        }
        phase = player->poseTimer * player->bobSpeed * 0.017453294f;
        if ((*(struct Model * *)&player->definition) != 0) {
            height = (*(struct Model * *)&player->definition)->height * 0.9f;
        } else {
            height = 82.94399261f;
        }
        rate = 0.5f;
        Graphu64_EaseValueToward(&player->baseHeight, height + player->bobStrength * (Gu_Sinf(phase) * 10.24f), rate);
        amount = player->bobStrength * (Math_Cosf(phase) * 8.192f);
        Graphu64_EaseValueToward(&player->sideOffset, -Gu_Sinf(camera->yaw + 3.1415927f) * amount, rate);
        Graphu64_EaseValueToward(&player->forwardOffset, -Math_Cosf(camera->yaw + 3.1415927f) * amount, rate);
    }
}

/* Starts the effect of an object through Graphu64_EaseValueToward at half intensity, with a
   level taken from the owner scaled by g_playerOwnerHeightEffectTuning[0], or g_playerOwnerHeightEffectTuning[1] without an
   owner. */

/**
 * Smoothly moves an object's height-derived value toward the level set by its owner.
 * @behavior Eases effect740 at rate 0.5 toward the owner height times g_playerOwnerHeightEffectTuning[0], or
 *    toward element 1 when there is no owner.
 * @param object Object with the owner pointer and the eased value. MUST NOT be null.
 */
void Player_EaseOwnerHeightEffect(struct EffectOwnerObject *object) {
    f32 level;

    if (object->owner != 0) {
        level = object->owner->intelligence.collisionHeight * g_playerOwnerHeightEffectTuning[0];
    } else {
        level = g_playerOwnerHeightEffectTuning[1];
    }
    Graphu64_EaseValueToward(&object->effect740, level, 0.5f);
}


#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const float g_playerHealthRegenerationConstants[4] = {
    68.26667f, 0.1f, 256.0f, 0.06666667f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_playerBodyMovementConstants[2] = {
    0.25f, 1.3333334f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerHealthRegenerationConstantsUsRevision[4] = {
    68.26667f, 0.1f, 256.0f, 0.06666667f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerBodyMovementConstantsUsRevision[2] = {
    0.25f, 1.3333334f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_playerMovementSpeedConstants[5] = {
    1.0f, 0.833f, 0.917f, 0.833f,
    0.917f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_playerHitReactionConstants[1] = {
    -20.48f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_playerThrowConstants[7] = {
    3.1415927f, 2e+01f, 3e+01f, 1.0f,
    5e+01f, 1.0f, 3e+01f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerMovementSpeedConstantsUsRevision[5] = {
    1.0f, 0.833f, 0.917f, 0.833f,
    0.917f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerHitReactionConstantsUsRevision[1] = {
    -20.48f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerThrowConstantsUsRevision[7] = {
    3.1415927f, 2e+01f, 3e+01f, 1.0f,
    5e+01f, 1.0f, 3e+01f,
};
#endif
#if !(defined(VERSION_US_REV1))
const float g_playerOwnerHeightEffectConstants[2] = {
    0.9f, 82.94399f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_playerOwnerHeightEffectConstantsUsRevision[2] = {
    0.9f, 82.94399f,
};
#endif
