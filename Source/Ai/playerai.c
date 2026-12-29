#include "Ai/player_updateplayercamera.h"
#include "Engine/session.h"
#include "Ai/Weapon/weapon.h"
#include "Ai/Nav/Patrol/patrol.h"
#include "Render/shared_reactioninteraction.h"
#include "Render/material_color_and_fog_views.h"
#include "Ai/playerai.h"
#include "Common/model_render.h"
#include "Weapons/player_movement_interfaces.h"
#include "Common/integerstate2c.h"
#include "types.h"
#include "Achieve/achieve.h"
#include "Ai/player_drawtintedplayer.h"
#include "Common/resident_event_handler.h"
#include "Common/frontend_clock_state.h"
#include "Common/menulistscreen.h"
#include "Common/characterselectionroot.h"
#include "Common/weapon_unlock_presets.h"
#include "Weapons/player_inventory.h"
struct Player;
#include "Ai/Player/player_getammocapacity.h"
#include "Ai/Player/player_resetplayerforround.h"
#include "Ai/Player/player_startplayeranimation.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Game/builddirectionmatrix.h"
#include "Geometry/geometry_drawblendparts.h"
#include "Gobjinst/gobjinst_requestanimatedmodelvariant.h"
#include "Gsky/sky_postscaledscreenmessage.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Render/setn64_updatefadetransition.h"
#include "Weapons/playerai_applystun.h"
#include "Scene/cache_allocateresourceat.h"
#include "Engine/Scene/scene_findtrackedactors.h"
#include "Render/movingai.h"
#include "Common/pakqueuestate.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Common/animationtriggerdefinition.h"
#include "Common/self.h"
#include "Common/viewflags.h"
#include "Weapons/weapon_switch_actions.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Audio/voice.h"
#include "Engine/Instance/gobjinst_getactoroffsetpositionandmodel.h"
#include "Gsky/sky.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.h"
#include "Camera/camera.h"
#include "Engine/contpad.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Ai/player_ammo_gift.h"
#include "Achieve/match_qualifies.h"
#include "Ai/Nav/portal.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#include "Render/rangenode.h"
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#include "Ai/cteamselect.h"
#include "Common/player_record_and_fragtag_views.h"
#include "Common/player_sequence_state.h"
#include "Data/WeaponCallbacks/playerai_initializeplayerhealth.h"
#include "Engine/Audio/voice.h"
#include "Frontend/player.h"
#include "Common/player_score_table.h"
#include "Ai/player.h"
#include "Scene/scene_findtrackedactors.h"
#include "Ui/XFiles/x_plus.h"
#endif

/* Steps an animation cursor one frame: looks up the clip in g_world_AchieveUpdateresultsscreen, keeps the previous frame,
   and moves forward in states 1 and 2 or backward in states 3 and 4; at either end a looping clip
   (mode 1) wraps and a ping-pong clip (mode 0) reverses direction. */


/**
 * Steps a route cursor one frame along its platform route, looping or turning around at the ends.
 * @behavior Looks up the route record for cursor->clip in g_world and copies frame into previous. States 1 and 2
 * set state to 1 and increment frame; states 3 and 4 set state to 3 and decrement it. Past an end, clip mode 1
 * wraps to the other end; mode 0 reflects to the second frame from that end and flips the direction state. Any
 * other state changes only previous.
 * @param cursor Route cursor holding the route index, current and previous frame, and direction state.
 * @hazard A clip mode other than 0 or 1 leaves frame outside the route once it passes an end.
 */
void Playerai_AdvanceRouteCursor(Cursor *cursor) {
    Clip *clip;
    s32 frames;
    s32 state;

    clip = Scene_GetPlatformRoute(&g_world, cursor->clip);
    frames = clip->frames;
    state = cursor->state;
    cursor->previous = cursor->frame;
    switch (state) {
    case 1:
    case 2:
        {
            cursor->state = 1;
            if (++cursor->frame == frames) {
                switch (clip->mode) {
                case 1:
                    cursor->frame = 0;
                    break;
                case 0:
                    cursor->frame = frames - 2;
                    cursor->state = 3;
                    break;
                }
            }
        }
        break;
    case 3:
    case 4:
        {
            cursor->state = 3;
            if (--cursor->frame < 0) {
                switch (clip->mode) {
                case 0:
                    cursor->frame = 1;
                    cursor->state = 1;
                    break;
                case 1:
                    cursor->frame = frames - 1;
                    break;
                }
            }
        }
    }
}


/**
 * Starts a forward-moving route cursor at the route frame nearest to a position.
 * @behavior Sets state to 1, stores the route index in clip, sets frame from Scene_FindNearestRouteFrame on
 * g_world and clears previous to 0.
 * @param cursorState Route cursor to initialize.
 * @param initialState Platform route index, stored in clip (not a direction state).
 * @param position World position to search from.
 */
void Playerai_InitializeRouteCursor(RouteCursorState *cursorState, s32 initialState, void *position) {
    cursorState->state = 1;
    cursorState->clip = initialState;
    cursorState->frame = Scene_FindNearestRouteFrame(&g_world, initialState, position);
    cursorState->previous = 0;
}


/**
 * Returns the route point at the cursor's current frame.
 * @behavior Returns Scene_GetPlatformRoutePoint of g_world for cursor->clip and cursor->frame.
 * @param cursor Route cursor.
 * @return Pointer into the route's point table.
 * @hazard Neither the route index nor the frame is range checked.
 */
PathMotionWaypoint *Playerai_GetRouteCursorPoint(Cursor *cursor) {
    return Scene_GetPlatformRoutePoint(&g_world, cursor->clip, cursor->frame);
}

/**
 * Returns the route point at the cursor's previous frame, despite the name.
 * @behavior Returns Scene_GetPlatformRoutePoint of g_world for cursor->clip and cursor->previous, the frame held
 * before the last advance (0 right after initialization).
 * @param cursor Route cursor.
 * @return Pointer into the route's point table.
 * @hazard Neither the route index nor the frame is range checked.
 */
PathMotionWaypoint *Playerai_GetRouteCursorNextPoint(Cursor *cursor) {
    return Scene_GetPlatformRoutePoint(&g_world, cursor->clip, cursor->previous);
}

/**
 * Sets an actor definition header to its defaults.
 * @behavior Writes gate = 1, kind = 0, character = 0, first = 0 and send = -1.
 * @param record Header to initialize.
 */
void Playerai_InitializeCompactAnimationState(CompactAnimationState *record) {
    record->definition.gate = 1;
    record->definition.kind = 0;
    record->definition.character = 0;
    record->definition.first = 0;
    record->definition.send = -1;
}

/**
 * Provides an empty weapon effect hook.
 * @behavior Does nothing; it only reserves a 16 byte stack frame.
 * @param effect Weapon effect record, unused.
 * @param player Owning player, unused.
 */
void Playerai_EmptyWeaponEffectHook(void *effect, void *player) {
    char unusedStackPadding[0x10]; /* reserves the original stack frame size */
}


/**
 * Draws a player's animated effect model into a camera view with its own matrix and fixed lighting.
 * @behavior Invalidates material keys and returns if the model is 0 or active is 0. Otherwise appends
 * perspective and bilinear commands to g_displayListCursor, clears the depth rectangle of the camera view, builds
 * a scale, yaw, pitch and translate matrix, and stores it in fixed point inside the object, in the slot chosen by
 * g_lightingBufferIndex. Video mode index 2 rescales it first. Queues the model with g_playerModelLighting,
 * flushes the batch, then resets color dither and the alpha override.
 * @param object AnimationSprite record with model, active flag, scale, angles, position and matrix buffers.
 * @param camera GameplayCamera whose view rectangle is used.
 */
void Playerai_DrawAnimatedSprite(char *object, char *camera) {
    f32 first[16];
    f32 second[16];
    s32 output[4];
    Gfx *command;
    f32 x;
    f32 y;
    f32 z;
    f32 viewRight;
    char *matrix;

    Geometry_InvalidateMaterialKeys();
    if (((AnimationSprite *)(object))->model == 0 || ((AnimationSprite *)(object))->active == 0) {
        return;
    }

    Geometry_SetColorDither(192);
    Geometry_SetPrimitiveAlphaOverride(1, 32);

    command = g_displayListCursor++;
    gDPSetTexturePersp(command, G_TP_PERSP);
    command = g_displayListCursor++;
    gDPSetTextureFilter(command, G_TF_BILERP);
    Geometry_BeginModelBatch();

    x = ((GameplayCamera *)(camera))->viewLeft;
    y = ((GameplayCamera *)(camera))->viewTop;
    z = ((GameplayCamera *)(camera))->viewHeight + y;
    viewRight = ((GameplayCamera *)(camera))->viewWidth + x;
    SetN64_ClearDepthRect(&g_gameSession, (s32)x, (s32)viewRight, (s32)y, (s32)z, 0);

    Graphu64_BuildScaleMatrix(first, ((AnimationSprite *)(object))->scaleX,
                   ((AnimationSprite *)(object))->scaleY, ((AnimationSprite *)(object))->scaleZ);
    YawMatrix(first, ((AnimationSprite *)(object))->yaw);
    PitchMatrix(first, ((AnimationSprite *)(object))->pitch);
    TranslateMatrix((char *)first, ((AnimationSprite *)(object))->position.x,
                   ((AnimationSprite *)(object))->position.y, ((AnimationSprite *)(object))->position.z);
    SwapMatrixUpForward(first);

    matrix = (char *)second;
    CopyMatrix(second, first);
    if (g_frontendCurrentVideoModeIndex == 2) {
        Graphu64_ScaleMatrixWorld(matrix, g_playerAnimatedSpriteScaleX, g_playerAnimatedSpriteScaleYZ, g_playerAnimatedSpriteScaleYZ);
    }
    {
        s32 offset = (g_lightingBufferIndex << 6) + 16;
        Graphu64_ConvertMatrixToFixed(matrix, object + offset);
    }
    Graphu64_TransformPoint(first, (char *)&((LevelActor *)object)->transform[13], output);
    {
        s32 offset = (g_lightingBufferIndex << 6) + 16;
        Geometry_QueueDirectModel(((AnimationSprite *)(object))->model, (s32)(object + offset),
                       (intptr_t)&g_playerModelLighting, 0, -1);
    }
    Geometry_FlushModelBatch();
    Geometry_SetColorDither(0);
    Geometry_SetPrimitiveAlphaOverride(0, 32);
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Selects the current language's string from a per-language text pointer table (European builds).
 * @behavior Returns entry settings->language of the pointer table at text.
 * @param text Table of string pointers, one per language.
 * @param settings Menu settings supplying the language index.
 * @return The selected string.
 * @hazard The language index is not range checked.
 */
static inline char *reactionText(void *text, MenuSettings *settings) { return ((char **)text)[settings->language]; }
#else
/**
 * Reads the string from a single-entry text pointer slot (non-European builds).
 * @behavior Returns the first pointer stored at text; the language setting is ignored.
 * @param text Slot holding a string pointer.
 * @param settings Menu settings, unused.
 * @return The string.
 */
static inline char *reactionText(void *text, MenuSettings *settings) { return *(char **)text; }
#endif


/**
 * Advances a message slot index around the four-entry message ring.
 * @behavior Increments the value and reduces it modulo 4.
 * @param next Slot index updated in place.
 */
static inline void nextMessage(s32 *next) {
    (*next)++;
    *next %= 4;
}

/**
 * Posts the frag tag or capture the flag kill messages to the dead player's and the scorer's views.
 * @behavior Returns unless the match is local. For two different players it returns unless the first one's
 * profile byte 0x8F (the frag tag or flag marker) is set, and unless frag tag or capture the flag is on. It formats
 * "tagged by" or "killed by" plus a name, and "you tagged" plus a name, into each player's four-slot message
 * ring; capture the flag adds one follow-up line each. Messages are posted only where the player has a view.
 * Finally advances the second player's messageNext, also when killer equals victim.
 * @param killer Despite the name, the player who died (the only caller passes the damaged player).
 * @param victim Despite the name, the player credited with the kill.
 * @param interaction Damage packet, unused.
 * @note Capture the flag reuses the frag tag "you tagged" string for the scorer.
 */
void Player_PostKillMessages(Shared_ReactionPlayer *killer, Shared_ReactionPlayer *victim, Shared_ReactionInteraction *interaction) {
    MenuSettings *settings = &g_frontendScreenStatus.settings;
    CGameStatus *modes;
    if (!settings->local) return;
    if (killer != victim) {
        if (!killer->statistics->bonus) return;
        modes = &g_frontendScreenStatus.counters;
        if (modes->m_bFragTagOn) {
            SetN64_CopyString(killer->messages[killer->messageNext], reactionText(&g_tagKillerMessage, settings));
            SetN64_CopyString(killer->messages[killer->messageNext]+10, victim->statistics->name);
            if (killer->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, killer->owner, killer->messages[killer->messageNext], 1.5f);
            nextMessage(&killer->messageNext);
            SetN64_CopyString(victim->messages[victim->messageNext], reactionText(&g_tagVictimMessage, settings));
            SetN64_CopyString(victim->messages[victim->messageNext]+11, killer->statistics->name);
            if (victim->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, victim->owner, victim->messages[victim->messageNext], 1.5f);
        } else {
            if (!modes->m_bCTFOn) return;
            SetN64_CopyString(killer->messages[killer->messageNext], reactionText(&g_captureFlagKillerMessage, settings));
            SetN64_CopyString(killer->messages[killer->messageNext]+10, victim->statistics->name);
            if (killer->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, killer->owner, killer->messages[killer->messageNext], 1.5f);
            nextMessage(&killer->messageNext);
            SetN64_CopyString(killer->messages[killer->messageNext], reactionText(&g_captureFlagKillerFollowupMessage, settings));
            if (killer->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, killer->owner, killer->messages[killer->messageNext], 1.5f);
            nextMessage(&killer->messageNext);
            SetN64_CopyString(victim->messages[victim->messageNext], reactionText(&g_tagVictimMessage, settings));
            SetN64_CopyString(victim->messages[victim->messageNext]+11, killer->statistics->name);
            if (victim->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, victim->owner, victim->messages[victim->messageNext], 1.5f);
            nextMessage(&victim->messageNext);
            SetN64_CopyString(victim->messages[victim->messageNext], reactionText(&g_captureFlagVictimFollowupMessage, settings));
            if (victim->owner) Gsky_PostScaledScreenMessage(&g_frontendScreenStatus, victim->owner, victim->messages[victim->messageNext], 1.5f);
        }
    }
    nextMessage(&victim->messageNext);
}

/* Interaction and score records used to select reactions and record statistics. */

/* Selects and records a player's reaction to an interaction. */

/* Reaction thresholds are loaded from the cartridge's shared float table. */



/**
 * Applies a damage packet to a player and, on death, records kill statistics and scores.
 * @behavior Does nothing during cinema or when g_gameSettings.flags bit 0 is set. Some projectile types only
 * stun and return, add stun, heal (reactionFlags 0x1000) or zero the damage. Otherwise calls
 * Playerai_CreditDamageSource and Player_ApplyPlayerDamage, sets hitDirection, counts g_playerHitCounts and
 * marks a bot's lastAttacker. On the first processed death with a credited player it updates kill and death
 * tables, kill history, lastKiller, scores, g_teamScores and navigation node counters, posts messages and
 * retires the victim's particles. A suicide lowers the score; frag tag and flag modes keep the team score.
 * @param attacker Actor record of the DAMAGED player (its player field takes the damage).
 * @param damageState Damage state, unused.
 * @param packet Damage packet with source object, amount and flags; its amount may be rewritten.
 * @hazard packet is tested for NULL but then dereferenced by the normal damage path anyway.
 * @bug A killing hit from projectile type 1003 or 1046 increments special_hits through the credited player
 * without checking that one was found.
 */
void Playerai_ApplyDamagePacket(struct Shared_ReactionActor *attacker, void *damageState, struct Shared_ReactionInteraction *packet) {
    f32 facingSine;
    f32 sourceForwardProjection;
    f32 accumulatedStun;
    s32 *teamScoreSlot;
    s32 previousKillHistoryCursor;
    s32 healedHealth;
    s32 victimPlayerIndex;
    s32 killerPlayerIndex;
    s32 wasAlive;
    s32 statisticsValue; /* Integer result reused after each score value is stored. */
    s32 previousHealth;
    s32 nextKillHistoryCursor;
    s32 kind;
    s32 signedKillHistoryCursor;
    s32 hasSpecialSourceFlag;
    s32 clampedHealth;
    Player *damageSource;
    struct Shared_ReactionPlayer *damagedPlayer;
    struct Shared_ReactionPlayer *creditedPlayer;
    u16 *sourceHandle;
    s32 interactionType;
    u16 projectileType;
    s32 hitCounterIndex;
    s32 specialKillerTeam;
    s32 killerTeam;
    s32 score_owner_6;
    s32 score_owner_8;
    s32 *first_score_slot;
    s32 suicideTeam;
    u8 sourceKind;
    struct Shared_ReactionObjectKind *interactionObject;
    struct Shared_ReactionPlayer *projectileOwner;
    Player *reaction_source;
    Player *attributionSource;
    Player *attributed_actor;
    s32 projectile_present;
    PlayerSettings *victimKillStatistics;
    PlayerSettings *killerTeamStatistics;
    struct Shared_ReactionFlags *sourceFlags;
    NavigationSearchNode *actorStatisticsNode;

    PlayerSettings *suicideStatistics;
    PlayerSettings *suicideScoreStatistics;
    PlayerSettings *victimDeathStatistics;
    PlayerSettings *specialKillStatistics;
    PlayerSettings *specialScoreStatistics;
    PlayerSettings *killerScoreStatistics;
    PlayerSettings *specialHitStatistics;
    PlayerSettings *countedDeathStatistics;

    creditedPlayer = 0;
    kind = -1;
    if ((Cinema_IsSequenceInWindow() == 0) && (Cinema_IsSequenceActive() == 0) && !(g_gameSettings.flags & 1)) {
        damagedPlayer = attacker->player;
        sourceHandle = damagedPlayer->sourceModelHandles;
        wasAlive = damagedPlayer->health > 0;
        if (sourceHandle == 0) {
            goto flag_clear;
        }

        while (sourceHandle != 0) {
            sourceFlags = Scene_GetModelRecordByIndexPointer(&g_world, sourceHandle);
            hasSpecialSourceFlag = 0;
            if (sourceFlags == 0) {
                break;
            }
            hasSpecialSourceFlag = 1;
            if (sourceFlags->flags52 & 0x40) {
                goto flag_done;
            }
            break;
        }
flag_clear:
        hasSpecialSourceFlag = 0;
flag_done:

        if (hasSpecialSourceFlag != 0) {
            kind = 23;
        }
        if (damagedPlayer->action == 32) {
            kind = 32;
        }
        if (packet != 0) {
            interactionObject = packet->sourceObject;
            if ((interactionObject != 0) && (interactionObject->category == 2)) {
                interactionType = interactionObject->type;
                if (interactionType == 1074) {
                    goto block_45;
                }
                if (interactionType < 1075) {
                    if (interactionType == 1029) {
                        goto block_33;
                    }
                    if (interactionType < 1030) {
                        if ((interactionType == 1026) || (interactionType == 1028)) {
                            goto block_38;
                        }
                        goto block_47;
                    }
                    if (interactionType < 1054) {
                        if (interactionType < 1051) {
                            goto block_47;
                        }
                        goto block_early_return;
                    }
                    goto block_46;
                }
                if (interactionType < 1248) {
                    if (interactionType >= 1245) {
                        goto block_early_return;
                    }
                    if (interactionType == 1084) {
                        goto block_38;
                    }
                    if (interactionType == 1242) {
                        goto block_33;
                    }
                    goto block_47;
                }
                if (interactionType == 1251) {
                    goto block_45;
                }
                goto block_47;
block_early_return:
                if (damagedPlayer->health > 0) {
                    Playerai_ApplyStun(damagedPlayer, 2.5f);
                }
                return;
block_33:
                if (damagedPlayer->health > 0) {
                    accumulatedStun = damagedPlayer->stun + g_playerDamageStunIncrement[0];
                    damagedPlayer->stun = accumulatedStun < g_playerMinimumAccumulatedStun ? g_playerMinimumAccumulatedStun : accumulatedStun;

                }
                packet->damage = 256;
                goto block_46;
block_38:
                if (damagedPlayer->reactionFlags & 0x1000) {
                    previousHealth = damagedPlayer->health;
                    if (previousHealth <= 0) {
                        packet->damage = 0;
                    } else {
                        healedHealth = previousHealth + packet->damage;
                        clampedHealth = Player_GetMaxHealth(damagedPlayer);
                        if (healedHealth < clampedHealth) {
                            clampedHealth = healedHealth;
                        }
                        damagedPlayer->health = clampedHealth;
                        goto block_45;
                    }
                }
                goto block_47;
block_45:
                packet->damage = 0;
                goto block_46;
            } else {
block_46:
                goto block_47;
            }
        } else {
block_47:
            Playerai_CreditDamageSource(damagedPlayer, packet);
            Player_ApplyPlayerDamage(damagedPlayer, attacker, packet->damage, packet->damageFlags, kind);

            damageSource = packet->sourceObject;
            if (damageSource != 0) {
                sourceKind = damageSource->kind;
                if (sourceKind != 1) {
                    if (sourceKind == 2) {
                        projectileOwner = (struct Shared_ReactionPlayer *)damageSource->actorParts[0].projectileOwner;
                        reaction_source = damageSource;
                        if (projectileOwner != 0) {
                            if (projectileOwner->category == 1) {
                                if (projectileOwner->flags & 0x300000) {
                                    creditedPlayer = projectileOwner;
                                } else if (projectileOwner->type == 1036) {
                                    creditedPlayer = projectileOwner->player;
                                }
                            }
                            projectileType = (u16)reaction_source->actorParts[0].modelIndex;
                            if (((projectileType == 1003) || (projectileType == 1046)) && (wasAlive != 0) && (Playerai_IsPlayerInactive(damagedPlayer) != 0)) {
                                specialHitStatistics = (void *)creditedPlayer->statistics;
                                specialHitStatistics->totalSnipes = (u16) (specialHitStatistics->totalSnipes + 1);
                            }
                            facingSine = Gu_Sinf(attacker->heading);
                            sourceForwardProjection =
                                ((damagedPlayer->positionX - reaction_source->pos.x) * -facingSine)
                                + ((damagedPlayer->positionZ - reaction_source->pos.z) * -Math_Cosf(attacker->heading));
                            if (sourceForwardProjection < g_playerDamageRearProjectionThreshold) {

                                damagedPlayer->hitDirection = 1;
                            } else if (sourceForwardProjection > g_playerDamageFrontProjectionThreshold) {

                                damagedPlayer->hitDirection = 2;
                            } else {
                                goto block_69;
                            }
                        }
                    }
                } else {
                    if (damageSource->actorParts[0].flags & 0x300000) {
                        creditedPlayer = (struct Shared_ReactionPlayer *)damageSource->actorParts[0].linkedPlayer;
                    }
block_69:
                    damagedPlayer->hitDirection = 0;
                }
            } else {
                creditedPlayer = damagedPlayer;
            }
            if (creditedPlayer != 0) {
                if (packet != 0) {
                    attributionSource = packet->sourceObject;
                    projectile_present = attributionSource != 0;
                    do {
                      if (!projectile_present) { break; }
                      if (attributionSource->kind == 2) {
                        hitCounterIndex = (u16)attributionSource->actorParts[0].modelIndex;
                        switch (hitCounterIndex) {
                            case 1028:
                            case 1039:
                                goto block_88;
                            case 1026:
                            case 1063:
                                goto block_87;
                            default:
                                if (!(packet->damageFlags & 0x100000)) {
                                    hitCounterIndex = creditedPlayer->profileIndex;
                                    goto block_86;
                                }
                                goto block_87;
                        }
                    }
                    } while (0);
                    if ((attributionSource != 0) && (attributionSource->kind == 1) && (attributionSource->actorParts[0].flags & 0x300000)) {
                        attributed_actor = attributionSource->actorParts[0].linkedPlayer;
                        if (!(packet->damageFlags & 0x100000)) {
                            hitCounterIndex = attributed_actor->slot;
block_86:
                            ++g_playerHitCounts[hitCounterIndex];

                        }
                    }
                    goto block_87;
                }
block_87:
                if (creditedPlayer != 0) {
block_88:
                    if ((creditedPlayer != damagedPlayer) && (damagedPlayer->isBot != 0)) {
                        damagedPlayer->botRecord->lastAttacker = (Player *)creditedPlayer;
                        damagedPlayer->botRecord->attackedTimer = 500;
                    }
                    if ((creditedPlayer != 0) && (damagedPlayer->health == 0)) {
                        countedDeathStatistics = (void *)damagedPlayer->statistics;
                        if (countedDeathStatistics->roundFlags[0] == 0) {
                            countedDeathStatistics->roundFlags[0] = 1U;
                            killerPlayerIndex = Player_GetPlayerIndex(&g_playerViewRenderContext, (u32) creditedPlayer);
                            victimKillStatistics = (void *)damagedPlayer->statistics;
                            if ((victimKillStatistics->bonus == 1)
                                    && (g_playerViewRenderContext.game.counters.m_bFragTagOn != 0)) {
                                victimKillStatistics->whoTaggedMe[killerPlayerIndex]++;
                            } else {
                                damagedPlayer->statistics->whoKilledMe[killerPlayerIndex]++;
                            }
                            victimPlayerIndex = Player_GetPlayerIndex(&g_playerViewRenderContext, (u32) damagedPlayer);
                            if ((damagedPlayer->statistics->bonus == 1)
                                    && (g_playerViewRenderContext.game.counters.m_bFragTagOn != 0)) {
                                creditedPlayer->statistics->whoITagged[victimPlayerIndex]++;
                            } else {
                                creditedPlayer->statistics->whoIKilled[victimPlayerIndex]++;
                            }
                            Player_PostKillMessages(damagedPlayer, creditedPlayer, packet);
                            if (creditedPlayer != 0) {
                                previousKillHistoryCursor = creditedPlayer->killHistoryIndex;
                                nextKillHistoryCursor = previousKillHistoryCursor + 1;
                                signedKillHistoryCursor = nextKillHistoryCursor;
                                if (nextKillHistoryCursor < 0) {
                                    signedKillHistoryCursor = previousKillHistoryCursor + 8;
                                }
                                statisticsValue = nextKillHistoryCursor - ((signedKillHistoryCursor >> 3) * 8);
                                creditedPlayer->killHistoryIndex = statisticsValue;
                                creditedPlayer->killHistory[statisticsValue] = damagedPlayer;
                                creditedPlayer->killHistoryTimers[creditedPlayer->killHistoryIndex] = 0xFF;
                            }
                            if (damagedPlayer != 0) {
                                damagedPlayer->lastKiller = creditedPlayer;
                                damagedPlayer->deathReactionVariant = (s32) (XPlus_NextRandomInteger() % 7);
                            }
                            if (killerPlayerIndex == victimPlayerIndex) {
                                suicideStatistics = (void *)damagedPlayer->statistics;
                                suicideStatistics->totalSuicide = (u16) (suicideStatistics->totalSuicide + 1);
                                suicideScoreStatistics = (void *)damagedPlayer->statistics;
                                statisticsValue = (u16)suicideScoreStatistics->score - 1;
                                suicideScoreStatistics->score = (u16) statisticsValue;
                                statisticsValue = g_teamScoringEnabled;
                                if (statisticsValue != 0) {
                                    suicideTeam = damagedPlayer->statistics->team;

                                    if (suicideTeam >= 0) {
                                        if (suicideTeam < 5) {
                                            teamScoreSlot = &g_teamScores[suicideTeam];

                                            if (g_resultReplayPending == 0) {
                                                if (g_resultExitPending != 0) {

                                                } else {
                                                    goto block_134;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                victimDeathStatistics = (void *)damagedPlayer->statistics;
                                victimDeathStatistics->totalDeaths = (u16) (victimDeathStatistics->totalDeaths + 1);
                                actorStatisticsNode = Portal_FindSearchNode(&g_navigationGraph, damagedPlayer->botRecord->current);
                                actorStatisticsNode->ticks = (s32) (actorStatisticsNode->ticks + 1);
                                actorStatisticsNode = Portal_FindSearchNode(&g_navigationGraph, creditedPlayer->botRecord->current);
                                actorStatisticsNode->delay = (s32) (actorStatisticsNode->delay + 1);
                                if (damagedPlayer->statistics->bonus == 1) {
                                    CGameStatus *counters = &g_playerViewRenderContext.game.counters;
                                    if (counters->m_bFragTagOn != 0) {
                                        specialKillStatistics = (void *)creditedPlayer->statistics;
                                        creditedPlayer->lastCountRuleVictim = damagedPlayer;
                                        specialKillStatistics->resultScore = (u16) (specialKillStatistics->resultScore + 1);
                                        specialScoreStatistics = (void *)creditedPlayer->statistics;
                                        statisticsValue = (u16)specialScoreStatistics->score + 1;
                                        specialScoreStatistics->score = (u16) statisticsValue;
                                        statisticsValue = g_teamScoringEnabled;
                                        if (statisticsValue != 0) {
                                            specialKillerTeam = creditedPlayer->statistics->team;
                                            score_owner_6 = damagedPlayer->statistics->team;

                                            if (specialKillerTeam >= 0) {
                                                if (specialKillerTeam < 5) {
                                                    first_score_slot = &g_teamScores[specialKillerTeam];

                                                    teamScoreSlot = first_score_slot;
                                                    if (score_owner_6 != specialKillerTeam) {
                                                        do {
                                                            *first_score_slot = *first_score_slot + 1;
                                                            goto reaction_statistics_done;
                                                        } while (0);
                                                    }
                                                }
                                            }
                                        }
                                    } else if (counters->m_bCTFOn != 0) {
                                        creditedPlayer->lastSquadVictim = damagedPlayer;
                                    } else {
                                        goto block_124;
                                    }
                                } else {
block_124:
                                    if (g_teamScoringEnabled != 0) {
                                        killerTeamStatistics = (void *)creditedPlayer->statistics;
                                        if (killerTeamStatistics->team == damagedPlayer->statistics->team) {
                                            killerTeamStatistics->score = (u16) (killerTeamStatistics->score - 1);
                                        } else {
                                            killerTeamStatistics->score = (u16) (killerTeamStatistics->score + 1);
                                        }
                                    } else {
                                        killerScoreStatistics = (void *)creditedPlayer->statistics;
                                        killerScoreStatistics->score = (u16) (killerScoreStatistics->score + 1);
                                    }
                                    if (g_teamScoringEnabled != 0) {
                                        killerTeam = creditedPlayer->statistics->team;
                                        score_owner_8 = damagedPlayer->statistics->team;

                                        if (killerTeam >= 0) {
                                            if (killerTeam < 5) {
                                                teamScoreSlot = &g_teamScores[killerTeam];

                                                if (score_owner_8 != killerTeam) {
                                                    *teamScoreSlot = *teamScoreSlot + 1;
                                                } else {
block_134:
                                                    *teamScoreSlot = *teamScoreSlot - 1;
                                                }

                                            }
                                        }
                                    }
                                }
                            }
reaction_statistics_done:
                            Particle_RetireOwnedActors(&g_actorParticleEffectSystem, damagedPlayer);
                            Particle_ReleaseOwnerListOneEffects(&g_actorParticleEffectSystem, damagedPlayer);
                        }
                    }
                }
            }
        }
    }
}


/**
 * Draws a player's body, with stun, tint or overlay effects, followed by its held weapon model.
 * @behavior While cooldown (stun) is positive, draws the body with a green (flags 0x4000) or blue model fill and
 * returns the fill globals and flag 0x8000 to normal. Otherwise skips dead tagged or overkilled players in local
 * matches, then draws tinted (flags 0x20) or normal plus a color overlay while opacity is positive. Sets
 * actor->team to the frag tag skin or definition default. The weapon is drawn unless the state is 15, 17 or 18,
 * the player is tagged in frag tag, dead, flags 0x20, or uses the frag tag model.
 * @param actor Player's level actor; controller points to the player.
 * @param animationContext Passed to Player_DrawTintedPlayer.
 * @param context Draw context holding the body model.
 */
void Player_DrawPlayerBodyAndWeapon(LevelActor *actor, s32 animationContext, Draw *context)
{
    Player *player;
    void **resource;
    s32 temporaryFlag, model;

    player = actor->controller;
    if (0.0f < player->cooldown) {
        temporaryFlag = 1;
        if (player->flags & 0x8000) temporaryFlag = 0;
        else player->flags |= 0x8000;
        g_menuModelFillColor[0] = 0.0f;
        g_menuModelFillEnabled = 3;
        if (player->flags & 0x4000) {
            g_menuModelFillColor[2] = 0.0f;
            g_menuModelFillColor[1] = 150.0f;
        } else {
            g_menuModelFillColor[1] = 0.0f;
            g_menuModelFillColor[2] = 150.0f;
        }
        if (player->computer) g_menuModelFillColor[3] = 70.0f;
        else g_menuModelFillColor[3] = (u8)player->camera->fadeState;
        g_menuModelFillColor[4] = 128.0f;
        { CGameStatus *counters = &g_gameSettings.counters; if (counters->m_bFragTagOn && player->profile->bonus) actor->team = (u8)counters->m_nFragTagSkin;
        else actor->team = (u8)actor->definition->first; }
        Geometry_DrawActorModelParts(context->model, player, actor->animationMatrices, 1,
                       &actor->lighting[g_lightingBufferIndex], 0, actor->renderPass);
        g_menuModelFillEnabled = 0;
        if (temporaryFlag) player->flags &= ~0x8000;
        if ((u32)(player->state - 17) < 2) return;
    if (player->state == 15) return;
    if (player->profile->bonus && g_frontendScreenStatus.counters.m_bFragTagOn) return;
    if (player->health == 0) return;
    if (player->objectId == g_fragTagModelId) return;
    if (player->flags & 0x20) return;
    { s32 weaponModel = ((WeaponInfo *)g_weaponInfoByType[player->selectedAction])->model;
    model = weaponModel - 1203;
    if (player->selectedAction >= 16) model = weaponModel - 1205; }
        goto weapon;
    } else {
        if (g_frontendScreenStatus.settings.local) {
            if (player->profile->bonus && g_frontendScreenStatus.counters.m_bFragTagOn && player->health == 0) return;
            if (g_frontendScreenStatus.settings.local && (player->overkill || player->objectId == g_playerDeathEffectModelIds[0]) &&
                player->health == 0) return;
        }
        if (player->flags & 0x20) Player_DrawTintedPlayer(actor, animationContext, context);
        else {
            { CGameStatus *counters = &g_gameSettings.counters;
            if (counters->m_bFragTagOn && player->profile->bonus) actor->team = (u8)counters->m_nFragTagSkin;
            else actor->team = (u8)actor->definition->first; }
            Geometry_DrawActorModelParts(context->model, player, actor->animationMatrices, 1,
                           &actor->lighting[g_lightingBufferIndex], 0, actor->renderPass);
            if (0.0f < player->opacity) {
                Geometry_DrawTintedModelParts(context->model, player, actor->animationMatrices, 1,
                    &actor->lighting[g_lightingBufferIndex], 0, actor->renderPass, player->color[0],
                    player->color[1], player->color[2], (s32)player->opacity & 255);
            }
        }
    }
    if ((u32)(player->state - 17) < 2) return;
    if (player->state == 15) return;
    if (player->profile->bonus && g_frontendScreenStatus.counters.m_bFragTagOn) return;
    if (player->health == 0) return;
    if (player->objectId == g_fragTagModelId) return;
    if (player->flags & 0x20) return;
    model = ((WeaponInfo *)g_weaponInfoByType[player->selectedAction])->model;
    model -= 1203;
    if (player->selectedAction >= 16) model -= 2;
weapon:
    if (model >= 0) {
        resource = Gobjinst_RequestAnimatedModelVariant(actor, model);
        if (resource) {
            Geometry_DrawModelResource(resource, actor->animationMatrices, 1,
                            &actor->lighting[g_lightingBufferIndex], 0, actor->renderPass);
            Cache_UnlockResource(0, resource);
        }
    }
}

/**
 * Resets a player's movement, aim, bob and camera state and binds its controller profile.
 * @behavior Initializes the tuning block with g_botControllerProfile for computer players or
 * g_controllerProfiles[slot] otherwise. Clears motion, pitch, sway, crouch, charge and controller fields, sets
 * baseHeight from the owner height, copies pos into previousPosition and previousTarget, takes heightDelta from
 * the definition (0 without one), requests player state 2 and clears profile->roundFlags[0].
 * @param playerObject Player to initialize; its profile MUST be valid.
 */
void Playerai_InitializeMovementAndAim(void *playerObject) {
    struct Player *player = playerObject;
    void *attributes;
    void *state = (char *)&((Player *)player)->tuning;
    f32 zero;
    f32 default_value;
    f32 tail_value;
    CQuatern *tail_vector;
    s32 type;
    if (player->computer != 0) {
        attributes = g_botControllerProfile;
    } else {
        s32 index = player->slot;
        attributes = (void *)(index << 4);
        attributes = (char *)attributes + index;
        attributes = (void *)((s32)attributes << 3);
        attributes = (char *)attributes + index;
        attributes = (void *)((s32)attributes << 2);
        attributes = (char *)g_controllerProfiles + (s32)attributes;
    }
    ContPad_InitControllerInput(state, attributes);
    player->stick = 0;
    player->lateralSpeed = 0;
    player->landing = 0;
    player->landingLateral = 0;
    player->active = 1;
    player->activeElapsed = 0;
    player->activeBlend = 0;
    player->activeResidual = 0;
    player->jumpDelay = 0;
    player->state758 = 0;
    player->state75C = 0;
    player->locked = 0;
    player->lockState = 0;
    player->pitchBias = 0;
    player->pitchBlendStart = 0;
    player->pitchBlendTarget = 0;
    player->pitchBlendProgress = 0;
    player->pitchOffset = 0;
    player->kickYaw = 0;
    player->lean = 0;
    player->sway[0] = 0;
    player->sway[1] = 0;
    player->sway[2] = 0;
    player->sideOffset = 0;
    player->baseHeight = Playerai_GetObjectOwnerHeight(player);
    default_value = g_playerInitialMotionScale;
    player->forwardOffset = 0;
    (&player->velocityWords)->x = (&player->velocityWords)->y =
        (&player->velocityWords)->z = 0;
    player->velocityScale = default_value;
    player->cameraOffsetWord = 0;
    player->cameraScale = default_value;
    player->previousPosition = player->pos;
    player->previousTarget = player->pos;
    player->poseStride = 0;
    player->reservedWord668 = 0;
    player->movementTimeScale = 0;
    if (player->definition != 0) {
        player->heightDelta = ((struct Desc *) player->definition)->intelligence.collisionHeight;
    } else {
        player->heightDeltaWord = 0;
    }
    tail_vector = &player->aimRotation;
    player->crosshairVelocityWords.z = 0;
    zero = player->crosshairVelocity.z;
    tail_value = g_playerInitialAimScale;
    type = 2;
    player->crouchDepth = 0;
    player->forceCrouch = 0;
    player->eyeOffset = 0;
    player->chargeBlend = 0;
    player->chargeBlendTarget = 0;
    player->chargeEnabled = 0;
    player->controllerMode = 0;
    player->controllerTimer = 0;
    player->reservedWord790 = 0;
    player->controllerOwner = 0;
    player->aimModelResource = -1;
    player->crosshairPositionWords.x = 0;
    player->crosshairPositionWords.y = 0;
    player->crosshairPositionWords.z = 0;
    player->crosshairVelocityWords.x = 0;
    player->crosshairVelocityWords.y = 0;
    tail_vector->x = tail_vector->y = tail_vector->z = zero;
    player->aimRotation.w = tail_value;
    player->candidateTarget = 0;
    player->lockedAimModelResource = -1;
    player->aimSpringPosition.x = zero;
    player->aimSpringPosition.y = zero;
    player->aimSpringPosition.z = zero;
    player->aimSpringVelocity.x = zero;
    player->aimSpringVelocity.y = zero;
    player->aimSpringVelocity.z = zero;
    Player_SetPlayerState(player, player, type);
    player->controllerEnabled = 0;
    player->rideWaveTime = zero;
    player->rideBumpDistance = zero;
    player->recoveryTime = zero;
    player->collisionState = 0;
    player->profile->roundFlags[0] = 0;
    player->rideLiftTimer = zero;
    player->pickupEffectToggle = 0;
}


/**
 * Tests whether any of a weapon's fire class records belongs to an effect.
 * @behavior Scans up to three record pointers, stopping at the first NULL, and compares each record's third
 * halfword with the effect id.
 * @param entries Table of up to three fire record pointers.
 * @param effect Effect id to find.
 * @return 1 when a record matches, otherwise 0.
 */
static __inline__ s32 containsFire(s16 **entries, s32 effect) {
 s32 i = 0; s16 **p = entries;
 search:
  if (*p == 0) return 0;
  if ((*p)[2] == effect) return 1;
  i++; p++;
 if (i<3) goto search;
 return 0;
}
/**
 * Fires a weapon effect for a player, spending ammo, advancing the fire animation and counting the shot.
 * @behavior Returns for states below 2, 16 and 17. Ammo is spent when the effect matches the weapon's fire
 * records, or for weapons 0 and 16 (which spend none); an emptied weapon whose slot type is 3 or 7 is removed.
 * That path also advances the fire animation or consumes its timer and clears animationPending. Always spawns the group
 * with Particle_SpawnEffectGroup, decrements effectResetFlag for effects 1044 and 1069 and increments g_playerCountedShots
 * except for weapons 9, 20 and 21. Some effect ids leave gear set to 1.
 * @param aimPlayer Firing player.
 * @param effect Effect group id.
 */
void Playerai_DispatchWeaponFireEffect(AimPlayer *aimPlayer, s32 effect) {

    GameplayCamera *weapon;
    s16 *mode;
    s16 **entries;
    CVector3 direction;
    CVector3 position;
    CQuatern aim;
    s32 value; void *extra; f32 timer;
    f32 amount;
    s16 *ammo;
    weapon = aimPlayer->player.camera;
    if ((u16)aimPlayer->player.pose < 2 || (s16)(u16)aimPlayer->player.pose == 16 || (s16)(u16)aimPlayer->player.pose == 17) return;
    aim = Gobjinst_BuildActorAimQuaternion(aimPlayer);
    if (effect == 1081 || effect == 1220 || effect == 1074 || effect == 1251 ||
        effect == 1049 || effect == 1235 || effect == 1061 || effect == 1226) aimPlayer->player.actorParts[1].gear = 2;
    mode = Playerai_GetWeaponFireMode(aimPlayer, aimPlayer->player.selectedAction);
    if (effect == 1081 || effect == 1220 || effect == 1074 || effect == 1251 ||
        effect == 1049 || effect == 1235 || effect == 1061 || effect == 1226) aimPlayer->player.actorParts[1].gear = 1;
    if (mode) {
        WeaponInfo *table = g_weaponInfoByType[aimPlayer->player.selectedAction];
        if (!aimPlayer->player.computer && g_playerWeaponClassMode == 1) entries = &table->weaponClass;
        else entries = table->computerClasses;
        if (containsFire(entries, effect)) goto fire;
    }
    if (aimPlayer->player.selectedAction != 0 && aimPlayer->player.selectedAction != 16) goto spawn;
fire:
    if (weapon) aim = aimPlayer->rotation;
    if (aimPlayer->player.selectedAction != 0 && aimPlayer->player.selectedAction != 16) {
        ammo = &aimPlayer->player.ammo[mode[0]];
        *ammo -= (u16)mode[3];
        if (*ammo < 0) *ammo = 0;
        if (*ammo == 0) {
            if (aimPlayer->player.actions[aimPlayer->player.selectedAction][1] == 3 || aimPlayer->player.actions[aimPlayer->player.selectedAction][1] == 7) {
                aimPlayer->player.actions[aimPlayer->player.selectedAction][0] = 0;
                aimPlayer->player.actions[aimPlayer->player.selectedAction][1] = -1;
            }
        }
    }
    if (aimPlayer->player.state == 17) {
        if (aimPlayer->player.animation == 4100) {timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[0];}
        else if (aimPlayer->player.animation == 4000) {timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[1];}
        else {
            if (aimPlayer->player.actorParts[1].animationMarker == 8) aimPlayer->player.animation = 4100;
            else aimPlayer->player.animation = 4000;
            goto clear;
        }
        goto consume;
    }
    if (aimPlayer->player.animation == 1) aimPlayer->player.animation = 4400;
    else if (aimPlayer->player.animation == 4400) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[2]; goto consume; }
    else if (aimPlayer->player.animation == 2600) aimPlayer->player.animation = 4405;
    else if (aimPlayer->player.animation == 4405) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[3]; goto consume; }
    else if (aimPlayer->player.animation == 20) aimPlayer->player.animation = 4420;
    else if (aimPlayer->player.animation == 4420) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[4]; goto consume; }
    else if (aimPlayer->player.selectedAction == 0 && aimPlayer->player.actorParts[1].animationMarker == 8) aimPlayer->player.animation = 24158;
    else {
            if (aimPlayer->player.animation == 24158) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[5]; goto consume; }
        if ((u32)(aimPlayer->player.animation - 24100) < 3) aimPlayer->player.animation = 24150;
        else if (aimPlayer->player.animation == 24150) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7]; goto consume; }
        else if (aimPlayer->player.animation == 24105) aimPlayer->player.animation = 24153;
        else if (aimPlayer->player.animation == 24153) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7]; goto consume; }
        else if (aimPlayer->player.animation == 24106) aimPlayer->player.animation = 24154;
        else if (aimPlayer->player.animation == 24154) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[6]; goto consume; }
        else if (aimPlayer->player.animation == 24107) aimPlayer->player.animation = 24155;
        else if (aimPlayer->player.animation == 24155) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7]; goto consume; }
        else if (aimPlayer->player.animation == 24108) aimPlayer->player.animation = 24156;
        else {
                    if (aimPlayer->player.animation == 24156) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7]; goto consume; }
            if (aimPlayer->player.animation == 24109) aimPlayer->player.animation = 24157;
            else if (aimPlayer->player.animation == 24157) { timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7]; goto consume; }
            else { aimPlayer->player.actorParts[0].animationPending = 0; goto spawn; }
        }
    }
    goto clear;
ordinary:
    timer = aimPlayer->player.actorParts[0].animationTime; amount = g_playerWeaponFireDurations[7];
consume:
    if (!(amount <= timer)) { aimPlayer->player.actorParts[0].animationPending = 0; goto spawn; }
    aimPlayer->player.actorParts[0].animationTime = timer-amount;
clear:
    aimPlayer->player.actorParts[0].animationPending = 0;
spawn:
    if (weapon && weapon->bobSuppressed != 1) direction = weapon->position;
    else Player_GetPlayerViewTranslation(aimPlayer, &direction.x);
    position = aimPlayer->player.actorParts[0].position1;
    extra = 0;
    if (aimPlayer->lockState == 2) extra = aimPlayer->lockedTarget;
    Particle_SpawnEffectGroup(&g_actorParticleEffectSystem, aimPlayer, aimPlayer, 0, extra, effect, position, aim,
                     direction, &aimPlayer->player.aimPoint, -1, (aimPlayer->player.movementFlags&0x1000)?5:1);
    if (effect == 1044 || effect == 1069) {
        s32 shots = aimPlayer->player.actorParts[1].effectResetFlag - 1;
        if (shots < 0) shots = 0;
        aimPlayer->player.actorParts[1].effectResetFlag = shots;
    }
    if (aimPlayer->player.selectedAction != 9 && aimPlayer->player.selectedAction != 21 && aimPlayer->player.selectedAction != 20)
        g_playerCountedShots[aimPlayer->player.slot]++;
}

/* Resets a player record for a new round: clears the ammo and the 22 action slots, marks every action but the first
   unavailable when the match is local and the player has a definition and no bonus, calls the setup for the current mode,
   sets the starting ammo by whether the player has a definition, and chooses the starting weapon (fixed for states 17 and
   18, none for a bonus profile, the low half of the second loadout word of the definition when the player is a computer, else the first
   action marked 1) before loading the weapon's animation table and count. */


/**
 * Resets a player's ammo and weapon slots for a round and selects the starting weapon.
 * @behavior Clears the ammo and owned flags. In local matches with a definition, applies the profile, level or
 * option unlocks by controllerMode, first emptying slots 1 to 21 unless a tagged frag tag player. Gives ammo
 * 100/100/50 without a definition, else 50. Selects weapon 16 (state 17), 17 (state 18), 0 (tagged in frag tag),
 * the definition loadout for computer players, or the first slot marked 1. In local matches loads the weapon
 * animation table and count.
 * @param player Player to reset.
 */
void Player_ResetPlayerWeapons(struct Player *player) {
    Shared_Game *game;
    s32 i;
    s32 j;
    s32 actionSlot;
    struct WeaponInfo *weaponInfo;
    Character *definition;
    for (i = 6; i >= 0; i--) {
        player->ammo[i] = 0;
    }
    for (i = 21; i >= 0; i--) {
        player->actions[i][0] = 0;
    }
    game = &g_gameSettings;
    if (game->local == 1 && player->definition != 0) {
        if (game->counters.m_bFragTagOn == 0 || player->profile->bonus == 0) {
            for (j = 1; j < 22; j++) {
                player->actions[j][0] = 0;
                player->actions[j][1] = -1;
            }
        }
        switch (g_gameSettings.controllerMode) {
        case 1:
            Achieve_ApplyProfileWeaponUnlocks(player);
            break;
        case 4:
            Achieve_EnableLevelWeapons(player);
            break;
        default:
            Achieve_ApplyPlayerOptionOverrides(player);
            break;
        }
    }
    if (player->definition == 0) {
        player->ammo[0] = 100;
        player->ammo[1] = 100;
        player->ammo[2] = 50;
    } else {
        player->ammo[0] = 50;
        player->ammo[1] = 0;
        player->ammo[2] = 0;
        player->ammo[3] = 0;
    }
    if (player->state == 17) {
        player->weapon = 16;
        player->selectedAction = 16;
        player->queuedAction = 16;
        player->lastAction = 16;
    } else if (player->state == 18) {
        player->weapon = 17;
        player->selectedAction = 17;
        player->queuedAction = 17;
        player->lastAction = 17;
    } else if (g_gameSettings.counters.m_bFragTagOn != 0 && player->profile->bonus != 0) {
        player->selectedAction = 0;
        player->weapon = 0;
        player->queuedAction = 0;
        player->lastAction = player->selectedAction;
    } else {
        if (player->computer != 0) {
            definition = player->definition;
            if (definition != 0 && definition->loadout != 0) {
                player->weapon = (u16)definition->loadout[1] - 1219;
                player->selectedAction = player->weapon;
            } else {
                player->weapon = 0;
                player->selectedAction = 0;
            }
        } else {
            for (actionSlot = 0; actionSlot < 22; actionSlot++) {
                if (player->actions[actionSlot][1] == 1) {
                    break;
                }
            }
            if (actionSlot < 22) {
                player->weapon = actionSlot;
                player->selectedAction = actionSlot;
            } else {
                player->weapon = 0;
                player->selectedAction = 0;
            }
        }
        player->queuedAction = player->selectedAction;
        player->lastAction = player->selectedAction;
    }
    if (g_frontendScreenStatus.settings.local != 0) {
        weaponInfo = g_weaponInfoByType[player->weapon];
        player->actorParts[1].animationTable = weaponInfo->animation;
        weaponInfo = g_weaponInfoByType[player->selectedAction];
        player->actorParts[1].weaponAnimationCount = weaponInfo->animationCount;
    }
}

/**
 * Moves a player to a spawn point matching a key and refreshes its floor and navigation cell.
 * @behavior Stops the player's sounds and resets its controller profile mode. In local matches picks, from up to
 * 32 matching points, the one farthest from its nearest player. Otherwise uses the first match; if that lies in
 * another link sequence, or nothing matches, calls Scene_SetSelection. On placement writes position, yaw and
 * floor and calls Player_InitActorHudState. Always stores the nearest navigation point in the AI controller.
 * @param player Player to place.
 * @param model Spawn object key.
 * @param scale Selection mode passed to Scene_SetSelection.
 * @param reset Nonzero clears reservedWord864 and reservedWord868.
 */
void Player_PlacePlayerAtSpawnPoint(struct Player *player, s32 model, s32 scale, s32 reset) {
    Shared_World *world;
    Shared_Placed single;
    Shared_Placed points[32];
    s32 count;
    s32 best;
    s32 i;
    f32 bestDistance;
    f32 distance;
    Player *other;
    struct Node75 *floor;
    s32 cell;
    Player_ReleaseObjectHandles(player);
    Control_SetProfileMode(((Player *)player)->controllerProfile, 0);
    world = &g_world;
    if (reset) {
        ((Player *)player)->reservedWord864 = 0;
        ((Player *)player)->reservedWord868 = 0;
    }
    if (g_frontendScreenStatus.settings.local) {
        count = Scene_FindPlacedObjectsByKey(world, -1, model, points, 32);
        best = -1;
        bestDistance = 0.0f;
        for (i = 0; i < count; i++) {
            distance = k_spawnNearestPlayerInitialDistance;
            for (other = g_transientPlayerList.actorList; other; other = other->next) {
                f32 d = Graphu64_GetPointDistance(&points[i].pos, &other->pos);
                if (d < distance) distance = d;
            }
            if (bestDistance <= distance) {
                bestDistance = distance;
                best = i;
            }
        }
        if (best == -1) goto fallback;
        ((Player *)player)->actorParts[1].position0 = points[best].pos;
        ((Player *)player)->pos = ((Player *)player)->actorParts[1].position0;
        ((LevelActor *)player)->yaw = ((Player *)player)->actorParts[1].yaw = points[best].heading;
        floor = Scene_FindFloorPolygon(&g_world, &((Player *)player)->pos);
    } else {
        if (model != 0 && player != 0) {
            floor = 0;
        }
        if (Scene_FindPlacedObjectsByKey(world, -1, model, &single, 1) == 0) {
            goto fallback;
        }
        if (single.kind != g_activeLinkSequenceId) {
            Scene_SetSelection(world, model, scale);
            goto done;
        }
        ((Player *)player)->actorParts[1].position0 = single.pos;
        ((Player *)player)->pos = ((Player *)player)->actorParts[1].position0;
        ((LevelActor *)player)->yaw = ((Player *)player)->actorParts[1].yaw = single.heading;
        floor = Scene_GetModelSectionTwoRecord(world, single.modelSectionIndex);
    }
    ((Player *)player)->actorParts[1].region = floor;
    ((Player *)player)->actorParts[0].region = floor;
    Player_InitActorHudState(player);
    goto done;
fallback:
    Scene_SetSelection(&g_world, model, scale);
done:
    cell = Portal_FindNearestPointIndex(&g_navigationGraph, &((Player *)player)->pos);
    ((AiController *)((Player *)player)->controller)->current = cell;
}

const float g_PlayeraiInitializeMovementAndAimConstantWordsUsRevision[2] = {
    1.0f, 1.0f,
};

/* Reports a win when, for some player, the scores earned against the other seven players reach the match's total score target. */
s32 Player_CheckTotalScoreWin(Root *);
s32 Player_CheckTeamPointWin(struct Shared_World *);


/* Updates round state, player health and round-start presentation. */



/* Provider passes the position identity as a 32-bit address; see SoundElement_PlaySoundAtPosition_PlayerUpdatefragtagselection
 * and the published Weapon_UpdateIdleWeaponSelection caller. */

/* Advances an elimination round when rule g_resultReplayPending is on and not paused (Cinema_IsSequenceActive,
   Cinema_IsSequenceInWindow): counts the players still in, clears g_ctfWaitingPlayerFlag while one is waiting, then by the
   round state of g_gameSettings.counters revives the first waiting player (crediting a point in state 1,
   scheduling g_ctfMode = 3 otherwise) or moves to state 2, and ends the round through Playerai_EndRound
   when Player_CheckTeamPointWin_PlayerUpdatefragtagselection reports it over. */

/**
 * Runs the frag tag state machine that picks and revives the tagged players.
 * @behavior Acts only in frag tag outside cinema. Ends the round on a total score win. Otherwise, by
 * m_FragTagMode: resets everyone, chooses a random or next player, spins an icon over eligible players until the
 * tick count expires, or flips every player's tag after a countdown. Newly tagged players get the marker, a
 * sound and a respawn; tagged health is counters.mask, others get character health plus any controller mode 1
 * bonus. Updates player health, camera sprites, the timers and possibly music playback.
 * @param world World block holding the player list.
 * @note The rotating states restore the same chosen player once per eligible player plus one, not each player.
 */
void Player_UpdateFragTagSelection(s8 *world) {
    CGameStatus *initial_rules;
    CGameStatus *select_rules;
    CGameStatus *case2_rules;
    CGameStatus *case3_entry;
    CGameStatus *case3_loop;
    CGameStatus *case4_entry;
    CGameStatus *case6_entry;
    CGameStatus *case4_loop;
    CGameStatus *case6_active_rules;
    CGameStatus *rules;
    u32 state;
    s32 restoredHealth;
    s32 unusedRotatingWord;
    s32 unusedChosenWord;
    s32 unusedFlippedWord;
    f32 scaled6x;
    f32 scaled6y;
    f32 scaled5x;
    f32 scaled5y;
    f32 scaled_x4;
    f32 scaled_y4;
    f32 scaled_x;
    f32 scaled_y;
    f32 banner_half;
    f32 banner_size;
    f32 allPlayersViewWidth;
    f32 allPlayersScaleX;
    f32 rotatingViewHeight;
    f32 rotatingScaleY;
    f32 chosenViewHeight;
    f32 chosenScaleY;
    f32 flippedViewWidth;
    f32 flippedScaleX;
    f32 allPlayersViewHeight;
    f32 allPlayersScaleY;
    f32 rotatingViewWidth;
    f32 chosenViewWidth;
    f32 flippedViewHeight;
    f32 flippedScaleY;
    s32 nextRotatingPosition;
    s32 nextChosenPosition;
    s32 selectionMode;
    s32 eligiblePlayerCount;
    s32 remainingFlipTicks;
    s32 ruleOrRandomValue; /* Reused for each initialized rule and actor-kind result in the health loops. */
    s32 randomPlayerQuotient;
    s32 nextChosenIndex;
    s32 selectedPlayerIndex;
    s8 unusedRotatingByte;
    s8 unusedChosenByte;
    s8 initialCharacter;
    s8 flippedCharacter;
    s32 playerIndex;
    PlayerSettings *rotatingPlayerProfile;
    PlayerSettings *chosenPlayerProfile;
    GameplayCamera *allPlayersView;
    GameplayCamera *rotatingView;
    GameplayCamera *chosenView;
    GameplayCamera *flippedView;
    Player *flippedPlayer;
    Player *player;
    Player *rotatingPlayer;
    Player *chosenPlayer;
    PlayerSettings *playerProfile;
    PlayerSettings *priorFlipProfile;
    PlayerSettings *flippedProfile;

    if ((Cinema_IsSequenceActive() == 0) && (Cinema_IsSequenceInWindow() == 0) && ((initial_rules = &g_gameSettings.counters)->m_bFragTagOn != 0)) {
        if ((Player_CheckTotalScoreWin(world) != 0) && (initial_rules->elapsed == 0)) {
            Playerai_EndRound(world);
            return;
        }
        eligiblePlayerCount = Playerai_CountEligiblePlayers(world);
        if (eligiblePlayerCount > 0) {
            state = g_fragTagSelectionState;
            switch (state) {
            case 0:
            default:
                Playerai_ClearPlayerResetFlags(world);
                Playerai_ResetAllPlayerHealth(world);
                g_fragTagSelectionState = 1;
                return;
            case 1:
                Playerai_ResetAllPlayerHealth(world);
                if (eligiblePlayerCount > 0) {
                    selectionMode = (select_rules = &g_gameSettings.counters)->m_FragTagSelectionType;
                    if (selectionMode == 3) {
                        ruleOrRandomValue = Graphu64_NextRandom();
                        randomPlayerQuotient = ruleOrRandomValue / eligiblePlayerCount;
                        if (eligiblePlayerCount == 0) {

                        }
                        if ((eligiblePlayerCount == -1) && (randomPlayerQuotient == S32_MIN_BITS)) {

                        }
                        selectedPlayerIndex = ruleOrRandomValue % eligiblePlayerCount;
                        select_rules->m_FragTagMode = selectionMode;
                        select_rules->m_FragTagPlayerChosen = selectedPlayerIndex;
                        select_rules->m_FragTagPlayerPos = selectedPlayerIndex;
                        return;
                    } else {
                        nextChosenIndex = select_rules->m_FragTagPlayerChosen + 1;
                        if (eligiblePlayerCount == 0) {

                        }
                        if ((eligiblePlayerCount == -1) && ((nextChosenIndex / eligiblePlayerCount) == S32_MIN_BITS)) {

                        }
                        selectedPlayerIndex = nextChosenIndex % eligiblePlayerCount;
                        select_rules->m_FragTagMode = 4;
                        select_rules->m_FragTagPlayerChosen = selectedPlayerIndex;
                        select_rules->m_FragTagPlayerPos = selectedPlayerIndex;
                        return;
                    }
                }
                goto state_end;
            case 2:
                if (eligiblePlayerCount > 0) {
                    (case2_rules = &g_gameSettings.counters)->m_FragTagMode = 5;
                    case2_rules->m_FragTagFlipTimer = 225;
                    case2_rules->m_FragTagPlayerPos = (s32) case2_rules->m_FragTagPlayerChosen;
                }
                Playerai_ResetAllPlayerHealth(world);
                return;
            case 5:                                 /* switch 1 */
                playerIndex = 0;
                if (eligiblePlayerCount >= 0) {
                    banner_half = g_fragTagRotatingBannerHalfWidth;
                    banner_size = g_fragTagRotatingBannerSize;
                    do {
                        player = Playerai_GetPlayerByIndex(world, playerIndex);
                        if (player != 0) {
                            playerProfile = player->profile;
                            if (playerProfile->assigned == 0) {
                                allPlayersView = player->camera;
                                if ((allPlayersView != 0) && (allPlayersView->messageList.flag == 0)) {
                                    Onscrn_SetupSpriteMode((s32) g_playerHudSpriteMode);
                                    allPlayersViewWidth = allPlayersView->viewWidth;
                                    allPlayersViewHeight = allPlayersView->viewHeight;
                                    scaled5x = allPlayersViewWidth * banner_half;
                                    scaled5y = allPlayersViewHeight * banner_half;
                                    allPlayersScaleX = allPlayersViewWidth / (f32) g_hudReferenceViewportWidth;
                                    allPlayersScaleY = allPlayersViewHeight / (f32) g_hudReferenceViewportHeight;
                                    OnScreen_DrawSpriteResource(507, 0,
                                        (s16) (s32) ((allPlayersView->viewLeft + scaled5x) - (allPlayersScaleX * banner_size)),
                                        (s16) (s32) ((allPlayersView->viewTop + scaled5y) - (allPlayersScaleY * banner_size)),
                                        allPlayersScaleX, allPlayersScaleY, 1);
                                }
                                player->profile->bonus = 1;
                                switch (g_fragTagSelectSoundVariant) {
                                case 0:
                                    SoundElement_PlaySoundAtPosition(6305, player->pos, (intptr_t)&player->pos, -1);
                                    break;
                                case 1:
                                    SoundElement_PlaySoundAtPosition(6505, player->pos, (intptr_t)&player->pos, -1);
                                    break;
                                case 2:
                                    SoundElement_PlaySoundAtPosition(6405, player->pos, (intptr_t)&player->pos, -1);
                                    break;
                                }
                                TeamSelect_EmptyWeaponWheelHook(&player->weaponWheel);
                                player->locked = 0;
                                Actor_RequestActorState(&player->actorParts[1], &player->actorParts[1].behaviorFlags, 1);
                                Player_PlacePlayerAtSpawnPoint(player, player->model, 0, 1);
                                Playerai_InitializePlayerHealth(player);
                                player->health = (s32) g_playerRespawnHealth;
                            } else {
                                if ((g_selectedProfileHealthOptionEnabled != 0) && (playerProfile->bossKind != 0)) {
                                    initialCharacter = playerProfile->character;
                                    if (initialCharacter == 11) {
                                    restoredHealth = 0x19000;
                                    } else if (initialCharacter == 12) {
                                    restoredHealth = 0x19000;
                                    } else if (initialCharacter == 14) {
                                    restoredHealth = 76800;
                                    } else if (initialCharacter == 13) {
                                    restoredHealth = 76800;
                                    } else {
                                        restoredHealth = ((struct Desc *)player->definition)->intelligence.startHealth << 8;
                                    }
                                } else {
                                    restoredHealth = ((struct Desc *)player->definition)->intelligence.startHealth << 8;
                                }
                                if ((g_gameControllerMode == 1) && (player->computer == 0)) {
                                    restoredHealth += g_characterHealthBonuses[player->slot].value;
                                }
                                player->health = restoredHealth;
                                player->actorParts[0].actorHealth = restoredHealth;
                            }
                        }
                        playerIndex += 1;
                    } while (eligiblePlayerCount >= (s32) playerIndex);
                }
                Playerai_ClearPlayerResetFlags(world);
                g_fragTagSelectionState = 6;
                return;
            case 3:
                case3_entry = &g_gameSettings.counters;
                if (eligiblePlayerCount == 0) {

                }
                if ((eligiblePlayerCount == -1) && (((s32) case3_entry->m_FragTagPlayerPos / eligiblePlayerCount) == S32_MIN_BITS)) {

                }
                case3_entry->m_FragTagFlipTimer = 0;
                rotatingPlayer = Playerai_GetEligiblePlayerByIndex(world, (u32) ((s32) case3_entry->m_FragTagPlayerPos % eligiblePlayerCount));
                rotatingView = rotatingPlayer->camera;
                if ((rotatingView != 0) && (rotatingView->messageList.flag == 0)) {
                    Onscrn_SetupSpriteMode((s32) g_playerHudSpriteMode);
                    rotatingViewWidth = rotatingView->viewWidth;
                    rotatingViewHeight = rotatingView->viewHeight;
                    scaled_x = rotatingViewWidth * g_fragTagRotatingViewCenterScale;
                    scaled_y = rotatingViewHeight * g_fragTagRotatingViewCenterScale;
                    rotatingScaleY = rotatingViewHeight / (f32) g_hudReferenceViewportHeight;
                    OnScreen_DrawSpriteResource(507, 0,
                        (s16) (s32) ((rotatingView->viewLeft + scaled_x)
                            - ((rotatingViewWidth / (f32) g_hudReferenceViewportWidth) * g_fragTagRotatingViewIconOffset)),
                        (s16) (s32) ((rotatingView->viewTop + scaled_y) - (rotatingScaleY * g_fragTagRotatingViewIconOffset)),
                        (rotatingViewWidth / (f32) g_hudReferenceViewportWidth), rotatingScaleY, 1);
                }
                rules = &g_gameSettings.counters;
                nextRotatingPosition = rules->m_FragTagPlayerPos + 1;
                rules->m_FragTagPlayerPos = nextRotatingPosition;
                if (nextRotatingPosition >= (((5 - eligiblePlayerCount) * 20) - rules->m_FragTagPlayerChosen)) {
                    Playerai_ClearPlayerResetFlags(world);
                    rules->m_FragTagMode = 7;
                    rotatingPlayer->profile->bonus = 1U;
                    switch (g_fragTagSelectSoundVariant) {
                    case 0:
                        SoundElement_PlaySoundAtPosition(6305, rotatingPlayer->pos, (intptr_t)&rotatingPlayer->pos, -1);
                        break;
                    case 1:
                        SoundElement_PlaySoundAtPosition(6505, rotatingPlayer->pos, (intptr_t)&rotatingPlayer->pos, -1);
                        break;
                    case 2:
                        SoundElement_PlaySoundAtPosition(6405, rotatingPlayer->pos, (intptr_t)&rotatingPlayer->pos, -1);
                        break;
                    }
                    TeamSelect_EmptyWeaponWheelHook(&rotatingPlayer->weaponWheel);
                    rotatingPlayer->locked = 0;
                    Actor_RequestActorState(&rotatingPlayer->actorParts[1], &rotatingPlayer->actorParts[1].behaviorFlags, 1);
                    Player_PlacePlayerAtSpawnPoint(rotatingPlayer, rotatingPlayer->model, 0, 1);
                    Playerai_InitializePlayerHealth(rotatingPlayer);
                }
                playerIndex = 0;
                if (eligiblePlayerCount >= 0) {
                    rotatingPlayerProfile = rotatingPlayer->profile;
                    case3_loop = &g_gameSettings.counters;
                    do {
                        if (rotatingPlayerProfile->bonus != 0) {
                            rotatingPlayer->health = (s32) case3_loop->mask;
                        } else {
                            ruleOrRandomValue = g_selectedProfileHealthOptionEnabled;
                            if ((ruleOrRandomValue != 0) && (rotatingPlayerProfile->bossKind != 0)) {
                                ruleOrRandomValue = rotatingPlayerProfile->character;
                                if (ruleOrRandomValue == 11) {
                                    restoredHealth = 0x19000;
                                    } else if (ruleOrRandomValue == 12) {
                                    restoredHealth = 0x19000;
                                    } else if (ruleOrRandomValue == 14) {
                                    restoredHealth = 76800;
                                    } else if (ruleOrRandomValue == 13) {
                                    restoredHealth = 76800;
                                    } else {
                                        restoredHealth = ((struct Desc *)rotatingPlayer->definition)->intelligence.startHealth << 8;
                                    }
                            } else {
                                restoredHealth = ((struct Desc *)rotatingPlayer->definition)->intelligence.startHealth << 8;
                            }
                            ruleOrRandomValue = g_gameControllerMode;
                            if ((ruleOrRandomValue == 1) && (rotatingPlayer->computer == 0)) {
                                restoredHealth += g_characterHealthBonuses[rotatingPlayer->slot].value;
                            }
                            rotatingPlayer->health = restoredHealth;
                            rotatingPlayer->actorParts[0].actorHealth = restoredHealth;
                        }
                        playerIndex += 1;
                    } while (eligiblePlayerCount >= playerIndex);
                    return;
                }
                goto state_end;
            case 4:
                case4_entry = &g_gameSettings.counters;
                if (eligiblePlayerCount == 0) {

                }
                if ((eligiblePlayerCount == -1) && (((s32) case4_entry->m_FragTagPlayerPos / eligiblePlayerCount) == S32_MIN_BITS)) {

                }
                case4_entry->m_FragTagFlipTimer = 0;
                chosenPlayer = Playerai_GetEligiblePlayerByIndex(world, (u32) ((s32) case4_entry->m_FragTagPlayerPos % eligiblePlayerCount));
                chosenView = chosenPlayer->camera;
                if ((chosenView != 0) && (chosenView->messageList.flag == 0)) {
                    Onscrn_SetupSpriteMode((s32) g_playerHudSpriteMode);
                    chosenViewWidth = chosenView->viewWidth;
                    chosenViewHeight = chosenView->viewHeight;
                    scaled_x4 = chosenViewWidth * g_fragTagChosenViewCenterScale;
                    scaled_y4 = chosenViewHeight * g_fragTagChosenViewCenterScale;
                    chosenScaleY = chosenViewHeight / (f32) g_hudReferenceViewportHeight;
                    OnScreen_DrawSpriteResource(507, 0,
                        (s16) (s32) ((chosenView->viewLeft + scaled_x4)
                            - ((chosenViewWidth / (f32) g_hudReferenceViewportWidth) * g_fragTagChosenViewIconOffset)),
                        (s16) (s32) ((chosenView->viewTop + scaled_y4) - (chosenScaleY * g_fragTagChosenViewIconOffset)),
                        (chosenViewWidth / (f32) g_hudReferenceViewportWidth), chosenScaleY, 1);
                }
                rules = &g_gameSettings.counters;
                nextChosenPosition = rules->m_FragTagPlayerPos + 1;
                rules->m_FragTagPlayerPos = nextChosenPosition;
                if (nextChosenPosition >= (((5 - eligiblePlayerCount) * 20) - rules->m_FragTagPlayerChosen)) {
                    Playerai_ClearPlayerResetFlags(world);
                    rules->m_FragTagMode = 7;
                    chosenPlayer->profile->bonus = 1U;
                    switch (g_fragTagSelectSoundVariant) {
                    case 0:
                        SoundElement_PlaySoundAtPosition(6305, chosenPlayer->pos, (intptr_t)&chosenPlayer->pos, -1);
                        break;
                    case 1:
                        SoundElement_PlaySoundAtPosition(6505, chosenPlayer->pos, (intptr_t)&chosenPlayer->pos, -1);
                        break;
                    case 2:
                        SoundElement_PlaySoundAtPosition(6405, chosenPlayer->pos, (intptr_t)&chosenPlayer->pos, -1);
                        break;
                    }
                    TeamSelect_EmptyWeaponWheelHook(&chosenPlayer->weaponWheel);
                    chosenPlayer->locked = 0;
                    Actor_RequestActorState(&chosenPlayer->actorParts[1], &chosenPlayer->actorParts[1].behaviorFlags, 1);
                    Player_PlacePlayerAtSpawnPoint(chosenPlayer, chosenPlayer->model, 0, 1);
                    Playerai_InitializePlayerHealth(chosenPlayer);
                }
                playerIndex = 0;
                if (eligiblePlayerCount >= 0) {
                    chosenPlayerProfile = chosenPlayer->profile;
                    case4_loop = &g_gameSettings.counters;
                    do {
                        if (chosenPlayerProfile->bonus != 0) {
                            chosenPlayer->health = (s32) case4_loop->mask;
                        } else {
                            ruleOrRandomValue = g_selectedProfileHealthOptionEnabled;
                            if ((ruleOrRandomValue != 0) && (chosenPlayerProfile->bossKind != 0)) {
                                ruleOrRandomValue = chosenPlayerProfile->character;
                                if (ruleOrRandomValue == 11) {
                                    restoredHealth = 0x19000;
                                    } else if (ruleOrRandomValue == 12) {
                                    restoredHealth = 0x19000;
                                    } else if (ruleOrRandomValue == 14) {
                                    restoredHealth = 76800;
                                    } else if (ruleOrRandomValue == 13) {
                                    restoredHealth = 76800;
                                    } else {
                                        restoredHealth = ((struct Desc *)chosenPlayer->definition)->intelligence.startHealth << 8;
                                    }
                            } else {
                                restoredHealth = ((struct Desc *)chosenPlayer->definition)->intelligence.startHealth << 8;
                            }
                            ruleOrRandomValue = g_gameControllerMode;
                            if ((ruleOrRandomValue == 1) && (chosenPlayer->computer == 0)) {
                                restoredHealth += g_characterHealthBonuses[chosenPlayer->slot].value;
                            }
                            chosenPlayer->health = restoredHealth;
                            chosenPlayer->actorParts[0].actorHealth = restoredHealth;
                        }
                        playerIndex += 1;
                    } while (eligiblePlayerCount >= playerIndex);
                    return;
                }
                goto state_end;
            case 6:
                case6_entry = &g_gameSettings.counters;
                remainingFlipTicks = case6_entry->m_FragTagFlipTimer - 1;
                case6_entry->m_FragTagFlipTimer = remainingFlipTicks;
                if (remainingFlipTicks <= 0) {
                    case6_entry->m_FragTagFlipTimer = 0;
                    if (g_pickupSavedMusicPlaybackEnabled != 0) {
                        SoundElement_SetMusicPlaybackEnabled(g_pickupSavedMusicPlaybackEnabled);
                    }
                    playerIndex = 0;
                    banner_half = g_fragTagChosenBannerHalfWidth;
                    banner_size = g_fragTagChosenBannerSize;
                    do {
                        flippedPlayer = Playerai_GetPlayerByIndex(world, playerIndex);
                        if (flippedPlayer != 0) {
                            priorFlipProfile = flippedPlayer->profile;
                            if (priorFlipProfile->bonus == 0) {
                                flippedView = flippedPlayer->camera;
                                if ((flippedView != 0) && (flippedView->messageList.flag == 0)) {
                                    Onscrn_SetupSpriteMode((s32) g_playerHudSpriteMode);
                                    flippedViewWidth = flippedView->viewWidth;
                                    flippedViewHeight = flippedView->viewHeight;
                                    scaled6x = flippedViewWidth * banner_half;
                                    scaled6y = flippedViewHeight * banner_half;
                                    flippedScaleX = flippedViewWidth / (f32) g_hudReferenceViewportWidth;
                                    flippedScaleY = flippedViewHeight / (f32) g_hudReferenceViewportHeight;
                                    OnScreen_DrawSpriteResource(507, 0,
                                        (s16) (s32) ((flippedView->viewLeft + scaled6x) - (flippedScaleX * banner_size)),
                                        (s16) (s32) ((flippedView->viewTop + scaled6y) - (flippedScaleY * banner_size)),
                                        flippedScaleX, flippedScaleY, 1);
                                }
                                flippedPlayer->profile->bonus = 1U;
                                switch (g_fragTagSelectSoundVariant) {
                                case 0:
                                    SoundElement_PlaySoundAtPosition(6305, flippedPlayer->pos, (intptr_t)&flippedPlayer->pos, -1);
                                    break;
                                case 1:
                                    SoundElement_PlaySoundAtPosition(6505, flippedPlayer->pos, (intptr_t)&flippedPlayer->pos, -1);
                                    break;
                                case 2:
                                    SoundElement_PlaySoundAtPosition(6405, flippedPlayer->pos, (intptr_t)&flippedPlayer->pos, -1);
                                    break;
                                }
                                TeamSelect_EmptyWeaponWheelHook(&flippedPlayer->weaponWheel);
                                flippedPlayer->locked = 0;
                                Actor_RequestActorState(&flippedPlayer->actorParts[1], &flippedPlayer->actorParts[1].behaviorFlags, 1);
                                Player_PlacePlayerAtSpawnPoint(flippedPlayer, flippedPlayer->model, 0, 1);
                                Playerai_InitializePlayerHealth(flippedPlayer);
                            } else {
                                priorFlipProfile->assigned = 0;
                                flippedPlayer->profile->bonus = 0U;
                                Player_PlacePlayerAtSpawnPoint(flippedPlayer, flippedPlayer->model, 0, 1);
                            }
                            flippedProfile = flippedPlayer->profile;
                            if (flippedProfile->bonus != 0) {
                                case6_active_rules = &g_gameSettings.counters;
                                flippedPlayer->health = (s32) case6_active_rules->mask;
                                flippedPlayer->actorParts[0].actorHealth = (s32) case6_active_rules->mask;
                            } else {
                                if ((g_selectedProfileHealthOptionEnabled != 0) && (flippedProfile->bossKind != 0)) {
                                    flippedCharacter = flippedProfile->character;
                                    if (flippedCharacter == 11) {
                                    restoredHealth = 0x19000;
                                    } else if (flippedCharacter == 12) {
                                    restoredHealth = 0x19000;
                                    } else if (flippedCharacter == 14) {
                                    restoredHealth = 76800;
                                    } else if (flippedCharacter == 13) {
                                    restoredHealth = 76800;
                                    } else {
                                        restoredHealth = ((struct Desc *)flippedPlayer->definition)->intelligence.startHealth << 8;
                                    }
                                } else {
                                    restoredHealth = ((struct Desc *)flippedPlayer->definition)->intelligence.startHealth << 8;
                                }
                                if ((g_gameControllerMode == 1) && (flippedPlayer->computer == 0)) {
                                    restoredHealth += g_characterHealthBonuses[flippedPlayer->slot].value;
                                }
                                flippedPlayer->health = restoredHealth;
                                flippedPlayer->actorParts[0].actorHealth = restoredHealth;
                            }
                        }
                        playerIndex += 1;
                    } while ((s32) playerIndex < 8);
                    g_fragTagSelectionState = 7;
                    return;
                }
                goto state_end;
            case 7:
                g_fragTagSelectionClearedFlag = 0;
                goto state_end;
            }
state_end:;
        }
    }
}

/**
 * Adds one point to a halfword score counter.
 * @behavior Increments the value at counter.
 * @param counter Counter to increment.
 */
static inline void Weapons_CountRelease(s16 *counter) {
    (*counter)++;
}
/**
 * Counts the players of a round that are not sitting out.
 * @behavior Walks the player list and counts records whose profile assigned byte is 0.
 * @param round Round holding the player list.
 * @return Number of such players.
 */
static inline s32 Weapons_CountPlayersIn(Round *round) {
    Player *node;
    s32 count = 0;
    for (node = ((Shared_MenuData *)round)->transientPlayers; node != 0; node = node->next) {
        if (node->profile->assigned == 0) {
            count += 1;
        }
    }
    return count;
}
/**
 * Finds the first player waiting to come back into a round.
 * @behavior Returns the first list entry whose profile bonus or assigned byte is 1.
 * @param round Round holding the player list.
 * @return The waiting player, or NULL.
 */
static inline Player *Weapons_FindWaitingPlayer(Round *round) {
    Player *node;
    for (node = ((Shared_MenuData *)round)->transientPlayers; node != 0; node = node->next) {
        if ((node->profile->bonus == 1) || (node->profile->assigned == 1)) {
            break;
        }
    }
    return node;
}
/**
 * Lets a waiting player back into a capture the flag round and checks for a team point win.
 * @behavior Acts only in capture the flag outside cinema with at least one player in. Clears
 * g_ctfWaitingPlayerFlag if someone waits. In CTF mode 0 (or unlisted) revives the first waiting player and
 * sets mode 3; in mode 1 sets mode 2, revives that player and adds a point to it. Then calls Playerai_EndRound if
 * Player_CheckTeamPointWin succeeds and the round has not ended.
 * @param round Round holding the player list.
 */
void Player_ReleaseWaitingPlayer(Round *round) {
    s32 count;
    Player *node;
    CGameStatus *state;
    s32 waiting;
    if ((g_gameSettings.counters.m_bCTFOn != 0) && (Cinema_IsSequenceActive() == 0) && (Cinema_IsSequenceInWindow() == 0)) {
        count = Weapons_CountPlayersIn(round);
        if (count > 0) {
            waiting = Weapons_FindWaitingPlayer(round) != 0;
            if (waiting) {
                g_ctfWaitingPlayerFlag = 0;
            }
            state = &g_gameSettings.counters;
            switch (state->m_CTFMode) {
            case 0:
            default:
                if (count > 0) {
                    node = Weapons_FindWaitingPlayer(round);
                    if (node != 0) {
                        node->profile->assigned = 0;
                        g_gameSettings.counters.m_CTFMode = 3;
                    }
                } else {
                    state->m_CTFMode = 2;
                }
                break;
            case 1:
                state->m_CTFMode = 2;
                node = Weapons_FindWaitingPlayer(round);
                if (node != 0) {
                    node->profile->assigned = 0;
                    Weapons_CountRelease(&node->profile->score);
                    g_ctfWaitingPlayerFlag = 0;
                }
                break;
            case 2:
            case 3:
                break;
            }
            if ((Player_CheckTeamPointWin(round) != 0) && (g_gameSettings.counters.elapsed == 0)) {
                Playerai_EndRound(round);
            }
        }
    }
}

/**
 * Gives access to the shared game settings record.
 * @behavior Returns the address of g_gameSettings.
 * @return Pointer to g_gameSettings.
 */
static inline Shared_Game *currentGame(void) {
    return &g_gameSettings;
}
/**
 * Gives access to the match status counters.
 * @behavior Returns the address of g_gameSettings.counters.
 * @return Pointer to the counters.
 */
static inline CGameStatus *gameStatus(void) {
    return &g_gameSettings.counters;
}
/**
 * Reports whether a team or player has reached the match score limit (counters.mode).
 * @behavior Returns 0 during cinema and, per version, for a limit of 0. Team matches test the five team scores,
 * others every player's score. With a controller mode set it writes counters.humanWon by whether the winner is
 * the human team or a human player (index below 4); in mode 1 a computer winner is ignored.
 * @param round Round whose player list is scanned in non-team matches.
 * @return 1 when the limit is reached, otherwise 0.
 * @bug In VERSION_US the zero-limit check covers only team matches, and frag tag stores a limit of 0, so any
 * player score of 0 or more counts as reaching it. Other versions return 0 for a zero limit.
 * @hazard In team matches with a controller mode set, the search for an enabled player slot is unbounded.
 */
s32 Player_CheckScoreLimit(Round *round) {
    Shared_Game *game;
    Player *player;
    u32 team, i;
    u32 slot;
    u8 mode;
    if (Cinema_IsSequenceActive() || Cinema_IsSequenceInWindow()
#if !defined(VERSION_US)
        || gameStatus()->mode == 0
#endif
    ) {
        return 0;
    }
    if (gameStatus()->teams != 0) {
#if defined(VERSION_US)
        if (gameStatus()->mode == 0) {
            return 0;
        }
#endif
        team = 0xFF;
        game = currentGame();
        if (game->controllerMode != 0) {
            slot = 0;
            while (game->playerSettings[slot].enabled == 0) {
                slot++;
            }
            team = g_gameSettings.playerSettings[slot].team;
        }
        for (i = 0; (s32)i < 5; i++) {
            if (gameStatus()->mode <= gameStatus()->scores[i]) {
                mode = currentGame()->controllerMode;
                if (mode == 0) {
                    return 1;
                }
                if (i == team) {
                    gameStatus()->humanWon = 1;
                    return 1;
                }
                gameStatus()->humanWon = 0;
                if (mode != 1) {
                    return 1;
                }
            }
        }
    } else {
        for (player = ((Shared_MenuData *)round)->transientPlayers; player != 0; player = player->next) {
            if (gameStatus()->mode <= player->profile->score) {
                mode = currentGame()->controllerMode;
                if (mode != 0) {
                    if (player->slot < 4) {
                        gameStatus()->humanWon = 1;
                        return 1;
                    }
                    gameStatus()->humanWon = 0;
                    if (mode == 1) {
                        continue;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

/* Checks accumulated opponent scores and updates the completion flag. */


/* Reports whether a team's points reached the point target (none when it is 0); in a trial it records
   in humanWon whether that team is the human side's and, when it is not, keeps looking. */

/* Ends a match when its conditions are met, unless a menu or pause is up (Cinema_IsSequenceActive,
   Cinema_IsSequenceInWindow), the match is locked of the rules g_gameSettings.counters or the game g_matchEndingTeamWheelClose disallows
   it: outside a cutscene (Menu_CountLiveNodes_PlayerUpdatefragtagselection) the time limit of the rules counts down by
   the frame time while Playerai_CountActivePlayers says the clock runs and ends the match when it expires (clearing
   humanWon of the rules in trial kind 3); outside a cutscene a score limit reached through Player_CheckScoreLimit
   ends it while the rules' limit is set and 0x54 is clear; and when g_selectedProfileHealthOptionEnabled asks, it counts
   the active players among the first eight and how many of them are out, ending the match once all
   are out, directly or, when a mode 14 player takes part, only after the rules' round count
   reaches 3, marking humanWon. */


/**
 * Fetches a player by its position in the world player list.
 * @behavior Walks the list from world->players, only for indices below 8.
 * @param world World holding the player list.
 * @param index Zero-based list position.
 * @return The player, or NULL when the index is 8 or more or past the list end.
 */
static inline Player *player_at(PlayerWorldActorTables *world, u32 index) {
    Player *player;
    s32 count;

    player = 0;
    count = 0;
    if (index < 8U) {
        player = ((Shared_MenuData *)world)->transientPlayers;
        if (player != 0) {
            do {
                if (count == (s32) index) {
                    return player;
                }
                player = player->next;
                count += 1;
            } while (player != 0);
        }
    }
    return player;
}




/**
 * Reports whether one player's summed score against the other seven reaches the total score target.
 * @behavior Returns 0 when the target (match rules totalScoreTarget) is 0. For each player sums its eight
 * per-opponent scores, skipping its own index. With a trial kind set, writes humanWon by whether the winner has
 * an index below 4; in trial kind 1 a computer winner is ignored.
 * @param root Root holding the player list.
 * @return 1 when a qualifying player reaches the target, otherwise 0.
 */
s32 Player_CheckTotalScoreWin(Root *root) {
    CGameStatus *initial = &g_gameSession.match.settings.counters; CGameStatus *state;
 Shared_Game *settings;
 Player *node; int i, sum, skip;
 if (initial->m_FragTagLimit == 0) return 0;
 node = ((Shared_MenuData *)root)->transientPlayers; state = initial;
 for (;node;node = node->next) {
  settings = &g_gameSession.match.settings;
  skip = Player_GetPlayerIndex(root, node);
  sum = 0;
  for (i = 0;i<8;i++) {
   if (i != skip) {
    sum += node->profile->whoITagged[i];
    if (sum >= state->m_FragTagLimit) {
     { unsigned char controllerMode = settings->controllerMode; if (controllerMode) {
      if (node->slot<4) {state->humanWon = 1;return 1;}
      state->humanWon = 0;
      if (controllerMode == 1) continue;
     }
     } return 1;
    }
   }
  }
 }
 return 0;
}

/**
 * Reports whether a team has reached the point target, recording whether it is the human team.
 * @behavior Returns 0 when the match rules pointTarget is 0. With a trial kind set, the human team is that of
 * the first enabled player record. Scans five team point totals: a human team win sets humanWon to 1; another
 * team's win clears it and counts only when no trial kind is set.
 * @param world World, unused.
 * @return 1 for a counted win, otherwise 0.
 * @hazard The search for an enabled player record is unbounded.
 */
s32 Player_CheckTeamPointWin(struct Shared_World *world) {
    CGameStatus *target;
    CGameStatus *rules;
    Shared_Game *settings;
    Shared_Game *trial;
    s32 humanTeam;
    s32 i;
    s32 team;
    s32 kind;

    target = &g_gameSession.match.settings.counters;
    if (target->otherLimit == 0) {
        return 0;
    }
    i = 0;
    settings = &g_gameSession.match.settings;
    humanTeam = 0xFF;
    if (settings->controllerMode != 0) {
        for (; settings->playerSettings[i].enabled == 0; i++) {
        }
        humanTeam = g_gameSession.match.settings.playerSettings[i].team;
    }
    for (team = 0; team < 5; team++) {
        rules = &g_gameSession.match.settings.counters;
        if (rules->counts[team] >= rules->otherLimit) {
            if (team == humanTeam) {
                rules->humanWon = 1;
                return 1;
            }
            trial = &g_gameSession.match.settings;
            kind = trial->controllerMode;
            rules->humanWon = 0;
            if (kind == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Runs the round clock and ends the round on time, score limit or elimination.
 * @behavior Does nothing during cinema, after the round ended, or when settings.local is 0. With no live menu
 * messages it subtracts g_frameElapsedTime from timeLimit while players are active and the clock is not paused;
 * expiry ends the round (humanWon = 0 in trial kind 3). A positive score limit ends it outside frag tag. In last
 * standing matches it ends when every displayed player has 0 health and sets humanWon to 1; if a character 14
 * is displayed this waits for rounds to reach 3.
 * @param world World holding the player list.
 */
void Playerai_UpdateRoundLimits(PlayerWorldActorTables *world) {
    Player *player;
    CGameStatus *rules;
    GameSessionState *game;
    CGameStatus *limits;
    s32 i;
    s32 active;
    s32 out;
    s32 special;

    if (Cinema_IsSequenceActive() == 0 && Cinema_IsSequenceInWindow() == 0) {
        rules = &g_gameSession.match.settings.counters;
        if (rules->elapsed != 0 || g_gameSession.match.settings.local == 0) {
            return;
        }
        if (Menu_CountLiveNodes(&g_gameSession.match.messages.head) == 0 && rules->timeLimit > 0.0f && g_gameSession.clockPaused == 0) {
            if (Playerai_CountActivePlayers(world) != 0) {
                rules->timeLimit -= g_frameElapsedTime;
            }
            if (rules->timeLimit <= 0.0f && rules->elapsed == 0) {
                rules->timeLimit = 0.0f;
                if (g_gameSession.match.settings.controllerMode == 3) {
                    rules->humanWon = 0;
                }
                Playerai_EndRound(world);
            }
        }
        game = &g_gameSession.match;
        if (Menu_CountLiveNodes(&game->messages.head) == 0 && Player_CheckScoreLimit(world) != 0) {
            limits = &game->settings.counters;
            if (limits->elapsed == 0 && g_gameSession.clockPaused == 0 && limits->mode > 0 && limits->m_bFragTagOn == 0) {
                Playerai_EndRound(world);
            }
        }
        if (g_gameSettings.counters.enabled != 0) {
            active = 0;
            out = 0;
            special = 0;
            for (i = 0; i < 8; i++) {
                player = player_at(world, i);
                if (player != 0 && player->profile->bossKind != 0) {
                    active++;
                    if (player->health == 0) {
                        out++;
                    }
                    if (player->profile->character == 14) {
                        special = 1;
                    }
                }
            }
            if (out == active) {
                if (special) {
                    limits = &g_gameSession.match.settings.counters;
                    if (limits->m_nTalsetLives >= 3) {
                        limits->humanWon = 1;
                        Playerai_EndRound(world);
                    }
                } else {
                    g_gameSettings.counters.humanWon = 1;
                    Playerai_EndRound(world);
                }
            }
        }
    }
}

/**
 * Silences out-of-play players and keeps the animation state of unshielded players advancing.
 * @behavior Returns in round states 8 and 11. For each player, during a cinema window or when the halfword at
 * 0x5EA is 0, stops and clears both voice handles. Otherwise, while g_frontendScreenStatus.status[7] is 0 and the
 * camera is not shielded, updates the actor controller (and root displacement once cooldown is 0 or less),
 * restores g_frameElapsedTime and saves position, yaw, source handle and resource block.
 * @param game Menu data block holding the transient player list.
 */
void Playerai_StopInactivePlayerSounds(char *game) {
    char *actor;

    if (g_gameplayRoundState.state == 11 || g_gameplayRoundState.state == 8) {
        return;
    }
    actor = ((Shared_MenuData *)(game))->transientPlayers;
    while (actor != 0) {
        if (Cinema_IsSequenceInWindow() != 0 || ((Player *)actor)->respawnHealth == 0) {
            void *work;

            work = SoundVoicePool_GetGlobalState();
            SoundVoicePool_StopNode(work, ((Player *)actor)->firstHandle);
            ((Player *)actor)->firstHandle = 0;
            work = SoundVoicePool_GetGlobalState();
            SoundVoicePool_StopNode(work, ((Player *)actor)->secondHandle);
            ((Player *)actor)->secondHandle = 0;
        } else if (g_frontendScreenStatus.status[7] == 0) {
            void *owner = ((Player *)actor)->view;
            s32 blocked;

            if (owner == 0) {
                blocked = 0;
            } else {
                blocked = ((GameplayCamera *)(owner))->messageList.flag != 0;
            }
            if (blocked == 0) {
                Block *base;
                s32 old_value;
                s32 new_value;
                f32 saved_value;

                base = (Block *)&((Player *)actor)->actorParts[1];
                old_value = ((Player *)actor)->animation;
                saved_value = g_frameElapsedTime;
                ((Player *)actor)->actorParts[1].flags |= 0x200;
                base->actor.renderFlags = 16;
                base->actor.flags &= 0xFFFDFFFF;
                Gobjinst_UpdateActorController(base);
                if (((Player *)actor)->cooldown <= 0.0f) {
                    Gobjinst_UpdateActorRootDisplacement((char *)base);
                }
                new_value = ((Player *)actor)->animation;
                g_frameElapsedTime = saved_value;
                if (old_value != new_value) {
                    ((Player *)actor)->actorParts[0].animationPending = 0;
                }
                ((Player *)actor)->actorParts[1].position0 = ((Player *)actor)->pos;
                ((Player *)actor)->actorParts[1].yaw = ((Player *)actor)->heading;
                ((Player *)actor)->actorParts[1].region = ((Player *)actor)->model14;
                ((Player *)actor)->actorParts[1].rotation = ((Player *)actor)->orientation;
                ((Player *)actor)->actorParts[1].flags &= ~0x200;
            }
        }
        actor = (char *)((Player *)actor)->next;
    }
}

/**
 * Updates the bounds of player models for a view and draws the blob shadow of the view's own player.
 * @behavior For each player with a camera and model flag 0x40000, loads the model resource, updates bounds and
 * unlocks it. The view's own player with camera bobSuppressed 0 uses the second actor part and also gets
 * GameObject_DrawBlobShadow toward the camera; all others use the first actor part.
 * @param game Menu data block holding the transient player list.
 * @param view Camera being drawn.
 */
void Playerai_UpdateViewModelBounds(void *game, void *view) {
    void *node;

    node = ((Shared_MenuData *)(game))->transientPlayers;
    if (node != 0) {
        do {
            void *owner;

            owner = ((Player *)(node))->camera;
            if (owner != 0) {
                if (owner == view) {
                    void *actor;

                    actor = &((Player *)(node))->actorParts[1];
                    if (((GameplayCamera *)(owner))->bobSuppressed == 0) {
                        if (((LevelActor *)(actor))->flags & 0x40000) {
                            void *resource;

                            resource = Cache_RequestResource(
                                0, ((LevelActor *)(actor))->resource,
                                ((LevelActor *)(actor))->resource,
                                ((LevelActor *)(actor))->resourceFlags,
                                4, 0, 0, g_playerModelResourceTag, 1);
                            if (resource != 0) {
                                void *linked;
                                void *linkedOwner;

                                linked = ((LevelActor *)(actor))->controller;
                                Gobjinst_UpdateModelBounds(actor, (s32)SetN64_GetPackSection(*(void **)resource, 0));
                                linkedOwner = ((Player *)(linked))->camera;
                                if (linkedOwner != 0) {
                                    CVector3 delta;

                                    delta.x = ((GameplayCamera *)(linkedOwner))->position.x -
                                              ((LevelActor *)(actor))->position0.x;
                                    delta.y = 0.0f;
                                    delta.z = ((Player *)(linked))->camera->position.z -
                                              ((LevelActor *)(actor))->position0.z;
                                    GameObject_DrawBlobShadow(actor, &delta, 1);
                                }
                                Cache_UnlockResource(0, (s32)resource);
                            }
                        }
                    } else {
                        goto generic;
                    }
                } else if (owner != 0) {
generic:
                    if (((LevelActor *)(node))->flags & 0x40000) {
                        void *resource;

                        resource = Cache_RequestResource(
                            0, ((LevelActor *)(node))->resource,
                            ((LevelActor *)(node))->resource,
                            ((LevelActor *)(node))->resourceFlags,
                            4, 0, 0, g_playerModelResourceTag, 1);
                        if (resource != 0) {
                            Gobjinst_UpdateModelBounds(node, (s32)SetN64_GetPackSection(*(void **)resource, 0));
                            Cache_UnlockResource(0, (s32)resource);
                        }
                    }
                }
            }
            node = ((Player *)(node))->next;
        } while (node != 0);
    }
}

/**
 * Gives access to the status counters of the running session.
 * @behavior Returns the address of g_gameSession.match.settings.counters.
 * @return Pointer to the counters.
 */
static inline CGameStatus *sessionStatus(void) {
    return &g_gameSession.match.settings.counters;
}

/**
 * Draws the per-view player markers: force markers, the red marker quad and teammate aim markers.
 * @behavior For every player with zoom above 0, queues model 3204 (zoomMode set) or 3205 at its transform1600.
 * The view's own player with an overlay gets Weaponai_DrawRedMarkerQuad. In team or capture the flag matches,
 * teammates of the viewer (not the viewer) get Playerai_DrawAimMarker. Runs inside one model batch.
 * @param game Menu data block holding the transient player list.
 * @param view Camera address of the view being drawn.
 * @hazard In team matches the player found for the view is dereferenced without a NULL check.
 */
void Playerai_DrawPlayerModelsForCamera(Shared_MenuData *game, s32 view) {
    char *player;
    CGameStatus *match;
    s32 team;
    s32 zoomed;
    s32 model;

    match = &g_gameSession.match.settings.counters;
    team = -1;
    if (match->teams != 0 || match->m_bCTFOn != 0) {
        team = ((struct Player *) Gsky_FindScreenMessage(view))->profile->team;
    }
    Geometry_BeginModelBatch();
    for (player = game->transientPlayers; player != 0; player = ((Player *)(player))->next) {
        zoomed = 0;
        if (((Player *)(player))->zoom > 0.0f) {
            zoomed = 1;
        }
        if (zoomed) {
            if (((Player *)(player))->zoomMode != 0) {
                model = Scene_FindModelIdIndex(&g_world, 3204);
            } else {
                model = Scene_FindModelIdIndex(&g_world, 3205);
            }
            if (model != -1) {
                Geometry_QueueDirectModel(Scene_GetIndexedModelResource(&g_world, model), (char *)&((Player *)player)->transform1600, &g_defaultParticleLighting, 0, -1);
            }
        }
        if (((Player *)(player))->camera != 0
                && ((Player *)(player))->overlay != 0
                && ((Player *)(player))->camera == view) {
            Weaponai_DrawRedMarkerQuad((char *)&((Player *)player)->actorParts[1],
                (char *)&((Player *)player)->actorParts[1].behaviorFlags);
        }
        if ((sessionStatus()->teams != 0 || sessionStatus()->m_bCTFOn != 0)
            && ((Player *) player)->profile->team == team && Gsky_FindScreenMessage(view) != player) {
            Playerai_DrawAimMarker(player);
        }
    }
    Geometry_FlushModelBatch();
}

/**
 * Draws the remaining match time as minutes and seconds over a view.
 * @behavior Returns during cinema or when the timer (counters.timeLimit, 15 units per second) is 0 or less.
 * Under one minute and 30 seconds it is hidden 5 of every 15 frames. Position and scale depend on the view size,
 * g_playerWeaponClassMode and the video mode. Draws two numbers and the separator text.
 * @param unusedPlayer Unused.
 * @param viewState View supplying width and height.
 */
void Player_DrawMatchCountdown(void *unusedPlayer, ViewState *viewState) {
    f32 x;
    f32 y;
    f32 center_x;
    f32 center_y;
    f32 scale_x;
    f32 scale_y;
    f32 position;
    HudGlobals *hud;

    if (Cinema_IsSequenceActive() != 0) {
        return;
    }
    if (Cinema_IsSequenceInWindow() != 0) {
        return;
    }
    hud = (HudGlobals *)&g_playerHudSpriteMode;
    Onscrn_SetupSpriteMode(hud->fade);
    if (((HudState *)&hud->state)->timer <= 0.0f) {
        return;
    }

    position = ((HudState *)&hud->state)->timer * g_playerMatchCountdownTimeScale;
    x = (f32)(s32)(position * g_playerMatchCountdownDigitScales);
    scale_x = ((GameplayCamera *)viewState)->viewWidth / (f32)g_hudReferenceViewportWidth;
    position -= x * ((ScalarPair *)&g_playerMatchCountdownDigitScales)->second;
    scale_y = ((GameplayCamera *)viewState)->viewHeight / (f32)((struct IntPair *)&g_hudReferenceViewportWidth)->second;
    if ((x < g_playerMatchCountdownDigitLimit) && (position < g_playerMatchCountdownFractionLimit) &&
        ((g_gameLoopFrameCount % 15U) < 5U)) {
        return;
    }

    if (g_playerWeaponClassMode == 1) {
        if (g_frontendCurrentVideoModeIndex == 0) {
            center_x = (f32)g_hudReferenceViewportWidth * g_playerMatchCountdownCenterXScale;
            scale_x *= g_playerMatchCountdownSpriteScale;
            center_y = g_playerMatchCountdownStandardPosition[0];
            scale_y *= g_playerMatchCountdownSpriteScale;
        } else {
            center_y = g_playerMatchCountdownAlternatePosition[0];
            center_x = (f32)g_hudReferenceViewportWidth * g_playerMatchCountdownStandardPosition[1];
        }
    } else {
        center_x = (f32)g_hudReferenceViewportWidth * g_playerMatchCountdownAlternatePosition[1];
        center_y = (f32)(((struct IntPair *)&g_hudReferenceViewportWidth)->second - 10) * g_playerMatchCountdownAlternatePosition[1];
    }

    OnScreen_DrawSpriteNumber((s32)x, center_x - (scale_x * g_playerMatchCountdownDigitOffsets),
                   center_y, scale_x, scale_y, 1, 1, 0);
    OnScreen_DrawSpriteNumber((s32)position, center_x + (2.0f * scale_x),
                   center_y, scale_x, scale_y, 1, 0, 2);
    OnScreen_SetupTextRendering();
    Onscrn_DrawText(&g_playerMatchCountdownText,
                  (s32)(center_x - (scale_x * ((ScalarPair *)&g_playerMatchCountdownDigitOffsets)->second)),
                  (s32)(center_y - (scale_y * g_playerMatchCountdownSpriteOffsets[0])),
                  0xFF, 0, 0, scale_x, scale_y);
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)



/**
 * Builds the force marker matrix at the player's aim position, facing along a surface normal (European builds).
 * @behavior Builds a direction matrix from normal, offsets it 5.12 units along the normal from aimPosition and
 * writes the fixed point result to player->transform1600.
 * @param player Player owning the marker.
 * @param attract Unused.
 * @param normal Surface normal at the marker.
 */
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal) {
    Matrix matrix;
    CVector3 offset;
    BuildDirectionMatrix(&matrix, normal);
    Graphu64_ScaleVector(&offset, normal, 5.12f);
    Graphu64_AddVec3(&offset, &offset, &player->aimPosition);
    TranslateMatrix(&matrix, offset.x, offset.y, offset.z);
    SwapMatrixUpForward((struct CMatrix4 *)&matrix);
    Graphu64_ConvertMatrixToFixed(&matrix, player->transform1600);
}

/**
 * Places the player's attract or repulse force marker at its aim point, or removes an active one (European builds).
 * @behavior Does nothing without aimTarget. If zoom (marker time) is above 0 clears it; otherwise copies aimPoint
 * to aimPosition, sets zoomMode and the duration and builds the transform. Plays sound 1400 and, when the player
 * has a camera, posts the localized removed, attract or repulse message.
 * @param player Player whose marker is toggled.
 * @param attract Nonzero for attract, 0 for repulse.
 */
void Playerai_ToggleForceMarkerEuropean(Player *player, s32 attract) {
    void *screen;
    if (player->aimTarget != 0) {
        if (player->zoom > 0.0f) {
            player->zoom = 0;
            SoundElement_PlayFlatSound(1400);
            screen = player->camera;
            if (screen == 0) return;
            Camera_PostScreenMessage((void *)&g_frontendScreenStatus, screen,
                (u8 *)g_forceMarkerRemovedTextEuropean[g_frontendScreenStatus.settings.language]);
        } else {
            player->aimPosition = player->aimPoint;
            player->zoomMode = attract;
            player->zoom = g_forceMarkerDurationEuropean;
            buildForceMarkerTransform(player, attract, &player->aimNormal);
            SoundElement_PlayFlatSound(1400);
            screen = player->camera;
            if (screen == 0) return;
            if (attract != 0) Camera_PostScreenMessage((void *)&g_frontendScreenStatus, screen,
                (u8 *)g_forceMarkerAttractTextEuropean[g_frontendScreenStatus.settings.language]);
            else Camera_PostScreenMessage((void *)&g_frontendScreenStatus, screen,
                (u8 *)g_forceMarkerRepulseTextEuropean[g_frontendScreenStatus.settings.language]);
        }
    }
}
#endif

/**
 * Tests whether a player's force marker strength is positive.
 * @behavior Compares player->zoom, the marker strength, against the supplied zero.
 * @param player Force player to test.
 * @param zero Value compared against, 0.0 from the caller.
 * @return 1 when strength exceeds zero, otherwise 0.
 */
static inline s32 playerHasForce(Player *player, f32 zero) { s32 value = 0; if (zero < player->zoom) value = 1; return value; }
/**
 * Adds the pull or push of every active force marker to a body's velocity.
 * @behavior For each listed player that is active with positive strength, takes the unit vector from the body to
 * the marker and scales it by g_playerForceMarkerStrength over squared distance (times the frame time when below
 * 1), negated for repulse and weighted by its alignment with the velocity. Adds it to velocity. If any marker
 * applied, sets direction to the normalized velocity.
 * @param listObject Record holding the force player list head.
 * @param bodyObject Moving body whose velocity and direction are written.
 * @note At squared distance at or below g_playerForceMarkerMaximumDistance the unscaled unit vector toward the
 * marker is added, even for repulse.
 */
void Playerai_ApplyPlayerForces(void *listObject, void *bodyObject) {
    Shared_MenuData *list = listObject;
    Shared_Particle *body = bodyObject;
    Player *player;
    s32 changed;
    CVector3 delta, direction;
    f32 distance, force, dot;
    f32 one, zero;
    player = list->transientPlayers;
    changed = 0;
    if (player != 0) {
        zero = 0.0f;
        one = g_playerForceMarkerUnit;
    do {
        if (player->actorState != 0 && playerHasForce(player, zero)) {
            Graphu64_SubtractVectors(&delta, &player->aimPosition, &body->inst.pos);
            distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
            Graphu64_NormalizeVec3(&delta);
            changed = 1;
            if (g_playerForceMarkerMaximumDistance < distance) {
                force = g_playerForceMarkerStrength / distance;
                if (g_frameElapsedTime < one) force *= g_frameElapsedTime;
                if (player->zoomMode == 0) force = -force;
                direction = body->inst.velocity;
                Graphu64_NormalizeVec3(&direction);
                dot = delta.x * direction.x + delta.y * direction.y;
                dot += delta.z * direction.z;
                if (dot < zero) dot = -dot;
                dot += one;
                dot *= g_playerForceMarkerProjectionScale;
                force *= dot;
                Graphu64_ScaleVector(&delta, &delta, force);
            }
            Graphu64_AddVec3(&body->inst.velocity, &body->inst.velocity, &delta);
        }
        player = player->next;
    } while (player != 0);
    }
    if (changed != 0) {
        delta = body->inst.velocity;
        Graphu64_NormalizeVec3(&delta);
        body->direction = delta;
    }
}

const char s_playerAnimObjectInfoText[24] = "player anim object info";

const float g_playerAiActorHalfConstant[1] = {
    0.5f,
};

/* Leading word of the target-facing distance limit pair (read as f32[], symbol_addrs name); Playerai_UpdateTargetFacing
   (PLAYERAI_INITIALIZEPLAYERHEALTH.CPP) only reads element [1], the f32 1024.0f right after it. */
s32 g_playerTargetFacingDistanceLimits = 1024;

/* The colon drawn between minutes and seconds on the match countdown; identical in every version. */
const char g_matchCountdownSeparatorText[4] __attribute__((aligned(4))) = ":\000\000\000";



/* de holds this 1.0 as g_playerReactionReserveTarget (player.cpp). */
#if !defined(VERSION_DE)
const float k_PlayeraiBuildforcemarkertransformUnit[1] = {
    1.0f,
};
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
f32 g_fragTagRotatingBannerHalfWidth = 0.5f;
f32 g_fragTagRotatingBannerSize = 32.0f;
f32 g_fragTagRotatingViewCenterScale = 0.5f;
f32 g_fragTagRotatingViewIconOffset = 32.0f;
f32 g_fragTagChosenViewCenterScale = 0.5f;
f32 g_fragTagChosenViewIconOffset = 32.0f;
f32 g_fragTagChosenBannerHalfWidth = 0.5f;
f32 g_fragTagChosenBannerSize = 32.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerAnimatedSpriteScaleYZ = 1.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerMatchCountdownTimeScale = 0.0666666701f;
#endif
