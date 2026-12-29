#include "Ai/player_updateplayercamera.h"
#include "types.h"
#include "Common/small_records.h"
#include "Ai/source.h"
struct LevelActor;
#include "Common/output.h"
#include "Render/player_spawn_placement.h"
#include "Ai/Player/playerai_buildforcemarkertransform.h"
#include "Ai/Player/player_startplayeranimation.h"
#include "Engine/Instance/gobjinst_getactoroffsetpositionandmodel.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Engine/session.h"
#include "Gsky/sky_postscaledscreenmessage.h"
#include "Particle/ghot_dispatchattachmenteffects_data.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Render/control_cycleactorsnapshotmode.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Ai/player_death_motion.h"
#include "Camera/camera.h"
#include "Ai/player_message_history.h"
#include "Ai/player_symbols.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Ai/Player/player_updatefragtagselection_data_player_updatefragtagselection_data.h"
#include "Common/player_sequence_state.h"
#include "Menu/Items/Scene/scene_registeractorinscenelists.h"
#include "Ai/ai_functions.h"
#include "Game/builddirectionmatrix.h"
#include "Engine/Unicol/instcol.h"
#include "Gsky/sky.h"
#include "Weapons/player_movement_interfaces.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Ai/cteamselect.h"
#include "Common/animationtriggerdefinition.h"
#include "Data/PlayerSwimming/player_swimming_sound_ids.h"
#include "Weapons/weapon_switch_actions.h"
#include "Menu/Pak/menu_createmenufromtemplate.h"
#include "Menu/pak_load.h"
#include "Data/WeaponCallbacks/playerai_initializeplayerhealth.h"
#include "Frontend/frontend.h"
#include "Ui/XFiles/x_plus.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Common/player_action_and_pose_views.h"
#include "Weapons/player_updatefragtagselection.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Common/playerprofiles.h"
#include "Render/weapon_initializechargeandstartupcues_data.h"
#include "Audio/voice.h"
#include "Engine/Audio/audio.h"
#include "Geometry/geometry_drawblendparts.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Render/shared_reactioninteraction.h"
#include "../../Sdk/Include/Audio/sprintf.H"
#include "Common/ai_behaviour_types.h"
#include "Gfx/Text/onscreen_drawscaledmaskedtilegrid.h"
#include "Gfx/player_updatefragtagselection_data.h"
#include "Ai/playerai.h"
#include "Common/track_spline.h"
#include "Insthdr/insthdr_getactorshadowradius.h"
#include "Data/Gfxdata/audio_decodeframe_data.h"
#include "World/playerprofile.h"
#include "Common/packed_callback_symbols.h"
#include "Camera/gsky_resetheadbob.h"
#include "Sound/sound.h"
#include "Engine/contpad.h"
#include "Common/pakqueuestate.h"
#include "Engine/gregion.h"
#include "Sound/playerai_sequence_waits.h"
#include "Ai/ai_address_labels.h"
#include "Control/control_cycleactorsnapshotmode.h"
#include "Camera/gsky.h"
#if ((defined(VERSION_EU))) || ((defined(VERSION_EU_X)))
#endif
#include "Ai/cbarrel.h"
#include "Ai/playerai_updatedelayeddamage__player.h"
#include "Ai/Weapon/weapon.h"
#include "Camera/ccinema_updatesequence.h"
#include "Common/cache_allocateresource.h"
#include "Frontend/player.h"
#include "Engine/trigger_links.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "ai.h"
#include "Ai/Nav/portal.h"
#include "Ui/Tsmos/tsmos_activatecontrollerstate.h"

/* Player state, projectiles, effects and linked-actor transitions. */
/* Apply player transitions, regional control gates, and localized linked-actor notifications. */

                                                  /* size = 0x18 */




void *Portal_GetGraphPoint(void *, s32);
struct CNavData_t; s32 Portal_FindNearestPointIndex(struct CNavData_t *pointSet, void *point);
 CQuatern Gobjinst_BuildActorAimQuaternion(char *);




struct EffectSlot;

 /* unable to generate initializer: non-zero padding; const */








/* The game settings record that holds the player settings array starting at the given address. */
#define SETTINGS_GAME(playerSettingsBase) ((Shared_Game *)((playerSettingsBase) - offsetof(Shared_Game, playerSettings)))

/**
 * Runs the death of a player: releases what it owns, applies game-mode rules and enters a death state.
 * @behavior Clears controller profile mode, stun (cooldown), force marker (zoom), damage timers, sound handles and
 * list-two particle effects, and dispatches links on the attacker. When the flow is active and the dead profile is
 * character 14, counts it and revives or re-places players by m_nTalsetLives; below 3 it enters state 46 and
 * returns. Otherwise, with frontend settings.local, drops an ammo pickup, returns the frag tag marker and cancels
 * delayed damage this player caused. Then plays death sounds, may spawn a gib effect and sets a death state.
 * @param player Player that died.
 * @param attacker Attacker passed to the link dispatch and to each state change.
 * @param damageFlags Flags of the killing hit; bits 0x4000, 0x1000 and 0x200 select overkill and death states.
 * @param state Death state to force, or -1 to choose one from pose, speed, flags and specialState.
 * @note The pickup carries a random share of one of the three ammo types; no drop happens if the share is 0 or the
 * model is one of the first two special ids. The dead player's ammo counts are not reduced here.
 */
void Playerai_HandlePlayerDeath(struct Player *player, void *attacker, s32 damageFlags, s32 state) {
    CVector3 spawnPosition;
    struct CVector3_t spawnVector;
    struct CVector3_t motionVector;
    struct Shared_GlobalPlayers *playersGlobal;
    CGameStatus *flow;
    CGameStatus *laterFlow;
    Shared_Game *localization;
    s32 *messageContext;
    CQuatern motionOutput;
    struct Node75 *spawnProbeResult;

    s8 *settingsBase;
    PlayerSettings *playerSettingsRecord;
    s16 firstAmmoCount;
    s16 secondAmmoCount;
    s16 thirdAmmoCount;
    s32 previousAction;
    s16 deathSound;
    s16 unusedShort;
    void *resetMessageTarget;
    void *releaseMessageTarget;
    struct LevelActor *deathEffectTarget;
    void *spawnedAmmoPickup;
    s32 unusedDeathWord;
    s32 firstAmmoRandom;
    s32 firstAmmoQuotient;
    s32 secondAmmoRandom;
    s32 secondAmmoQuotient;
    s32 thirdAmmoRandom;
    s32 thirdAmmoQuotient;
    s32 unusedEffectWord;
    s32 motionRandomX;
    s32 motionRandomY;
    s32 motionRandomZ;
    s32 firstAmmoDrop;
    s32 secondAmmoDrop;
    s32 thirdAmmoDrop;
    s32 unusedPickupWord;
    s32 ammoPickupType;
    s32 deathEffectFlags;
    s32 i;

    s32 loopLimit;
    s32 hasAmmoDrop;
    s32 playerArrayOffset;
    s32 signedMotionRandomX;
    s32 signedMotionRandomY;
    s32 signedMotionRandomZ;
    s32 movingAtDeath;
    struct Shared_PickupAmmoDefinition *thirdAmmoDropRecord;
    struct Shared_PickupAmmoDefinition *firstAmmoDropRecord;
    struct Shared_PickupAmmoDefinition *secondAmmoDropRecord;
    u16 ammoDropActorKind;
    u16 deathEffectActorKind;
    u32 ammoPickupMode;
    void *retiredAmmoPickup;
    void *roundPlayer;
    void *nearestSpawnPoint;
    void *roundPlayerModel;
    void *existingAmmoPickup;
    void *resetMessageActor;
    void *childActor;

    Control_SetProfileMode(((struct Player *)player)->controllerProfile, 0);
    if (((struct Player *)player)->pose == 39) {
        Player_SetPlayerState(player, attacker, 2);
    }
    ((struct Player *)player)->damageToggle = 0;
    Link_DispatchActorLinks(attacker, 1, attacker);
    Player_ReleaseObjectHandles(player);
    Playerai_ResetDamageTimers((s32)player);
    ((struct Player *)player)->cooldown = 0;
    ((struct Player *)player)->zoom = 0;
    Particle_ReleaseOwnerListTwoEffects(&g_actorParticleEffectSystem, player);
    flow = &g_transientPlayerList.game.counters;
    if ((flow->enabled != 0)
        && gameplayTransitionEnabled(player->profile->bossKind)
        && (i = 0, (((struct Player *)player)->profile->character == 14))) {
        flow->m_nTalsetLives = (s32) (flow->m_nTalsetLives + 1);
        playersGlobal = (struct Shared_GlobalPlayers *)&g_playerViewRenderContext;
        if (playersGlobal->count > 0) {
            settingsBase = (s8 *)&g_playerSettings;
            playerSettingsRecord = (PlayerSettings *)settingsBase;
            playerArrayOffset = 0;
settings_loop:
            do {
                roundPlayer = playersGlobal->players + playerArrayOffset;
                if (playerSettingsRecord->active != 0) {
                    if (SETTINGS_GAME(settingsBase)->counters.m_nTalsetLives == 1) {
                    ((struct Player *)roundPlayer)->actorState = (s32) SETTINGS_GAME(settingsBase)->counters.m_nTalsetLives;
                    Player_ResetPlayerForRound(roundPlayer, playerSettingsRecord->character, 1);
                    roundPlayerModel = ((struct Player *)roundPlayer)->definition;
                    ((struct Desc *)roundPlayerModel)->flags = (s32) (((struct Desc *)roundPlayerModel)->flags & ~4);
                    Actor_RequestActorState(&((struct Player *)roundPlayer)->actorParts[1], &((struct Player *)roundPlayer)->actorParts[1].behaviorFlags, 2);
                    Player_PlacePlayerAtSpawnPoint(roundPlayer, SETTINGS_GAME(settingsBase)->playerSpawnSelector, 0, 0);
                    List_RemoveIntrusive(playersGlobal->controller, roundPlayer);
                    List_PrependIntrusive(&playersGlobal->effects, roundPlayer);
                    } else if (SETTINGS_GAME(settingsBase)->counters.m_nTalsetLives < 3) {
                        Player_PlacePlayerForRound(roundPlayer);
                    }
                }
block_13:
                do {
                    playerSettingsRecord++;
                } while (0);
                loopLimit = playersGlobal->count;
                do {
                    i += 1;
                } while (0);
                playerArrayOffset += 5864;
                if (i < loopLimit) goto settings_loop;
            } while (0);
        }
        if (g_gameSettings.counters.m_nTalsetLives < 3) {
            ((struct Player *)player)->overkill = 0;
            Player_SetPlayerState(player, attacker, 46);
            return;
        } else {
            goto block_17;
        }
    } else {
block_17:
        if (g_frontendScreenStatus.settings.local != 0) {
            if ((((struct Player *)player)->ammo[0] > 0) || (((struct Player *)player)->ammo[1] > 0) || (((struct Player *)player)->ammo[2] > 0)) {
                ammoPickupMode = ((struct Player *)player)->slot;
                hasAmmoDrop = 0;
                switch (ammoPickupMode) {
case 0:
default:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3033;
                    break;
case 1:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3035;
                    break;
case 2:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3037;
                    break;
case 3:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3039;
                    break;
case 4:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3041;
                    break;
case 5:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3043;
                    break;
case 6:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3045;
                    break;
case 7:
                    ammoPickupType = ((struct Player *)player)->projectileIndex + 3047;
                    break;
                }
                Scene_FindModelIdIndex(&g_world, ammoPickupType);
                existingAmmoPickup = ((struct Player *)player)->projectiles[((struct Player *)player)->projectileIndex];
                if (existingAmmoPickup != 0) {
                    ((EffectSlot *)existingAmmoPickup)->flags = (u16) (((EffectSlot *)existingAmmoPickup)->flags | 1);
                    retiredAmmoPickup = ((struct Player *)player)->projectiles[((struct Player *)player)->projectileIndex];
                    if (((EffectSlot *)retiredAmmoPickup)->flags & 8) {
                        SetN64_RecycleGlobalEffectNode(retiredAmmoPickup);
                    } else {
                        Scene_SetLevelRecordStateBit(&g_world, retiredAmmoPickup, 1);
                        Link_DispatchObjectLinks(((EffectSlot *)((struct Player *)player)->projectiles[((struct Player *)player)->projectileIndex])->owner, 0x400, player);
                    }
                }
                ammoDropActorKind = ((struct Player *)player)->objectId;
                if (ammoDropActorKind == g_playerSpecialModelIds[0]) {
                    hasAmmoDrop = 0;
                } else if (ammoDropActorKind == g_playerSpecialModelIds[1]) {
                    hasAmmoDrop = 0;
                } else {
                    switch (XPlus_NextRandomInteger() % 3) {            /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        firstAmmoCount = ((struct Player *)player)->ammo[0];
                        firstAmmoDrop = 0;
                        if (firstAmmoCount != 0) {
                            firstAmmoRandom = XPlus_NextRandomInteger();
                            firstAmmoQuotient = firstAmmoRandom / firstAmmoCount;
                            if (firstAmmoCount == 0) {

                            }
                            if ((firstAmmoCount == -1) && (firstAmmoQuotient == S32_MIN_BITS)) {

                            }
                            firstAmmoDrop = firstAmmoRandom % firstAmmoCount;
                        }
                        if (firstAmmoDrop != 0) {
                            hasAmmoDrop = 1;
                            firstAmmoDropRecord = &g_pickupAmmoDefinitions[((struct Player *)player)->projectileBase + ((struct Player *)player)->projectileIndex];
                            firstAmmoDropRecord->firstAmmoDrop = (s16) firstAmmoDrop;
                            firstAmmoDropRecord->secondAmmoDrop = 0;
                            firstAmmoDropRecord->thirdAmmoDrop = 0;
                        }
                        break;
                    case 1:                         /* switch 2 */
                        secondAmmoCount = ((struct Player *)player)->ammo[1];
                        secondAmmoDrop = 0;
                        if (secondAmmoCount != 0) {
                            secondAmmoRandom = XPlus_NextRandomInteger();
                            secondAmmoQuotient = secondAmmoRandom / secondAmmoCount;
                            if (secondAmmoCount == 0) {

                            }
                            if ((secondAmmoCount == -1) && (secondAmmoQuotient == S32_MIN_BITS)) {

                            }
                            secondAmmoDrop = secondAmmoRandom % secondAmmoCount;
                        }
                        if (secondAmmoDrop != 0) {
                            hasAmmoDrop = 1;
                            secondAmmoDropRecord = &g_pickupAmmoDefinitions[((struct Player *)player)->projectileBase + ((struct Player *)player)->projectileIndex];
                            secondAmmoDropRecord->secondAmmoDrop = (s16) secondAmmoDrop;
                            secondAmmoDropRecord->firstAmmoDrop = 0;
                            secondAmmoDropRecord->thirdAmmoDrop = 0;
                        }
                        break;
                    case 2:                         /* switch 2 */
                        thirdAmmoCount = ((struct Player *)player)->ammo[2];
                        thirdAmmoDrop = 0;
                        if (thirdAmmoCount != 0) {
                            thirdAmmoRandom = XPlus_NextRandomInteger();
                            thirdAmmoQuotient = thirdAmmoRandom / thirdAmmoCount;
                            if (thirdAmmoCount == 0) {

                            }
                            if ((thirdAmmoCount == -1) && (thirdAmmoQuotient == S32_MIN_BITS)) {

                            }
                            thirdAmmoDrop = thirdAmmoRandom % thirdAmmoCount;
                        }
                        if (thirdAmmoDrop != 0) {
                            hasAmmoDrop = 1;
                            thirdAmmoDropRecord = &g_pickupAmmoDefinitions[((struct Player *)player)->projectileBase + ((struct Player *)player)->projectileIndex];
                            thirdAmmoDropRecord->thirdAmmoDrop = (s16) thirdAmmoDrop;
                            thirdAmmoDropRecord->firstAmmoDrop = 0;
                            thirdAmmoDropRecord->secondAmmoDrop = 0;
                        }
                        break;
                    }
                }
                if (hasAmmoDrop != 0) {
                    nearestSpawnPoint = Portal_GetGraphPoint(&g_navigationGraph, Portal_FindNearestPointIndex(&g_navigationGraph, &player->pos));
                    InstHdr_CopyActorPositionAndModel(player, player->pos, &spawnPosition, &spawnProbeResult, 0, 0);
                    if (nearestSpawnPoint != 0) {
                        spawnPosition = *(CVector3 *)nearestSpawnPoint;
                    }
                    spawnVector.x = 0;
                    spawnVector.y = 0.0f;
                    spawnVector.z = 0;
                    spawnedAmmoPickup = SetN64_SpawnModelEffect(&g_modelEffectPool, 0, ammoPickupType, spawnVector, spawnPosition, 0, 0);
                    if (spawnedAmmoPickup != 0) {
                        spawnPosition.y += g_playerDeathHeightOffsets.spawn;
                        ((struct Player *)player)->projectiles[((struct Player *)player)->projectileIndex] = (void *)spawnedAmmoPickup;
                    }
                } else {
                    ((struct Player *)player)->projectiles[((struct Player *)player)->projectileIndex] = 0;
                }
                ((struct Player *)player)->projectileIndex = (s32) (((struct Player *)player)->projectileIndex == 0);
            }
            if ((((struct Player *)player)->profile->bonus != 0) && (laterFlow = &g_transientPlayerList.game.counters, laterFlow->m_bCTFOn != 0)) {
                if (g_fragTagObjectiveActor != 0) {
                    Actor_RequestActorState(g_fragTagObjectiveActor, &g_fragTagObjectiveActor->behaviorFlags, 1);
                    g_fragTagObjectiveActor->holdTime = 0;
                    laterFlow->m_CTFPlayerWithFlag = 0;
                    SoundElement_PlayFlatSound(720);
                    resetMessageActor = g_transientPlayerList.actorList;
                    if (resetMessageActor != 0) {
                        messageContext = &g_transientPlayerList.messageContext;
                        localization = &g_transientPlayerList.game;
                        do {
                            resetMessageTarget = ((struct Player *)resetMessageActor)->camera;
                            if (resetMessageTarget != 0) {
                                Camera_PostScreenMessage(gameplayMessageContext(messageContext), resetMessageTarget,
                                    gameplayResetMessage(localization->language));
                            }
                            resetMessageActor = ((struct Player *)resetMessageActor)->next;
                        } while (resetMessageActor != 0);
                    }
                }
                ((struct Player *)player)->profile->bonus = 0U;
                ((struct Player *)player)->profile->assigned = 0;
            }
            childActor = g_transientPlayerList.actorList;
            if (childActor != 0) {
                messageContext = &g_transientPlayerList.messageContext;
                localization = &g_transientPlayerList.game;
                do {
                    if ((childActor != player) && (((struct Player *)childActor)->effectSource == player)) {
                        releaseMessageTarget = ((struct Player *)childActor)->camera;
                        ((struct Player *)childActor)->pending = 0;
                        ((struct Player *)childActor)->effectSource = 0;
                        if (releaseMessageTarget != 0) {
                            Gsky_PostScaledScreenMessage(gameplayMessageContext(messageContext), releaseMessageTarget,
                                gameplayReleaseMessage(localization->language), 1.0f);
                        }
                    }
                    childActor = ((struct Player *)childActor)->next;
                } while (childActor != 0);
            }
        }
        ((struct Player *)player)->fxStage = -1;
        ((struct Player *)player)->fxTime = 0;
        ((struct Player *)player)->fxSpeed = 0;
        ((struct Player *)player)->opacity = 0;
        ((struct Player *)player)->reactionFlags = (s32) (((struct Player *)player)->reactionFlags & 0xFFFF0000);
        if (damageFlags & 0x4000) {
            if ((u32) (((struct Player *)player)->state - 17) < 2U) {
                ((struct Player *)player)->overkill = 1;
            }
        }
        if (((struct Player *)player)->overkill == 0) {
            deathSound = 700;
            if (state != 31) {
                deathSound = Playerai_SelectCharacterSound(player, 5015);
            }
            SoundElement_PlaySoundAtPosition(deathSound, player->pos, (intptr_t)&player->pos, -1);
        } else {
            SoundElement_PlaySoundAtPosition(2555, player->pos, (intptr_t)&player->pos, -1);
        }
        SoundElement_PlayFlatSound(530);
        if ((((struct Player *)player)->overkill != 0) || (deathEffectActorKind = ((struct Player *)player)->objectId, (deathEffectActorKind == g_playerDeathEffectModelIds[0])) || (deathEffectActorKind == g_playerDeathEffectModelIds[1])) {
            spawnVector.x = player->pos.x;
            spawnVector.y = player->pos.y + g_playerDeathHeightOffsets.projectile;
            deathEffectFlags = 1;
            spawnVector.z = player->pos.z;
            signedMotionRandomX = XPlus_NextRandomInteger();
            motionRandomX = signedMotionRandomX;
            if (motionRandomX < 0) {
                signedMotionRandomX = motionRandomX + 1023;
            }
            motionVector.x = (f32) (motionRandomX - ((signedMotionRandomX >> 10) << 10)) - g_playerDeathMotionCenter;
            signedMotionRandomY = XPlus_NextRandomInteger();
            motionRandomY = signedMotionRandomY;
            if (motionRandomY < 0) {
                signedMotionRandomY = motionRandomY + 1023;
            }
            motionVector.y = (f32) (motionRandomY - ((signedMotionRandomY >> 10) << 10)) - g_playerDeathMotionCenter;
            signedMotionRandomZ = XPlus_NextRandomInteger();
            motionRandomZ = signedMotionRandomZ;
            if (motionRandomZ < 0) {
                signedMotionRandomZ = motionRandomZ + 1023;
            }
            motionVector.z = (f32) (motionRandomZ - ((signedMotionRandomZ >> 10) << 10)) - g_playerDeathMotionCenter;
            motionOutput = Gobjinst_BuildActorAimQuaternion((char *)player);
            deathEffectTarget = (struct LevelActor *)((struct Player *)player)->actorParts[0].lockOn;
            if (Gobjinst_GetModelRenderMode(player) == 5) {
                deathEffectFlags = 3;
            }
            Particle_SpawnEffectGroup(&g_actorParticleEffectSystem, player, player, 0, deathEffectTarget, 100, motionVector,
                motionOutput, spawnVector, 0, -1, deathEffectFlags);
        }
        if (state != -1) {
            Player_SetPlayerState(player, attacker, state);
            return;
        }
        if (((struct Player *)player)->state != 17) {
            if (((struct Player *)player)->pose == 10 && (damageFlags & 0x4000)) {
                Player_SetPlayerState(player, attacker, 42);
                return;
            }
            if (damageFlags & 0x4000) {
                Player_SetPlayerState(player, attacker, 41);
                return;
            }
        }
        movingAtDeath = 1;
        if (!(((struct Player *)player)->crouchDepth > g_playerDeathMovingSpeed)) {
            movingAtDeath = 0;
        }
        if (movingAtDeath != 0) {
            Player_SetPlayerState(player, attacker, 28);
            return;
        }
        previousAction = ((struct Player *)player)->pose;
        if ((previousAction ^ 0xF) == 0) {
            Player_SetPlayerState(player, attacker, 33);
            return;
        }
        if (previousAction == 9) {
            Player_SetPlayerState(player, attacker, 31);
            return;
        }
        if (previousAction == 10) {
            Player_SetPlayerState(player, attacker, 31);
            return;
        }
        if (previousAction == 11) {
            Player_SetPlayerState(player, attacker, 31);
            return;
        }
        if (previousAction == 12) {
            Player_SetPlayerState(player, attacker, 31);
            return;
        }
        if (damageFlags & 0x1000) {
            Player_SetPlayerState(player, attacker, 31);
            return;
        }
        if (damageFlags & 0x200) {
            Player_SetPlayerState(player, attacker, 25);
            return;
        }
        if ((((struct Player *)player)->state != 17) && (((struct Player *)player)->specialState == 1)) {
            Player_SetPlayerState(player, attacker, 30);
            return;
        }
        if (((struct Player *)player)->specialState == 2) {
            Player_SetPlayerState(player, attacker, 29);
            return;
        }
        Player_SetPlayerState(player, attacker, 22);
        return;
    }
}


/* Applies damage to a player: ignored while the game is paused, the player is protected or the damage
 * source is not allowed; scales the amount by one fifth with armour; when the health stays above
 * zero and drops through half of the maximum it respawns the weapon (Player_PlacePlayerAtSpawnPoint); lowers the health
 * (with a flash sound at random), starts the knock-back and the hit effect scaled by the damage, and on death
 * reports the kill through Playerai_HandlePlayerDeath. */
/**
 * Applies damage to a player, honouring protections and shields, and starts death when health reaches zero.
 * @behavior Does nothing during a cinema sequence, round end or frozen world, in pose 0 or 1, or (unless kind is 32)
 * while settings flag 1 or damageCooldown is set. A mount cuts damage to a fifth. The character 11 Bastille shield
 * absorbs it and on breaking sets its timer and state 45. Writes health and overkill, may move a flag-0x100 player
 * to a spawn point on crossing half, quarter or eighth health, plays a hurt sound at random, and on death calls
 * Playerai_HandlePlayerDeath. A survivor gets a low health message, rumble and a damage screen effect.
 * @param player Player that takes the damage.
 * @param attacker Attacker forwarded to the death handler.
 * @param amount Damage in 24.8 fixed point health.
 * @param damageFlags Damage flags, forwarded to the death handler.
 * @param kind Death state forwarded to the death handler (-1 lets it choose); 32 bypasses the flag and cooldown.
 * @note In VERSION_DE and VERSION_EU_X the shield applies only to computer players with profile enabled set.
 * @note The counter passed to Playerai_AddCappedEventCounter is amount times 15 capped at 100; amount is 24.8 fixed
 * point, so nearly any hit saturates it.
 */
void Player_ApplyPlayerDamage(void *player, void *attacker, s32 amount, s32 damageFlags, s32 kind) {
    s32 oldHealth = ((struct Player *)player)->health;
    s32 health;
    s32 threshold;
    s32 step;
    s32 found;
    s32 dead;
    s32 wasDead;
    s32 intensity;
    s32 delay;
    s32 roll;
    s32 shifted;
    CGameStatus *state;
    s32 remaining;
    if (Cinema_IsSequenceActive() != 0 || Playerai_IsRoundEndState(player) != 0 || g_world.frozen != 0) {
        return;
    }
    if ((g_gameSettings.flags & 1) && kind != 32) {
        return;
    }
    if ((u16)((struct Player *)player)->pose < 2) {
        return;
    }
    if (((Player *)player)->mount != 0) {
        amount = amount / 5;
    }
    if (0.0f < ((Player *)player)->damageCooldown && kind != 32) {
        return;
    }
    wasDead = ((struct Player *)player)->health == 0;
    if (((Player *)player)->flags & 0x100) {
        health = ((struct Player *)player)->health - amount;
        if (health < 0) {
            health = 0;
        }
        step = Player_GetMaxHealth(player);
        found = 0;
        for (threshold = 2; threshold < 5; threshold++) {
            step = step - step / 2;
            if (step < ((struct Player *)player)->health && health < step && health > 0) {
                found = 1;
                break;
            }
        }
        if (found != 0) {
            Player_PlacePlayerAtSpawnPoint(player, ((struct Player *)player)->model, 0, 1);
        }
    }
#if defined(VERSION_DE) || defined(VERSION_EU_X)
    if (((Player *)player)->computer != 0 && (state = &g_playerViewRenderContext.game.counters)->enabled != 0 &&
#else
    state = &g_playerViewRenderContext.game.counters;
    if (state->enabled != 0 &&
#endif
#if defined(VERSION_DE) || defined(VERSION_EU_X)
        ((struct Player *)player)->profile->bossKind != 0 &&
#endif
        ((struct Player *)player)->profile->character == 11 && state->m_nBastilleShield > 0) {
        state->m_nBastilleShield -= amount >> 8;
        if (state->m_nBastilleShield <= 0) {
            state->m_nBastilleShield = 0;
            switch (((struct Player *)player)->profile->difficulty) {
            case 0:
                state->m_nBastilleTimer = 75;
                break;
            case 1:
                state->m_nBastilleTimer = 60;
                break;
            case 2:
                state->m_nBastilleTimer = 60;
                break;
            }
            Player_SetPlayerState(player, player, 45);
        }
        amount = 0;
    }
    if (((struct Player *)player)->health != 0) {
        ((Player *)player)->overkill = ((struct Player *)player)->health - amount < -7679;
    }
    remaining = ((struct Player *)player)->health - amount;
    if (remaining < 0) {
        remaining = 0;
    }
    ((struct Player *)player)->health = remaining;
    roll = Graphu64_NextRandom();
    if ((roll % 2) == 1) {
        if (((Player *)player)->health > 0) {
            s32 id = Playerai_SelectCharacterSound((struct Player *)player, 5005);
            if (SoundElement_HasActiveOrPendingSound(id) == 0) {
                SoundElement_PlaySoundAtPosition((s16)id, ((struct Player *)player)->pos,
                    (s32)&((struct Player *)player)->pos, -1);
            }
        }
    }
    ((Player *)player)->actorParts[0].active = ((struct Player *)player)->health;
    ((Player *)player)->actorParts[1].active = ((struct Player *)player)->health;
    dead = ((struct Player *)player)->health == 0;
    if (dead != 0) {
        if (wasDead == 0) {
            Playerai_HandlePlayerDeath((struct Player *)player, attacker, damageFlags, kind);
        }
        intensity = 0xFF;
        delay = 12;
    } else {
        shifted = amount >> 8;
        intensity = shifted * 255 / 20;
        intensity = ((intensity > 0xFF ? 0xFF : intensity) < 128) ? 128 : (intensity > 0xFF ? 0xFF : intensity);
        delay = 30;
        if (((struct Player *)player)->camera != 0) {
            if (oldHealth > 3840 && ((struct Player *)player)->health <= 3840 && g_frontendScreenStatus.settings.local == 0) {
#if defined(VERSION_EU) || defined(VERSION_EU_X)
                Camera_PostScreenMessage(&g_frontendScreenStatus, ((struct Player *)player)->camera,
                    ((u8 **)&g_playerHealthDropMessage)[g_frontendScreenStatus.settings.language]);
#else
                Camera_PostScreenMessage(&g_frontendScreenStatus, ((struct Player *)player)->camera, (u8 *)g_playerHealthDropMessage);
#endif
            }
        }
        if ((amount >> 8) != 0) {
            f32 strength;
            strength = ((f32)(amount >> 8) * g_playerDamageRumbleScale > g_playerDamageRumbleMaximum) ? g_playerDamageRumbleMaximum : (f32)(amount >> 8)
                * g_playerDamageRumbleScale;
            {
                Triple position;
                position.x = 0;
                position.y = 0;
                position.z = 0;
                CScene_StartEventClips(&g_world,
                    (s32)&(((Player *)player)->controllerProfile)->effectPool,
                    17, position, g_playerHeightScalePair_us, strength);
            }
        }
    }
    if (dead == 0 && ((struct Player *)player)->pose != 18 && ((struct Player *)player)->camera != 0) {
        s32 hit;
        if (((Player *)player)->pickupEffectToggle == 0) {
            Gsky_SetDamageEffect(((struct Player *)player)->camera, intensity & 0xFF, delay);
        }
        hit = amount * 15;
        if (hit > 100) {
            hit = 100;
        }
        Playerai_AddCappedEventCounter(player, (u16)hit);
    }
    return;
}



/**
 * Applies the special effect of a projectile type to a living, unprotected player.
 * @behavior Ignored when health is 0, in a round end state, during damageCooldown, behind the character 11 Bastille
 * shield or with reactionFlags 0x8000. By particle type: 1019/1229, 1021/1231 and 1022/1232 drain 0.1, 0.125 and
 * 0.3 reserve; 1074/1251 start an inflator damage timer; 1032/1248 add 0.25 reaction reserve; 1049/1235 start the
 * source effect; 297 clears stun and pending, records the reaction owner and enters state 38.
 * @param playerObject Player that is hit.
 * @param linkedActor Not used.
 * @param statusArg Not used.
 * @param projectileEvent Projectile particle; its type selects the effect and its owner is credited.
 * @note In VERSION_DE and VERSION_EU_X the shield blocks the effect only when the profile enabled byte is set.
 */
void Playerai_ApplyProjectileStatus(void *playerObject, void *linkedActor, s32 statusArg, void *projectileEvent) {
    Player *actor = playerObject;
    Shared_Particle *event = projectileEvent;
    CGameStatus *audio;
    u16 type;

    if (actor->health == 0) {
        return;
    }
    if (Playerai_IsRoundEndState(actor) != 0) {
        return;
    }
    if (actor->damageCooldown > 0.0f) {
        return;
    }
    audio = &g_gameSettings.counters;
    if (audio->enabled != 0 &&
#if defined(VERSION_DE) || defined(VERSION_EU_X)
        actor->profile->bossKind != 0 &&
#endif
        actor->profile->character == 11 &&
        audio->m_nBastilleShield > 0) {
        return;
    }
    if (actor->reactionFlags & 0x8000) {
        return;
    }

    type = event->inst.type;
    switch (type) {
    case 1019:
    case 1229:
        Player_DrainReserveAndDamage(actor, 0.1f, event->owner);
        return;
    case 1021:
    case 1231:
        Player_DrainReserveAndDamage(actor, 0.125f, event->owner);
        return;
    case 1022:
    case 1232:
        Player_DrainReserveAndDamage(actor, 0.3f, event->owner);
        return;
    case 1074:
    case 1251:
        Playerai_StartDamageTimer(actor, 80.0f, 2.0f, event->owner, 1);
        return;
    case 1032:
    case 1248:
        Playerai_AddReactionReserve(actor, 0.25f, event->owner);
        return;
    case 1049:
    case 1235:
        Player_StartSourceEffect(actor, event->owner);
        return;
    case 297:
        actor->cooldown = 0;
        actor->pending = 0;
        if (!(actor->reactionFlags & 0x8000)) {
            if (actor->reactionOwner == 0) {
                actor->reactionOwner = event->owner;
            }
            Player_SetPlayerState(actor, actor, 38);
        }
        return;
    }
}

/* Draws a player's marker when it is enabled: loads the player's matrix for the current view
   g_lightingBufferIndex from its table, sets the render and geometry modes, fills the eight vertices of
   a red prism in g_playerDeathEffectVertices (alpha 150 on the upper and 100 on the lower corners), emits them with the
   eight triangles joining them, and passes the same colour and alphas to Fx_DrawRedParticleQuad with the
   matrix from the table when 0x147C is set. */




/**
 * Draws the red translucent beam of a player's sight, and its dot when the aim ray has a target.
 * @behavior When overlayState is nonzero, loads lasers[g_lightingBufferIndex], rewrites the eight vertices of
 * g_playerDeathEffectVertices (alpha 150 and 100) and appends eight triangles to the display list. When aimTarget is
 * set it also draws Fx_DrawRedParticleQuad with dots[g_lightingBufferIndex].
 * @param player Player holding the matrices built by Player_BuildAimMarkerMatrices.
 * @param camera Not used.
 */
void Player_DrawRedMarkerPrism(Player *player, void *camera) {
    s32 red;
    s32 low;
    s32 high;

    if (player->overlayState != 0) {
        gSPMatrix(g_displayListCursor++, &player->lasers[g_lightingBufferIndex], G_MTX_LOAD);
        gDPPipeSync(g_displayListCursor++);
        Geometry_InvalidateMaterialKeys();
        Geometry_SetModePreset(14);
        Geometry_SetCombineMode(28);
        red = 200;
        low = 100;
        high = 150;
        gSPGeometryMode(g_displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN | 0x80, 0);
        gSPGeometryMode(g_displayListCursor++, 0, G_SHADE | G_SHADING_SMOOTH);
        g_playerDeathEffectVertices[0].x = 0;
        g_playerDeathEffectVertices[0].y = 1;
        g_playerDeathEffectVertices[0].z = 0;
        g_playerDeathEffectVertices[0].flag = 0;
        g_playerDeathEffectVertices[0].s = 0;
        g_playerDeathEffectVertices[0].t = 0;
        g_playerDeathEffectVertices[0].r = red;
        g_playerDeathEffectVertices[0].g = 0;
        g_playerDeathEffectVertices[0].b = 0;
        g_playerDeathEffectVertices[0].a = high;
        g_playerDeathEffectVertices[1].x = 1;
        g_playerDeathEffectVertices[1].y = 0;
        g_playerDeathEffectVertices[1].z = 0;
        g_playerDeathEffectVertices[1].flag = 0;
        g_playerDeathEffectVertices[1].s = 0;
        g_playerDeathEffectVertices[1].t = 0;
        g_playerDeathEffectVertices[1].r = red;
        g_playerDeathEffectVertices[1].g = 0;
        g_playerDeathEffectVertices[1].b = 0;
        g_playerDeathEffectVertices[1].a = high;
        g_playerDeathEffectVertices[2].x = 0;
        g_playerDeathEffectVertices[2].y = -1;
        g_playerDeathEffectVertices[2].z = 0;
        g_playerDeathEffectVertices[2].flag = 0;
        g_playerDeathEffectVertices[2].s = 0;
        g_playerDeathEffectVertices[2].t = 0;
        g_playerDeathEffectVertices[2].r = red;
        g_playerDeathEffectVertices[2].g = 0;
        g_playerDeathEffectVertices[2].b = 0;
        g_playerDeathEffectVertices[2].a = low;
        g_playerDeathEffectVertices[3].x = -1;
        g_playerDeathEffectVertices[3].y = -1;
        g_playerDeathEffectVertices[3].z = 0;
        g_playerDeathEffectVertices[3].flag = 0;
        g_playerDeathEffectVertices[3].s = 0;
        g_playerDeathEffectVertices[3].t = 0;
        g_playerDeathEffectVertices[3].r = red;
        g_playerDeathEffectVertices[3].g = 0;
        g_playerDeathEffectVertices[3].b = 0;
        g_playerDeathEffectVertices[3].a = low;
        g_playerDeathEffectVertices[4].x = 0;
        g_playerDeathEffectVertices[4].y = 1;
        g_playerDeathEffectVertices[4].z = -1;
        g_playerDeathEffectVertices[4].flag = 0;
        g_playerDeathEffectVertices[4].s = 0;
        g_playerDeathEffectVertices[4].t = 0;
        g_playerDeathEffectVertices[4].r = red;
        g_playerDeathEffectVertices[4].g = 0;
        g_playerDeathEffectVertices[4].b = 0;
        g_playerDeathEffectVertices[4].a = high;
        g_playerDeathEffectVertices[5].x = 1;
        g_playerDeathEffectVertices[5].y = 0;
        g_playerDeathEffectVertices[5].z = -1;
        g_playerDeathEffectVertices[5].flag = 0;
        g_playerDeathEffectVertices[5].s = 0;
        g_playerDeathEffectVertices[5].t = 0;
        g_playerDeathEffectVertices[5].r = red;
        g_playerDeathEffectVertices[5].g = 0;
        g_playerDeathEffectVertices[5].b = 0;
        g_playerDeathEffectVertices[5].a = high;
        g_playerDeathEffectVertices[6].x = 0;
        g_playerDeathEffectVertices[6].y = -1;
        g_playerDeathEffectVertices[6].z = -1;
        g_playerDeathEffectVertices[6].flag = 0;
        g_playerDeathEffectVertices[6].s = 0;
        g_playerDeathEffectVertices[6].t = 0;
        g_playerDeathEffectVertices[6].r = red;
        g_playerDeathEffectVertices[6].g = 0;
        g_playerDeathEffectVertices[6].b = 0;
        g_playerDeathEffectVertices[6].a = low;
        g_playerDeathEffectVertices[7].x = -1;
        g_playerDeathEffectVertices[7].y = -1;
        g_playerDeathEffectVertices[7].z = -1;
        g_playerDeathEffectVertices[7].flag = 0;
        g_playerDeathEffectVertices[7].s = 0;
        g_playerDeathEffectVertices[7].t = 0;
        g_playerDeathEffectVertices[7].r = red;
        g_playerDeathEffectVertices[7].g = 0;
        g_playerDeathEffectVertices[7].b = 0;
        g_playerDeathEffectVertices[7].a = low;
        gSPVertex(g_displayListCursor++, (u32) g_playerDeathEffectVertices, 8, 0);
        gSP1Triangle(g_displayListCursor++, 0, 1, 4, 0);
        gSP1Triangle(g_displayListCursor++, 1, 4, 5, 0);
        gSP1Triangle(g_displayListCursor++, 1, 2, 5, 0);
        gSP1Triangle(g_displayListCursor++, 2, 5, 6, 0);
        gSP1Triangle(g_displayListCursor++, 2, 3, 6, 0);
        gSP1Triangle(g_displayListCursor++, 3, 6, 7, 0);
        gSP1Triangle(g_displayListCursor++, 3, 0, 7, 0);
        gSP1Triangle(g_displayListCursor++, 0, 7, 4, 0);
        if (player->aimTarget != 0) {
            Fx_DrawRedParticleQuad((u32)&player->dots[g_lightingBufferIndex]);
        }
    }
}

/**
 * Lights, selects the model for and draws a player's body, plus its sight beam while alternate fire is held.
 * @behavior Samples world lighting above the player into lighting[g_lightingBufferIndex]. Uses model 102, or when
 * g_gameSettings.local is set the frag tag model for a marker carrier with g_resultExitPending set, else the
 * character model and profile variant. Sets two-cycle mode, fog and clip ratio, draws the actor and calls
 * Player_DrawRedMarkerPrism when the overlay word is nonzero.
 * @param player Player to draw.
 * @param camera View passed to the actor and marker drawing.
 */
void Player_DrawPlayerModel(void *player, void *camera) {
    CVector3 pos;
    s32 value;
    Gfx *cmd;

    pos = ((LevelActor *)player)->position0;
    pos.y += ((LevelActor *)player)->eyeHeight;
    pos.y += Gobjinst_GetActorHeight(player) * ((ScalarPair *)&g_playerHeightScalePair_us)->second;
    Scene_SampleWorldLighting(&g_world, &pos,
                  &((LevelActor *)player)->lighting[g_lightingBufferIndex]);

    value = 102;
    if (g_gameSettings.local != 0) {
        if ((g_resultExitPending != 0) &&
            (((Player *)player)->profile->bonus != 0)) {
            value = g_fragTagModelId;
        } else {
            value = g_characterModelIds[((MovementDescriptor *)((LevelActor *)player)->definition)->body.header.character];
            ((LevelActor *)player)->renderPass =
                ((Player *)player)->profile->variant;
        }
    }
    ((void (*)(void *, void *, s32, s32))Scene_ChangeInstanceModel)(&g_world, player, value,
                  ((Player *)player)->animation);

    cmd = g_displayListCursor++;
    gDPPipeSync(cmd);
    cmd = g_displayListCursor++;
    gDPSetCycleType(cmd, G_CYC_2CYCLE);
    cmd = g_displayListCursor++;
    gSPGeometryMode(cmd, 0, G_FOG);
    cmd = g_displayListCursor++;
    gMoveWd(cmd, G_MW_CLIP, 4, 2);
    cmd = g_displayListCursor++;
    gMoveWd(cmd, G_MW_CLIP, 12, 2);
    cmd = g_displayListCursor++;
    gMoveWd(cmd, G_MW_CLIP, 20, 0xFFFE);
    cmd = g_displayListCursor++;
    gMoveWd(cmd, G_MW_CLIP, 28, 0xFFFE);

    Gobjinst_DrawVisibleCachedActor(player, camera);
    if (((Player *)player)->overlay != 0) {
        Player_DrawRedMarkerPrism(player, camera);
    }
}

/**
 * Draws the first person weapon model of a player over a freshly cleared depth rectangle.
 * @behavior Does nothing when selectedAction is -1 or respawnHealth is 0. Otherwise sets texture filtering, clears
 * depth in the rectangle given by the weapon's scopeBounds scaled into the camera view, changes fog and clip
 * settings, and draws actorParts[1].
 * @param player Player whose weapon is drawn.
 * @param camera Camera supplying view size, origin and monochrome flag.
 */
void Player_DrawHeldWeapon(void *player, GameplayCamera *camera) {
    WeaponInfo *entry;
    f32 *rect;
    f32 x;
    f32 y;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    if ((((Player *)player)->selectedAction != -1) &&
        (((Player *)player)->respawnHealth != 0)) {
        gDPSetTextureFilter(g_displayListCursor++, G_TF_BILERP);
        gDPSetTexturePersp(g_displayListCursor++, G_TP_PERSP);
        Geometry_InvalidateMaterialKeys();

        entry = g_weaponInfoByType[((Player *)player)->selectedAction];
        rect = &camera->viewWidth;
        x = rect[0];
        y = rect[1];
        left = entry->scopeBounds[0] * x + rect[2];
        right = entry->scopeBounds[2] * x + rect[2];
        top = entry->scopeBounds[1] * y + rect[3];
        bottom = entry->scopeBounds[3] * y + rect[3];
        SetN64_ClearDepthRect(&g_gameSession, (s32)left, (s32)right, (s32)top,
                      (s32)bottom, camera->monochrome);

        gSPGeometryMode(g_displayListCursor++, 0, G_FOG);
        gMoveWd(g_displayListCursor++, G_MW_CLIP, 4, 1);
        gMoveWd(g_displayListCursor++, G_MW_CLIP, 12, 1);
        gMoveWd(g_displayListCursor++, G_MW_CLIP, 20, 0xFFFF);
        gMoveWd(g_displayListCursor++, G_MW_CLIP, 28, 0xFFFF);
        Geometry_BeginModelBatch();
        Gobjinst_DrawVisibleCachedActor(&((Player *)player)->actorParts[1], camera);
        Geometry_FlushModelBatch();
    }
}

/**
 * Tells whether a target's screen view currently has a menu open.
 * @behavior Reads target->player.view and the open menu count of its message list.
 * @param target Target to test; it must be a player, since the player view pointer is read.
 * @return 1 when the view exists and has an open menu, otherwise 0.
 */
static inline s32 Weapons_TargetHasOpenMenu(NavActor *target) {
    GameplayCamera *view = target->player.view;
    if (view == NULL) {
        return 0;
    }
    return view->messageList.flag != 0;
}
/**
 * Decides whether the attacker's selected weapon may lock onto a target.
 * @behavior Weapon 18 accepts player targets (flags 0x300000) with definition flag 0x20, and kind 1 actors with
 * definition flags 0x2400, excluding some animation markers, with a clear eye line. Otherwise kind 4 needs an
 * active target in clear line, kind 11 needs an active, target without an open menu outside markers 18 and 38, and every
 * other kind is refused.
 * @param attacker Player whose selectedAction and motion state are used.
 * @param target Candidate target; its definition must be valid.
 * @return 1 when the target can be locked, otherwise 0.
 * @note The kind 11 path performs no line of sight test.
 */
s32 Playerai_CanLockTarget(Player *attacker, NavActor *target) {
    s16 weapon;
    s8 mode;
    s32 canLock;

    weapon = attacker->selectedAction;
    if (weapon == 18) {
        if (target->actor.flags & 0x300000) {
            if (!(target->actor.definition->flags & 0x20)) {
                return 0;
            }
            mode = target->actor.animationMarker;
            if (mode == 38 || mode == weapon || target->actor.active == 0) {
                return 0;
            }
            if (!Weapons_TargetHasOpenMenu(target)) {
                return Cbarrel_TestTargetEyeObstruction(attacker, &attacker->actorParts[0].behaviorFlags, target) == 0;
            }
            return 0;
        }
        if (target->actor.definition->kind == 1) {
            if (!(target->actor.definition->flags & 0x2400)) {
                return 0;
            }
            mode = target->actor.animationMarker;
            if (mode == 33 || mode == 52 || mode == 60 || mode == 61) {
                return 0;
            }
            if (target->actor.active != 0) {
                return Cbarrel_TestTargetEyeObstruction(attacker, &attacker->actorParts[0].behaviorFlags, target) == 0;
            }
            return 0;
        }
    }
    switch (target->actor.definition->kind) {
    case 4:
        if (target->actor.active != 0) {
            return Cbarrel_TestTargetEyeObstruction(attacker, &attacker->actorParts[0].behaviorFlags, target) == 0;
        }
        return 0;
    case 0:
    case 7:
        return 0;
    case 11:
        canLock = 0;
        mode = target->actor.animationMarker;
        if (mode != 38 && mode != 18 && target->actor.active != 0 && !Weapons_TargetHasOpenMenu(target)) {
            canLock = 1;
        }
        return canLock;
    }
    return 0;
}

union NavActor;


/**
 * Finds the lockable target closest to the aim direction inside the weapon's cone and bends the aim toward it.
 * @behavior Scans the player list (only when frontend settings.local is set) and g_playerAimCandidateActors, keeping
 * the best dot product above the cosine of the scaled weapon angle. Writes the chosen target and its aim point,
 * stores a sine in g_turretAimSine and returns the facing quaternion rotated part of the way to the target.
 * @param player Aiming player.
 * @param target Receives the chosen target, or NULL.
 * @param targetPosition Receives the target's aim point, or zero.
 * @return The bent aim rotation; the default (0, 0, 0, g_playerAimDefaultRotationW) without a target.
 * @bug Only the world candidate loop records the direction used for the rotation axis. When the best target comes
 * from the player list loop, the axis is built from a zero vector, so no turn toward that player is produced.
 */
CQuatern Playerai_ComputeAimRotation(Player *player, Player **target,
                            CVector3 *targetPosition)
{
    CVector3 candidate, direction, origin;
    CVector3 bestPosition;
    CVector3 forward, unit;
    CVector3 bestDirection;
    CVector3 axis;
    CQuatern correction, facing, result;
    Player *other, *best;
    u8 *enable;
    f32 angle, dot, threshold, half, amount, scale;
    s32 count, i, firstSpecial, secondSpecial;

    bestPosition.x = 0.0f;
    bestPosition.y = 0.0f;
    bestPosition.z = 0.0f;
    bestDirection.x = 0.0f;
    bestDirection.y = 0.0f;
    bestDirection.z = 0.0f;
    result.x = result.y = result.z = bestPosition.x;
    result.w = g_playerAimDefaultRotationW;
    best = 0;
    if (player->selectedAction != -1) angle = ((DraftAimWeapon *)g_weaponInfoByType[player->selectedAction])->angle;
    else angle = bestPosition.x;
    threshold = Math_Cosf(angle * g_playerAimConeAngleScale);
    if (angle != 0.0f) {
        unit.x = 0.0f;
        unit.y = 0.0f;
        unit.z = g_playerAimForwardDistance;
        Gobjinst_TransformVectorByActorAim(&forward, player, unit);
        origin = player->pos;
        origin.y += Playerai_GetObjectOwnerHeight(player);
        enable = &g_frontendScreenStatus.settings.local;
        if (*enable) {
            other = ((Shared_GlobalRuntimeState *)(enable
                - ((char *)&((Shared_GlobalRuntimeState *)0)->messageContext - (char *)0)
                - ((char *)&((MenuMatchGlobals *)0)->settings.local - (char *)0)))->actorList;
            if (other) {
                firstSpecial = 18;
                scale = g_playerAimPrimaryTurnScale;
                do {
                if (Playerai_CanLockTarget((void *)player, (void *)other) && other != player) {
                    if (player->selectedAction == firstSpecial) candidate = other->actorParts[0].attachmentPosition;
                    else {
                        candidate = other->pos;
                        candidate.y += other->actorParts[0].eyeHeight;
                        candidate.y += Gobjinst_GetActorHeight(other) * scale;
                    }
                    Graphu64_SubtractVectors(&direction, &candidate, &origin);
                    Graphu64_NormalizeVec3(&direction.x);
                    dot = forward.x * direction.x + forward.y * direction.y +
                          forward.z * direction.z;
                    if (threshold < dot) {
                        threshold = dot;
                        bestPosition = candidate;
                        best = other;
                    }
                }
                            } while ((other = other->next) != 0);
            }
        }
        count = g_world.registeredCount;
        i = 0;
        if (i < count) {
            secondSpecial = 18;
            scale = g_playerAimSecondaryTurnScale;
            do {
            other = (void *)g_playerAimCandidateActors[i];
            if (Playerai_CanLockTarget((void *)player, (void *)other)) {
                if (player->selectedAction == secondSpecial) candidate = other->actorParts[0].attachmentPosition;
                else {
                    candidate = other->pos;
                    candidate.y += other->actorParts[0].eyeHeight;
                    candidate.y += Gobjinst_GetActorHeight(other) * scale;
                }
                Graphu64_SubtractVectors(&direction, &candidate, &origin);
                Graphu64_NormalizeVec3(&direction.x);
                dot = forward.x * direction.x + forward.y * direction.y +
                      forward.z * direction.z;
                if (threshold < dot) {
                    threshold = dot;
                    best = other;
                    bestPosition = candidate;
                    bestDirection = direction;
                }
            }
                        i++;
            } while (i < count);
        }
    }
    *target = best;
    *targetPosition = bestPosition;
    if (best) {
        Graphu64_CrossVectors(&axis, &forward, &bestDirection);
        Graphu64_NormalizeVec3(&axis.x);
        scale = g_playerAimFallbackTurnScale;
        threshold = Graphu64_ArcCos(threshold);
        amount = Gu_Sqrtf(g_playerAimTurnRootBase - threshold / (angle * scale));
        amount = Gu_Sqrtf(amount);
        threshold *= amount;
        threshold *= scale;
        amount = Gu_Sinf(threshold);
        correction.x = axis.x * amount;
        correction.y = axis.y * amount;
        correction.z = axis.z * amount;
        g_turretAimSine = amount;
        correction.w = Math_Cosf(threshold);
        facing = Gobjinst_BuildActorAimQuaternion((char *)player);
        MultiplyQuaternions(&result, &facing, &correction);
    }
    return result;
}

/**
 * Gives the magnitude of a float.
 * @behavior Returns the value negated when it is below zero, otherwise unchanged.
 * @param value Input value.
 * @return The absolute value.
 */
static inline f32 aimAbs(f32 value) { return value < 0.0f ? -value : value; }





/**
 * Builds the matrices that draw a player's sight: the eye line, the weapon beam and the surface dot.
 * @behavior Writes beams[], lasers[] and, when a normal is given, dots[] at g_lightingBufferIndex, and sets
 * overlayState to 1. The eye comes from the view position or Player_GetPlayerViewTranslation. The weapon beam runs
 * from actorParts[0].secondaryAttachmentPosition toward aimPoint2, with its height lowered by the eye offset when a
 * view exists.
 * @param player Player whose marker matrices are written.
 * @param target World point where the eye line ends and the dot is placed.
 * @param normal Surface normal that orients the dot, or NULL to leave the dot matrix unchanged.
 */
void Player_BuildAimMarkerMatrices(Player *player, CVector3 *target, CVector3 *normal) {
    CVector3 to;
    CVector3 eye;
    CVector3 lift;
    CVector3 direction;
    CVector3 aim;
    CVector3 origin;
    Matrix matrix;
    CQuatern turn;
    f32 scale;
    f32 height;
    f32 aimHeight;

    if (player->view5DC != 0) {
        origin = player->view5DC->position;
    } else {
        Player_GetPlayerViewTranslation(player, &origin);
    }
    eye = origin;
    to = *target;
    Graphu64_SubtractVectors(&direction, &to, &eye);
    Graphu64_NormalizeVec3(&direction);
    Graphu64_IdentityMatrix(&matrix);
    if (0.99999899f <= direction.y) {
        Graphu64_MatrixFromEulerXYZ(&matrix, -1.57079649f, player->heading, 0.0f);
    } else if (direction.y <= -0.99999899f) {
        Graphu64_MatrixFromEulerXYZ(&matrix, 1.57079649f, player->heading, 0.0f);
    } else {
        BuildDirectionMatrix(&matrix, &direction);
    }
    TranslateMatrix(&matrix, eye.x, eye.y, eye.z);
    TranslateMatrixLocal(&matrix, 0.0f, 0.0f, g_playerAimMarkerDepth);
    ScaleMatrixLocal(&matrix, 0.05f, 1.0f, g_playerAimMarkerDepth - Graphu64_GetPointDistance(&eye, &to));
    Graphu64_ConvertMatrixToFixed(&matrix, &player->beams[g_lightingBufferIndex]);

    aim = player->aimPoint2;
    if (player->view5DC != 0) {
        height = player->view5DC->position.y - player->actorParts[0].secondaryAttachmentPosition.y;
        aimHeight = aim.y;
        height = height < 0.0f ? aimHeight + height : aimHeight - height;
        aim.y = height;
    }
    Graphu64_SubtractVectors(&direction, &aim, &player->actorParts[0].secondaryAttachmentPosition);
    Graphu64_NormalizeVec3(&direction);
    Graphu64_IdentityMatrix(&matrix);
    BuildDirectionMatrix(&matrix, &direction);
    TranslateMatrix(&matrix, player->actorParts[0].secondaryAttachmentPosition.x, player->actorParts[0].secondaryAttachmentPosition.y, player->actorParts[0].secondaryAttachmentPosition.z);
    scale = 1.0f;
    ScaleMatrixLocal(&matrix, scale, scale, -Graphu64_GetPointDistance(&origin, &player->aimPoint2));
    Graphu64_ConvertMatrixToFixed(&matrix, &player->lasers[g_lightingBufferIndex]);

    if (normal != 0) {
        lift = *normal;
        turn = Graphu64_BuildDirectionQuaternion(&lift);
        MatrixFromQuaternion(&turn, &matrix);
        PitchMatrixLocal(&matrix, 1.57079649f);
        Graphu64_NormalizeVec3(&lift);
        Graphu64_ScaleVector(&lift, &lift, 2.048f);
        Graphu64_AddVec3(&eye, &eye, &lift);
        TranslateMatrix(&matrix, to.x, to.y, to.z);
        ScaleMatrixLocal(&matrix, 1.536f, scale, 1.536f);
        Graphu64_ConvertMatrixToFixed(&matrix, &player->dots[g_lightingBufferIndex]);
    }
    player->overlayState = 1;
}

s32 CCollision_SweepPoint(char *, CVector3, CVector3, s32);


/**
 * Updates a player's aim point, target lock and crosshair positions for the frame.
 * @behavior Casts aim rays from the view, writing aimPoint, aimTarget and aimPoint2 and, when enabled, the sight matrices.
 * Chooses the crosshair icon from the weapon and fire mode. Weapons 1 and 18 lock a target through a lockState
 * machine with a delay; other weapons with auto aim on only bend player->rotation. Springs the smooth and
 * out positions toward the aim and writes aimModelResource and lockedAimModelResource.
 * @param player Aiming player.
 * @hazard Reads g_collisionCurrentActor->vecF0 for the dot normal even when the sweep reported no hit.
 */
void Playerai_UpdateAimAndLockMarker(AimPlayer *player) {
    AimOutput aimResult;
    CVector3 localForward;
    CVector3 smoothOffset;
    CVector3 desired;
    f32 matrix[16];
    CVector3 current;
    CQuatern aimRotation;
    AimWeapon *weapon;
    AimOutput probeLow;
    CQuatern probeHigh;
    CVector3 direction;
    LevelActor *lockedTarget, *probeTarget;
    CVector3 *aimOffsetOutput, *smoothPosition, *outputPosition, *unusedAimOffset, *smoothVelocity, *outputVelocity;
    f32 smoothingFactor, springAcceleration, springDamping, hitDistance, lockElapsed, targetSwitchDelay, initialLockDelay;
    s16 selectedWeapon, unusedWeaponVariant;
    s32 aimIcon;
    s32 unusedWeaponFlags, allowFallbackLock, lockedIcon;
    LevelActor *rayHitActor, *target;
    GameplayCamera *view;
    lockedTarget = NULL;
    view = player->player.camera;
    springAcceleration = g_playerAimSpringAcceleration;
    springDamping = g_playerAimSpringDamping;
    if (view) { switch (view->bobSuppressed) { case 1: Player_BuildPlayerViewTransform(player, matrix); Player_GetPlayerViewTranslation(player, &current.x); break;
        default: CopyMatrix(matrix,
        view->viewOrient); current =
            view->position; break; } } else { Player_BuildPlayerViewTransform(player, matrix); Player_GetPlayerViewTranslation(player, &current.x); }
    localForward.x = 0.0f;
    localForward.y = 0;
    localForward.z = g_playerAimProbeDistance;
    Graphu64_TransformPoint(matrix, &localForward, &desired);
    if (CCollision_SweepPoint((char *)player, current, desired, (intptr_t) &g_particleCollisionProbeResult) != 0) {
        player->player.aimPoint = (*(CVector3 *)&g_collisionCurrentActor->vecE4);
        player->player.aimNormal = (*(CVector3 *)&g_collisionCurrentActor->vecF0);
        player->player.aimTarget = g_collisionCurrentActor->instance0;
    } else {
        player->player.aimPoint = desired;
        player->player.aimTarget = NULL;
    }
    localForward.x = 0.0f;
    localForward.y = 0;
    localForward.z = g_playerAimLockProbeDistance;
    Graphu64_TransformPoint(matrix, &localForward, &desired);
    if (player->player.overlay != 0) {
        if ((CCollision_SweepPoint((char *)player, current, desired, (intptr_t) &g_playerCollisionProbe) != 0)
                && (rayHitActor = g_collisionCurrentActor->instance0, (rayHitActor != NULL))) {
            if (rayHitActor->kind == 1) {
                if (rayHitActor->flags & 0x300000) {
                    Graphu64_SubtractVectors((CVector3 *)&aimRotation, &rayHitActor->position0, &player->player.pos);
                    hitDistance = Gu_Sqrtf((aimRotation.x * aimRotation.x) + (aimRotation.y * aimRotation.y) + (aimRotation.z * aimRotation.z));
                    direction = localForward;
                    Graphu64_NormalizeVec3(&direction);
                    Graphu64_ScaleVector(&probeLow.xyz, &direction, hitDistance);
                    Graphu64_TransformPoint(matrix, &probeLow.xyz, (CVector3 *)&probeHigh);
                    player->player.aimPoint2 = (*(CVector3 *)&probeHigh);
                    Player_BuildAimMarkerMatrices((void *)player, (CVector3 *)&probeHigh, &(*(CVector3 *)&g_collisionCurrentActor->vecF0));
                } else {
                    goto block_14;
                }
            } else {
                goto block_15;
            }
        } else {
block_14:
block_15:
            player->player.aimPoint2 = player->player.aimPoint;
            Player_BuildAimMarkerMatrices((void *)player, &player->player.aimPoint, &(*(CVector3 *)&g_collisionCurrentActor->vecF0));
        }
    } else {
        player->player.aimPoint2 = desired;
    }
    if (player->player.selectedAction == 1 && player->player.actorParts[1].gear == 2) {
        aimIcon = 710;
    } else {
        weapon = g_weaponInfoByType[player->player.selectedAction]; aimIcon = weapon->idleIcon;
    }
    selectedWeapon = player->player.selectedAction;
    lockedIcon = aimIcon + 100;
    allowFallbackLock = 1;
    if ((selectedWeapon == 1) || (selectedWeapon == 18)) {
        targetSwitchDelay = g_playerAimLockDelay;
        initialLockDelay = targetSwitchDelay;
    } else {
        targetSwitchDelay = 0.0f;
        initialLockDelay = 0.0f;
    }
    switch (player->player.selectedAction) {
    case 7:
        if (player->alternateAimMode != 0) {
            aimIcon = 740;
            lockedIcon = -1;
        }
        break;
    case 2:
        if (player->alternateAimMode != 0) {
            aimIcon = 700;
            lockedIcon = -1;
        }
        break;
    case 1:
    case 18:
        aimRotation = Playerai_ComputeAimRotation(player, &lockedTarget, &aimResult.words);
        allowFallbackLock = 0;
        break;
    default:
        lockedIcon = -1;
        break;
    }
    aimRotation = Gobjinst_BuildActorAimQuaternion((char *)player);
    player->rotation = aimRotation;
    probeLow.xyz = player->player.aimPoint;
    probeLow.xyz.x -= g_playerAimProbeRadius;
    (*(CVector3 *)&probeHigh) = player->player.aimPoint;
    (*(CVector3 *)&probeHigh).x += g_playerAimProbeRadius;
    probeLow.xyz = player->player.aimPoint;
    probeLow.xyz.z -= g_playerAimProbeRadius;
    (*(CVector3 *)&probeHigh) = player->player.aimPoint;
    (*(CVector3 *)&probeHigh).z += g_playerAimProbeRadius;
    probeLow.xyz = player->player.aimPoint;
    probeLow.xyz.y -= g_playerAimProbeRadius;
    (*(CVector3 *)&probeHigh) = player->player.aimPoint;
    (*(CVector3 *)&probeHigh).y += g_playerAimProbeRadius;
    if (lockedTarget == NULL) {
        aimResult.xyz = desired;
        if ((player->player.profile->autoAim != 0) && (allowFallbackLock != 0)) {
            probeHigh = Playerai_ComputeAimRotation(player, &probeTarget, &probeLow.words);
            if (probeTarget != NULL) {
                player->rotation = probeHigh;
            }
        }
        if (lockedTarget == NULL) {
            player->lockedTarget = NULL;
        }
    }
    if (aimIcon == -1) {
        player->lockState = 0;
    } else if (player->lockState == 0) {
        player->lockState = 1;
        player->out = desired;
        player->velocity.x = 0;
        player->velocity.y = 0;
        player->velocity.z = 0;
        player->smooth = desired;
        player->smoothVelocity.x = 0;
        player->smoothVelocity.y = 0;
        player->smoothVelocity.z = 0;
    }
    smoothPosition = &player->smooth;
    smoothingFactor = g_playerAimTargetSpringScale;
    Graphu64_SubtractVectors(&smoothOffset, &aimResult.xyz, smoothPosition);
    Graphu64_ScaleVector(&smoothOffset, &smoothOffset, springAcceleration * smoothingFactor);
    smoothVelocity = &player->smoothVelocity;
    Graphu64_AddVec3(smoothVelocity, smoothVelocity, &smoothOffset);
    Graphu64_AddVec3(smoothPosition, smoothPosition, smoothVelocity);
    Graphu64_ScaleVector(smoothVelocity, smoothVelocity, springDamping * smoothingFactor);
    if (lockedTarget != NULL) {
        weapon = g_weaponInfoByType[player->player.selectedAction]; player->lockedAimModelResource = weapon->lockedIcon+100;
    } else {
        player->lockedAimModelResource = lockedIcon;
    }
    switch (player->lockState) {
    case 1:
        if ((lockedTarget == NULL) || (player->lockedTarget != lockedTarget)) {
            player->lockedTarget = lockedTarget;
            player->lockTimer = 0.0f;
        }
        lockElapsed = player->lockTimer + g_frameElapsedTime;
        player->lockTimer = lockElapsed;
        if (initialLockDelay <= lockElapsed) {
            player->lockState = 2;
            player->lockTimer = 0.0f;
        }
        goto reset_position;
    case 2:
            if (player->candidateTarget != lockedTarget) {
                player->candidateTarget = lockedTarget;
                player->lockTimer = 0.0f;
            } else {
                player->lockTimer += g_frameElapsedTime;
            }
            if ((lockedTarget != NULL) && (player->lockedTarget != lockedTarget) && (targetSwitchDelay <= player->lockTimer)) {
                player->lockedTarget = lockedTarget;
                player->lockTimer = 0.0f;
            }
            target = player->lockedTarget;
            lockedTarget = target;
            if (target != NULL) {
                if (Playerai_CanLockTarget((void *)player, (void *)target) == 0) {
                    player->lockState = 1;
                    player->lockTimer = 0.0f;
                }
                if (player->player.selectedAction == 18) {
                    aimResult.xyz = lockedTarget->attachmentPosition;
                } else {
                    aimResult.xyz = lockedTarget->position0;
                    aimResult.xyz.y = aimResult.xyz.y + lockedTarget->eyeHeight;
                    aimResult.xyz.y += Gobjinst_GetActorHeight(lockedTarget) * g_playerAimTargetHeightScale;
                }
                if (player->player.selectedAction == 1 && player->player.actorParts[1].gear == 2) {
                    aimIcon = 711;
                } else {
                    weapon = g_weaponInfoByType[player->player.selectedAction]; aimIcon = weapon->lockedIcon;
                }
            } else {
                goto reset_position;
            }
        break;
    case 0:
reset_position:
        aimResult.xyz = desired;
        break;
    default:
        break;
    }
    aimOffsetOutput = &smoothOffset;
    outputPosition = &player->out;
    Graphu64_SubtractVectors(aimOffsetOutput, &aimResult.xyz, outputPosition);
    Graphu64_ScaleVector(&smoothOffset, &smoothOffset, springAcceleration);
    outputVelocity = &player->velocity;
    Graphu64_AddVec3(outputVelocity, outputVelocity, &smoothOffset);
    Graphu64_AddVec3(outputPosition, outputPosition, outputVelocity);
    Graphu64_ScaleVector(outputVelocity, outputVelocity, springDamping);
    player->aimModelResource = (s32) aimIcon;
}

/* Draws an icon sprite for a view: icons 0x2DA, 0x2E4, 0x2BC and 0x2EF to 0x2F2 sit at the centre of
   the view's viewport, any other icon is placed at a world point projected through Gsky_ProjectToScreen_PlayerUpdateplayereffectlightsData when
   the point lies in front of the view's plane and within 64 pixels of the screen g_hudReferenceViewportWidth, remapped
   into the viewport when g_gameSettings.local is set; the sprite is drawn back by its scaled size less one. */


/**
 * Draws an aim icon at a projected world point, or at the view centre for the fixed crosshair icons.
 * @behavior Icons 700, 730, 740 and 751 to 754 go to the viewport centre. Others are drawn only when the point passes
 * the view plane test and projects within 64 pixels of the screen, remapped into the viewport when
 * g_gameSettings.local is set. Draws with OnScreen_DrawSpriteResource.
 * @param view View with viewport and view plane.
 * @param point World point to project.
 * @param icon Sprite resource id.
 * @param frame Sprite frame or animation time.
 * @param scale Half extent used to centre the sprite.
 * @param size Sprite scale factor on both axes.
 */
void Playerai_DrawProjectedAimIcon(GameplayCamera *view, CVector3 *point, s32 icon, f32 frame, f32 scale, f32 size) {
    f32 x;
    f32 y;
    f32 offset;

    if (icon == 730 || icon == 740 || icon == 700 || icon == 751 || icon == 752
        || icon == 753 || icon == 754) {
        x = view->viewLeft + view->viewWidth * 0.5f;
        y = view->viewTop + view->viewHeight * 0.5f;
    } else {
        if (!(view->clipPlanes[5].x * point->x + view->clipPlanes[5].y * point->y + view->clipPlanes[5].z * point->z
              <= view->clipPlanes[5].w)) {
            return;
        }
        Gsky_ProjectToScreen(view, point, &x, &y);
        if (x < -64.0f || (f32) (g_hudReferenceViewportWidth + 64) < x || y < -64.0f
            || (f32) (*(&g_hudReferenceViewportWidth + 1) + 64) < y) {
            return;
        }
        if (g_gameSettings.local != 0) {
            x = view->viewLeft + x / g_hudReferenceViewportWidth * view->viewWidth;
            y = view->viewTop + y / *(&g_hudReferenceViewportWidth + 1) * view->viewHeight;
        }
    }
    offset = scale * size - 1.0f;
    OnScreen_DrawSpriteResource(icon, frame, x - offset, y - offset, size, size, 1);
}

/**
 * Draws a player's lock marker and crosshair unless the mode or state hides them.
 * @behavior Always advances player->timer. Returns when controllerMode is 0, for a remote-1 profile in frag tag, in
 * pose 39, for gear 2 with weapon 3, or while the frontend is active. Replaces icon 730 in aimModelResource by 751,
 * 753 or 770 by gear and model, resetting the icon timer, then draws the icons in lockedAimModelResource and
 * aimModelResource, hiding icon 730 by g_playerAimHudEnabled when frontend settings.local is set.
 * @param player Player whose aim icons are drawn.
 * @param view View the icons are drawn in.
 */
void Playerai_DrawAimHud(Player *player, void *view) {
    s32 icon;
    s32 show;
    f32 scale;

    player->timer += g_frameElapsedTime;
    if (player->controllerMode == 0) {
        return;
    }
    if (player->profile->bonus == 1 && g_gameSettings.counters.m_bFragTagOn != 0) {
        return;
    }
    if (player->pose == 39) {
        return;
    }
    if (player->actorParts[1].gear == 2 && player->selectedAction == 3) {
        return;
    }
    if (Tsmos_IsFrontendActive() != 0) {
        return;
    }
    if (player->aimModelResource == 730) {
        if (player->actorParts[1].gear == 1) {
            if (player->objectId != g_playerSpecialModelIds[0] && player->objectId != g_playerSpecialModelIds[1]) {
                player->aimModelResource = 751;
                if ((u8) player->actorParts[1].animationMarker - 2U < 2) {
                    player->timer = 0.0f;
                } else if (player->actorParts[1].busy != 0) {
                    player->timer = 0.0f;
                } else {
                    player->timer = 1.0f;
                }
            }
        } else if (player->objectId != g_playerSpecialModelIds[0] && player->objectId != g_playerSpecialModelIds[1]) {
            player->aimModelResource = 753;
            if (player->selectedAction == 9 && player->actorParts[1].charge > 0.0f) {
                player->timer = 1.0f;
            } else if (player->actorParts[1].animationMarker == 11 || player->actorParts[1].animationMarker == 3 || player->actorParts[1].animationMarker == 2) {
                player->timer = 0.0f;
            } else if (player->actorParts[1].busy != 0) {
                player->timer = 0.0f;
            } else {
                player->timer = 1.0f;
            }
        } else {
            player->aimModelResource = 770;
            player->timer = 0.0f;
        }
    }
    Onscrn_SetupSpriteMode(0xFF);

    icon = player->lockedAimModelResource;
    show = 1;
    if (icon == 730 && g_frontendScreenStatus.settings.local != 0) {
        show = g_playerAimHudEnabled;
    }
    if (icon != -1) {
        switch (icon) {
        case 730:
        case 751:
        case 752:
            scale = 8.0f;
            break;
        case 700:
        case 740:
        case 753:
        case 754:
        case 770:
        case 800:
        case 810:
        case 811:
        case 860:
        case 861:
            scale = 32.0f;
            break;
        default:
            scale = 16.0f;
            break;
        }
        if (show) {
            Playerai_DrawProjectedAimIcon(view, &player->aimSpringPosition, icon, player->timer, scale, 1.0f);
        }
    }

    icon = player->aimModelResource;
    show = 1;
    if (icon == 730 && g_frontendScreenStatus.settings.local != 0) {
        show = g_playerAimHudEnabled;
    }
    if (icon != -1) {
        switch (icon) {
        case 730:
        case 751:
        case 752:
            scale = 8.0f;
            break;
        case 700:
        case 740:
        case 753:
        case 754:
        case 770:
        case 800:
            scale = 32.0f;
            break;
        case 755:
        case 756:
        default:
            scale = 16.0f;
            break;
        }
        if (show) {
            Playerai_DrawProjectedAimIcon(view, &player->crosshairPosition, icon, player->timer, scale, 1.0f);
        }
    }
}

/* Gdynlight allocates the same CDLight records initialized by Ovlgame. */
#if defined(VERSION_US)
#define PLAYER_SECOND_LIGHT_RADIUS g_playerSecondaryLightRadiusUs
#else
#define PLAYER_SECOND_LIGHT_RADIUS g_playerSecondaryLightRadius
#endif

/**
 * Enables a dynamic light and positions it relative to a player's aim.
 * @behavior Rotates (0, 0, offsetZ) by the actor aim, adds the player position, raises it by actor height times
 * *heightScale, and stores the integer coordinates, m_bEnabled = 1 and m_ColorFade = *radius.
 * @param player Player the light follows.
 * @param light Light to fill; MUST NOT be NULL.
 * @param offsetZ Forward offset along the aim.
 * @param heightScale Fraction of the actor height for the light height.
 * @param radius Value stored in m_ColorFade.
 */
static inline void placePlayerLight(struct Player *player, CDLight *light,
                                    f32 offsetZ, const f32 *heightScale, const f32 *radius) {
    CVector3 offset;
    CVector3 position;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = offsetZ;
    Gobjinst_TransformVectorByActorAim(&position, player, offset);
    Graphu64_AddVec3(&position, &position, &player->pos);
    light->m_bEnabled = 1;
    light->x = (s16)position.x;
    light->y = (s16)(position.y + Gobjinst_GetActorHeight(player) * *heightScale);
    light->z = (s16)position.z;
    light->m_ColorFade = *radius;
}
/**
 * Keeps a player's timed and mode dynamic lights allocated, placed and flickering.
 * @behavior With settings flag 0x4000 it zeroes rangeTimer and keeps light rangeNodes[2], toggling its pattern when
 * actionFlags 0x20 is set; without the flag it releases that light. While rangeTimer is nonzero it keeps lights 0
 * and 1 and flickers them at random near the end; otherwise it releases them.
 * @param player Player whose lights are updated.
 * @param actor Not used.
 */
void Player_UpdatePlayerEffectLights(struct Player *player, void *actor) {
    CDLight *light;
    s32 flicker;
    if (g_gameSettings.flags & 0x4000) {
        player->rangeTimer = 0.0f;
    } else if (player->rangeNodes[2] != 0) {
        Gdynlight_ReleaseLight(&g_dynamicLightPool, (s32)player->rangeNodes[2]);
        player->rangeNodes[2] = 0;
    }
    if (player->rangeTimer != 0.0f) {
        light = (CDLight *)player->rangeNodes[0];
        if (light == 0) {
            light = Gdynlight_AllocateLightNode(&g_dynamicLightPool, &PLAYER_EFFECT_LIGHT_PATTERN);
        }
        if (light != 0) {
            player->rangeNodes[0] = (struct CDLight_t *)light;
            placePlayerLight(player, light, g_playerPrimaryLightForwardOffset, &g_playerPrimaryLightHeight, &g_playerPrimaryLightRadius);
        }
        light = (CDLight *)player->rangeNodes[1];
        if (light == 0) {
            light = Gdynlight_AllocateLightNode(&g_dynamicLightPool, &g_playerSecondaryLightPattern);
        }
        if (light != 0) {
            player->rangeNodes[1] = (struct CDLight_t *)light;
            placePlayerLight(player, light, g_playerSecondaryLightForwardOffset, &g_playerSecondaryLightHeight, &PLAYER_SECOND_LIGHT_RADIUS);
        }
        if (player->rangeTimer < g_playerRangeLightFlickerInterval) {
            flicker = 1;
            if (player->rangeTimer < g_playerRangeLightRapidFlickerInterval) {
                flicker ^= (Graphu64_NextRandom() % 100) < 50;
            } else {
                if ((Graphu64_NextRandom() % 100) < 15) {
                    flicker = 0;
                }
            }
            if (player->rangeNodes[0] != 0) {
                ((CDLight *)player->rangeNodes[0])->m_bEnabled = flicker;
            }
            if (player->rangeNodes[1] != 0) {
                ((CDLight *)player->rangeNodes[1])->m_bEnabled = flicker;
            }
        }
    } else {
        if (player->rangeNodes[0] != 0) {
            Gdynlight_ReleaseLight(&g_dynamicLightPool, (s32)player->rangeNodes[0]);
            player->rangeNodes[0] = 0;
        }
        if (player->rangeNodes[1] != 0) {
            Gdynlight_ReleaseLight(&g_dynamicLightPool, (s32)player->rangeNodes[1]);
            player->rangeNodes[1] = 0;
        }
    }
    if (g_gameSettings.flags & 0x4000) {
        light = (CDLight *)player->rangeNodes[2];
        if (light == 0) {
            light = Gdynlight_AllocateLightNode(&g_dynamicLightPool, &PLAYER_MODE_LIGHT_PATTERN);
        }
        if (light != 0) {
            player->rangeNodes[2] = (struct CDLight_t *)light;
            placePlayerLight(player, light, 0.0f, &g_playerRangeLightHeight, &g_playerRangeLightRadius);
        }
        if ((player->actionFlags & 0x20) && player->rangeNodes[2] != 0) {
            CDLight *entry = (CDLight *)player->rangeNodes[2];
            if (entry->m_pROMLight == &PLAYER_MODE_LIGHT_PATTERN) {
                entry->m_pROMLight = (struct LightData *)&g_playerAlternateModeLightPattern;
            } else {
                entry->m_pROMLight = (struct LightData *)&PLAYER_MODE_LIGHT_PATTERN;
            }
        }
    }
}

#undef PLAYER_SECOND_LIGHT_RADIUS

/**
 * Draws the three ammo counters of the power HUD and restarts their slide animation when a count changes.
 * @behavior Starts a mover script for each counter whose count differs from its last value or has its refresh flag
 * set, choosing scripts by Frontend_GetScreenMode, and records the value. When the selected weapon has an ammo icon
 * and weapon is below 18, draws icons 3050 to 3052 with the counts for counters that have an object and state.
 * @param player Player record of the viewer.
 * @param view Screen view giving size and origin.
 */
void Playerai_DrawAmmoCounters(Player *player, GameplayCamera *view) {
    f32 sx, sy, numberScale, offset, halfWidth, x, y;
    sx = view->viewWidth/(f32)g_hudReferenceViewportWidth;
    sy = view->viewHeight/(f32)g_hudReferenceViewportHeight;
    if (Frontend_GetScreenMode() == 0) {
        numberScale = g_playerAmmoNumberScaleStandard;
        offset = g_playerAmmoNumberOffsetStandard;
    } else {
        numberScale = g_playerAmmoNumberScaleAlternate;
        offset = g_playerAmmoNumberOffsetAlternate;
    }
    halfWidth = sx*g_playerAmmoIconHalfWidth;
    if (player->ammo[0] != player->hudMovers[0].handle || player->weaponChanged) {
        if (Frontend_GetScreenMode() == 0) OnScreen_StartMoverScript(&player->hudMovers[0], g_playerAmmoCounterAMoverScript);
        else OnScreen_StartMoverScript(&player->hudMovers[0], g_playerAmmoCounterAMoverScript+12);
        player->weaponChanged = 0;
        player->hudMovers[0].handle = player->ammo[0];
    }
    if (player->ammo[1] != player->hudMovers[1].handle || player->secondaryChanged) {
        if (Frontend_GetScreenMode() == 0) OnScreen_StartMoverScript(&player->hudMovers[1], g_playerAmmoCounterBMoverScript-12);
        else OnScreen_StartMoverScript(&player->hudMovers[1], g_playerAmmoCounterBMoverScript);
        player->secondaryChanged = 0;
        player->hudMovers[1].handle = player->ammo[1];
    }
    if (player->ammo[2] != player->hudMovers[2].handle || player->specialChanged) {
        if (Frontend_GetScreenMode() == 0) OnScreen_StartMoverScript(&player->hudMovers[2], g_playerAmmoCounterCMoverScriptStandard);
        else OnScreen_StartMoverScript(&player->hudMovers[2], g_playerAmmoCounterCMoverScriptAlternate);
        player->specialChanged = 0;
        player->hudMovers[2].handle = player->ammo[2];
    }
    if (Playerai_GetSelectedAmmoIcon(player) != -1) {
        if (player->hudMovers[0].active && player->hudMovers[0].state && player->selectedAction<18) {
            x = player->hudMovers[0].x*sx+view->viewLeft;
            y = player->hudMovers[0].y*sy+view->viewTop+view->viewHeight;
            x += offset;
            OnScreen_DrawSpriteResource(3050, 0, (s16)(x-halfWidth), (s16)(y-sy*g_playerAmmoCounterAIconYOffset), sx, sy, 1);
            x -= sx*g_playerAmmoCounterANumberXOffset;
            y -= sy*g_playerAmmoCounterANumberYOffset;
            OnScreen_DrawSpriteNumber(player->ammo[0], x, y, sx*numberScale, sy, 1, 0, 0);
        }
        if (player->hudMovers[1].active && player->hudMovers[1].state && player->selectedAction<18) {
            x = player->hudMovers[1].x*sx+view->viewLeft;
            y = player->hudMovers[1].y*sy+view->viewTop+view->viewHeight;
            x += offset;
            OnScreen_DrawSpriteResource(3051, 0, (s16)(x-halfWidth), (s16)(y-sy*g_playerAmmoCounterBIconYOffset), sx, sy, 1);
            x -= sx*g_playerAmmoCounterBNumberXOffset;
            y -= sy*g_playerAmmoCounterBNumberYOffset;
            OnScreen_DrawSpriteNumber(player->ammo[1], x, y, sx*numberScale, sy, 1, 0, 0);
        }
        if (player->hudMovers[2].active && player->hudMovers[2].state && player->selectedAction<18) {
            x = player->hudMovers[2].x*sx+view->viewLeft;
            y = player->hudMovers[2].y*sy+view->viewTop+view->viewHeight;
            x += offset;
            OnScreen_DrawSpriteResource(3052, 0, (s16)(x-halfWidth), (s16)(y-sy*g_playerAmmoCounterCIconYOffset), sx, sy, 1);
            x -= sx*g_playerAmmoCounterCNumberXOffset;
            y -= sy*g_playerAmmoCounterCNumberYOffset;
            OnScreen_DrawSpriteNumber(player->ammo[2], x, y, sx*numberScale, sy, 1, 0, 0);
        }
    }
}

/* Runs a player's standing and walking state for its body: settles the weapon sway through
   Player_UpdateWeaponSwayAndBob, turns the view through Player_UpdateViewAngles with the crouching tuning g_playerGroundViewAngleParameters while the
   crouch is past 5.12 or the standing tuning g_playerAirViewAngleParameters otherwise, and unless a jump releases
   the player into mode 5 it hands strafing or lifting (outside zoom mode 2) to mode
   3; then, unless an unfinished pickup, reload or wave animation is playing, it picks the animation at
   0x86C: for the idle character g_fragTagModelId the fidget animations 1 and 2 alternate after 12 and 21 time
   units, and otherwise the turning animations follow the heading change this frame (0xA28
   while the body is falling, with a separate set for the character g_playerSpecialAnimationTable). */




/**
 * Starts a jump from the standing state when input, surface and timers allow it.
 * @behavior Enters state 5 when chargeEnabled is 0, jumpDelay is at most 11.25, body flags 0xC0000 are clear, the
 * surface has flag 2, actionFlags 0x10 is set and the player has no stun cooldown.
 * @param player Player to test.
 * @param body Body with the flags and surface; its surface MUST NOT be NULL.
 * @return 1 when state 5 was requested, otherwise 0.
 */
static inline s32 try_jump_Player_UpdateFlyMode(Player *player, Player *body) {
    if (player->chargeEnabled == 0 && !(11.25f < player->jumpDelay) && !(body->movementFlags & 0xC0000)
        && (((Character *)body->definition)->header.flags & 2) && (player->actionFlags & 0x10) && player->cooldown <= 0.0f) {
        Player_SetPlayerState(player, body, 5);
        return 1;
    }
    return 0;
}

/**
 * Runs one frame of free flight: steering, thrust, vertical movement and the exit combination.
 * @behavior Eases body yaw and pitchOffset from the stick, accelerates or decays forward and lateral speed, rises on
 * input 0x10 and falls on 0x2020, adds the frame's motion to previousPosition and updates the floor polygon. When
 * pose is 1 and all of input 0xE000 is held with an 0xE000 action bit, enters state 2 and posts the fly mode off
 * message. Also sets pose 1 from 0 once no 0xE000 input is held, and zeroes lean.
 * @param player Player in fly mode.
 * @param bodyActor Body actor whose yaw, vertical speed and floor are updated.
 */
void Player_UpdateFlyMode(void *player, void *bodyActor) {
    CVector3 direction;
    f32 held;
    f32 value;
    s32 flags;
    struct Node75 *floor;
    void *data;

    if (((Player *)player)->pose == 0 &&
        !(((Player *)player)->inputFlags & 0xE000)) {
        ((Player *)player)->pose = 1;
    }
    ((Player *)player)->lean = 0;

    held = (&g_playerFlyYawInputScale)[1];
    Graphu64_EaseValueToward(&((LevelActor *)(bodyActor))->yaw,
                  ((LevelActor *)bodyActor)->yaw +
                      (f32)((StickInput *)((Player *)player)->controllerProfile)->profile.previousStickX * g_playerFlyYawInputScale,
                  held);
    Graphu64_EaseValueToward(&((Player *)(player))->pitchOffset,
                  ((Player *)player)->pitchOffset +
                      (f32)-((StickInput *)((Player *)player)->controllerProfile)->profile.previousStickY * g_playerFlyPitchInputScale,
                  held);

    value = ((Player *)player)->forward;
    if (value != 0.0f) {
        f32 step;
        f32 limit;
        step = value * (&g_playerFlyPitchInputScale)[1];
        if (value < 0.0f) {
            limit = -value * g_playerFlyReverseSpeedScale;
        } else {
            limit = value * g_playerFlyForwardSpeedScale;
        }
        ((Player *)player)->stick =
            Graphu64_IntegrateBoundedValue(((Player *)player)->stick, step, limit);
    } else {
        ((Player *)player)->stick =
            Graphu64_DecayToZero(((Player *)player)->stick, g_playerFlyForwardSpeedDecay);
    }

    value = ((Player *)player)->strafe;
    if (value != 0.0f) {
        f32 step;
        f32 limit;
        step = value * g_playerFlyStrafeAcceleration;
        if (value < 0.0f) {
            limit = -value * g_playerFlyLeftSpeedScale;
        } else {
            limit = value * g_playerFlyRightSpeedScale;
        }
        ((Player *)player)->lateralSpeed =
            Graphu64_IntegrateBoundedValue(((Player *)player)->lateralSpeed, step, limit);
    } else {
        ((Player *)player)->lateralSpeed =
            Graphu64_DecayToZero(((Player *)player)->lateralSpeed, g_playerFlyStrafeSpeedDecay);
    }

    flags = ((Player *)player)->inputFlags;
    if (flags & 0x10) {
        ((LevelActor *)bodyActor)->position1.y =
            Graphu64_IntegrateBoundedValue(((LevelActor *)bodyActor)->position1.y, g_playerFlyRiseAcceleration, 71.68f);
    } else if (flags & 0x2020) {
        ((LevelActor *)bodyActor)->position1.y =
            Graphu64_IntegrateBoundedValue(((LevelActor *)bodyActor)->position1.y, g_playerFlyFallAcceleration, 71.68f);
    } else {
        ((LevelActor *)bodyActor)->position1.y =
            Graphu64_DecayToZero(((LevelActor *)bodyActor)->position1.y, g_playerFlyVerticalSpeedDecay);
    }

    {
        f32 angle;
        angle = ((LevelActor *)bodyActor)->yaw;
        angle += (held = g_playerFlyPositiveYawPeriod);
        direction.x = ((Player *)player)->stick * Gu_Sinf(angle);
    }
    direction.y = ((LevelActor *)bodyActor)->position1.y;
    direction.z = ((Player *)player)->stick *
                  Math_Cosf(((LevelActor *)bodyActor)->yaw + held);
    held = g_playerFlyNegativeYawPeriod;
    direction.x += ((Player *)player)->lateralSpeed *
                   Gu_Sinf(((LevelActor *)bodyActor)->yaw - held);
    direction.z += ((Player *)player)->lateralSpeed *
                   Math_Cosf(((LevelActor *)bodyActor)->yaw - held);

    Graphu64_ScaleVector(&direction, &direction, g_frameElapsedTime);
    Graphu64_AddVec3(&((Player *)(player))->previousPosition,
                  &((Player *)(player))->previousPosition, &direction);
    floor = Scene_FindFloorPolygon(&g_world, &((LevelActor *)bodyActor)->position0);
    if (floor != 0) {
        ((LevelActor *)bodyActor)->region = floor;
    }

    if (((Player *)player)->pose == 1 &&
        (((Player *)player)->inputFlags & 0xE000) == 0xE000 &&
        (((Player *)player)->actionFlags & 0xE000)) {
        Player_SetPlayerState(player, bodyActor, 2);
        data = ((Player *)player)->camera;
        if (data != 0) {
            Camera_PostScreenMessage(&g_frontendScreenStatus, data, &s_flyModeOffText);
        }
    }
}

/**
 * Runs one frame of the standing state: view, jump, transition to walking and idle animation.
 * @behavior Updates weapon sway and view angles (table chosen by crouchDepth over 5.12), may jump to state 5, and
 * enters state 3 on strafe input or forward input (unless chargeEnabled is 2). Unless a listed one-shot animation is
 * unfinished, picks the idle animation: fidgets 1 and 2 for the frag tag model, turn or 0xC0000 flag animations
 * otherwise.
 * @param player Standing player.
 * @param body Body with heading and flags.
 * @note After requesting state 3 the function still overwrites the animation.
 */
void Player_UpdateStandingState(Player *player, Player *body) {
    f32 heading;
    s32 crouching;
    s32 animate;

    Player_UpdateWeaponSwayAndBob(player, body);
    heading = body->heading;
    crouching = 5.12f < player->crouchDepth;
    if (crouching) {
        Player_UpdateViewAngles(player, body, &g_playerGroundViewAngleParameters);
    } else {
        Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    }
    heading = body->heading - heading;
    if (try_jump_Player_UpdateFlyMode(player, body)) {
        return;
    }
    if (player->strafe != 0.0f || (player->chargeEnabled != 2 && player->forward != 0.0f)) {
        Player_SetPlayerState(player, body, 3);
    }
    animate = 1;
    if ((player->animation == 4400 || player->animation == 4405) && player->actorParts[0].animationPending == 0) {
        animate = 0;
    }
    if ((player->animation == 24150 || player->animation == 24158) && player->actorParts[0].animationPending == 0) {
        animate = 0;
    }
    if ((player->animation == 4000 || player->animation == 4100) && player->actorParts[0].animationPending == 0) {
        animate = 0;
    }
    if (animate) {
        if (player->objectId == g_fragTagModelId) {
            if (player->animation == 1 && 12.0f <= player->actorParts[0].animationTime) {
                player->animation = 2;
            } else if (player->animation == 2 && 21.0f <= player->actorParts[0].animationTime) {
                player->animation = 1;
            } else if ((u32) (player->animation - 1) >= 2) {
                player->animation = 1;
            }
        } else if (player->animationTable == &g_playerSpecialAnimationTable) {
            if (body->movementFlags & 0xC0000) {
                player->animation = 2600;
            } else if (0.017453294f < heading) {
                player->animation = 24102;
            } else if (heading < -0.017453294f) {
                player->animation = 24101;
            } else {
                player->animation = 24100;
            }
        } else {
            if (body->movementFlags & 0xC0000) {
                player->animation = 2600;
            } else if (0.017453294f < heading) {
                player->animation = 2910;
            } else if (heading < -0.017453294f) {
                player->animation = 2900;
            } else {
                player->animation = 1;
            }
        }
    }
}

/**
 * Runs one frame of ground movement: view, thrust, jump, stop and the walk or strafe animation.
 * @behavior Eases lean to 0, updates view angles and ground thrust with tables chosen by crouchDepth, and may jump to
 * state 5. When both speeds are 0 enters state 2. Advances soundTime on body flags 0x4000, then picks the animation
 * by model, body flags 0xC0000 and whether forward or lateral speed dominates, letting fire animations 24150 and up
 * play for a set time first.
 * @param playerContext Walking player.
 * @param bodyContext Body with flags and definition.
 * @note The step timer is only advanced and wrapped here; no step sound is played. The state change to 2 does not
 * stop the animation selection that follows.
 */
void Playerai_UpdateWalkingMovement(void *playerContext, void *bodyContext) {
    Player *player = playerContext;
    Player *body = bodyContext;
    f32 strafeSpeed;
    f32 elapsedStepTime;
    f32 forwardSpeedMagnitude;
    s32 currentFireAnimation;
    s32 leftStrafeAnimation;
    s32 rightStrafeAnimation;
    s32 forwardAnimation;
    s32 backwardAnimation;
    s32 crouchingView;
    s32 crouchingMovement;
    s32 jumpStarted;
    s32 animationChoice;
    char *primaryFireMode;
    char *secondaryFireMode;
    u16 kind;
    s32 nextAnimation;

    Player_EaseOwnerHeightEffect(playerContext);
    Graphu64_EaseValueToward(&player->lean, 0.0f, 0.25f);
    crouchingView = 1;
    if (!(player->crouchDepth > g_playerWalkingCrouchThreshold)) {
        crouchingView = 0;
    }
    if (crouchingView != 0) {
        Player_UpdateViewAngles(player, body, &g_playerGroundViewAngleParameters);
    } else {
        Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    }
    crouchingMovement = 1;
    if (!(player->crouchDepth > g_playerWalkingCrouchReleaseThreshold)) {
        crouchingMovement = 0;
    }
    if (crouchingMovement != 0) {
        Player_UpdateGroundThrustAndBoost(player, body, &g_playerGroundMovementParameters);
    } else {
        Player_UpdateGroundThrustAndBoost(player, body, &g_playerJumpMovementParameters);
    }
    if ((player->chargeEnabled == 0)
            && !(player->jumpDelay > g_playerWalkingJumpDelayLimit) && !(body->movementFlags & 0xC0000)
            && (((Character *)body->definition)->header.flags & 2) && (player->actionFlags & 0x10)
            && (player->cooldown <= 0.0f)) { Player_SetPlayerState(player, body, 5); jumpStarted = 1; } else jumpStarted = 0;
    if (jumpStarted == 0) {
        if ((player->stick == 0.0f) && (player->lateralSpeed == 0.0f)) {
            Player_SetPlayerState(player, body, 2);
        }
        if (((body->movementFlags & 0x5000) == 0x4000) && (player->active != 0)) {
            elapsedStepTime = player->soundTime + g_frameElapsedTime;
            player->soundTime = elapsedStepTime;
            if ((player->landing > g_playerWalkingStepSpeedThreshold) && (g_playerWalkingStepInterval <= elapsedStepTime)) {
                player->soundTime = (f32) (elapsedStepTime - g_playerWalkingStepInterval);
            }
        }
        kind = player->objectId;
        if (kind == g_playerSpecialModelIds[2]) {
            if (player->animation == 2010
                    && player->actorParts[0].animationTime >= g_playerWalkAnimationSwapTime) player->animation =
                        2011; else player->animation = 2010;
            return;
        }
        if (kind == g_playerSpecialModelIds[0]) {
            currentFireAnimation = player->animation;
            if (currentFireAnimation == 4000 && player->actorParts[0].animationTime < g_playerWalkFireDurations[0]) return;
            if (currentFireAnimation == 4100 && player->actorParts[0].animationTime < g_playerWalkFireDurations[1]) return;
        }
        if (body->movementFlags & 0xC0000) {
            if (player->stick >= 0.0f) player->animation = 2610;
            else player->animation = 2615;
            return;
        }
        forwardSpeedMagnitude = player->stick;
        if (forwardSpeedMagnitude < 0.0f) forwardSpeedMagnitude = -forwardSpeedMagnitude;
        strafeSpeed = player->lateralSpeed;
        if (strafeSpeed < 0.0f) {
            if (forwardSpeedMagnitude < -strafeSpeed) goto sideways;
            goto forward;
        }
        if (forwardSpeedMagnitude < strafeSpeed) {
sideways:
            if (player->lateralSpeed < 0.0f) {
                if (player->animationTable != &g_playerSpecialAnimationTable) { player->animation = 2050; return; }
                leftStrafeAnimation = player->animation;
                if ((u32)(leftStrafeAnimation - 24150) < 7U) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[2]) player->animation = 24107;
                    return;
                }
                if (leftStrafeAnimation == 24158) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[3]) player->animation = 24107;
                    return;
                }
                player->animation = 24107;
            } else {
                if (player->animationTable != &g_playerSpecialAnimationTable) { player->animation = 2060; return; }
                rightStrafeAnimation = player->animation;
                if ((u32)(rightStrafeAnimation - 24150) < 7U) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[4]) player->animation = 24108;
                    return;
                }
                if (rightStrafeAnimation == 24158) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[5]) player->animation = 24108;
                    return;
                }
                player->animation = 24108;
            }
        } else {
forward:
            if (player->stick >= 0.0f) {
                if (player->animationTable != &g_playerSpecialAnimationTable) { player->animation = 2010; return; }
                forwardAnimation = player->animation;
                if ((u32)(forwardAnimation - 24150) < 9U) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[6]) player->animation = 24105;
                    return;
                }
                if (forwardAnimation == 24158) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[7]) player->animation = 24105;
                    return;
                }
                player->animation = 24105;
            } else {
                if (player->animationTable != &g_playerSpecialAnimationTable) { player->animation = 2015; return; }
                backwardAnimation = player->animation;
                if ((u32)(backwardAnimation - 24150) < 7U) {
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[8]) player->animation = 24106;
                    return;
                }
                nextAnimation = 24158;
                if (backwardAnimation != nextAnimation) {
                    nextAnimation = 24106;
                    player->animation = nextAnimation;
                } else {
                    nextAnimation = 24106;
                    if (player->actorParts[0].animationTime >= g_playerWalkFireDurations[9]) player->animation = nextAnimation;
                }
            }
        }
    }
}

/* Runs a player's wading state for its body: sets the movement mode to 9 when still and 10
   when moving, settles the roll kick, turns the view and moves the body through Player_UpdateViewAngles
   and Player_UpdateGroundThrustAndBoost with tunings g_playerAirViewAngleParameters and g_playerClimbMovementParameters,
       and leaves the state (clearing the strokes
  , release mode 3) once the body loses surface flag 0x2000; otherwise looking down past 40
   degrees while lifting lowers the eye height and sets flag 0x100000 of g_globalGameplayFlags
   (cleared otherwise), the weapon sways on three sine waves of the state time, a jump input
   0x10 in shallow enough ground that allows it releases the player into mode 5, and otherwise the
   animation follows the vertical speed and a moving player plays the tuning's step sound
   whenever the step timer passes 11.25. Adapted from Player_UpdateFloatingState with the jump check as
   an inline function and the g_globalGameplayFlags word read and written in place. */




/**
 * Starts a jump from the wading state when input, surface and timers allow it.
 * @behavior Enters state 5 when chargeEnabled is 0, jumpDelay is at most 11.25, body flags 0xC0000 are clear, the
 * surface has flag 2, actionFlags 0x10 is set and the player has no stun cooldown.
 * @param player Wading player.
 * @param body Body with the flags and surface; its surface MUST NOT be NULL.
 * @return 1 when state 5 was requested, otherwise 0.
 */
static inline s32 try_jump_Player_UpdateWadingState(Player *player, Player *body) {
    if (player->chargeEnabled == 0 && !(11.25f < player->jumpDelay) && !(body->movementFlags & 0xC0000)
        && (((Character *)body->definition)->header.flags & 2) && (player->actionFlags & 0x10) && player->cooldown <= 0.0f) {
        Player_SetPlayerState(player, body, 5);
        return 1;
    }
    return 0;
}

/**
 * Runs one frame of wading: movement, water exit, dive input, camera sway, jump and animation.
 * @behavior Sets pose 9 when still or 10 when moving, updates view and thrust, and enters state 3 when body flag
 * 0x2000 is gone. Looking down past 40 degrees while moving forward lowers previousPosition.y by 10.24 and sets
 * g_globalGameplayFlags bit 0x100000, otherwise clears it. Writes sway, tries to jump, then sets the animation and
 * plays the stroke sound while moving.
 * @param player Wading player.
 * @param body Body with flags and position.
 */
void Player_UpdateWadingState(Player *player, Player *body) {
    s32 idle;

    if (player->landing == 0.0f) {
        player->pose = 9;
    } else {
        player->pose = 10;
    }
    Graphu64_EaseValueToward(&player->lean, 0.0f, 0.25f);
    Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    Player_UpdateGroundThrustAndBoost(player, body, &g_playerClimbMovementParameters);
    if (!(body->movementFlags & 0x2000)) {
        TeamSelect_EmptyWeaponWheelHook(&((Player *)player)->weaponWheel);
        Player_SetPlayerState(player, body, 3);
        return;
    }
    if (player->pitchOffset * 57.295776f < -40.0f && player->forward > 0.0f) {
        player->previousPosition.y -= 10.24f;
        g_globalGameplayFlags[0] |= 0x100000;
    } else {
        g_globalGameplayFlags[0] &= ~0x100000;
    }
    player->sway[0] = Gu_Sinf(player->poseTimer * 0.06981318f) * 0.043633237f;
    player->sway[1] = Gu_Sinf(player->poseTimer * 0.08726647496f) * 0.043633237f;
    player->sway[2] = Gu_Sinf(player->poseTimer * 0.10471976548f) * 0.043633237f;
    if (!try_jump_Player_UpdateWadingState(player, body)) {
        idle = 0;
        if (player->animation == 4420) {
            idle = player->actorParts[0].animationPending == 0;
        }
        if (player->objectId == g_fragTagModelId) {
            player->animation = 2210;
        } else if (!idle) {
            if (1.024f <= player->stick) {
                player->animation = 2210;
            } else if (player->stick <= -1.024f) {
                player->animation = 2215;
            } else {
                player->animation = 20;
            }
        }
        player->soundTime += g_frameElapsedTime;
        if (5.12f < player->landing && 11.25f < player->soundTime) {
            player->soundTime = 0.0f;
            SoundElement_PlaySoundAtPosition(g_playerClimbMovementParameters.movement.boostSoundId, body->pos, 0, -1);
        }
    }
}

/* Runs a player's floating movement state for its body: sets the movement mode to 11 when
   still and 12 when moving (speed), turns the view through Player_UpdateViewAngles with tuning
   g_playerSwimViewAngleParameters, sways the weapon on three sine waves of the state time, moves the body through
   Player_UpdateFlyingThrustAndBoost with tuning g_playerSwimMovementParameters, and once the state time passes 2 without the body's flag
   0x1000 it ends the state: clears the strokes and the body's 0x20, plays sound 0x2DE, clears
   0x840 and hands the player to Player_SetPlayerState (mode 2 when body flags 3 are set, else 10); it then
   picks the animation from the vertical speed (kept while idle animation 0x1144
   plays) and, while moving faster than 5.12, plays the tuning's stroke sound and sound 0x2E0 whenever
   the sound timer passes 45, restarting it at a random value below 15. */


/**
 * Runs one frame of floating in water: view sway, thrust, leaving the water and swim sounds.
 * @behavior Sets pose 11 when still or 12 when moving, updates view angles, sway and flying thrust. After 2 time
 * units without body flag 0x1000 it plays sound 734, clears surfaced and enters state 2 (body flags 3) or 10. Sets
 * animation 20, 2210 or 2215 by speed and, while moving, plays stroke sounds on a randomised timer.
 * @param player Floating player.
 * @param body Body with flags, stroke counter and position.
 */
void Player_UpdateFloatingState(Player *player, Player *body) {
    s32 idle;

    if (player->landing == 0.0f) {
        player->pose = 11;
    } else {
        player->pose = 12;
    }
    Player_UpdateViewAngles(player, body, &g_playerSwimViewAngleParameters);
    player->sway[0] = 2.0f * Gu_Sinf(player->poseTimer * 0.06981318f) * 0.017453294f;
    player->sway[1] = 2.0f * Gu_Sinf(player->poseTimer * 0.08726647496f) * 0.017453294f;
    player->sway[2] = 2.0f * Gu_Sinf(player->poseTimer * 0.10471976548f) * 0.017453294f;
    Player_UpdateFlyingThrustAndBoost(player, body, &g_playerSwimMovementParameters);
    if (!(body->movementFlags & 0x1000) && 2.0f < player->poseTimer) {
        TeamSelect_EmptyWeaponWheelHook(&((Player *)player)->weaponWheel);
        body->actorMotionWords[1] = 0;
        SoundElement_PlaySoundAtPosition(734, body->pos, 0, -1);
        player->surfaced = 0;
        if (body->movementFlags & 3) {
            Player_SetPlayerState(player, body, 2);
        } else {
            Player_SetPlayerState(player, body, 10);
        }
    }
    idle = 0;
    if (player->animation == 4420) {
        idle = player->actorParts[0].animationPending == 0;
    }
    if (player->objectId == g_fragTagModelId) {
        player->animation = 2210;
    } else if (!idle) {
        if (1.024f <= player->stick) {
            player->animation = 2210;
        } else if (player->stick <= -1.024f) {
            player->animation = 2215;
        } else {
            player->animation = 20;
        }
    }
    player->soundTime += g_frameElapsedTime;
    if (5.12f < player->landing && 45.0f < player->soundTime) {
        player->soundTime = Graphu64_RandomFloat(15.0f);
        SoundElement_PlaySoundAtPosition(g_playerSwimMovementParameters.movement.boostSoundId, body->pos, 0, -1);
        SoundElement_PlaySoundAtPosition(736, body->pos, 0, -1);
    }
}

s32 InstHdr_GetActorMotionState(void *);
/**
 * Runs one frame of movement on a surface with body flag 0x100: turning, pitch, strides, jump off and animation.
 * @behavior Without flag 0x100 it levels the view, backs the player off if InstHdr_GetActorMotionState is 0 and
 * enters state 5. Otherwise steers within limits, may jump off with a displacement, accelerates forward and strafe
 * speeds, moves previousPosition, and at each stride flips the roll side, damps speed and, when g_gameSettings.local
 * is set, plays a surface sound. Sets animation 2620/2630 (24103/24104 for the special table).
 * @param player Player in this state.
 * @param body Body with flags, heading and position.
 * @note The tuning symbols read here are the g_playerClimb set.
 */
void Player_UpdateSwimmingState(Player *player, Player *body) {
    Shared_Game *game;
    f32 detachDistance;
    f32 jumpHeadingOffset;
    f32 previousClimbSpeed;
    f32 strafeHeadingOffset;
    f32 motionSine;
    f32 motionIntermediate;
    f32 jumpedHeading;
    f32 releaseTurn;
    f32 movementHeading;
    f32 jumpTurn;
    f32 strideRoll;
    f32 climbInput;
    f32 strafeInput;
    f32 rollInput;
    f32 strideTime;
    f32 climbAcceleration;
    f32 strafeAcceleration;
    f32 pitchLimit;
    f32 adjustedJumpHeading;
    f32 climbSpeedLimit;
    f32 strafeSpeedLimit;
    f32 turnLimit;
    f32 targetPitch;
    s32 surfaceFlagsOrActorKind;
    s32 jumpStarted;
    s32 descending;
    f32 *eyex;
    f32 *eyey;
    f32 *eyez;
    s32 actorKindOrAnimation;
    s32 ascending;

    if (!(body->movementFlags & 0x100)) {
        player->pitchOffset = 0.0f;
        player->turnAccumulator = 0.0f;
        if (InstHdr_GetActorMotionState(body) == 0) {
            detachDistance = g_playerSwimConstants;
            player->previousPosition.x -= Gu_Sinf(body->heading) * detachDistance;
            player->previousPosition.z -= Math_Cosf(body->heading) * detachDistance;
        }
        Player_SetPlayerState(player, body, 5);
        return;
    }
    motionIntermediate = player->steer;
    if ((g_playerClimbTurnZero < motionIntermediate) || (motionIntermediate < g_playerClimbTurnZero)) {
        player->turnAccumulator += motionIntermediate * g_playerClimbTurnInputScale;
    }
    motionIntermediate = player->turnAccumulator;
    turnLimit = g_playerClimbTurnMaximum;
    if (turnLimit < motionIntermediate) player->turnAccumulator = turnLimit;
    else if (motionIntermediate < g_playerClimbTurnMinimum) player->turnAccumulator = g_playerClimbTurnMinimum;
    Graphu64_EaseValueToward(&player->kickYaw, player->turnAccumulator * g_playerClimbYawSwayScale, 0.5f);
    targetPitch = -player->pitch * g_playerClimbPitchInputScale;
    pitchLimit = g_playerClimbPitchMinimum;
    if ((targetPitch < pitchLimit) || (pitchLimit = g_playerClimbPitchMaximum, (pitchLimit < targetPitch))) {
        targetPitch = pitchLimit;
    }
    Graphu64_EaseValueToward(&player->pitchOffset, targetPitch * g_playerClimbPitchScale, 0.0625f);
    if ((player->chargeEnabled == 0)
            && !(player->jumpDelay > g_playerClimbJumpDelayLimit)
            && !(body->movementFlags & 0xC0000) && (((Character *)body->definition)->header.flags & 2)
            && (player->actionFlags & 0x10)
            && (player->cooldown <= 0.0f)) { Player_SetPlayerState(player, body, 5); jumpStarted = 1; } else jumpStarted = 0;
    if (jumpStarted != 0) {
        jumpedHeading = body->heading + player->kickYaw;
        body->heading = jumpedHeading;
        jumpTurn = player->kickYaw;
        if (g_playerClimbJumpPositiveWrapThreshold <= jumpTurn) {
            adjustedJumpHeading = jumpedHeading + g_playerClimbJumpPositiveYawPeriod;
            goto block_25;
        }
        if (jumpTurn <= g_playerClimbJumpNegativeWrapThreshold) {
            adjustedJumpHeading = jumpedHeading - g_playerClimbJumpNegativeYawPeriod;
block_25:
            body->heading = adjustedJumpHeading;
        }
        movementHeading = body->heading;
        jumpHeadingOffset = g_playerClimbJumpHeadingOffset;
        motionSine = Gu_Sinf(movementHeading + jumpHeadingOffset);
        motionIntermediate = Math_Cosf(body->heading + jumpHeadingOffset);
        body->actorParts[0].position1.x += motionSine * g_playerClimbJumpDisplacementScale;
        body->actorParts[0].position1.z += motionIntermediate * g_playerClimbJumpDisplacementScale;
        releaseTurn = player->kickYaw;
        if (g_playerClimbReleasePositiveWrapThreshold <= releaseTurn) {
            body->heading += g_playerClimbReleasePositiveYawPeriod;
        } else if (releaseTurn <= g_playerClimbReleaseNegativeWrapThreshold) {
            body->heading -= g_playerClimbReleaseNegativeYawPeriod;
        }
        player->kickYaw = 0.0f;
        player->turnAccumulator = 0.0f;
        return;
    }
    strideRoll = player->movementScale * player->stick
        * Gu_Sinf(player->poseTimer * g_playerClimbStrideFrequency);
    rollInput = player->forward;
    if (rollInput > 0.0f || rollInput < 0.0f)
        Graphu64_EaseValueToward(&player->lean, strideRoll, 0.25f);
    else Graphu64_EaseValueToward(&player->lean, 0.0f, 0.9f);
    climbInput = player->forward;
    ascending = climbInput > 0.0f;
    descending = climbInput < 0.0f;
    previousClimbSpeed = player->stick;
    if ((ascending != 0) || (descending != 0)) {
        climbAcceleration = climbInput * g_playerClimbAcceleration;
        if (climbInput < 0.0f) {
            climbSpeedLimit = -climbInput * g_playerClimbReverseSpeedScale;
        } else {
            climbSpeedLimit = climbInput * g_playerClimbForwardSpeedScale;
        }
        player->stick = Graphu64_IntegrateBoundedValue(player->stick,
            climbAcceleration, climbSpeedLimit);
    } else {
        player->stick = Graphu64_DecayToZero(previousClimbSpeed, g_playerClimbForwardSpeedDecay);
    }
    strafeInput = player->strafe;
    if (strafeInput != 0.0f) {
        strafeAcceleration = strafeInput * g_playerClimbStrafeAcceleration;
        if (strafeInput < 0.0f) {
            strafeSpeedLimit = -strafeInput * g_playerClimbLeftSpeedScale;
        } else {
            strafeSpeedLimit = strafeInput * g_playerClimbRightSpeedScale;
        }
        player->lateralSpeed = Graphu64_IntegrateBoundedValue(player->lateralSpeed, strafeAcceleration, strafeSpeedLimit);
    } else {
        player->lateralSpeed = Graphu64_DecayToZero(player->lateralSpeed, g_playerClimbStrafeSpeedDecay);
    }
    if ((player->stick == 0.0f) && (player->lateralSpeed == 0.0f)) {
        player->poseTimer = 0.0f;
        if (previousClimbSpeed != 0.0f) {
            player->movementScale = -player->movementScale;
        }
    } else {
        strideTime = player->poseTimer;
        if (g_playerClimbStridePeriod < strideTime) {
            player->movementScale = -player->movementScale;
            player->poseTimer = strideTime - g_playerClimbStridePeriod;
            player->stick *= g_playerClimbSpeedDamping;
            player->lateralSpeed *= g_playerClimbSpeedDamping;
            game = &g_gameSettings;
            if ((game->local != 0) && ((player->profile->bonus != 1) || (game->counters.m_bFragTagOn == 0))) {
                surfaceFlagsOrActorKind = player->movementFlags;
                if (surfaceFlagsOrActorKind & 0x200) {
                    SoundElement_PlaySoundAtPosition(g_playerClimbStepSound, body->pos, 0, -1);
                } else if (surfaceFlagsOrActorKind & 0x400) {
                    SoundElement_PlaySoundAtPosition(g_playerClimbReleaseSound, body->pos, 0, -1);
                } else if (surfaceFlagsOrActorKind & 0x800) {
                    SoundElement_PlaySoundAtPosition(g_playerClimbJumpSound, body->pos, 0, -1);
                } else {
                    SoundElement_PlaySoundAtPosition(strideSound(player->state), body->pos, 0, -1);
                }
            }
        }
    }
    eyex = &player->previousPosition.x;
    eyey = &player->previousPosition.y;
    eyez = &player->previousPosition.z;
    movementHeading = body->heading;
    strafeHeadingOffset = g_playerClimbStrafeHeadingOffset;
    motionSine = Gu_Sinf(movementHeading - strafeHeadingOffset);
    motionIntermediate = Math_Cosf(body->heading - strafeHeadingOffset);
    {
    f32 horizontal = *eyex + motionSine * player->lateralSpeed * player->movementTimeScale;
    f32 coefficient = k_playerSwimmingVerticalMotionScale;
    f32 frameDelta = g_frameElapsedTime;
    *eyex = horizontal;
    *eyez += motionIntermediate * player->lateralSpeed * player->movementTimeScale;
    motionIntermediate = *eyey + player->stick * (frameDelta * coefficient);
    *eyey = motionIntermediate;
    actorKindOrAnimation = g_fragTagModelId;
    surfaceFlagsOrActorKind = player->objectId;
    if (surfaceFlagsOrActorKind != actorKindOrAnimation) { if (player->stick > 0.0f) {
        if (player->animationTable != &g_playerSpecialAnimationTable) player->animation = 2630;
        else player->animation = 24104; } else {
        if (player->animationTable != &g_playerSpecialAnimationTable) player->animation = 2620;
        else player->animation = 24103; } } else { actorKindOrAnimation = 2630;
        player->animation = actorKindOrAnimation; }
}}

/* Handles a player's death: stops the body's motion to 0x24 and runs Player_ReleaseObjectHandles_PlayeraiResetplayerafterdeath; in a
   single player game (g_gameSettings.local) a player with limited lives gets the death menu for its
   profile slot 0 to 3 on its view, and when g_selectedProfileHealthOptionEnabled asks and the player is out of a team game, once
   every active player among the first eight is out the team is revived through Player_PlacePlayerForRound (every
   active player in mode 2 when the mode 14 leader is down, and the leader in modes below 3); in
   multiplayer the view shows the respawn menu, g_playerRespawnCountDialog when the player has a respawn count
   or g_playerRespawnDialog otherwise. */




/**
 * Stops a dead player and offers the death or respawn dialog, reviving the squad when all are down.
 * @behavior Clears actorMotionWords and sound handles. With g_gameSettings.local, a human gets the dialog for slot 0
 * to 3, and in an enabled mode with every active player at 0 health, players are placed for a new round by
 * m_nTalsetLives and the mode 14 player. Otherwise a player with a view gets one of two respawn dialogs by
 * respawnHealth.
 * @param player Dead player.
 * @param body Body whose motion words are cleared.
 * @hazard The mode 14 player pointer is NULL when none exists among the first 8, yet it is dereferenced or passed
 * to Player_PlacePlayerForRound.
 */
void Playerai_ResetPlayerAfterDeath(Player *player, Player *body) {
    Player *other;
    Player *leader;
    s32 i;
    s32 active;
    s32 out;

    body->actorMotionWords[0] = 0;
    body->actorMotionWords[1] = 0;
    body->actorMotionWords[2] = 0;
    Player_ReleaseObjectHandles(player);
    if (g_gameSettings.local != 0) {
        if (player->computer == 0) {
            switch (player->slot) {
            case 0:
                Menu_OpenDialog(&player->view5DC->messageList, &g_playerDeathDialogs[0], player, player->controllerProfile, 0);
                break;
            case 1:
                Menu_OpenDialog(&player->view5DC->messageList, &g_playerDeathDialogs[1], player, player->controllerProfile, 0);
                break;
            case 2:
                Menu_OpenDialog(&player->view5DC->messageList, &g_playerDeathDialogs[2], player, player->controllerProfile, 0);
                break;
            case 3:
                Menu_OpenDialog(&player->view5DC->messageList, &g_playerDeathDialogs[3], player, player->controllerProfile, 0);
                break;
            }
        }
        if (g_gameSettings.counters.enabled != 0 && player->profile->bossKind == 0 && player->profile->active != 0) {
            active = 0;
            out = 0;
            leader = 0;
            for (i = 0; i < 8; i++) {
                other = Playerai_GetPlayerByIndex(&g_playerViewRenderContext, i);
                if (other != 0) {
                    if (other->profile->active != 0) {
                        active++;
                        if (other->health == 0) {
                            out++;
                        }
                    }
                    if (other->profile->character == 14) {
                        leader = other;
                    }
                }
            }
            if (out == active) {
                if (g_gameSettings.counters.m_nTalsetLives == 2 && leader->health == 0) {
                    for (i = 0; i < 8; i++) {
                        other = Playerai_GetPlayerByIndex(&g_playerViewRenderContext, i);
                        if (other != 0 && other->profile->active != 0) {
                            Player_PlacePlayerForRound(other);
                        }
                    }
                }
                if (g_gameSettings.counters.m_nTalsetLives < 3) {
                    Player_PlacePlayerForRound(leader);
                }
            }
        }
    } else if (player->view5DC != 0) {
        if (player->respawnHealth != 0) {
            Menu_OpenDialog(&player->view5DC->messageList, g_playerRespawnCountDialog_de, player, player->controllerProfile, 0);
        } else {
            Menu_OpenDialog(&player->view5DC->messageList, g_playerRespawnDialog, player, player->controllerProfile, 0);
        }
    }
}



/**
 * Plays a scripted camera sequence for a player when the world, player and model allow it.
 * @behavior Refuses when world visibility is enabled, sequenceFlags has 0x8000, there are 2 or more players, the type
 * is 12, or the model record forbids it (0x1000000, or 0x80000 except types 20, 30, 40). Stores the result in
 * shortSequenceState. If allowed, type 50 saves view bytes, and the track is requested for g_playerSequenceActor.
 * In all cases copies the scale of actor definition 3141, when found, into the player.
 * @param playerActor Player with the model pointer, view and scale.
 * @param bodyActor Not used.
 * @param sequenceType Cinema track type.
 */
void Playerai_TryStartPlayerSequence(Player *playerActor, void *bodyActor, s32 sequenceType)
{
    s32 enabled;
    u32 resource_flags;
    void *resource;
    s32 i;

    enabled = 1;
    resource_flags = 0;

    if (playerActor->model14 != 0) {
        resource = Scene_GetModelRecordByIndexPointer(&g_world, (u16 *)playerActor->model14);
        if (resource != 0) {
            resource_flags = ((Character *)(resource))->resourceFlagBits;
        }
    }

    if (g_world.visibilityEnabled != 0) {
        enabled = 0;
    }
    if (playerActor->sequenceFlags & 0x8000) {
        enabled = 0;
    }
    if (g_world.visibilityEnabled != 0) {
        enabled = 0;
    }
    if (g_playerCount >= 2) {
        enabled = 0;
    }
    if (sequenceType == 12) {
        enabled = 0;
    }
    if (playerActor->sequenceFlags & 0x8000) {
        enabled = 0;
    }
    if (resource_flags & 0x1000000) {
        enabled = 0;
    }
    if ((resource_flags & 0x80000) &&
        (sequenceType != 20) && (sequenceType != 40) && (sequenceType != 30)) {
        enabled = 0;
    }

    playerActor->shortSequenceState = enabled;
    if (enabled != 0) {
        if (sequenceType == 50) {
            void *data;

            data = playerActor->view;
            g_playerSequenceCompletionPending = 1;
            if (data != 0) {
                for (i = 0; i < 4; i++) {
                    g_playerSequenceSavedViewBytes[i] = playerActor->view5DC->clearColor[i];
                }
            }
        }
        g_playerSequenceWindowEnabled = 0;
        g_playerSequenceActor = playerActor;
        CCinema_RequestTrackWithCallbacks(sequenceType, 0, (VoidCallback)&g_playerSequenceCallbacks);
    }

    resource = Scene_FindActorDefinition(&g_world, -1, 3141);
    if (resource != 0) {
        playerActor->scale.x = ((Character *)(resource))->scaleX;
        playerActor->scale.y = ((Character *)(resource))->scaleY;
        playerActor->scale.z = ((Character *)(resource))->scaleZ;
    }
}

typedef struct { f32 x, y, z; } Position;
/* A travel waypoint: where the player ends up, the arc height of the trip, and its duration in 15-frame units. */
#include "Ai/player_layouts.h"


/**
 * Flies a player along an arc to a travel target while turning to the travel heading.
 * @behavior Updates view angles. With a target in effectModel, advances travelElapsed, turns heading and
 * actorParts[1].yaw toward modelDistance by the shorter way, and while elapsed is below duration times 15 sets
 * previousPosition on a parabola from effectPosition to the target. Without a target or when time is up, enters
 * state 2.
 * @param player Travelling player.
 * @param body Body passed to the view update and state change.
 */
void Playerai_UpdateTravelSequence(Player *player, void *body) {
    f32 yaw, targetYaw, distance, otherDistance, alternate, duration, t;
    CVector3 pos;
    Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    if (((struct RegionSet *)player->effectModel) != 0) {
        player->travelElapsed += g_frameElapsedTime;
        yaw = player->heading;
        targetYaw = player->modelDistance;
        if (targetYaw != yaw) {
            Graphu64_WrapPeriodicValue(&yaw);
            Graphu64_WrapPeriodicValue(&targetYaw);
            if (yaw > targetYaw) {
                alternate = targetYaw + g_playerTravelPositiveYawPeriod;
                if (alternate - yaw < yaw - targetYaw) targetYaw = alternate;
            } else {
                alternate = targetYaw - g_playerTravelNegativeYawPeriod;
                if (yaw - alternate < targetYaw - yaw) targetYaw = alternate;
            }
            if (targetYaw > yaw) {
                yaw += (targetYaw - yaw) * g_playerTravelYawRiseScale;
                if (targetYaw < yaw) yaw = targetYaw;
            } else {
                yaw -= (yaw - targetYaw) * g_playerTravelYawFallScale;
                if (yaw < targetYaw) yaw = targetYaw;
            }
            Graphu64_WrapPeriodicValue(&yaw);
        }
        player->actorParts[1].yaw = yaw;
        player->heading = yaw;
        duration = (f32)(((struct RegionSet *)player->effectModel)->jumpPadTime * 15);
        if (player->travelElapsed < duration) {
            t = player->travelElapsed / duration;
            pos.x = player->effectPosition.x + (((struct RegionSet *)player->effectModel)->jumpPadEnd.x - player->effectPosition.x) * t;
            pos.z = player->effectPosition.z + (((struct RegionSet *)player->effectModel)->jumpPadEnd.z - player->effectPosition.z) * t;
            pos.y = player->effectPosition.y + (((struct RegionSet *)player->effectModel)->jumpPadEnd.y - player->effectPosition.y) * t + ((struct RegionSet *)player->effectModel)->jumpPadHeight * ((t - t * t) * g_playerTravelArcHeightScale);
            player->previousPosition = pos;
            return;
        }
    }
    Player_SetPlayerState(player, body, 2);
}

/**
 * Runs one frame of riding a mount: steering with gait sway, charge input, thrust, shake and seat offset.
 * @behavior Eases body heading and lean from the stick and a ride wave and updates view angles. Input 0x8 requests
 * mount state 46 and sets speed. Accumulated travel past a threshold damps speed (except in state 46) and shakes the
 * view. Applies one of two thrust tables by speed sign, and for kind810 310 computes a rotated seat offset.
 * @param player Riding player; mount MUST NOT be NULL.
 * @param body Body with heading and position.
 */
void Playerai_UpdateMountedMovement(Player *player, Player *body) {
    Matrix rotation;
    LevelActor *mount;
    CVector3 *offset;
    SharedMovement *movement;
    f32 wave, yaw, unit, forward, side, bump, result, force, absolute, sway, rawForward, rawSide, time;
    mount = player->mount;
    wave = Math_Cosf(player->rideWaveTime*g_playerRideWaveFrequency);
    wave = (((wave+g_playerRideWaveInputOffset)*g_playerRideWaveInputScale+g_playerRideWaveOutputOffset)*g_playerRideWaveOutputScale);
    time = player->rideWaveTime;
    sway = player->steer; sway *= wave;
    time += g_frameElapsedTime;player->rideWaveTime = time;
    unit = g_playerRideYawScale;
    yaw = body->heading;
    sway *= unit;force = yaw+sway;
    Graphu64_EaseValueToward(&body->heading, force, 0.9f);
    yaw = ((yaw-body->heading)+player->steer*g_playerRideSteeringScale)*unit;
    Graphu64_EaseValueToward(&player->lean, yaw, 0.1f);
    Player_UpdateViewAngles(player, body, &g_playerRideViewAngleParameters);
    offset = 0;
    if (player->buttonHistory[1]&8) {
        Actor_RequestActorState(mount, &mount->behaviorFlags, 46);
        player->rideLiftTimer = g_playerRideDefaultLift;
        player->stick = g_playerRideInitialSpeedHalf+g_playerRideInitialSpeedHalf;
    }
    absolute = player->stick;
    bump = player->rideBumpDistance;
    if (absolute<0.0f)absolute = -absolute;
    side = 2.0f*player->lateralSpeed;
    if (side<0.0f ? -side<absolute : side<absolute) {
        rawForward = player->stick;
        if (rawForward<0.0f)result = bump-rawForward;
        else result = bump+rawForward;
    } else {
        rawSide = 2.0f*player->lateralSpeed;
        if (rawSide<0.0f)result = bump-rawSide;
        else result = bump+rawSide;
    }
    player->rideBumpDistance = result;
    if (g_playerRideBumpThreshold<result) {
        player->rideBumpDistance = result-g_playerRideBumpThreshold;
        if (mount->animationMarker != 46) {
            player->stick *= g_playerRideSpeedDamping;
            player->lateralSpeed *= g_playerRideSpeedDamping;
        }
        forward = player->stick;
        if (forward<0.0f)force = -forward*g_playerRideReverseShakeScale;
        else force = forward*g_playerRideForwardShakeScale;
        if (g_playerRideShakeMaximum<force)force = g_playerRideShakeMaximum;
        if (player->storage)Gsky_StartScaledShake(player->storage, 0.0f, force, 0.0f, g_playerRideShakeDuration, 1,
            body->pos);
    }
    if (0.0f<player->stick)Player_UpdateGroundThrustAndBoost(player, body, ((struct SharedMovement *)&g_playerRideMovementParameters));
    else Player_UpdateGroundThrustAndBoost(player, body, ((struct SharedMovement *)&g_playerRideMovementParameters + 1));
    forward = player->stick;
    if (forward<0.0f ? g_playerRideReverseLiftThreshold < -forward : g_playerRideForwardLiftThreshold < forward)player->rideLiftTimer =
        g_playerRideRaisedLift;
    if (player->kind810 == 310) {
        offset = &g_playerRideOffset;
        __builtin_memcpy(&player->offset, &g_playerRideBaseOffset, sizeof(g_playerRideBaseOffset));
    }
    if (offset) {
        BuildYawMatrix(&rotation, body->heading);
        Graphu64_TransformPoint(&rotation, offset, &(*(CVector3 *)&player->sideOffset));
        Graphu64_ScaleVector(&(*(CVector3 *)&player->sideOffset), &(*(CVector3 *)&player->sideOffset), 10.24f);
    }
}

/* Runs a player's hold on a carried object: while the player has a view, one frame in five
   on average it tints the view through Gsky_StartFade_PlayeraiInitializeplayerhealth with a random alpha below 7.5 and plays effect
   g_frontendScreenStatus at the view's position; the hold time counts down by the frame time g_frameElapsedTime,
   and once it runs out or the hold flag is clear the player drops flag 0x800000, is released
   through Player_SetPlayerState, and lets go of the object through Barrel_FillDamagePacket_PlayeraiInitializeplayerhealth (flags 0x30200 when
   the object is a carried actor with option 0x200, 0x4600 otherwise) before forgetting it and applying
   the result through Playerai_ApplyDamagePacket. */




/**
 * Keeps a player held by an actor until its timer ends, then releases and damages it.
 * @behavior With a view, about one frame in five flashes the screen and starts an emitter. Counts down
 * actorParts[0].holdTime; at expiry or zero health clears actorParts[0].flags 0x800000, enters state 2, clears held and
 * applies damage from the holder: 0x30200 if its options have 0x200, else 0x4600, with damage flags 128.
 * @param player Held player; held MUST NOT be NULL.
 * @hazard When held is not a type 1 actor with flags 0x300000, the local owner pointer is NULL and owner->options
 * is still read.
 */
void Playerai_UpdateHazardDamage(Player *player) {
    Slot hit;
    GameplayCamera *view;
    Player *owner;
    f32 alpha;
    s32 level;

    if (player->view5DC != 0 && 80.0f < Graphu64_RandomFloat(100.0f)) {
        view = player->view5DC;
        alpha = Graphu64_RandomFloat(7.5f);
        level = (u32) alpha;
        Gsky_StartFade(view, 0xFF, 0xFF, 0, 0, (u8) level, 3, 7);
        Gsky_StartEmitter(&g_frontendScreenStatus, 0.0f, 204.79999f, 0.0f, 512.0f, 0, view->position);
    }
    player->actorParts[0].holdTime -= g_frameElapsedTime;
    if (player->actorParts[0].holdTime <= 0.0f || player->health == 0) {
        owner = 0;
        if (player->held->kind == 1 && (player->held->actorParts[0].flags & 0x300000)) {
            owner = player->held;
        }
        player->actorParts[0].flags &= ~0x800000;
        Player_SetPlayerState(player, player, 2);
        if (owner->flags & 0x200) {
            Barrel_FillDamagePacket(&hit, player->held, 0x30200, 25.599998f, 128, 0);
        } else {
            Barrel_FillDamagePacket(&hit, player->held, 17920, 25.599998f, 128, 0);
        }
        player->held = 0;
        Playerai_ApplyDamagePacket(player, &player->actorParts[0].behaviorFlags, &hit);
    }
}




/**
 * Turns a player's body toward an auto aim target while alternate fire is held.
 * @behavior Updates view angles. When overlay is set and Playerai_ComputeAimRotation finds a target within the
 * distance limit whose sweep is clear or hits the target, eases body yaw to the target's horizontal angle, adding a
 * period to one angle to avoid turning the long way.
 * @param player Player facing the target.
 * @param body Body whose yaw is turned.
 */
void Playerai_UpdateTargetFacing(void *player, void *body) {
    CQuatern aimRotation;
    Shared_Quad aimWords;
    CVector3 toTarget;
    void *aimTarget;
    f32 targetAngle;
    f32 *position;
    f32 comparisonAngle;

    Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    if (((Player *)player)->overlay != 0) {
        aimRotation = Playerai_ComputeAimRotation(player, &aimTarget, (CVector3 *)&aimWords);
        if (aimTarget != 0) {
            position = &((Player *)player)->pos.x;
            if (!(((f32 *)&g_playerTargetFacingDistanceLimits)[1] < Graphu64_GetPointDistance(position, &((LevelActor *)aimTarget)->position0.x))) {
                if (CCollision_SweepPoint(player, ((Player *)player)->pos,
                                     ((LevelActor *)aimTarget)->position0,
                                     &g_particleCollisionProbeResult) == 0 ||
                    g_collisionCurrentActor->instance0 == aimTarget) {
                    Graphu64_SubtractVectors(&toTarget, &((LevelActor *)aimTarget)->position0, (CVector3 *)position);
                    targetAngle = Graphu64_GetHorizontalAngle(&toTarget);
                    Graphu64_WrapPeriodicValue(&targetAngle);
                    Graphu64_WrapPeriodicValue(&((LevelActor *)body)->yaw);
                    comparisonAngle = ((LevelActor *)body)->yaw;
                    if (g_playerTargetFacingPositiveWrapThreshold < comparisonAngle) {
                        if (targetAngle < g_playerTargetFacingNegativeWrapThreshold) {
                            targetAngle += g_playerTargetFacingYawPeriod;
                        } else {
                            goto positive;
                        }
                    } else {
positive:
                        comparisonAngle = targetAngle;
                        if (g_playerTargetFacingTurnThreshold < comparisonAngle &&
                            ((LevelActor *)body)->yaw < g_playerTargetFacingBodyYawThreshold) {
                            ((LevelActor *)body)->yaw =
                                ((LevelActor *)body)->yaw + g_playerTargetFacingBodyYawPeriod;
                        }
                    }
                    Graphu64_EaseValueToward(&((LevelActor *)body)->yaw, targetAngle, g_playerTargetFacingEaseRate);
                }
            }
        }
    }
}


/* Spawn definition of a player model: starting health and spawn position. */
typedef struct PlayerModelDefinition {
    u8 header[0x18];
    s32 startHealth;
    u8 body[0xE0];
    CVector3 spawnPosition;
} PlayerModelDefinition;

/**
 * Looks up an actor definition in g_world by kind and id.
 * @behavior Calls Scene_FindActorDefinition and casts the result to a player model definition.
 * @param kind Definition kind, or -1 as passed for the generic fallback.
 * @param id Definition id, or -1 as passed for the generic fallback.
 * @return The definition, or NULL when the lookup finds none.
 */
static inline PlayerModelDefinition *findModel(s32 kind, s32 id) {
    return (PlayerModelDefinition *)Scene_FindActorDefinition(&g_world, kind, id);
}
/**
 * Computes the health a player starts with.
 * @behavior In an enabled mode with an enabled profile, characters 11 and 12 get 0x19000 and 13 and 14 get 76800;
 * otherwise uses the definition's startHealth shifted by 8. Adds g_characterHealthBonuses[slot] for a human when
 * controllerMode is 1.
 * @param player Player with definition and profile set.
 * @return Health in 24.8 fixed point.
 */
static inline s32 startHealth(Player *player) {
    s32 health;
    s8 kind;
    if (g_gameSettings.counters.enabled && player->profile->bossKind != 0) {
        kind = player->profile->character;
        if (kind == 11) health = 0x19000;
        else if (kind == 12) health = 0x19000;
        else if (kind == 14) health = 76800;
        else if (kind == 13) health = 76800;
        else health = ((PlayerModelDefinition *)player->definition)->startHealth << 8;
    } else {
        health = ((PlayerModelDefinition *)player->definition)->startHealth << 8;
    }
    if (g_gameSettings.controllerMode == 1 && player->computer == 0) health += g_characterHealthBonuses[player->slot].value;
    return health;
}
/**
 * Binds a player to its model definition and sets its body scale and starting health.
 * @behavior Looks up kind 11 by player->state (id 19 for a frag tag carrier), falling back to (11, -1) and (-1, -1),
 * stores definition and scale, then writes health and actorParts[0].active: 2560 for a frag tag carrier, else the
 * starting health, also setting playerId to -1.
 * @param player Player to initialize.
 * @hazard The result of the last fallback lookup is dereferenced without a NULL check.
 * @note The frag tag path returns before playerId is written.
 */
void Playerai_InitializePlayerHealth(Player *player) {
    PlayerModelDefinition *model;
    s32 id;
    id = player->state;
    if (g_gameSettings.counters.m_bFragTagOn && player->profile->bonus == 1) id = 19;
    model = findModel(11, id);
    if (model == 0) {
        model = findModel(11, -1);
        if (model == 0) model = findModel(-1, -1);
    }
    player->definition = model;
    player->scale.x = model->spawnPosition.x;
    player->scale.y = model->spawnPosition.y;
    player->scale.z = model->spawnPosition.z;
    if (g_gameSettings.counters.m_bFragTagOn && player->profile->bonus != 0) {
        player->health = 2560;
        player->actorParts[0].active = 2560;
        return;
    }
    player->health = startHealth(player);
    player->actorParts[0].active = startHealth(player);
    *(s8 *)&player->playerId = -1;
}

/**
 * Allocates one zeroed block holding the player records and their AI records and links them.
 * @behavior Allocates from the resource cache, stores handle, count and players in the list, clears both arrays and
 * points each player's controller at its AI record.
 * @param list List that receives the allocation.
 * @param count Number of players.
 * @hazard The allocation result is not checked for NULL.
 */
void Player_AllocPlayerList(PlayerList *list, int count) {
    int playerSize = count * sizeof(Player);
    int stateSize = count * sizeof(Brain);
    char *states;
    struct CacheResourceNode *handle;
    int i;

    handle = Cache_AllocateResource(0, playerSize + stateSize, 35, s_playersText);
    list->handle = (void **)handle;
    list->count = count;
    list->players = handle->data;
    states = (char *)list->players + playerSize;
    XPlus_FillMemory(list->players, 0, playerSize);
    XPlus_FillMemory(states, 0, stateSize);
    for (i = 0; i < count; i++) {
        list->players[i].controller = (struct AiController *)(states + i * sizeof(Brain));
    }
}

/* Updates every player in a world for one frame unless the game state g_gameplayRoundState is 8 or 11: turns
   the world's spin by 5 degrees, then for each player in the list runs its body
   through ContPad_BuildControllerState (restoring the frame time g_frameElapsedTime it may change), its team logic through
   Playerai_BuildEyeMarkerTransform when either team rule is set, its controls through Player_UpdateBodyMovementAndActions unless input is
   frozen by g_simpleObjectPauseState, and its camera through Player_UpdatePlayerCamera_PlayerBuildplayerviewtransform; a second pass opens the pause menu
   through Cinema_RequestSequenceFade for a paused player or one whose controller asks while a menu is
   possible, or otherwise starts the in-game menu for a live player with a view not already showing
   one (unless the match forbids it), before the match end check Playerai_UpdateRoundLimits and the world updates
   Player_UpdateFragTagSelection and Player_ReleaseWaitingPlayer run and the frame time is restored. */



/**
 * Runs the per-frame update of every player, the pause triggers and the round rules.
 * @behavior Does nothing in round states 8 and 11. Advances world->spin by 5 (mod 360); for each player builds
 * controller state, builds eye markers in team modes, updates movement unless the clock is paused and updates the
 * camera. Then handles sequence skip and the pause frontend on start, updates round limits, frag tag selection and
 * waiting players, and restores g_frameElapsedTime.
 * @param world World with the player list and spin counter.
 */
void Player_UpdateWorldPlayers(struct WorldWeaponsUpdateWorldPlayers *world) {
    f32 frameTime;
    Player *player;
    CGameStatus *rules;

    if (g_gameplayRoundState.state != 11 && g_gameplayRoundState.state != 8) {
        frameTime = g_frameElapsedTime;
        world->spin += 5;
        if (world->spin >= 360) {
            world->spin = 0;
        }
        rules = &g_gameplayRoundState.rules;
        for (player = ((Shared_MenuData *)world)->transientPlayers; player != 0; player = player->next) {
            ContPad_BuildControllerState((struct ControllerInput *)player->tuning, (Player *)player);
            g_frameElapsedTime = frameTime;
            if (rules->teams != 0 || rules->m_bCTFOn != 0) {
                Playerai_BuildEyeMarkerTransform(player);
            }
            if (g_gameSession.clockPaused == 0) {
                Player_UpdateBodyMovementAndActions(player);
            }
            Player_UpdatePlayerCamera(player, player);
        }
        for (player = ((Shared_MenuData *)world)->transientPlayers; player != 0; player = player->next) {
            if (Cinema_IsSequenceActive() != 0 && (player->actionFlags & 0x8000)) {
                Cinema_RequestSequenceFade();
            } else if (Control_IsStartPressed(player->controllerProfile) != 0) {
                if (Cinema_IsSequenceActive() != 0 || Cinema_HasSequenceResource() != 0) {
                    Cinema_RequestSequenceFade();
                } else if (Tsmos_IsFrontendActive() == 0 && Menu_CountLiveNodes(&g_matchEndingTeamWheelClose) == 0 && player->health != 0
                           && player->view5DC != 0 && player->view5DC->messageList.flag == 0
                           && ((&((MenuWeaponsUpdateWorldPlayers *)&g_matchEndingTeamWheelClose)->rules)->locked == 0 || ((MenuWeaponsUpdateWorldPlayers *)&g_matchEndingTeamWheelClose)->allowed == 0)) {
                    ((MenuWeaponsUpdateWorldPlayers *)&g_matchEndingTeamWheelClose)->open = 1;
                    SoundElement_EnableMusicGainOverride();
                    SoundElement_DisablePeriodicSound();
                    TeamSelect_EmptyWeaponWheelHook(&((Player *)player)->weaponWheel);
                    player->hudMovers[4].handle = -1;
                    player->hudMovers[5].handle = -1;
                    Frontend_OpenGameplayFrontend();
                }
            }
        }
        Playerai_UpdateRoundLimits(world);
        Player_UpdateFragTagSelection(world);
        Player_ReleaseWaitingPlayer(world);
        g_frameElapsedTime = frameTime;
    }
}


/**
 * Builds the world orientation of a player from its view angles, sway and base orientation.
 * @behavior Combines pitch (pitchOffset + sway[0] - pitchBias), yaw (heading + kickYaw + sway[1]), the player's
 * orientation and roll (lean + sway[2]) into one quaternion. Uses g_turretAimSine as scratch.
 * @param player Player whose angles are read.
 * @param output Receives the orientation.
 */
void Player_BuildPlayerOrientation(Player *player, CQuatern *output)
{
    CQuatern pitchRotation;
    CQuatern yawRotation;
    CQuatern rollRotation;
    CQuatern orientation;
    CQuatern pitchYaw;
    CQuatern oriented;
    f32 pitch, yaw, roll, scale, heading;
    f32 rollAngle, pitchAngle, yawAngle;
    pitch = player->pitchOffset + player->sway[0] - player->pitchBias;
    yaw = player->kickYaw + player->sway[1];
    roll = player->lean + player->sway[2];
    heading = player->heading;
    scale = 0.5f;
    rollAngle = roll * scale;
    orientation = player->orientation;
    g_turretAimSine = Gu_Sinf(rollAngle);
    rollRotation.x = 0.0f;
    rollRotation.y = 0.0f;
    rollRotation.z = g_turretAimSine;
    rollRotation.w = Math_Cosf(rollAngle);
    pitchAngle = pitch * scale;
    g_turretAimSine = Gu_Sinf(pitchAngle);
    pitchRotation.x = g_turretAimSine;
    pitchRotation.y = 0.0f;
    pitchRotation.z = 0.0f;
    pitchRotation.w = Math_Cosf(pitchAngle);
    yawAngle = (heading + yaw) * scale;
    g_turretAimSine = Gu_Sinf(yawAngle);
    yawRotation.x = 0.0f;
    yawRotation.y = g_turretAimSine;
    yawRotation.z = 0.0f;
    yawRotation.w = Math_Cosf(yawAngle);
    MultiplyQuaternions(&pitchYaw, &pitchRotation, &yawRotation);
    MultiplyQuaternions(&oriented, &pitchYaw, &orientation);
    MultiplyQuaternions(output, &rollRotation, &oriented);
}


/**
 * Builds the camera matrix at a player's eye from its view angles and position.
 * @behavior Eye height is baseHeight + cameraOffset - crouchDepth, at least 40.96. Composes view rotation (pitch,
 * yaw, roll with sway), the height lift, the player's orientation and the position including sideOffset and
 * forwardOffset. Uses g_turretAimSine as scratch.
 * @param player Player whose view is built.
 * @param out Receives the 4x4 transform.
 */
void Player_BuildPlayerViewTransform(Player *player, f32 out[4][4])
{
    CQuatern pitchRotation;
    CQuatern yawRotation;
    CQuatern rollRotation;
    CQuatern orientation;
    CQuatern pitchYaw;
    CQuatern rotation;
    f32 viewRotation[4][4];
    f32 lift[4][4];
    f32 bodyRotation[4][4];
    f32 placement[4][4];
    f32 lifted[4][4];
    f32 oriented[4][4];
    f32 eyeHeight, height, pitch, yaw, roll, x, y, z, scale, heading;
    f32 rollAngle, pitchAngle, yawAngle;
    eyeHeight = player->baseHeight + player->cameraOffset - player->crouchDepth;
    pitch = player->pitchOffset + player->sway[0] - player->pitchBias;
    yaw = player->kickYaw + player->sway[1];
    roll = player->lean + player->sway[2];
    x = player->pos.x + player->sideOffset;
    z = player->pos.z + player->forwardOffset;
    heading = player->heading;
    y = player->pos.y;
    height = (eyeHeight < 40.96f) ? 40.96f : eyeHeight;
    scale = 0.5f;
    rollAngle = roll * scale;
    orientation = player->orientation;
    g_turretAimSine = Gu_Sinf(rollAngle);
    rollRotation.x = 0.0f;
    rollRotation.y = 0.0f;
    rollRotation.z = g_turretAimSine;
    rollRotation.w = Math_Cosf(rollAngle);
    pitchAngle = pitch * scale;
    g_turretAimSine = Gu_Sinf(pitchAngle);
    pitchRotation.x = g_turretAimSine;
    pitchRotation.y = 0.0f;
    pitchRotation.z = 0.0f;
    pitchRotation.w = Math_Cosf(pitchAngle);
    yawAngle = (heading + yaw) * scale;
    g_turretAimSine = Gu_Sinf(yawAngle);
    yawRotation.x = 0.0f;
    yawRotation.y = g_turretAimSine;
    yawRotation.z = 0.0f;
    yawRotation.w = Math_Cosf(yawAngle);
    MultiplyQuaternions(&pitchYaw, &pitchRotation, &yawRotation);
    MultiplyQuaternions(&rotation, &rollRotation, &pitchYaw);
    MatrixFromQuaternion(&rotation, viewRotation);
    Graphu64_BuildTranslationMatrix(lift, 0.0f, height, 0.0f);
    MatrixFromQuaternion(&orientation, bodyRotation);
    Graphu64_MultiplyAffineMatrices(lifted, viewRotation, lift);
    Graphu64_MultiplyAffineMatrices(oriented, lifted, bodyRotation);
    Graphu64_BuildTranslationMatrix(placement, x, y, z);
    Graphu64_MultiplyAffineMatrices(out, oriented, placement);
}




/**
 * Adds stun time to a player, up to 75, unless it is protected.
 * @behavior Ignored for zero amount, stun already at 75, damageCooldown, the Bastille shield or reactionFlags 0x8000.
 * Adds amount times 15 to cooldown, requests state 2 on the weapon part, cancels alternate fire (entering state 2 if
 * alive), clears actorParts[0].flags 0x01000000 and starts or refreshes the screen effect on the player's view.
 * @param player Player to stun.
 * @param amount Stun in units of 15 cooldown time.
 * @note In VERSION_DE and VERSION_EU_X the shield also requires a nonzero controls->team.
 * @note The fade's last colour argument is cooldown - 22.5 cast through u32, which is negative for small stuns.
 */
void Playerai_ApplyStun(Player *player, f32 amount) {
    CGameStatus *counters;
    f32 stun;

    if (amount != 0.0f && !(75.0f <= player->cooldown) && !(player->damageCooldown > 0.0f)
        && !((counters = &g_gameSettings.counters)->enabled != 0
#if defined(VERSION_DE) || defined(VERSION_EU_X)
            && player->profile->bossKind != 0
#endif
            && player->profile->character == 11 && counters->m_nBastilleShield > 0)
        && !(player->reactionFlags & 0x8000)) {
        stun = player->cooldown + amount * 15.0f;
        if (75.0f < stun) {
            stun = 75.0f;
        }
        player->cooldown = stun;
        Actor_RequestActorState(&player->actorParts[1], &player->actorParts[1].behaviorFlags, 2);
        if (player->overlay != 0) {
            if (player->health != 0) {
                Player_SetPlayerState(player, player, 2);
            }
            player->overlay = 0;
            player->overlayState = 0;
        }
        player->actorParts[0].flags &= ~0x01000000;
        if (player->view5DC != 0) {
            if (player->view5DC->fadeEnabled == 0) {
                Gsky_StartFade(player->view5DC, 128, 0, 0, 250, (u8) (u32) Graphu64_RandomFloat(7.5f), 0,
                              (u8) (u32) ((player->cooldown * 0.06666667f - 1.5f) * 15.0f));
            } else {
                player->view5DC->fadeEnabled = 3;
                player->view5DC->fadeBlue = (u32) player->cooldown;
            }
        }
    }
}

/* Draws the marker over a player that is alive: loads the player's matrix from its table at
   0x1640 (the first entry while Tsmos_IsFrontendActive reports a shared view, otherwise the entry for the current
   view g_lightingBufferIndex), sets the render and geometry modes, fills the five vertices of a green pyramid in
   g_playerAimMarkerVertices and emits them with its four triangles. Adapted from Player_DrawRedMarkerPrism with the pyramid, the
   colour and the matrix selection changed. */




/* Scales damage by ownership and player state and suppresses friendly damage when configured. */




/**
 * Finds which of five teams has the most kills.
 * @behavior Sums each active player's kills[] against the other 7 slots into its profile's team total and picks the
 * highest, keeping the lowest team index on a tie.
 * @param game Player pool with the active list and player array.
 * @return Team index 0 to 4; 0 also when no kills exist or as soon as any player has team 0xFF.
 */
s32 Playerai_FindHighestScoringPlayerIndex(struct CPlayerPool_t *game) {
    s32 total0;
    s32 total1;
    s32 total2;
    s32 total3;
    s32 total4;
    char *player;
    char *stats;
    s32 self;
    s32 other;
    s32 best;
    s32 leader;

    total4 = 0;
    total3 = 0;
    total2 = 0;
    total1 = 0;
    total0 = 0;
    for (player = game->m_ActiveList.head; player != 0; player = (char *)((struct Player *)(player))->next) {
        self = (u32) (player - game->m_Players) / 5864;
        for (other = 0; other < 8; other++) {
            if (other == self) {
                continue;
            }
            stats = (char *)((struct Player *)(player))->profile;
            switch (((PlayerSettings *)(stats))->team) {
            case 0xFF:
                return 0;
            case 0:
                total0 += ((PlayerSettings *) stats)->whoIKilled[other];
                break;
            case 1:
                total1 += ((PlayerSettings *) stats)->whoIKilled[other];
                break;
            case 2:
                total2 += ((PlayerSettings *) stats)->whoIKilled[other];
                break;
            case 3:
                total3 += ((PlayerSettings *) stats)->whoIKilled[other];
                break;
            case 4:
                total4 += ((PlayerSettings *) stats)->whoIKilled[other];
                break;
            }
        }
    }
    do {
        best = leader = -1;
    } while (0);
    if (best < total0) {
        best = total0;
        leader = 0;
    }
    if (best < total1) {
        best = total1;
        leader = 1;
    }
    if (best < total2) {
        best = total2;
        leader = 2;
    }
    if (best < total3) {
        best = total3;
        leader = 3;
    }
    if (best < total4) {
        best = total4;
        leader = 4;
    }
    return leader;
}

/**
 * Converts a base voice sound id into the variant for the player's model or character.
 * @behavior Adds an offset: for the frag tag model by m_nFragTagSkin, for the two ids before g_fragTagModelId 400 and
 * 1000, otherwise by profile->character. An out of range skin or character is reset to 0 in place.
 * @param player Player whose model and profile are read.
 * @param baseSoundId Sound id of the base variant.
 * @return The base id plus the offset.
 */
s32 Playerai_SelectCharacterSound(struct Player *player, s32 baseSoundId) {
    s32 *types = &g_fragTagModelId;
    u16 type = player->objectId;
    char *state;
    s32 offset;

    if (type == types[0]) {
        switch (g_gameSettings.counters.m_nFragTagSkin) {
        case 0:
            offset = 1300;
            break;
        case 1:
            offset = 1500;
            break;
        case 2:
            offset = 1400;
            break;
        default:
            g_gameSettings.counters.m_nFragTagSkin = 0;
            offset = 1300;
            break;
        }
    } else if (type == types[-2]) {
        offset = 400;
    } else if (type == types[-1]) {
        offset = 1000;
    } else {
        state = (char *)player->profile;
        switch (((PlayerSettings *)(state))->character) {
        default:
            ((PlayerSettings *)(state))->character = 0;
        case 0:
            offset = 0;
            break;
        case 1:
            offset = 1100;
            break;
        case 2:
            offset = 200;
            break;
        case 3:
            offset = 300;
            break;
        case 4:
            offset = 1200;
            break;
        case 5:
            offset = 100;
            break;
        case 6:
            offset = 600;
            break;
        case 7:
            offset = 900;
            break;
        case 8:
            offset = 800;
            break;
        case 9:
        case 15:
            offset = 700;
            break;
        case 10:
            offset = 500;
            break;
        case 11:
            offset = 1600;
            break;
        case 12:
            offset = 1700;
            break;
        case 13:
        case 16:
            offset = 1800;
            break;
        case 14:
            offset = 1900;
            break;
        }
    }
    return baseSoundId + offset;
}

/**
 * Draws the green translucent pyramid marker of a living player.
 * @behavior When alive is nonzero, loads markers[0] while the frontend is active or markers[g_lightingBufferIndex]
 * otherwise, rewrites the five vertices of g_playerAimMarkerVertices and appends four triangles.
 * @param player Player with the marker matrices.
 */
void Playerai_DrawAimMarker(Player16C0 *player) {
    s32 green;
    s32 alpha;

    if (((Player *)player)->health != 0) {
        if (Tsmos_IsFrontendActive() != 0) {
            gSPMatrix(g_displayListCursor++, (uintptr_t) &player->markers[0], G_MTX_LOAD);
        } else {
            gSPMatrix(g_displayListCursor++, (uintptr_t) &player->markers[g_lightingBufferIndex], G_MTX_LOAD);
        }
        gDPPipeSync(g_displayListCursor++);
        Geometry_InvalidateMaterialKeys();
        Geometry_SetModePreset(14);
        Geometry_SetCombineMode(28);
        green = 200;
        alpha = 150;
        gSPGeometryMode(g_displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN | 0x80, 0);
        gSPGeometryMode(g_displayListCursor++, 0, G_SHADE | G_SHADING_SMOOTH);
        g_playerAimMarkerVertices[0].x = 0;
        g_playerAimMarkerVertices[0].y = 0;
        g_playerAimMarkerVertices[0].z = 0;
        g_playerAimMarkerVertices[0].flag = 0;
        g_playerAimMarkerVertices[0].s = 0;
        g_playerAimMarkerVertices[0].t = 0;
        g_playerAimMarkerVertices[0].r = 0;
        g_playerAimMarkerVertices[0].g = green;
        g_playerAimMarkerVertices[0].b = 0;
        g_playerAimMarkerVertices[0].a = alpha;
        g_playerAimMarkerVertices[1].x = 20;
        g_playerAimMarkerVertices[1].y = 40;
        g_playerAimMarkerVertices[1].z = 20;
        g_playerAimMarkerVertices[1].flag = 0;
        g_playerAimMarkerVertices[1].s = 0;
        g_playerAimMarkerVertices[1].t = 0;
        g_playerAimMarkerVertices[1].r = 0;
        g_playerAimMarkerVertices[1].g = green;
        g_playerAimMarkerVertices[1].b = 0;
        g_playerAimMarkerVertices[1].a = alpha;
        g_playerAimMarkerVertices[2].x = -20;
        g_playerAimMarkerVertices[2].y = 40;
        g_playerAimMarkerVertices[2].z = 20;
        g_playerAimMarkerVertices[2].flag = 0;
        g_playerAimMarkerVertices[2].s = 0;
        g_playerAimMarkerVertices[2].t = 0;
        g_playerAimMarkerVertices[2].r = 0;
        g_playerAimMarkerVertices[2].g = green;
        g_playerAimMarkerVertices[2].b = 0;
        g_playerAimMarkerVertices[2].a = alpha;
        g_playerAimMarkerVertices[3].x = -20;
        g_playerAimMarkerVertices[3].y = 40;
        g_playerAimMarkerVertices[3].z = -20;
        g_playerAimMarkerVertices[3].flag = 0;
        g_playerAimMarkerVertices[3].s = 0;
        g_playerAimMarkerVertices[3].t = 0;
        g_playerAimMarkerVertices[3].r = 0;
        g_playerAimMarkerVertices[3].g = green;
        g_playerAimMarkerVertices[3].b = 0;
        g_playerAimMarkerVertices[3].a = alpha;
        g_playerAimMarkerVertices[4].x = 20;
        g_playerAimMarkerVertices[4].y = 40;
        g_playerAimMarkerVertices[4].z = -20;
        g_playerAimMarkerVertices[4].flag = 0;
        g_playerAimMarkerVertices[4].s = 0;
        g_playerAimMarkerVertices[4].t = 0;
        g_playerAimMarkerVertices[4].r = 0;
        g_playerAimMarkerVertices[4].g = green;
        g_playerAimMarkerVertices[4].b = 0;
        g_playerAimMarkerVertices[4].a = alpha;
        gSPVertex(g_displayListCursor++, (u32) g_playerAimMarkerVertices, 5, 0);
        gSP1Triangle(g_displayListCursor++, 0, 1, 2, 0);
        gSP1Triangle(g_displayListCursor++, 0, 1, 4, 0);
        gSP1Triangle(g_displayListCursor++, 0, 2, 3, 0);
        gSP1Triangle(g_displayListCursor++, 0, 3, 4, 0);
    }
}

/**
 * Resolves who dealt a damage packet and rescales or cancels its damage accordingly.
 * @behavior Takes the source's linked player, a projectile owner (or its linked player for object 1036), or the
 * damaged player when there is no source. Scales self hits from own projectiles, scales damage from computer players
 * by difficulty (invalid values reset to 0), and zeroes same-team damage in team play when multiplayerRuleBytes[0]
 * is 0 and either side is human.
 * @param damagedPlayer Player taking the damage.
 * @param damagePacket Packet whose amount is modified in place.
 * @note Self and sourceless damage credit the damaged player, so the same-team test also zeroes it for humans.
 */
void Playerai_CreditDamageSource(Player *damagedPlayer, TransientPlayerDamagePacket *damagePacket) {
    f32 damageScale;
    f32 scaledDamage;
    u8 sourceKind;
    u8 difficulty;
    Player *damageSource;
    Player *projectileOwner;
    Player *creditedPlayer;

    damageSource = damagePacket->source;
    creditedPlayer = 0;
    if (damageSource != 0) {
        sourceKind = damageSource->kind;
        if (sourceKind != 1) {
            if (sourceKind == 2) {
                projectileOwner = damageSource->actorParts[0].projectileOwner;
                if ((projectileOwner != 0) && (projectileOwner->kind == 1)) {
                    if (projectileOwner->actorParts[0].flags & 0x300000) {
                        creditedPlayer = projectileOwner;
                        if (creditedPlayer == damagedPlayer) {
                            damagePacket->amount =
                                (s32) ((f32) damagePacket->amount * g_playerDamageFixedPointScale * g_playerDamageBaseScale * g_playerDamageDifficultyScale);
                        }
                    } else if (projectileOwner->objectId == 1036) {
                        creditedPlayer = projectileOwner->actorParts[0].linkedPlayer;
                    }
                }
            }
        } else if (damageSource->actorParts[0].flags & 0x300000) {
            creditedPlayer = damageSource->actorParts[0].linkedPlayer;
        }
    } else {
        creditedPlayer = damagedPlayer;
    }
    if (creditedPlayer != 0) {
        if (creditedPlayer->computer != 0) {
            difficulty = creditedPlayer->profile->difficulty;
            switch (difficulty) { /* irregular */
            case 2:
                break;
            default:
                creditedPlayer->profile->difficulty = 0U;
                /* fallthrough */
            case 0:
                scaledDamage = (f32) damagePacket->amount * g_playerDamagePrimaryFixedPointScale;
                scaledDamage *= g_playerDamagePrimaryModeScale;
                damagePacket->amount = (s32) (scaledDamage * g_playerDamageAndDistanceConstants);
                break;
            case 1:
                scaledDamage = (f32) damagePacket->amount * g_playerDamageSecondaryFixedPointScale;
                scaledDamage *= g_playerDamageSecondaryModeScale;
                damagePacket->amount = (s32) (scaledDamage * g_playerDamageAndDistanceConstants);
                break;
            }
        }
        { CGameStatus *state = (&g_gameSettings.counters);
        if ((state->teams != 0)
                && (g_gameSettings.multiplayerRuleBytes[0] == 0)
                && ((creditedPlayer->computer == 0) || (damagedPlayer->computer == 0))
                && (damagedPlayer->profile->team == creditedPlayer->profile->team)) {
            damagePacket->amount = 0;
        }}
    }
}

/**
 * Advances the pose matrix buffers of every active player before the frame is built.
 * @behavior Marks the pool resource in use, then for each active player rotates the buffers of the body and
 * actorParts[1], calls Playerai_DrawCachedModelAndShadow without shadow and, when g_gameSettings.local is set,
 * builds the animated pose.
 * @param playerPool Player pool with the active list.
 */
void Playerai_RotatePlayerPoseBuffers(struct CPlayerPool_t *playerPool) {
    void *node;
    struct Shared_Game *settings;

    if (*(void **)playerPool != 0) {
        Cache_MarkResourceInUse(0, *(void **)playerPool);
    }

    node = playerPool->m_ActiveList.head;
    if (node != 0) {
        settings = &g_gameSettings;
        do {
            Gobjinst_RotatePoseMatrixBuffers(node);
            Gobjinst_RotatePoseMatrixBuffers(&((struct Player *)(node))->actorParts[1]);
            Playerai_DrawCachedModelAndShadow(node, 0);
            if (settings->local != 0) {
                Gobjinst_BuildAnimatedPose(node, 1);
            }
            node = ((struct Player *)(node))->next;
        } while (node != 0);
    }
}

/**
 * Registers the interactable players in the world's per-frame object lists.
 * @behavior Zeroes eyeHeight of both parts of each active player. When InstHdr_CanActorReceiveInteraction accepts it,
 * appends the player to two world lists, with limits of 512 and 128 entries.
 * @param playerPool Player pool with the active list.
 * @param world World that owns the two lists and their counts.
 */
void Playerai_UpdatePlayerRenderResources(struct CPlayerPool_t *playerPool, void *world) {
    void *node;
    int scale;
    s32 count1;
    s32 count2;

    node = playerPool->m_ActiveList.head;
    if (node != 0) {
        do {
            ((Player *)(node))->actorParts[0].eyeHeight = 0;
            ((Player *)(node))->actorParts[1].eyeHeight = 0;
            if (InstHdr_CanActorReceiveInteraction(node) != 0) {
                if (node) {
                    count1 = ((IntegerStateB4C *)(world))->itemCount1;
                } else {
                    count1 = ((IntegerStateB4C *)(world))->itemCount1;
                }
                if (count1 != 512) {
                    scale = 4;
                    ((ControllerProfile *)(((s32)world + count1 * scale)))->effectPool.free.tail = node;
                    ((IntegerStateB4C *)(world))->itemCount1 = count1 + 1;
                }
                count1 = 2888;
                count2 = ((IntegerStateB4C *)world)->itemCount2;
                if (count2 != 128) {
                    ((IntegerStateB4C *)world)->secondItemSlots[count2] = node;
                    ((IntegerStateB4C *)world)->itemCount2 = count2 + 1;
                }
            }
            node = ((Player *)(node))->next;
        } while (node != 0);
    }
}

/**
 * Draws the player bodies visible to one view, omitting the view's own player in first person.
 * @behavior Inside a model batch, calls Player_DrawPlayerModel for each listed player unless its view is this view,
 * bobSuppressed is not 1 and cinema sequence flag two is clear.
 * @param world World with the player list.
 * @param view View being drawn.
 */
void Playerai_DrawPlayersForCamera(void *world, void *view) {
    Shared_MenuData *object;
    GameplayCamera *argument;
    PlayerViewListNode *cur;

    Geometry_BeginModelBatch();
    object = world;
    cur = object->transientPlayers;
    if (cur != 0) {
        do {
            argument = view;
            if (cur->record.view != view ||
                argument->bobSuppressed == 1 ||
                Cinema_IsSequenceFlagTwoSet() != 0) {
                Player_DrawPlayerModel(cur, view);
            }
            cur = (PlayerViewListNode *)cur->record.next;
        } while (cur != 0);
    }
    Geometry_FlushModelBatch();
}

/**
 * Draws the first person weapon of the player that owns a view.
 * @behavior For each listed player with this view, when bobSuppressed is 0 and its model is not the frag tag model,
 * calls Player_DrawHeldWeapon.
 * @param world World with the player list.
 * @param view View being drawn.
 * @note In VERSION_US_REV1 nothing is drawn unless g_playerViewRenderingEnabled is nonzero.
 */
void Playerai_DrawViewPlayer(void *world, void *view) {
    Shared_MenuData *object;
    GameplayCamera *argument;
    PlayerViewRenderListNode *viewPlayer;

#if defined(VERSION_US_REV1)
    if (g_playerViewRenderingEnabled != 0) {
        object = world;
        object = world;
    viewPlayer = object->transientPlayers;
        if (viewPlayer != 0) {
            do {
                argument = view;
                if (viewPlayer->record.view == view &&
                    argument->bobSuppressed == 0 &&
                    viewPlayer->record.objectId != g_fragTagModelId) {
                    Player_DrawHeldWeapon(viewPlayer, view);
                }
                viewPlayer = (PlayerViewRenderListNode *)viewPlayer->record.next;
            } while (viewPlayer != 0);
        }
    }
#else
    object = world;
    viewPlayer = object->transientPlayers;
    if (viewPlayer != 0) {
        do {
            argument = view;
            if (viewPlayer->record.view == view &&
                argument->bobSuppressed == 0 &&
                viewPlayer->record.objectId != g_fragTagModelId) {
                Player_DrawHeldWeapon(viewPlayer, view);
            }
            viewPlayer = (PlayerViewRenderListNode *)viewPlayer->record.next;
        } while (viewPlayer != 0);
    }
#endif
}

/**
 * Sets up a view's projection and draws the HUD of the player using it.
 * @behavior Calls Gsky_LoadProjectionMatrix, then Player_DrawHeadsUpDisplay for each player whose camera is the
 * entity.
 * @param roundContext Round with the player list.
 * @param entity Camera being drawn.
 * @note In VERSION_US_REV1 nothing happens unless g_playerViewRenderingEnabled is nonzero.
 */
void Playerai_UpdateViewPlayerProjection(void *roundContext, void *entity) {
    Round *round = roundContext;
    Player *viewPlayer;

#if defined(VERSION_US_REV1)
    if (g_playerViewRenderingEnabled != 0) {
#endif
        Gsky_LoadProjectionMatrix(entity);
        viewPlayer = ((Shared_MenuData *)round)->transientPlayers;
        if (viewPlayer != 0) {
            do {
                if (viewPlayer->camera == entity) {
                    Player_DrawHeadsUpDisplay(viewPlayer, entity);
                }
                viewPlayer = viewPlayer->next;
            } while (viewPlayer != 0);
        }
#if defined(VERSION_US_REV1)
    }
#endif
}

/**
 * Draws the match countdown on a view.
 * @behavior Forwards both arguments to Player_DrawMatchCountdown.
 * @param roundContext First argument of Player_DrawMatchCountdown, which does not use it.
 * @param viewState View the countdown is drawn on.
 */
void Playerai_DrawViewMatchCountdown(void *roundContext, void *viewState) { Player_DrawMatchCountdown(roundContext, viewState); }

/**
 * Gives the head of the player list for iteration.
 * @behavior Reads the head field of the context.
 * @param world Context holding the list.
 * @return Address of the first player, or 0 when the list is empty.
 */
int Playerai_GetFirstPlayer(void *world) {
    Context *context = world;
    return (int)context->head;
}

/**
 * Finds the player currently carrying the frag tag marker.
 * @behavior Returns nothing while frag tag is on and m_FragTagFlipTimer is nonzero; otherwise scans the list for
 * profile->bonus equal to 1.
 * @param context Context with the player list head.
 * @return The first such player, or NULL.
 */
void *Playerai_FindTransientPlayer(struct Context *context) {
    CGameStatus *base = (&g_gameSettings.counters);
    Player *record;

    if (base->m_bFragTagOn != 0 && base->m_FragTagFlipTimer != 0) {
        return 0;
    }
    record = (void *)context->head;
    if (record != 0) {
        do {
            if (record->profile->bonus == 1) {
                return record;
            }
            record = record->next;
        } while (record != 0);
    }
    return 0;
}

/**
 * Finds the player closest to a world point.
 * @behavior Compares squared distances of all listed players, alive or not, against the limit
 * (&g_playerDamageAndDistanceConstants)[1].
 * @param world World with the player list.
 * @param point Point to measure from.
 * @return The nearest player inside the limit, or NULL.
 */
void *Playerai_FindNearestPlayer(void *world, CVector3 point) {
    f32 nearestDistanceSquared;
    PlayerPositionListNode *candidatePlayer;
    void *result;
    f32 dx, dy, dz, distSq;

    Shared_MenuData *object;

    nearestDistanceSquared = (&g_playerDamageAndDistanceConstants)[1];
    object = world;
    candidatePlayer = object->transientPlayers;
    result = 0;
    if (candidatePlayer != 0) {
        do {
            dx = candidatePlayer->record.pos.x - point.x;
            dx = dx * dx;
            dy = candidatePlayer->record.pos.y - point.y;
            dy = dy * dy;
            dz = candidatePlayer->record.pos.z - point.z;
            dz = dz * dz;
            distSq = (dx + dy) + dz;
            if (distSq < nearestDistanceSquared) {
                nearestDistanceSquared = distSq;
                result = candidatePlayer;
            }
            candidatePlayer = (PlayerPositionListNode *)candidatePlayer->record.next;
        } while (candidatePlayer != 0);
    }
    return result;
}

/**
 * Finds the closest player with health, ignoring one player.
 * @behavior Compares squared distances against g_playerNearestLiveDistanceLimit.
 * @param context Context with the player list head.
 * @param position Point to measure from.
 * @param excludedPlayer Player to skip; may be any pointer not in the list.
 * @return The nearest qualifying player, or NULL.
 */
void *Playerai_FindNearestLivePlayer(struct Context *context, CVector3 position, void *excludedPlayer) {
    f32 nearestDistanceSquared;
    Player *actor;
    void *nearestPlayer;
    f32 dx, dy, dz, distSq;

    nearestDistanceSquared = g_playerNearestLiveDistanceLimit;
    actor = (void *)context->head;
    nearestPlayer = 0;
    if (actor != 0) {
        do {
            if (actor->health != 0 && actor != excludedPlayer) {
                dx = ((LevelActor *)actor)->position0.x - position.x;
                dx = dx * dx;
                dy = ((LevelActor *)actor)->position0.y - position.y;
                dy = dy * dy;
                dz = ((LevelActor *)actor)->position0.z - position.z;
                dz = dz * dz;
                distSq = (dx + dy) + dz;
                if (distSq < nearestDistanceSquared) {
                    nearestDistanceSquared = distSq;
                    nearestPlayer = actor;
                }
            }
            actor = actor->next;
        } while (actor != 0);
    }
    return nearestPlayer;
}

/**
 * Converts a player record address into its array index.
 * @behavior Divides the byte offset from m_Players by the 5864 byte record size.
 * @param world Player pool holding the array base.
 * @param playerAddress Address of a record in that array.
 * @return The index of the record.
 * @hazard The address is not range checked.
 */
s32 Player_GetPlayerIndex(void *world, unsigned int playerAddress)
{
    struct CPlayerPool_t *playerPool = world;
  return (playerAddress - (u32)playerPool->m_Players) / 5864;
}

/**
 * Finds the player that owns a given controller.
 * @behavior Compares each listed player's controller with the given one.
 * @param object Round with the player list.
 * @param controller Controller to match.
 * @return The player, or NULL.
 */
void *Playerai_FindPlayerByController(char *object, struct ControllerProfile *controller) {
    Round *round = (Round *)object;
    Player *record = (Player *)((Shared_MenuData *)round)->transientPlayers;
    if (record != 0) {
        do {
            if (record->controllerProfile == controller) {
                return record;
            }
            record = record->next;
        } while (record != 0);
    }
    return 0;
}

/**
 * Returns the player at a position in the list.
 * @behavior Walks the list, only for indices below 8.
 * @param world Context with the player list head.
 * @param playerIndex Zero based list position.
 * @return The player, or NULL for an index of 8 or more or beyond the end of the list.
 */
void *Playerai_GetPlayerByIndex(void *world, u32 playerIndex) {
    Player *actor;
    s32 currentPlayerIndex;

    actor = 0;
    currentPlayerIndex = 0;
    if (playerIndex < 8U) {
        actor = ((struct Context *)world)->head;
        if (actor != 0) {
            do {
                if (currentPlayerIndex == (s32)playerIndex) {
                    return actor;
                }
                actor = actor->next;
                currentPlayerIndex += 1;
            } while (actor != 0);
        }
    }
    return actor;
}

/**
 * Returns the nth player that owns a screen view.
 * @behavior Counts, in list order, players whose camera exists and has messageList.flag equal to 0.
 * @param context Context with the player list head.
 * @param viewPlayerIndex Zero based index among those players, below 8.
 * @return The player, or NULL when there is none.
 */
void *Playerai_GetPlayerByViewIndex(struct Context *context, u32 viewPlayerIndex) {
    void *result;
    void *playerView;
    s32 currentViewIndex;

    result = 0;
    currentViewIndex = 0;
    if (viewPlayerIndex < 8U) {
        result = context->head;
        if (result != 0) {
            do {
                playerView = ((Player *)result)->camera;
                if (playerView != 0 && ((GameplayCamera *)playerView)->messageList.flag == 0) {
                    if (currentViewIndex == (s32) viewPlayerIndex) {
                        return result;
                    }
                    currentViewIndex += 1;
                }
                result = ((Player *)result)->next;
            } while (result != 0);
        }
    }
    return result;
}

/**
 * Starts the round end once a player has flagged it and nothing blocks it.
 * @behavior Refuses during a cinema sequence or its window, with a frozen world, or unless counters state is 0 and
 * elapsed is nonzero. Counts profiles with roundFlags[1] equal to 1 and, if any, sets state to 1 and elapsed to 0.
 * @param forcePlayerList Player list to scan.
 * @return 1 when the round end was started, otherwise 0.
 */
int Playerai_BeginRoundEnd(char *forcePlayerList) {
    Player *p;
    int count;
    CGameStatus *roundCounters;
    CGameStatus *t;

    if (Cinema_IsSequenceInWindow() != 0 || Cinema_IsSequenceActive() != 0 || g_world.frozen != 0) {
        return 0;
    }
    t = &g_gameSettings.counters;
    if (t->state != 0 || t->elapsed == 0) {
        return 0;
    }
    count = 0;
    for (p = (Player *)((Shared_MenuData *)forcePlayerList)->transientPlayers; p != 0; p = p->next) {
        if (p->profile->roundFlags[1] == 1) {
            count++;
        }
    }
    if (count <= 0) {
        return 0;
    }
    roundCounters = &g_gameSettings.counters;
    roundCounters->state = 1;
    roundCounters->elapsed = 0;
    return 1;
}

/**
 * Ends the running round and puts every player into the round end state.
 * @behavior Does nothing unless counters elapsed and state are both 0. Sets controller mode 0. In team play sets
 * round to 1 and enters state 21 only if round was 0; otherwise sets elapsed to 1 and enters state 21. Then raises
 * g_playerRoundEndSignal and sets playerStateDirty to 0 and roundFlags[1] on every player.
 * @param roundContext Round with the player list.
 */
void Playerai_EndRound(void *roundContext) {
    CGameStatus *state;
    Round *round = roundContext;
    Node_Weapons_EndRound *node;

    state = &g_gameSettings.counters;
    if ((state->elapsed != 0) || (state->state != 0)) {
        return;
    }

    Control_SetControllerMode(0);
    if (state->teams != 0) {
        if (state->round == 0) {
            state->round = 1;
            node = (Node_Weapons_EndRound *)((Shared_MenuData *)round)->transientPlayers;
            while (node != 0) {
                Player_SetPlayerState(node, node, 21);
                node = (Node_Weapons_EndRound *)node->record.next;
            }
        }
    } else {
        state->elapsed = 1;
        node = (Node_Weapons_EndRound *)((Shared_MenuData *)round)->transientPlayers;
        while (node != 0) {
            Player_SetPlayerState(node, node, 21);
            node = (Node_Weapons_EndRound *)node->record.next;
        }
    }

    g_playerRoundEndSignal.value = 1;
    node = (Node_Weapons_EndRound *)((Shared_MenuData *)round)->transientPlayers;
    while (node != 0) {
        node->record.playerStateDirty = 0;
        node->record.profile->roundFlags[1] = 1;
        node = (Node_Weapons_EndRound *)node->record.next;
    }
}

/**
 * Finds the first player holding or assigned the frag tag marker.
 * @behavior Matches profile->bonus equal to 1 or profile->assigned equal to 1.
 * @param object Context with the player list head.
 * @return The player, or NULL.
 */
void *Playerai_FindPlayerWithMarker(char *object) {
    Player *record = (void *)((struct Context *)object)->head;
    while (record != 0) {
        PlayerSettings *nested = record->profile;
        if (nested->bonus == 1 ||
            (u8)nested->assigned == 1) {
            return record;
        }
        record = record->next;
    }
    return record;
}

/**
 * Stops all rumble on every player's controller.
 * @behavior For each player frees the controller's rumble pool nodes and clears its `pakAmount`.
 * @param object Context with the player list head.
 * @hazard Each player's controller pointer is used without a NULL check.
 */
void Playerai_ResetPlayerControllers(struct Context *object) {
    Player *record = (void *)object->head;
    if (record != 0) {
        do {
            Rumble_FreeAllPoolNodes(&(record->controllerProfile)->effectPool);
            (record->controllerProfile)->pakAmount = 0;
            record = record->next;
        } while (record != 0);
    }
}

/**
 * Applies one time scale to every player.
 * @behavior Writes the timeScale field of each listed player.
 * @param object Menu data block with the player list.
 * @param timeScale Factor to store.
 */
void Playerai_SetAllPlayerTimeScales(char *object, f32 timeScale) {
    Shared_MenuData *object_record = (void *)object;
    PlayerTimeScaleListNode *record = object_record->transientPlayers;
    if (record != 0) {
        do {
            record->record.damageCooldown = timeScale;
            record = (PlayerTimeScaleListNode *)record->record.next;
        } while (record != 0);
    }
}

/**
 * Counts the human players whose sixth ammo entry is nonzero.
 * @behavior Scans the list for ammo[5] != 0 with computer == 0.
 * @param context Context with the player list head.
 * @return The number of matching players.
 */
s32 Playerai_CountLocalActivePlayers(struct Context *context) {
    Player *record = (void *)context->head;
    s32 count = 0;
    if (record != 0) {
        do {
            if (record->ammo[5] != 0 && record->computer == 0) {
                count += 1;
            }
            record = record->next;
        } while (record != 0);
    }
    return count;
}

/**
 * Stores a value in a record and marks when the same value is set again.
 * @behavior Sets flags to 1 when owner already equals the new value, then writes owner. The flag is never cleared
 * here.
 * @param record Record to change.
 * @param newValue Value to store in owner.
 */
void Playerai_SetTrackedRecordValue(PlayerHudEffect *record, int newValue) {
    if (record->owner == newValue) {
        record->flags = 1;
    }
    record->owner = newValue;
}

/**
 * Asks a running effect to end.
 * @behavior Changes state to 3 when it is neither 0 nor already 3.
 * @param effect Effect to stop.
 */
void Playerai_StopActiveEffect(PlayerHudEffect *effect) {
    s32 effectState = effect->flags;
    if (effectState != 0 && effectState != 3) {
        effect->flags = 3;
    }
}

/**
 * Animates the held weapon part and keeps it attached to the player.
 * @behavior Updates the actorParts[1] controller and, when not stunned, its root displacement, restoring
 * g_frameElapsedTime afterwards. Clears animationPending if the animation id changed, then copies position, yaw,
 * floor model and rotation from the player to the part.
 * @param player Player whose weapon part is updated.
 */
void Playerai_UpdateHeldWeaponPose(void *player) {
    LevelActor *base;
    s32 old_value;
    s32 new_value;
    f32 saved_value;

    base = &((Player *)player)->actorParts[1];
    old_value = ((Player *)player)->animation;
    saved_value = g_frameElapsedTime;
    base->renderFlags = 0x10;
    base->flags &= 0xFFFDFFFF;
    Gobjinst_UpdateActorController(base);
    if (((Player *)player)->cooldown <= 0.0f) {
        Gobjinst_UpdateActorRootDisplacement(base);
    }
    new_value = ((Player *)player)->animation;
    g_frameElapsedTime = saved_value;
    if (old_value != new_value) {
        ((LevelActor *)player)->animationPending = 0;
    }
    ((Player *)player)->actorParts[1].position0 = ((LevelActor *)player)->position0;
    ((Player *)player)->actorParts[1].yaw = ((LevelActor *)player)->yaw;
    ((Player *)player)->actorParts[1].region = ((LevelActor *)player)->region;
    ((Player *)player)->actorParts[1].rotation = ((LevelActor *)player)->rotation;
}

/**
 * Computes the remaining fade from a player's recovery time.
 * @behavior Returns 1 - min((recoveryTime - 285) / 15, 1), or 0 when collisionState is nonzero.
 * @param rampState Player with recoveryTime and collisionState.
 * @return 1 at recovery time 285 falling to 0 at 300 and beyond.
 * @note There is no upper clamp: recovery times below 285 give values above 1.
 */
f32 Playerai_GetSequenceFade(Player *rampState) {
    f32 value;
    f32 scaled;
    f32 initial;
    initial = rampState->recoveryTime - 285.0f;
    if (rampState->collisionState != 0) {
        value = 1.0f;
    } else {
        scaled = initial * 0.06666667f;
        if (scaled > 1.0f) {
            value = 1.0f;
        } else {
            value = scaled;
        }
    }
    return 1.0f - value;
}

/**
 * Selects the fire mode value of a weapon for the player's gear.
 * @behavior Returns weaponClass when gear is 1, otherwise alternateClass, from
 * g_weaponInfoByType[weaponId].
 * @param aimPlayer Player with the gear.
 * @param weaponId Weapon table index.
 * @return The selected fire mode value.
 * @hazard weaponId is not bounds checked.
 */
s32 Playerai_GetWeaponFireMode(AimPlayer *aimPlayer, s32 weaponId) {
    void *weaponInfo = g_weaponInfoByType[weaponId];
    if (aimPlayer->player.actorParts[1].gear == 1) {
        return (s32)((WeaponInfo *)weaponInfo)->weaponClass;
    }
    return (s32)((WeaponInfo *)weaponInfo)->alternateClass;
}

/**
 * Gives the ammo class a weapon uses with the player's current gear.
 * @behavior Reads weaponClass when gear is 1, otherwise alternateClass.
 * @param player Player with the gear.
 * @param weaponId Weapon table index.
 * @return The class id, or -1 when the weapon has none.
 * @hazard weaponId is not bounds checked.
 */
s32 Playerai_GetWeaponClassId(Player *player, s32 weaponId) {
    s16 *selectedClassEntry;
    WeaponInfo *weaponDefinition;

    weaponDefinition = g_weaponInfoByType[weaponId];
    if (player->actorParts[1].gear == 1) {
        selectedClassEntry = weaponDefinition->weaponClass;
    } else {
        selectedClassEntry = weaponDefinition->alternateClass;
    }
    if (selectedClassEntry != 0) {
        return *selectedClassEntry;
    }
    return -1;
}

/**
 * Gives the ammo the player has for a weapon.
 * @behavior Resolves the ammo class by gear and reads ammo[class]. Weapon 1 reports no count when owned.
 * @param actor Player whose ammo is read.
 * @param weaponId Weapon table index.
 * @return The ammo count, or -1 for owned weapon 1 or a weapon without an ammo class.
 * @hazard weaponId is not bounds checked.
 */
s32 Playerai_GetWeaponAmmo(void *actor, s32 weaponId) {
    s16 *selectedClassEntry;
    s32 ammoSlot;
    WeaponInfo *weapon;

    if ((weaponId == 1) && (((Player *)actor)->weaponSlots[1].owned != 0)) {
        return -1;
    }
    weapon = g_weaponInfoByType[weaponId];
    if (((Player *)actor)->actorParts[1].gear == 1) {
        selectedClassEntry = weapon->weaponClass;
    } else {
        selectedClassEntry = weapon->alternateClass;
    }
    if (selectedClassEntry != 0) {
        ammoSlot = *selectedClassEntry;
    } else {
        ammoSlot = -1;
    }
    if (ammoSlot != -1) {
        return ((Player *)actor)->ammo[ammoSlot];
    }
    return -1;
}

/**
 * Gives the HUD icon for the ammo of the selected weapon.
 * @behavior Resolves the ammo class of selectedAction by gear and looks it up in g_ammoClassIconIds.
 * @param player Player with the selected weapon.
 * @return The icon id, or -1 when the weapon has no ammo class.
 * @hazard selectedAction indexes the weapon table without a check, including the value -1.
 */
s32 Playerai_GetSelectedAmmoIcon(void *player) {
    s16 *selectedClassEntry;
    s32 ammoClassId;
    WeaponInfo *weapon;

    weapon = g_weaponInfoByType[((Player *)player)->selectedAction];
    if (((Player *)player)->actorParts[1].gear == 1) {
        selectedClassEntry = weapon->weaponClass;
    } else {
        selectedClassEntry = weapon->alternateClass;
    }
    if (selectedClassEntry != 0) {
        ammoClassId = *selectedClassEntry;
    } else {
        ammoClassId = -1;
    }
    if (ammoClassId != -1) {
        return g_ammoClassIconIds[ammoClassId];
    }
    return -1;
}

/**
 * Gives the health cap of a player for its character and mode.
 * @behavior In an enabled mode with an enabled profile, characters 11 and 12 cap at 0x19000 and 13 and 14 at 76800;
 * otherwise the definition health shifted by 8. Adds the slot bonus for a human when controllerMode is 1.
 * @param player Player with definition and profile set.
 * @return Maximum health in 24.8 fixed point.
 */
s32 Player_GetMaxHealth(void *player) {
    char *healthPlayer = (char *)player;
    s32 value;
    s8 type;

    if (g_gameSettings.counters.enabled != 0 && ((Player *) healthPlayer)->profile->bossKind != 0) {
        type = ((Player *) healthPlayer)->profile->character;
        if (type == 11) {
            value = 0x19000;
        } else if (type == 12) {
            value = 0x19000;
        } else if (type == 14) {
            value = 76800;
        } else if (type == 13) {
            value = 76800;
        } else {
            value = ((ActorHealthDefinition *)((Player *)healthPlayer)->definition)->health << 8;
        }
    } else {
        value = ((ActorHealthDefinition *)((Player *)healthPlayer)->definition)->health << 8;
    }
    if (g_gameSettings.controllerMode == 1 && ((Player *)(healthPlayer))->computer == 0) {
        value += g_characterHealthBonuses[((Player *)(healthPlayer))->slot].value;
    }
    return value;
}

/**
 * Gives how much of one ammo type a player may carry.
 * @behavior Outside controllerMode 1 returns the loadout capacity. In mode 1 returns the base table value plus, for
 * humans and slots 0 to 2, the character profile bonus.
 * @param player Player whose loadout and profile are read.
 * @param slot Ammo slot index, or -1 for none.
 * @return The capacity, or 0 for slot -1.
 * @hazard Other slot values are not bounds checked.
 */
int Player_GetAmmoCapacity(PlayerWeaponsGetAmmoCapacity *player, int slot) {
    int value;

    if (slot == -1) {
        return 0;
    }
    if (g_gameSettings.controllerMode != 1) {
        value = ((struct Character *)player->record.definition)->caps[slot];
    } else {
        value = g_baseAmmoCapacities[slot];
        if (player->record.computer == 0) {
            if (slot == 0) {
                value += g_localPlayerProfiles[player->record.slot].bonus0;
            } else if (slot == 1) {
                value += g_localPlayerProfiles[player->record.slot].bonus1;
            } else if (slot == 2) {
                value += g_localPlayerProfiles[player->record.slot].bonus2;
            }
        }
    }
    return value;
}

/**
 * Tests whether a player is below 100 health.
 * @behavior Compares health with 25600 (24.8 fixed point).
 * @param object Player to test.
 * @param choiceId Not used.
 * @return 1 when below, otherwise 0.
 */
int Playerai_IsHealthBelowThreshold(struct Player *object, s32 choiceId) {
    return object->health < 25600;
}

/**
 * Gives the eye reference height derived from an object's owner record.
 * @behavior Returns the owner height times g_playerOwnerHeightScale, or g_playerDefaultOwnerHeight without an owner.
 * @param actorObject Object with the owner pointer.
 * @return The height in world units.
 */
f32 Playerai_GetObjectOwnerHeight(void *actorObject) {
    struct EffectOwnerObject *object = actorObject;
    struct Desc *owner;

    owner = object->owner;
    if (owner != 0) {
        return owner->intelligence.collisionHeight * g_playerOwnerHeightScale;
    }
    return g_playerDefaultOwnerHeight;
}

/**
 * Gives an actor's height, with a fallback for actors without a definition.
 * @behavior Returns Gobjinst_GetActorHeight when definition is set, else g_playerUndefinedActorHeight.
 * @param actor Actor to measure.
 * @return The height in world units.
 */
f32 Playerai_GetDefinedActorHeight(LevelActor *actor) {
    if (actor->definition != 0) {
        return Gobjinst_GetActorHeight(actor);
    } else {
        return g_playerUndefinedActorHeight;
    }
}

/**
 * Teleports a player and its weapon part to a position and floor polygon.
 * @behavior Looks up the floor polygon, then writes position and floor to the player and actorParts[1], even when no
 * floor was found.
 * @param player Player to move.
 * @param newPosition Destination CVector3.
 * @return 1 when a floor polygon was found, otherwise 0.
 * @hazard Scene_FindFloorPolygon is called through a one argument cast; its point argument is never passed
 * explicitly and relies on the second argument register still holding newPosition.
 */
int Playerai_SetPositionAndFloor(void *player, void *newPosition) {
    struct Node75 *floor;
    CVector3 *src;
    src = newPosition;
    floor = ((struct Node75 *(*)(void *))Scene_FindFloorPolygon)(&g_world);
    ((LevelActor *)player)->position0 = *src;
    ((LevelActor *)player)->region = floor;
    ((Player *)player)->actorParts[1].position0 = *src;
    ((Player *)player)->actorParts[1].region = floor;
    return floor != 0;
}

/**
 * Plays a sound that follows the player in its primary voice slot.
 * @behavior Unless the world is frozen or the clock paused, stops firstHandle and stores a new spatial sound that
 * tracks the camera position, or the player position without a camera.
 * @param actor Player that emits the sound.
 * @param soundId Sound id.
 */
void Playerai_StartPrimaryAttachedSound(Player *actor, s32 soundId) {
    s32 viewAddress;
    void *soundPosition;

    viewAddress = (s32) actor->camera;
    if (viewAddress != 0) {
        soundPosition = (void *)((char *)&((GameplayCamera *)viewAddress)->position);
    } else {
        soundPosition = &actor->pos;
    }
    if (g_world.frozen == 0 && g_gameSession.clockPaused == 0) {
        SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), (void *)actor->firstHandle);
        actor->firstHandle = (void *)SoundVoicePool_PlaySpatialSound((void *)SoundVoicePool_GetGlobalState(), soundId, soundPosition, soundPosition, (s32)actor);
    }
}

/**
 * Silences the player's primary attached sound.
 * @behavior Stops the voice in firstHandle and clears the handle.
 * @param player Player whose sound stops.
 */
void Playerai_StopPrimaryAttachedSound(void *player) {
    SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), ((Player *) player)->firstHandle);
    ((Player *) player)->firstHandle = 0;
}

/**
 * Plays a sound that follows the player in its secondary voice slot.
 * @behavior Unless the world is frozen or the clock paused, stops secondHandle and stores a new spatial sound that
 * tracks the camera position, or the player position without a camera.
 * @param actor Player that emits the sound.
 * @param soundId Sound id.
 */
void Playerai_StartSecondaryAttachedSound(Player *actor, s32 soundId) {
    s32 viewAddress;
    void *soundPosition;

    if (g_world.frozen == 0 && g_gameSession.clockPaused == 0) {
        viewAddress = (s32) actor->camera;
        if (viewAddress != 0) {
            soundPosition = (void *)((char *)&((GameplayCamera *)viewAddress)->position);
        } else {
            soundPosition = &actor->pos;
        }
        SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), (void *)actor->secondHandle);
        actor->secondHandle = (void *)SoundVoicePool_PlaySpatialSound((void *)SoundVoicePool_GetGlobalState(), soundId, soundPosition, soundPosition, (s32)actor);
    }
}

/**
 * Silences the player's secondary attached sound.
 * @behavior Stops the voice in secondHandle and clears the handle.
 * @param player Player whose sound stops.
 */
void Playerai_StopSecondaryAttachedSound(void *player) {
    SoundVoicePool_StopNode(SoundVoicePool_GetGlobalState(), ((Player *) player)->secondHandle);
    ((Player *) player)->secondHandle = 0;
}

/**
 * Sends a player into state 16 with a parameter for it.
 * @behavior Stores transitionParameter, then calls Player_SetPlayerState with state 16.
 * @param player Player to change.
 * @param transitionParameter Value the state reads.
 */
void Playerai_StartTransitionState(void *player, s32 transitionParameter) {
    (((Player *) player)->transitionParameter) = transitionParameter;
    Player_SetPlayerState(player, player, 16);
}

/**
 * Sends a player into state 17 with the position it is to be reset to.
 * @behavior Copies the position into resetPosition, then calls Player_SetPlayerState with state 17.
 * @param actorObject Player to change.
 * @param newResetPosition Position to copy.
 */
void Player_SetPlayerResetPosition(void *actorObject, CVector3 *newResetPosition)
{
  Player *player = actorObject;
  void *positionRecord;
  player->resetPosition = *newResetPosition;
  positionRecord = actorObject;
  Player_SetPlayerState(positionRecord, positionRecord, 17);
}


/**
 * Converts a point from a player's view space to world space.
 * @behavior Uses the viewOrient matrix of transformOwner when set, otherwise builds the player's view transform.
 * @param player Player supplying the transform.
 * @param point Point transformed in place.
 */
void Player_TransformPointByViewOrOwnerMatrix(void *player, CVector3 *point) {
    CVector3 input;
    MatrixF matrix;
    CVector3 *input_ptr;
    MatrixF *matrix_ptr;

    Player *object = player;
    GameplayCamera *owner;

    input = *point;
    input_ptr = &input;
    matrix_ptr = object->transformOwner;

    if (matrix_ptr != 0) {
        owner = (void *)matrix_ptr;
        matrix_ptr = (MatrixF *)owner->viewOrient;
    } else {
        Player_BuildPlayerViewTransform(player, &matrix);
        matrix_ptr = &matrix;
    }
    Graphu64_TransformPoint(matrix_ptr, input_ptr, point);
}

/**
 * Raises the player's pendingBonus counter without letting it exceed 100.
 * @behavior Adds in 16 bits, then clamps the stored value to 100.
 * @param player Player whose counter changes.
 * @param increment Amount to add.
 * @note The sum wraps at 65536 before the clamp.
 */
void Playerai_AddCappedEventCounter(void *player, s32 increment) {
    u16 wrappedSum;
    u16 cappedCounter;
    wrappedSum = (((Player *) player)->pendingBonus) + increment;
    cappedCounter = wrappedSum;
    (((Player *) player)->pendingBonus) = wrappedSum;
    if ((u32) (cappedCounter & 0xFFFF) >= 101U) {
        cappedCounter = 100;
    }
    (((Player *) player)->pendingBonus) = cappedCounter;
}

/**
 * Gives the world position of a player's eye.
 * @behavior Builds the view transform and extracts its translation.
 * @param player Player whose view is built.
 * @param origin Receives three floats.
 */
void Player_GetPlayerViewTranslation(void *player, f32 *origin) {
    MatrixF viewTransform;
    Player_BuildPlayerViewTransform(player, &viewTransform);
    Graphu64_GetMatrixTranslation((char *)&viewTransform, origin);
}

/**
 * Tests whether a player is out of health.
 * @behavior Compares health with 0.
 * @param player Player to test.
 * @return 1 when health is 0, otherwise 0.
 */
int Playerai_IsPlayerInactive(struct Player *player) {
    return player->health == 0;
}

/**
 * Reports the player's alternate fire marker.
 * @behavior Returns the overlay word.
 * @param object Player to read.
 * @return Nonzero while alternate fire is held, otherwise 0.
 */
int Playerai_IsAlternateFireHeld(struct Player *object) {
    return object->overlay;
}

/**
 * Ends the particle emitters that belong to an actor.
 * @behavior Calls Particle_ReleaseOwnerEmitters on g_actorParticleEffectSystem.
 * @param actor Owning actor.
 */
void Player_ReleasePlayerParticleEmitters(void *actor) {
    Particle_ReleaseOwnerEmitters(&g_actorParticleEffectSystem[0], actor);
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))


/**
 * Orients and stores the matrix of a force marker on a surface.
 * @behavior Builds a matrix along the normal, places it 5.12 units off aimPosition, swaps up and forward and writes
 * transform1600. Compiled only outside VERSION_EU and VERSION_EU_X.
 * @param player Player that owns the marker.
 * @param attract Not used.
 * @param normal Surface normal.
 */
static inline void buildForceMarkerTransform(Player *player, s32 attract, CVector3 *normal) {
    Matrix matrix;
    CVector3 offset;
    BuildDirectionMatrix(&matrix, normal);
    Graphu64_ScaleVector(&offset, normal, 5.12f);
    Graphu64_AddVec3(&offset, &offset, &player->aimPosition);
    TranslateMatrix(&matrix, offset.x, offset.y, offset.z);
    SwapMatrixUpForward(&matrix);
    Graphu64_ConvertMatrixToFixed(&matrix, player->transform1600);
}
/**
 * Places a force marker at the aim point, or removes the one already placed.
 * @behavior Only when aimTarget is nonzero. With zoom above 0, clears it. Otherwise copies aimPoint, stores the mode,
 * sets the 150 unit timer and builds the marker matrix. Plays sound 1400 and posts the matching message when the
 * player has a camera. Not compiled in VERSION_EU and VERSION_EU_X.
 * @param player Player toggling the marker.
 * @param attract Nonzero for an attract marker, zero for repulse.
 */
void Playerai_ToggleForceMarker(Player *player, s32 attract) {
    void *screen;
    u8 *text;
    if (player->aimTarget != 0) {
        if (player->zoom > 0.0f) {
            player->zoom = 0;
            SoundElement_PlayFlatSound(1400);
            screen = player->camera;
            if (screen == 0) return;
            text = g_forceMarkerRemovedText;
        } else {
            player->aimPosition = player->aimPoint;
            player->zoomMode = attract;
            player->zoom = 150.0f;
            buildForceMarkerTransform(player, attract, &player->aimNormal);
            SoundElement_PlayFlatSound(1400);
            screen = player->camera;
            if (screen == 0) return;
            if (attract != 0) text = g_forceMarkerAttractText;
            else text = g_forceMarkerRepulseText;
        }
        Camera_PostScreenMessage((void *)&g_frontendScreenStatus, screen, text);
    }
}
#endif

/**
 * Finds the player whose force marker is closest to a point.
 * @behavior Considers players with nonzero actorState and zoom, comparing squared distance to aimPosition.
 * @param forcePlayerList Player list to scan.
 * @param position Point to measure from.
 * @return The owner of the nearest marker, or NULL when none is placed.
 */
void *Playerai_FindNearestForceMarker(void *forcePlayerList, void *position) {
    CVector3 markerDelta;
    Player *node;
    void *bestNode;
    f32 bestDist;
    f32 distSq;

    node = ((Shared_MenuData *)forcePlayerList)->transientPlayers;
    bestDist = 0.0f;
    bestNode = 0;
    if (node != 0) {
        do {
            if (node->actorState != 0 &&
                node->zoom != 0.0f) {
                Graphu64_SubtractVectors(&markerDelta, position, &node->aimPosition);
                distSq = markerDelta.x * markerDelta.x + markerDelta.y * markerDelta.y + markerDelta.z * markerDelta.z;
                if (bestNode == 0 || distSq < bestDist) {
                    bestNode = node;
                    bestDist = distSq;
                }
            }
            node = node->next;
        } while (node != 0);
    }
    return bestNode;
}

/**
 * Rebuilds the matrix of a player's force marker for a surface direction.
 * @behavior Builds a matrix along the direction, places it 5.12 units off aimPosition, swaps up and forward and
 * writes transform1600.
 * @param actorView Player that owns the marker.
 * @param markerContext Not used.
 * @param direction Surface direction.
 */
void Playerai_BuildForceMarkerTransform(char *actorView, s32 markerContext, CVector3 *direction) {
    Player *actor = (Player *)actorView;
    Matrix matrix;
    CVector3 offset;

    BuildDirectionMatrix(&matrix, direction);
    Graphu64_ScaleVector(&offset, direction, 5.12f);
    Graphu64_AddVec3(&offset, &offset, &actor->aimPosition);
    TranslateMatrix(&matrix, offset.x, offset.y, offset.z);
    SwapMatrixUpForward(&matrix);
    Graphu64_ConvertMatrixToFixed(&matrix, actor->transform1600);
}

/**
 * Tests whether a player has a live force marker.
 * @behavior Checks that the zoom timer is above 0.
 * @param object Player to test.
 * @return 1 when a marker exists, otherwise 0.
 */
int Playerai_HasForceMarker(char *object) {
    Player *actor = (void *)object;
    return actor->zoom > 0.0f;
}

/**
 * Queues the model of a player's force marker for drawing.
 * @behavior Uses model 3204 when forceMarkerModelSelector is nonzero, else 3205, and queues it with transform1600
 * when the model is found.
 * @param player Player that owns the marker.
 */
void Playerai_DrawForceMarker(char *player) {
    Player *object = (Player *)player;
    s32 index;

    if (object->forceMarkerModelSelector != 0) {
        index = Scene_FindModelIdIndex(&g_world, 3204);
    } else {
        index = Scene_FindModelIdIndex(&g_world, 3205);
    }
    if (index != -1) {
        Geometry_QueueDirectModel(Scene_GetIndexedModelResource(&g_world, index),
                      (s32)((Player *)player)->transform1600, (intptr_t)&g_defaultParticleLighting, 0, -1);
    }
}

/**
 * Cancels all damage over time effects on a player.
 * @behavior Zeroes m_FramesRemaining of the five timer slots.
 * @param player Address of the player record.
 */
void Playerai_ClearDamageTimers(s32 player) {
    s32 effectIndex;
    void *effectBase;
    effectIndex = 4;
    effectBase = player + 96;
    do {
        (((PlayerEffectTimerSet *) effectBase)->timers[0].m_FramesRemaining) = 0;
        effectIndex -= 1;
        effectBase -= sizeof(Timer);
    } while (effectIndex >= 0);
}

/**
 * Cancels all damage over time effects on a player, as done when it dies.
 * @behavior Zeroes m_FramesRemaining of the five timer slots.
 * @param playerAddress Address of the player record.
 */
void Playerai_ResetDamageTimers(s32 playerAddress) {
    s32 effectIndex;
    void *effectBase;
    effectIndex = 4;
    effectBase = playerAddress + 4 * sizeof(Timer);
    do {
        (((PlayerEffectTimerSet *) effectBase)->timers[0].m_FramesRemaining) = 0;
        effectIndex -= 1;
        effectBase -= sizeof(Timer);
    } while (effectIndex >= 0);
}

/* Starts a timer in the first of the object's five 24-byte slots whose remaining time is not
   positive: records the kind, target, a zero elapsed value and the tag, sets the duration to rate
   times g_playerDamageTimerDurationScale and the step to target over duration. */


/**
 * Starts a damage over time effect in a free timer slot.
 * @behavior Fills the first of five slots with no time left: source, total damage, zero issued, inflator flag,
 * duration of rate times g_playerDamageTimerDurationScale and damage per frame. Does nothing when all slots are busy.
 * @param obj Player record viewed as its timer set.
 * @param target Total damage to deal.
 * @param rate Duration before scaling; MUST NOT be 0.
 * @param kind Damage source address, stored for crediting.
 * @param tag Nonzero marks an inflator effect, which also feeds the reaction reserve.
 */
void Playerai_StartDamageTimer(PlayerEffectTimerSet *obj, float target, float rate, int kind, int tag) {
    int i;

    for (i = 0; i < 5; i++) {
        Timer *t = &obj->timers[i];
        if (t->m_FramesRemaining <= 0.0f) {
            t->kind = kind;
            t->m_TotalDamage = target;
            t->m_DamageIssued = 0.0f;
            t->m_bIsInflator = tag;
            t->m_FramesRemaining = rate * g_playerDamageTimerDurationScale;
            do {
                t->m_DamagePerFrame = target / t->m_FramesRemaining;
                return;
            } while (0);
        }
    }
}

/**
 * Lets a living player's reserve drift back to its resting value.
 * @behavior When health is nonzero, moves reserve toward g_playerReactionReserveTarget by
 * g_playerReactionReserveApproachRate.
 * @param player Player to update.
 */
void Playerai_UpdateReactionReserve(void *player) {
    if ((((Player *) player)->health) != 0) {
        (((Player *) player)->reserve) =
            Graphu64_ApproachValue((((Player *) player)->reserve),
            g_playerReactionReserveTarget, g_playerReactionReserveApproachRate);
    }
}


/**
 * Raises a player's reserve and damages the player when it reaches the maximum.
 * @behavior Adds the amount, clamped to gReactionReserveMaximum. At the maximum applies a packet of 0x40000 damage
 * with damage flags 128 from the source.
 * @param actorObject Player whose reserve rises.
 * @param amount Amount to add.
 * @param source Damage source recorded in the packet.
 */
void Playerai_AddReactionReserve(void *actorObject, f32 amount, void *source) {
    Shared_ReactionPlayer *actor = actorObject;
    Shared_ReactionInteraction packet;
    f32 value;
    f32 limited;
    value = actor->reserve + amount;
    limited = gReactionReserveMaximum;
    if (!(limited <= value)) {
        limited = value;
    }
    actor->reserve = limited;
    if (gReactionReserveMaximum <= limited) {
        Barrel_FillDamagePacket(&packet, (s32)source, 0x40000, 25.599998f, 128, 0);
        Playerai_ApplyDamagePacket((Shared_ReactionActor *)actor, &actor->damageState, &packet);
    }
}

/**
 * Arms the delayed effect of a source on a player and tells the victim about it.
 * @behavior Ignored while pending is nonzero. Plays sound 2885, sets pending and effectSource, and posts a start
 * message to the camera. For a player source (kind 1, flags 0x300000) also posts its name, formatted into
 * effectPayload, and a final message. Playerai_UpdateDelayedDamage deals the damage when pending runs out.
 * @param actor Player that receives the effect.
 * @param effectSource Source of the effect, may be NULL.
 * @note VERSION_EU and VERSION_EU_X pick the texts by settings language; other builds use entry 0.
 */
void Player_StartSourceEffect(void *actor, void *effectSource) {
    Player *state = actor;
    Player *source = effectSource;
    void *owner;
    void *payload;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    MenuMatchGlobals *game;
    MenuSettings *settings;
#endif

    if (state->pending != 0.0f) {
        return;
    }

    SoundElement_PlayFlatSound(2885);
    state->pending = g_playerSourceEffectDuration;
    state->effectSource = source;
    owner = state->camera;
    if (owner == 0) {
        return;
    }

#if defined(VERSION_EU) || defined(VERSION_EU_X)
    game = &g_frontendScreenStatus;
    settings = &game->settings;
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Camera_PostScreenMessage((ScreenMessageOwner *)game, owner, g_playerSourceEffectStartMessage[settings->language]);
#else
    Camera_PostScreenMessage((ScreenMessageOwner *)&g_frontendScreenStatus, owner, g_playerSourceEffectStartMessage[0]);
#endif
    if (source == 0) {
        return;
    }
    if (((LevelActor *)source)->kind != 1) {
        return;
    }
    if ((((LevelActor *)source)->flags & 0x300000) == 0) {
        return;
    }

    payload = state->effectPayload;
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Libc_FormatString(payload, g_playerSourceEffectOwnerFormatEuropean[settings->language],
#else
    Libc_FormatString(payload, g_playerSourceEffectOwnerFormatEuropean[0],
#endif
#else
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Libc_FormatString(payload, g_playerSourceEffectOwnerFormat[settings->language],
#else
    Libc_FormatString(payload, g_playerSourceEffectOwnerFormat[0],
#endif
#endif
                  source->profile->name);
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Camera_PostScreenMessage((ScreenMessageOwner *)game, state->camera, payload);
#else
    Camera_PostScreenMessage((ScreenMessageOwner *)&g_frontendScreenStatus, state->camera, payload);
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Camera_PostScreenMessage((ScreenMessageOwner *)game, state->camera, g_playerSourceEffectFinalMessageEuropean[settings->language]);
#else
    Camera_PostScreenMessage((ScreenMessageOwner *)&g_frontendScreenStatus, state->camera, g_playerSourceEffectFinalMessageEuropean[0]);
#endif
#else
#if defined(VERSION_EU) || defined(VERSION_EU_X)
    Camera_PostScreenMessage((ScreenMessageOwner *)game, state->camera, g_playerSourceEffectFinalMessage[settings->language]);
#else
    Camera_PostScreenMessage((ScreenMessageOwner *)&g_frontendScreenStatus, state->camera, g_playerSourceEffectFinalMessage[0]);
#endif
#endif
}




/**
 * Counts down a player's pending effect and deals its damage at expiry.
 * @behavior Subtracts g_frameElapsedTime from pending while positive. On reaching 0, unless settings flag 1 is set,
 * applies damage of actorParts[0].active plus 6400 with damage flags 0x4000 from effectSource.
 * @param player Player with the pending effect.
 * @note If settings flag 1 is set on the expiry frame the damage is dropped, not deferred.
 */
void Playerai_UpdateDelayedDamage(void *player) {
    Slot damage;
    f32 remainingDelay;
    f32 previousDelay;

    previousDelay = ((Player *)(player))->pending;
    if (previousDelay > 0.0f) {
        remainingDelay = previousDelay - g_frameElapsedTime;
        ((Player *)(player))->pending = remainingDelay;
        if ((remainingDelay <= 0.0f) && !(g_gameSettings.flags & 1)) {
            Barrel_FillDamagePacket(&damage,
                          (s32)((Player *)(player))->effectSource,
                          ((Player *)(player))->actorParts[0].active + 6400,
                          25.599998f, 0x4000, 0);
            Playerai_ApplyDamagePacket(player, &((Player *)(player))->actorParts[0].behaviorFlags, &damage);
        }
    }
}


/**
 * Tell whether the camera that follows the player has a menu open.
 * @behavior Reads the open menu count of the camera of the player. Writes nothing.
 * @param object Player record; MUST NOT be null. Its camera pointer may be null.
 * @return 1 when a camera exists and has an open menu, otherwise 0.
 */
int Playerai_HasActiveCamera(void *object) {
    Player *object_record = object;
    GameplayCamera *nested = object_record->camera;
    if (nested != 0) {
        return nested->messageList.flag != 0;
    }
    return 0;
}

/**
 * Tell whether the game session clock is paused.
 * @behavior Reads g_gameSession.clockPaused. Writes nothing.
 * @return 1 when clockPaused is nonzero, otherwise 0.
 */
int Player_IsClockPaused(void) {
    return g_gameSession.clockPaused != 0;
}

/**
 * Bind the player to its model definition and adopt that definition's scale.
 * @behavior Looks up a type 11 definition in g_world for the player's state field, using id 19 instead when frag tag
 * is on and profile->bonus is 1. Falls back to any type 11 definition, then to any definition. Stores the result in
 * definition and copies its scaleX, scaleY and scaleZ into the actor scale.
 * @param actor Player record; MUST NOT be null and MUST have a valid profile when frag tag is on.
 * @hazard The result of the last fallback lookup is dereferenced without a null check.
 */
void Playerai_LoadActorModel(void *actor) {
    s32 modelKind;
    void *result;

    modelKind = ((Player *)actor)->state;
    if (g_gameSettings.counters.m_bFragTagOn != 0 && ((Player *)actor)->profile->bonus == 1) {
        modelKind = 19;
    }
    result = Scene_FindActorDefinition(&g_world, 11, modelKind);
    if (result != 0) {
        ((Player *)actor)->definition = result;
    } else {
        result = Scene_FindActorDefinition(&g_world, 11, -1);
        if (result != 0) {
            ((Player *)actor)->definition = result;
        } else {
            result = Scene_FindActorDefinition(&g_world, -1, -1);
            ((Player *)actor)->definition = result;
        }
    }
    ((LevelActor *)actor)->scale.x = ((struct Character *)result)->scaleX;
    ((LevelActor *)actor)->scale.y = ((struct Character *)result)->scaleY;
    ((LevelActor *)actor)->scale.z = ((struct Character *)result)->scaleZ;
}

/**
 * Give the player's body instance the model that fits the current rules and character.
 * @behavior Picks model 102 when g_gameSettings.local is 0, else g_fragTagModelId when fragTagEnabled is set and
 * profile->bonus is nonzero, else g_characterModelIds[definition->character]. Only that last case also copies
 * profile->variant into playerId. Applies the model through Scene_ChangeInstanceModel with the current animation.
 * @param actor Player record; MUST have a valid profile, and a definition when the character model is selected.
 */
void Playerai_UpdateCharacterModel(void *actor) {
    s32 modelKind;
    Shared_Game *base;

    base = &g_gameSettings;
    if (base->local == 0) {
        modelKind = 102;
    } else if (base->counters.m_bFragTagOn != 0 && ((Player *)actor)->profile->bonus != 0) {
        modelKind = g_fragTagModelId;
    } else {
        modelKind = g_characterModelIds[((LevelActor *)actor)->definition->character];
        ((Player *)actor)->playerId = ((Player *)actor)->profile->variant;
    }
    ((void (*)(void *, void *, s32, s32))Scene_ChangeInstanceModel)(&g_world, actor, modelKind, ((Player *)actor)->animation);
}

/**
 * Match the held weapon instance to the selected weapon.
 * @behavior Adds 23 to the weapon's model id for a computer player while transitionActive is 0. Otherwise adds 0 when
 * g_playerWeaponClassMode is 1 and 23 when it is not. Applies the model to actor->actorParts[1] through
 * Scene_ChangeInstanceModel with weaponAnimationTable->defaultAnimation.
 * @param actor Player whose weapon actor is updated; selectedAction indexes g_weaponInfoByType.
 * @hazard selectedAction is not range checked and weaponAnimationTable is not null checked.
 */
void Playerai_UpdateHeldWeaponModel(Player *actor) {
    s32 modelOffset;

    if (actor->computer != 0) {
        if (g_gameSettings.counters.transitionActive == 0) {
            modelOffset = 23;
            goto after;
        }
    }
    modelOffset = (g_playerWeaponClassMode == 1) ? 0 : 23;
after:
    ((void (*)(void *, void *, s32, s32))Scene_ChangeInstanceModel)(&g_world, &actor->actorParts[1],
        ((WeaponInfo *)g_weaponInfoByType[actor->selectedAction])->model + modelOffset,
        actor->actorParts[1].animationTable->defaultAnimation);
}

/**
 * Refresh a player's model bounds from its cached resource and optionally draw its blob shadow.
 * @behavior Does nothing unless actor flag 0x40000 is set. Requests the actor resource from the cache, updates the
 * model bounds from section 0 of the pack and, when shadowMode is nonzero and the owning player has a camera, calls
 * GameObject_DrawBlobShadow with the horizontal offset from the actor to the camera. Unlocks the resource afterwards.
 * @param actorIn Actor record whose controller field points to the player; MUST NOT be null.
 * @param shadowMode 0 draws no shadow; any other value is passed to GameObject_DrawBlobShadow as its raised flag.
 * @hazard The controller pointer is not checked before its camera is read.
 */
void Playerai_DrawCachedModelAndShadow(void *actorIn, s32 shadowMode) {
    CVector3 viewOffset;
    void *animationResource;
    Player *actor;
    GameplayCamera *message;
    NavActor *object = actorIn;

    if (object->actor.flags & 0x40000) {
        animationResource = Cache_RequestResource(0, object->actor.resource, object->actor.resource, object->actor.resourceFlags, 4, 0, 0, g_playerModelResourceTag, 1);
        if (animationResource != 0) {
            actor = (Player *)object->actor.controller;
            Gobjinst_UpdateModelBounds(actorIn, (s32)SetN64_GetPackSection(*(void **)animationResource, 0));
            if (shadowMode != 0) {
                message = actor->camera;
                if (message != 0) {
                    viewOffset.x = message->position.x - object->actor.position0.x;
                    viewOffset.y = 0.0f;
                    viewOffset.z = actor->camera->position.z - object->actor.position0.z;
                    GameObject_DrawBlobShadow(actorIn, &viewOffset, shadowMode);
                }
            }
            Cache_UnlockResource(0, animationResource);
        }
    }
}

/**
 * Run the damage and drain effects selected by the motion state bits of a source surface or actor.
 * @behavior Does nothing when enabled is 0. Bit 0x1000 of source motionState calls Playerai_ApplyDamageOverTime; when
 * clear, the player's effectTimer (the same storage as recoveryTime) is zeroed. Bit 0x8000 calls the empty
 * Playerai_NoopDamageSourceCallback_de. Bit 0x10000 calls Playerai_ApplyPeriodicHazardDamage.
 * @param player Player record that receives the effects; MUST NOT be null.
 * @param source Actor record whose motionState is read; MUST NOT be null when enabled is nonzero.
 * @param enabled Nonzero to evaluate the source bits.
 */
void Playerai_SetInheritedMotionFlags(void *player, void *source, s32 enabled) {
    Player *object = player;
    LevelActor *argument = source;
    s32 flags;
    s32 flag_1000;
    s32 flag_8000;
    s32 periodicHazardFlag;

    if (enabled != 0) {
        flags = argument->motionState;
        flag_1000 = flags & 0x1000;
        flag_8000 = flags & 0x8000;
        periodicHazardFlag = flags & 0x10000;
        if (flag_1000 == 0) {
            object->effectTimer = 0;
        } else {
            Playerai_ApplyDamageOverTime(player, source);
        }
        if (flag_8000) {
            Playerai_NoopDamageSourceCallback_de(player, source);
        }
        if (periodicHazardFlag) {
            Playerai_ApplyPeriodicHazardDamage(player, source);
        }
    }
}

/**
 * Damage a player repeatedly while it stays exposed, hitting harder the lower its health is.
 * @behavior Adds g_frameElapsedTime to recoveryTime. Once it exceeds 300, sets collisionState to 1 and calls
 * Player_ApplyPlayerDamage with kind 31 and (150 - health/256) / 15 health points (at least 1), then lowers
 * recoveryTime by 22.5, so further hits follow every 22.5 time units.
 * @param player Player that takes the damage; MUST NOT be null.
 * @param source Passed to Player_ApplyPlayerDamage as the attacker.
 */
void Playerai_ApplyDamageOverTime(Player *player, void *source) {
    s32 missing;
    s32 amount;
    f32 elapsed;
    f32 previous;
    f32 step;
    previous = player->recoveryTime;
    step = g_frameElapsedTime;
    elapsed = previous + step;
    if (elapsed - previous != step) {
        player->recoveryTime = elapsed;
    } else {
        player->recoveryTime = elapsed;
    }
    if (300.0f < elapsed) {
        missing = 150 - (player->health >> 8);
        amount = 1;
        if (missing > 0) {
            missing /= 15;
            if (missing > 0) {
                amount = missing;
            }
        }
        player->collisionState = 1;
        Player_ApplyPlayerDamage(player, source, amount << 8, 0, 31);
        player->recoveryTime -= 22.5f;
    }
}


/* Drains a player's ammunition over time: unless Cinema_IsSequenceActive reports a pause, Playerai_IsRoundEndState blocks
   the player, g_worldFrozenFlag is set, bit 1 of g_gameSettings is set or the player's state is below 2, it
   advances the tick counter modulo the period (a fifth of it while the controller is enabled), counting
   only kind 0x20 while the value is positive, and on each wrap takes one from each of the
   three slot counts without going below zero. Written from its own assembly with early
   returns and a clamp-at-zero decrement. */



/**
 * Tell whether the selected weapon has an ammo capacity.
 * @behavior Reads the capacity of g_weaponInfoByType[selectedAction]. Writes nothing.
 * @param actor Player record; MUST NOT be null.
 * @return 1 when the capacity is greater than 0, otherwise 0.
 * @hazard selectedAction is used as a table index without a range check.
 */
int Playerai_SelectedWeaponUsesAmmo(Player *actor) {
    short index = actor->selectedAction;
    return ((WeaponInfo *)g_weaponInfoByType[index])->capacity > 0;
}

/**
 * Placeholder effect for the 0x8000 motion state bit.
 * @behavior Does nothing. Playerai_SetInheritedMotionFlags calls it when that bit is set.
 * @param player Unused.
 * @param damageSource Unused.
 */
void Playerai_NoopDamageSourceCallback_de(void *player, void *damageSource) {
}

/**
 * Drain one unit from each of the first three ammo pools every few calls while the player is exposed.
 * @behavior Returns during a cinema sequence, a round end state, a frozen world, when bit 0 of g_gameSettings.flags
 * is set, when pose is below 2, or when damageCooldown is positive and kind is not 32. Divides period by 5 when mount
 * is nonzero. Advances periodicTick modulo period and, when it wraps to 0, lowers ammo[0..2] by 1, not below 0.
 * Health is not changed.
 * @param player Player record; MUST NOT be null.
 * @param damageSource Unused.
 * @param period Number of calls between drains; MUST be nonzero, and at least 5 for a mounted player.
 * @param kind Only compared with 32, which bypasses the damageCooldown check.
 * @hazard A mounted player with a period below 5 makes the modulo divisor 0.
 */
void Playerai_ApplyPeriodicDamage(void *player, s32 damageSource, s32 period, s32 kind) {
    s32 tick;
    if (Cinema_IsSequenceActive() != 0) {
        return;
    }
    if (Playerai_IsRoundEndState(player) != 0) {
        return;
    }
    if (g_world.frozen != 0) {
        return;
    }
    if (g_gameSettings.flags & 1) {
        return;
    }
    if ((u16)(((Player *)(player))->pose) < 2) {
        return;
    }
    if (((Player *)(player))->mount != 0) {
        period /= 5;
    }
    if (((Player *)(player))->damageCooldown > 0.0f && kind != 32) {
        return;
    }
    tick = (((Player *)(player))->periodicTick + 1) % period;
    ((Player *)(player))->periodicTick = tick;
    if (tick != 0) {
        return;
    }
    ((((Player *)(player))->ammo[0]) =
        ((((Player *)(player))->ammo[0]) - 1 < 0) ? 0 : (((Player *)(player))->ammo[0]) - 1);
    ((((Player *)(player))->ammo[1]) =
        ((((Player *)(player))->ammo[1]) - 1 < 0) ? 0 : (((Player *)(player))->ammo[1]) - 1);
    ((((Player *)(player))->ammo[2]) =
        ((((Player *)(player))->ammo[2]) - 1 < 0) ? 0 : (((Player *)(player))->ammo[2]) - 1);
}


/**
 * Get the world position of the player's eye.
 * @behavior Copies mount->position when the player is mounted. Otherwise builds the view transform with
 * Player_BuildPlayerViewTransform and takes its translation.
 * @param player Player record; MUST NOT be null.
 * @param pos Receives the eye position.
 */
static inline void getEye(Player1680 *player, CVector3 *pos) {
    Matrix frame;

    if (player->player.camera != 0) {
        *pos = player->player.camera->position;
    } else {
        Player_BuildPlayerViewTransform(player, &frame);
        Graphu64_GetMatrixTranslation(&frame, pos);
    }
}

/**
 * Give the current yaw of the eye marker in radians.
 * @behavior Returns g_playerEyeMarkerAngle multiplied by the degrees to radians factor in
 * g_playerEyeMarkerYawAndHeight.first.
 * @return Marker yaw in radians.
 */
static inline float getYaw(void) {
    return g_playerEyeMarkerAngle * g_playerEyeMarkerYawAndHeight.first;
}


/**
 * Apply the hazard ammo drain at its fixed rate.
 * @behavior Calls Playerai_ApplyPeriodicDamage with period 5 and kind 27, which drains the first three ammo pools and
 * leaves health unchanged.
 * @param player Address of the player record.
 * @param damageSource Address of the hazard source, passed on and not used.
 */
void Playerai_ApplyPeriodicHazardDamage(s32 player, s32 damageSource) {
    Playerai_ApplyPeriodicDamage(player, damageSource, 5, 27);
}

/**
 * Ease the player's camera offset toward the blend target of a model record.
 * @behavior When the body actor has a model record, moves cameraOffset toward its blend value by the fraction
 * g_playerModelBlendRate (0.2) of the difference. The step is per call and ignores frame time.
 * @param actorView Player record whose cameraOffset is updated.
 * @param bodyActor Actor whose model record is looked up.
 */
void Playerai_UpdateModelBlend(void *actorView, void *bodyActor) {
    void *result;
    f32 blendDelta;
    f32 currentBlend;

    result = InstHdr_FindActorModelEntry(bodyActor);
    if (result != 0) {
        blendDelta = ((struct RegionSet *)result)->cameraVertEyeOffset;
        currentBlend = ((Player *)actorView)->cameraOffset;
        blendDelta = blendDelta - currentBlend;
        blendDelta = blendDelta * g_playerModelBlendRate;
        currentBlend = currentBlend + blendDelta;
        ((Player *)actorView)->cameraOffset = currentBlend;
    }
}

/**
 * Run down the player's range timer.
 * @behavior When rangeTimer is positive, subtracts g_frameElapsedTime and clamps the result at 0.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_UpdateCountdown(void *player) {
    f32 remainingTime;
    f32 previousTime;
    previousTime = (((Player *) player)->rangeTimer);
    if (previousTime > 0.0f) {
        remainingTime = previousTime - g_frameElapsedTime;
        (((Player *) player)->rangeTimer) = remainingTime;
        if (remainingTime < 0.0f) {
            (((Player *) player)->rangeTimer) = 0.0f;
        }
    }
}

/**
 * Set the player's starting tries and respawn value for the current mode.
 * @behavior When g_gameSettings.local is nonzero, a human in controllerMode 1 gets countdown = level progress / 2 +
 * 1, a human in controllerMode 4 gets countdown = g_currentStagePreset->laps when a preset exists, and respawnHealth
 * becomes 1. Otherwise respawnHealth becomes 3. Always clears overkill.
 * @param player Player record; MUST NOT be null and MUST have a valid profile and slot.
 * @hazard slot indexes g_localPlayerProfiles without a range check.
 */
void Playerai_InitializeLivesAndRespawn(Player *player) {
    short state;

    if (g_gameSettings.local != 0) {
        if (g_gameSettings.controllerMode == 1 && player->computer == 0) {
            player->countdown = (unsigned char)Player_GetLevelProgress(&g_localPlayerProfiles[player->slot], player->profile->character) / 2 + 1;
        }
        if (g_gameSettings.controllerMode == 4 && player->computer == 0 && g_currentStagePreset != 0) {
            player->countdown = g_currentStagePreset->laps;
        }
        state = 1;
    } else {
        state = 3;
    }
    player->respawnHealth = state;
    player->overkill = 0;
}

/**
 * Draw HUD image resource 0x1FC near the bottom right corner of a player's view.
 * @behavior Sets up sprite mode, scales by the view size over the HUD reference size, and draws resource 508 at the
 * view's right and bottom edges offset by -50 scaled pixels. The image number is player->timer truncated to an
 * integer. Player_DrawHeadsUpDisplay calls it under frag tag rules.
 * @param player Player record that supplies timer.
 * @param view Camera that supplies viewLeft, viewTop, viewWidth and viewHeight.
 */
void Playerai_DrawHudSprite1FC(char *player, char *view) {
    f32 x, y;
    f32 sx, sy;
    f32 bx, by;
    f32 hudScreenX, hudScreenY;
    f32 w;
    f32 screenX, screenY;

    Onscrn_SetupSpriteMode(g_playerHudSpriteMode);

    x = ((GameplayCamera *)view)->viewWidth;
    sx = x / (f32) g_hudReferenceViewportWidth;
    bx = sx * g_playerHudSprite1FCOffset;

    y = ((GameplayCamera *)view)->viewHeight;
    sy = y / (f32) g_hudReferenceViewportHeight;
    by = sy * g_playerHudSprite1FCOffset;

    hudScreenX = ((GameplayCamera *)view)->viewLeft + x;
    hudScreenY = ((GameplayCamera *)view)->viewTop + y;
    w = ((Player *)player)->timer;

    screenX = hudScreenX + bx;
    screenY = hudScreenY + by;

    OnScreen_DrawSpriteResource(508, (s32) w, (s16) (s32) screenX, (s16) (s32) screenY, sx, sy, 1);
}

/**
 * Draw HUD image resource 0x1FB slightly up and left of the centre of a view.
 * @behavior Sets up sprite mode and draws image 0 of resource 507 at the view centre minus 32 scaled pixels on each
 * axis, scaled by the view size over the HUD reference size.
 * @param unusedPlayer Unused.
 * @param viewport Record read at offset 0x29C; MUST NOT be null.
 * @note The fields named x and y hold the view size, and width and height hold the view's left and top edges.
 */
void Playerai_DrawHudSprite1FB(void *unusedPlayer, struct ScreenRectangle *viewport)
{
  f32 x;
  f32 y;
  f32 ax;
  f32 ay;
  f32 sx;
  f32 sy;
  f32 bx;
  f32 by;
  f32 screenX;
  f32 screenY;
  Onscrn_SetupSpriteMode(g_playerHudSpriteMode);
  x = viewport->x;
  ax = x * g_playerHudSprite1FBCenterScale;
  y = viewport->y;
  ay = y * g_playerHudSprite1FBCenterScale;
  sx = x / ((f32) g_hudReferenceViewportWidth);
  bx = sx * g_playerHudSprite1FBOffset;
  sy = y / ((f32) g_hudReferenceViewportHeight);
  by = sy * g_playerHudSprite1FBOffset;
  screenX = ((viewport->width) + ax) - bx;
  screenY = ((viewport->height) + ay) - by;
  OnScreen_DrawSpriteResource(507, 0, (s16) ((s32) (((viewport->width) + ax) - bx)), (s16) ((s32) screenY), sx, sy, 1);
}

/**
 * Draw HUD image resource 0x201 near the bottom right corner of a player's view.
 * @behavior Sets up sprite mode and draws resource 513 at the view's right and bottom edges offset by -50 scaled
 * pixels, with the vertical scale multiplied by 1.5. The image number is player->timer truncated to an integer.
 * Player_DrawHeadsUpDisplay calls it under capture the flag rules.
 * @param player Player record that supplies timer.
 * @param view Camera that supplies viewLeft, viewTop, viewWidth and viewHeight.
 */
void Playerai_DrawHudSprite201(char *player, char *view) {
    f32 x, y;
    f32 sx, sy;
    f32 bx, by, cz;
    f32 hudScreenX, hudScreenY;
    f32 w;
    f32 screenX, screenY;

    Onscrn_SetupSpriteMode(g_playerHudSpriteMode);

    x = ((GameplayCamera *)view)->viewWidth;
    sx = x / (f32) g_hudReferenceViewportWidth;
    bx = sx * g_playerHudSprite201Offset;

    y = ((GameplayCamera *)view)->viewHeight;
    sy = y / (f32) g_hudReferenceViewportHeight;
    by = sy * g_playerHudSprite201Offset;

    cz = sy * g_playerHudSprite201HeightScale;

    hudScreenX = ((GameplayCamera *)view)->viewLeft + x;
    hudScreenY = ((GameplayCamera *)view)->viewTop + y;
    w = ((Player *)player)->timer;

    screenX = hudScreenX + bx;
    screenY = hudScreenY + by;

    OnScreen_DrawSpriteResource(513, (s32) w, (s16) (s32) screenX, (s16) (s32) screenY, sx, cz, 1);
}

/**
 * Clear the frag tag assignment byte of the player's profile.
 * @behavior Writes 0 to profile->assigned.
 * @param actorObject Player record; MUST NOT be null and MUST have a profile.
 * @return The player's profile pointer.
 */
void *Playerai_ResetProfileState(void *actorObject) {
    struct Player *player = actorObject;
    PlayerSettings *profile = player->profile;
    profile->assigned = 0;
    return profile;
}

/**
 * Tell whether the player is in one of the round end states.
 * @behavior Compares pose with 19, 20 and 21. Writes nothing.
 * @param actorObject Player record; MUST NOT be null.
 * @return 1 when pose is 19, 20 or 21, otherwise 0.
 */
s32 Playerai_IsRoundEndState(void *actorObject) {
    Player *player = actorObject;
    s16 action;
    action = player->pose;
    if ((action == 21) || (action == 19) || (action == 20)) {
        return 1;
    }
    return 0;
}

/**
 * Build the fixed point transform that places the player's eye marker for the current frame.
 * @behavior Takes the eye position, builds a yaw rotation from getYaw, translates it to 20 units above the eye and
 * converts it into player->views[g_lightingBufferIndex].
 * @param player Player record; MUST NOT be null.
 */
void Playerai_BuildEyeMarkerTransform(Player1680 *player) {
    Matrix mtx;
    CVector3 pos;

    getEye(player, &pos);
    Graphu64_IdentityMatrix(&mtx);
    BuildYawMatrix(&mtx, getYaw());
    TranslateMatrix(&mtx, pos.x, pos.y + g_playerEyeMarkerYawAndHeight.second, pos.z);
    Graphu64_ConvertMatrixToFixed(&mtx, &player->views[g_lightingBufferIndex]);
}

/**
 * Find the Nth player whose frag tag assignment byte is clear.
 * @behavior Walks the world's player list, counting only players with profile->assigned equal to 0. Writes nothing.
 * @param playerWorld World record that holds the player list.
 * @param eligiblePlayerIndex Zero based position among the eligible players; values of 8 or more find nothing.
 * @return The matching player, or null when the index is 8 or more or too few players are eligible.
 */
void *Playerai_GetEligiblePlayerByIndex(void *playerWorld, u32 eligiblePlayerIndex) {
    struct PlayerWorldActorTables *world = playerWorld;
    Player *actor;
    s32 eligibleOrdinal;

    actor = 0;
    eligibleOrdinal = 0;
    if (eligiblePlayerIndex < 8U) {
        actor = ((Shared_MenuData *)world)->transientPlayers;
        if (actor != 0) {
            do {
                if ((u8)actor->profile->assigned == 0) {
                    if (eligibleOrdinal == (s32) eligiblePlayerIndex) {
                        return actor;
                    }
                    eligibleOrdinal += 1;
                }
                actor = actor->next;
            } while (actor != 0);
        }
    }
    return actor;
}

/**
 * Release the frag tag assignment of every player that holds it.
 * @behavior Walks the world's player list and writes 0 to each profile->assigned that equals 1. Other values stay.
 * @param object World record that holds the player list.
 */
void Playerai_ClearPlayerResetFlags(char *object) {
    struct PlayerWorldActorTables *world = (void *)object;
    Player *record = ((Shared_MenuData *)world)->transientPlayers;
    while (record != 0) {
        PlayerSettings *nested = record->profile;
        if ((u8)nested->assigned == 1) {
            nested->assigned = 0;
        }
        record = record->next;
    }
}

/**
 * Strip the frag tag bonus from all players and give them fresh health.
 * @behavior Walks the world's player list, writes 0 to profile->bonus and calls Playerai_InitializePlayerHealth,
 * which also reloads each model definition and scale.
 * @param object World record that holds the player list.
 */
void Playerai_ResetAllPlayerHealth(void *object) {
    struct PlayerWorldActorTables *world = (void *)object;
    Player *record = ((Shared_MenuData *)world)->transientPlayers;
    if (record != 0) {
        do {
            record->profile->bonus = 0;
            Playerai_InitializePlayerHealth(record);
            record = record->next;
        } while (record != 0);
    }
}

/**
 * Count the players that are not yet assigned in the frag tag rotation.
 * @behavior Walks the world's player list and counts profiles with assigned equal to 0. Writes nothing.
 * @param object World record that holds the player list.
 * @return Number of such players.
 */
s32 Playerai_CountEligiblePlayers(char *object) {
    struct PlayerWorldActorTables *world = (void *)object;
    Player *record = ((Shared_MenuData *)world)->transientPlayers;
    s32 count = 0;
    while (record != 0) {
        PlayerSettings *nested = record->profile;
        if ((u8)nested->assigned == 0) {
            count += 1;
        }
        record = record->next;
    }
    return count;
}

/**
 * Count the players that are active.
 * @behavior Walks the world's player list and counts records with a nonzero actorState. Writes nothing.
 * @param object World record that holds the player list.
 * @return Number of active players.
 */
s32 Playerai_CountActivePlayers(char *object) {
    struct PlayerWorldActorTables *world = (void *)object;
    Player *record = ((Shared_MenuData *)world)->transientPlayers;
    s32 count = 0;
    while (record != 0) {
        if (record->actorState != 0) {
            count += 1;
        }
        record = record->next;
    }
    return count;
}

/* Resets a player record to its defaults: clears the reserved and state words, sets both keys to -1, and loads
 * the default float pair, the initial vector (the first default used for x and z) and the default scalar from
 * the constant tables. */

/**
 * Put a HUD effect record into its default state.
 * @behavior Zeroes flags, state, count, mode, frame and phase; sets owner and slot to -1; sets the position to
 * (437.5, -675), the scale to (0.25, 0.1875, 0.25) and angle to pi/2 from the k_playerRecordDefault constants.
 * @param recordMemory PlayerHudEffect record to initialize; MUST NOT be null.
 * @hazard Two defaults are read 4 bytes past a scalar constant, so the constants MUST stay adjacent in data.
 */
void Player_InitRecordDefaults(void *recordMemory) {
    PlayerHudEffect *record = recordMemory;
    float defaultFirst = k_playerRecordDefaultPair;
    float defaultSecond = *(float *)((char *)&k_playerRecordDefaultPair + 4);
    float vectorValue = k_playerRecordDefaultVectorValues;
    float vectorSecondValue = *(float *)((char *)&k_playerRecordDefaultVectorValues + 4);
    float scalarDefault = k_playerRecordDefaultScalar;

    record->flags = 0;
    record->state = 0;
    record->count = 0;
    record->owner = -1;
    record->slot = -1;
    record->mode = 0;
    record->frame = 0;
    record->phase = 0;
    record->positionX = defaultFirst;
    record->positionY = defaultSecond;
    record->scaleX = vectorValue;
    record->scaleY = vectorSecondValue;
    record->scaleZ = vectorValue;
    record->angle = scalarDefault;
}

/**
 * Start the floating state when the player's actor reports the float motion bit.
 * @behavior Does nothing in pose 19 to 21, 13 or 14, or when motionState bit 0x20000 is clear. Otherwise requests
 * state 13 through Player_SetPlayerState.
 * @param player Player record; MUST NOT be null.
 * @param bodyActor Actor whose motionState is read, passed on as the state context.
 * @return 1 when the state change was requested, even if Player_SetPlayerState refused it, otherwise 0.
 */
s32 Playerai_TryEnterMotionFlagState(void *player, void *bodyActor) {
    s16 state = ((Player *)player)->pose;
    s32 blocked;

    if ((state == 21) || (state == 19) || (state == 20)) {
        blocked = 1;
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        if ((((LevelActor *)bodyActor)->motionState & 0x20000) == 0) {
            return 0;
        }
        if (((Player *)player)->pose == 13) {
            return 0;
        }
        if (((Player *)player)->pose == 14) {
            return 0;
        }
        Player_SetPlayerState(player, bodyActor, 13);
        return 1;
    }
    return 0;
}

/**
 * Start the swimming state when an actor that can swim is in the matching motion state.
 * @behavior Requires a pose outside 19 to 21 and 38, sequenceFlags bit 0x8000 clear, definition flag 1 and
 * motionState bit 0x80. Then sets motionState bit 0x100 and requests state 15 through Player_SetPlayerState.
 * @param player Player record; MUST NOT be null.
 * @param bodyActor Actor whose definition and motionState are used; MUST have a definition.
 * @return 1 when the state change was requested, even if Player_SetPlayerState refused it, otherwise 0.
 */
s32 Playerai_TryEnterBodyFlagState(void *player, void *bodyActor) {
    s16 state = ((Player *)player)->pose;
    s32 blocked;
    s32 flags;

    if ((state == 21) || (state == 19) || (state == 20)) {
        blocked = 1;
    } else {
        blocked = 0;
    }
    if (blocked == 0) {
        if (((MovementDescriptor *)((LevelActor *)bodyActor)->definition)->body.header.flags & 1) {
            if (((Player *)player)->pose == 38) {
                return 0;
            }
            if (((Player *)player)->sequenceFlags & 0x8000) {
                return 0;
            }
            flags = ((LevelActor *)bodyActor)->motionState;
            if (flags & 0x80) {
                goto fire;
            }
        }
        return 0;
    }
    return 0;
fire:
    ((LevelActor *)bodyActor)->motionState = flags | 0x100;
    Player_SetPlayerState(player, bodyActor, 15);
    return 1;
}

/**
 * Start a jump when the jump input and the player's situation permit it.
 * @behavior Requires chargeEnabled 0, jumpDelay at most 11.25, motionState bits 0xC0000 clear, definition flag 2,
 * actionFlags bit 0x10 and cooldown not above 0. Then requests state 5 through Player_SetPlayerState.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST have a definition.
 * @return 1 when the jump state was requested, otherwise 0.
 */
s32 Player_TryStartJump(void *player, LevelActor *actor) {
    f32 jumpDelay;

    if (((Player *)player)->chargeEnabled == 0) {
        jumpDelay = ((Player *)player)->jumpDelay;
        if (!(g_playerJumpInputDelayLimit < jumpDelay)) {
            if (!(actor->motionState & 0xC0000)) {
                if (((MovementDescriptor *)actor->definition)->body.header.flags & 2) {
                    if ((((Player *)player)->actionFlags & 0x10) && (((Player *)player)->cooldown <= 0.0f)) {
                        Player_SetPlayerState(player, actor, 5);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/**
 * Stubbed hook run after the player's movement collides.
 * @behavior Changes nothing. Player_UpdatePlayerCamera calls it and discards the result.
 * @param player Unused.
 * @param actor Unused.
 * @param stateFlags Unused.
 * @return Always 0.
 */
int Player_ReturnZeroStub(void *player, void *actor, s32 *stateFlags) {
    return 0;
}

/**
 * Stop the actor's motion.
 * @behavior Zeroes the three components of the actor velocity (position1). It is the entry handler of state 0.
 * @param unusedPlayer Unused.
 * @param actor Actor whose velocity is cleared; MUST NOT be null.
 */
void Player_ZeroBodyVelocity(void *unusedPlayer, LevelActor *actor) {
    actor->position1.x = 0;
    actor->position1.y = 0;
    actor->position1.z = 0;
}

/* Runs a player's grounded movement state: updates it through Player_EaseOwnerHeightEffect_PlayerJumpAndLeapStates, eases the value at
   0x72C to zero by a quarter, applies the movement tables g_playerGroundViewAngleParameters and g_playerGroundMovementParameters, then leaves for
   state 2 when not on the ground (animation 0x5E24 for the g_playerSpecialAnimationTable state table, otherwise 1), or
   picks the animation from the stick: 0xA64 at rest, 0xA67 or 0xA66 when the
   second axis dominates and 0xA65 or 0xA68 otherwise, by the sign of the dominant axis. */





/* Phase1 source candidate; contract holds and immutable inputs in per-function JSON. */


/**
 * Leave standing for walking when movement speed is already present on entry.
 * @behavior Requests state 3 through Player_SetPlayerState when stick or lateralSpeed is nonzero. It is the entry
 * handler of state 2.
 * @param player Player record; MUST NOT be null.
 * @param bodyActor State context passed to Player_SetPlayerState.
 */
void Player_StartMovingOnStickInput(struct Player *player, void *bodyActor) {
    if ((player->stick != 0.0f) || (player->lateralSpeed != 0.0f)) {
        Player_SetPlayerState(player, bodyActor, 3);
    }
}

/**
 * Empty entry handler of the walking state (state 3).
 * @behavior Does nothing.
 */
void Player_EmptyHandlerAfterStartMovingOnStickInput_de(void) {
}

/**
 * Empty entry handler of ground movement state 4.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerBeforeUpdateGroundMoveState_de(void) {
}

/**
 * Run one update of ground movement state 4 and choose its animation from the movement direction.
 * @behavior Eases the eye height and returns lean to 0, updates view angles and ground thrust. With inputFlags bit
 * 0x10 clear, requests state 2 and sets animation 24100 (g_playerSpecialAnimationTable) or 1. Otherwise sets
 * animation 2660 at rest; 2663 or 2662 when stick is less than lateralSpeed (by the sign of lateralSpeed); else 2661
 * or 2664 (by the sign of stick).
 * @param player Player record; MUST NOT be null.
 * @param bodyActor Player's actor, passed to the view, thrust and state routines.
 * @note The direction test compares signed speeds, not magnitudes, so a small forward speed with a large negative
 * lateral speed still selects 2661.
 */
void Player_UpdateGroundMoveState(struct Player *player, void *bodyActor) {
    f32 x;
    f32 y;
    f32 zero;

    Player_EaseOwnerHeightEffect(player);
    zero = 0.0f;
    Graphu64_EaseValueToward(&player->lean, zero, 0.25f);
    Player_UpdateViewAngles(player, bodyActor, &g_playerGroundViewAngleParameters);
    Player_UpdateGroundThrustAndBoost(player, bodyActor, &g_playerGroundMovementParameters);
    if (!(player->inputFlags & 0x10)) {
        Player_SetPlayerState(player, bodyActor, 2);
        if (player->animationTable == &g_playerSpecialAnimationTable) {
            player->animation = 24100;
        } else {
            player->animation = 1;
        }
    } else {
        x = player->stick;
        if (x != zero || player->lateralSpeed != zero) {
            y = player->lateralSpeed;
            if (x < y) {
                if (zero < y) {
                    player->animation = 2663;
                } else {
                    player->animation = 2662;
                }
            } else if (zero < x) {
                player->animation = 2661;
            } else {
                player->animation = 2664;
            }
        } else {
            player->animation = 2660;
        }
    }
}

/**
 * Launch the player upward, carrying over the motion of an attached actor.
 * @behavior Sets the vertical velocity to the definition's baseOffset times 389.12, or 481.28 when g_activeActorKind
 * is 7601. Adds the target offset of the enabled attached actor, if any, to the velocity. A player with
 * profile->bonus 1 under frag tag rules plays sound 6305, 6505 or 6405 for skin 0, 1 or 2. It is the entry handler of
 * state 5.
 * @param player Player record; MUST NOT be null.
 * @param bodyActor Player's actor; MUST have a definition.
 */
void Player_BeginJump(Player *player, void *bodyActor) {
    CVector3 vector;
    f32 scale;
    u8 *result;
    u8 state;
    s32 mode;
    CGameStatus *audio;

    scale = g_playerJumpInitialSpeedScale;
    if (g_activeActorKind == 7601) {
        scale = g_playerJumpInitialSpeedScaleSpecial;
    }
    ((LevelActor *)bodyActor)->position1.y =
        scale * ((Character *)((LevelActor *)bodyActor)->definition)->jumpScaler;
    result = InstHdr_GetEnabledItemValue(bodyActor);
    if (result != 0) {
        InstHdr_GetActorTargetOffset(result, &vector);
        Graphu64_AddVec3(&((LevelActor *)bodyActor)->position1,
                      &((LevelActor *)bodyActor)->position1, &vector);
    }

    state = player->profile->bonus;
    if (state == 1) {
        audio = &g_gameSettings.counters;
        if (audio->m_bFragTagOn != 0) {
            mode = audio->m_nFragTagSkin;
            switch (mode) {
        case 0:
            SoundElement_PlaySoundAtPosition(6305,
                          player->pos,
                          (intptr_t)&player->pos, -1);
            break;
        case 1:
            SoundElement_PlaySoundAtPosition(6505,
                          player->pos,
                          (intptr_t)&player->pos, -1);
            break;
        case 2:
            SoundElement_PlaySoundAtPosition(6405,
                          player->pos,
                          (intptr_t)&player->pos, -1);
            break;
            }
        }
    }
}

/**
 * Sustain the rising part of a jump while its input and time limit allow.
 * @behavior Requests state 6 when a computer player's poseTimer reaches 3, or when a human releases inputFlags bit
 * 0x10 or reaches 3. Otherwise resets the vertical velocity to baseOffset times 389.12 (481.28 when g_activeActorKind
 * is 7601). In both cases it then runs Player_UpdateJumpAirMotion.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST have a definition.
 */
void Player_UpdateJumpAscent(void *player, LevelActor *actor) {
    f32 scale;

    scale = g_playerJumpAscentSpeedScale;
    if (g_activeActorKind == 7601) {
        scale = g_playerJumpAscentSpeedScaleSpecial;
    }
    if (((Player *)player)->computer != 0) {
        f32 current;

        current = ((Player *)player)->poseTimer;
        if (g_playerBotJumpAscentLimit <= current) {
            goto transition;
        }
        goto scale_value;
    }
    if (!(((Player *)player)->inputFlags & 0x10)) {
        goto transition;
    } else {
        f32 current;

        current = ((Player *)player)->poseTimer;
        if (!(g_playerHumanJumpAscentLimit <= current)) {
            goto scale_value;
        }
    }
transition:
    Player_SetPlayerState(player, actor, 6);
    goto finish;
scale_value:
    actor->position1.y =
        scale * ((Character *)actor->definition)->jumpScaler;
finish:
    Player_UpdateJumpAirMotion(player, actor);
}

/**
 * Steer a jumping player in the air and finish the jump on landing.
 * @behavior Eases lean to 0, updates view angles and, unless flags660 bit 0x8000 is set, jump thrust. With vertical
 * velocity at or below 0 and a ground motion state, requests state 2. While that velocity is still at or below 0 and
 * the shadow ground height is within 61.44 of zero, sets animation 24110 (special table) or 2040.
 * @param player Player record; MUST NOT be null.
 * @param body Player's actor.
 * @note The landing animation test compares the ground height value itself, not the body's distance above ground.
 */
void Player_UpdateJumpAirMotion(void *player, void *body) {
    s32 value;

    Graphu64_EaseValueToward(&((Player *)player)->lean, 0.0f, 0.25f);
    Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
    if (!(((Player *)player)->flags660 & 0x8000)) {
        Player_UpdateGroundThrustAndBoost(player, body, &g_playerJumpMovementParameters);
    }
    if (((LevelActor *)body)->position1.y <= 0.0f) {
        if (InstHdr_GetActorMotionState(body) != 0) {
            Player_SetPlayerState(player, body, 2);
        }
    }
    if (((LevelActor *)body)->position1.y <= 0.0f) {
        if (InstHdr_GetShadowGroundHeight(body, 0) < 0.0f) {
            if (-InstHdr_GetShadowGroundHeight(body, 0) < g_playerJumpLandingHeightLimits[0]) {
                goto set_value;
            }
        } else if (InstHdr_GetShadowGroundHeight(body, 0) < g_playerJumpLandingHeightLimits[1]) {
set_value:
            if (((Player *)player)->animationTable == &g_playerSpecialAnimationTable) {
                ((Player *)player)->animation = 24110;
            } else {
                ((Player *)player)->animation = 2040;
            }
        }
    }
}

/**
 * Start a sideways leap toward the strafe input with a small hop.
 * @behavior Sets lateralSpeed to -30.72 when strafe is negative and to 30.72 otherwise, including zero strafe. Sets
 * the actor's vertical velocity to 307.2. It is the entry handler of state 7.
 * @param movementState Player record; MUST NOT be null.
 * @param actorMotion Player's actor; MUST NOT be null.
 */
void Player_BeginLateralLeap(void *movementState, void *actorMotion) {
    if ((((Player *)movementState)->strafe) < 0.0f) {
        (((Player *)movementState)->lateralSpeed) = (f32) g_playerLateralLeapNegativeInputSpeed;
    } else {
        (((Player *)movementState)->lateralSpeed) = (f32) g_playerLateralLeapPositiveInputSpeed;
    }
    (((LevelActor *)actorMotion)->position1.y) = (f32) g_playerLateralLeapInitialVerticalSpeed;
}

/**
 * Sustain a sideways leap until its time ends or the strafe input lets go or reverses.
 * @behavior Requests state 8 when strafe no longer has the sign of lateralSpeed or poseTimer reaches 1.5; otherwise
 * holds the vertical velocity at 307.2. Then runs Player_UpdateLeapMotion.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 */
void Player_UpdateLateralLeap(void *player, LevelActor *actor) {
    f32 currentLateralSpeed;

    currentLateralSpeed = ((Player *)player)->lateralSpeed;
    if ((currentLateralSpeed < 0.0f && ((Player *)player)->strafe >= 0.0f) ||
        (currentLateralSpeed > 0.0f && ((Player *)player)->strafe <= 0.0f) ||
        (((Player *)player)->poseTimer >= g_playerLateralLeapDuration)) {
        Player_SetPlayerState(player, actor, 8);
    } else {
        actor->position1.y = g_playerLateralLeapVerticalSpeed;
    }
    Player_UpdateLeapMotion((s32)player, (s32)actor);
}

/**
 * Steer a leaping player and finish the leap on landing.
 * @behavior Eases lean to 0, updates view angles and leap thrust, and requests state 2 when the vertical velocity is
 * at or below 0 and the actor has a ground motion state.
 * @param player Address of the player record.
 * @param body Address of the player's actor.
 */
void Player_UpdateLeapMotion(s32 player, s32 body) {
    Graphu64_EaseValueToward(player + 1836, 0.0f, 0.25f);
    Player_UpdateViewAngles((void *)player, (void *)body, &g_playerAirViewAngleParameters);
    Player_UpdateGroundThrustAndBoost((void *)player, (void *)body, &g_playerLeapMovementParameters);
    if (((LevelActor *)body)->position1.y <= 0.0f) {
        if (InstHdr_GetActorMotionState((void *) body) != 0) {
            Player_SetPlayerState((void *) player, (void *) body, 2);
        }
    }
}

/**
 * Reset a gameplay collision flag on entering the wading states.
 * @behavior Clears bit 0x100000 of the first word of g_globalGameplayFlags. It is the entry handler of states 9 and
 * 10.
 */
void Player_ClearGlobalFlagBit(void) {
    s32 *gameplayFlags = g_globalGameplayFlags;
    *gameplayFlags &= 0xFFEFFFFF;
}

/* Runs a player's landing state: sets state 0xD when the value is zero or 0xE otherwise,
   applies the movement tables g_playerFloatViewAngleParameters and g_playerFloatMovementParameters, picks animation 0x8A2 for the model
   g_fragTagModelId or, unless animation 0x1144 is still running with the byte clear, 0x8A2, 0x8A7
   or 0x14 by the stick against g_playerFloatForwardAnimationThreshold and g_playerFloatReverseAnimationThreshold, and switches to state 3 once the
   timer passes g_playerFloatPoseMinimumDuration without input bit 0x20000. */




/**
 * Soften the player's motion on entering a floating water state and play the entry effects.
 * @behavior Halves stick and lateralSpeed, scales the vertical velocity by 0.75 and limits its downward value to
 * -51.2. Clears collisionState, resets the camera head bob, calls an empty weapon wheel hook and plays sound 730 when
 * motionState bit 0x8000 is set, else 732. It is the entry handler of states 11 and 12.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 */
void Player_AbsorbImpact(void *player, LevelActor *actor) {
    f32 value;
    f32 minimum;
    ((Player *)player)->stick *= g_playerImpactHorizontalDamping;
    ((Player *)player)->lateralSpeed *= g_playerImpactHorizontalDamping;

    value = actor->position1.y * g_playerImpactVerticalDamping;
    minimum = g_playerImpactMinimumVerticalSpeed;
    actor->position1.y = value;
    if (value < minimum) {
        actor->position1.y = minimum;
    }

    ((Player *)player)->collisionState = 0;
    Gsky_ResetHeadBob(((Player *)player)->camera);
    TeamSelect_EmptyWeaponWheelHook(&((Player *)player)->weaponWheel);

    if (actor->motionState & 0x8000) {
        SoundElement_PlaySoundAtPosition(730, actor->position0, 0, -1);
    } else {
        SoundElement_PlaySoundAtPosition(732, actor->position0, 0, -1);
    }
}

/**
 * Halve the player's movement speeds on entering the float states.
 * @behavior Multiplies stick, lateralSpeed and the actor's vertical velocity by g_playerMotionDamping (0.5). It is
 * the entry handler of states 13 and 14.
 * @param actorState Player record; MUST NOT be null.
 * @param levelActor Player's actor; MUST NOT be null.
 */
void Player_DampMotion(void *actorState, void *levelActor) {
    Player *actor = actorState;
    LevelActor *other = levelActor;
    actor->stick = actor->stick * (g_playerMotionDamping);
    actor->lateralSpeed = actor->lateralSpeed * (g_playerMotionDamping);
    other->position1.y = other->position1.y * (g_playerMotionDamping);
}

/**
 * Run one update of the float states, separating idle from moving and picking the animation.
 * @behavior Sets pose to 13 when landing (the horizontal speed) is 0 and to 14 otherwise, updates view angles and
 * flying thrust, and picks animation 2210 for g_fragTagModelId; else, unless animation 4420 is unfinished, 2210, 2215
 * or 20 by stick against +1.024 and -1.024. Requests state 3 when motionState bit 0x20000 is clear and poseTimer
 * exceeds 2.
 * @param playerState Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 */
void Player_UpdateFloatPose(void *playerState, LevelActor *actor) {
    Player *player;
    s32 busy;
    f32 x;

    player = playerState;
    if (player->landing == 0.0f) {
        player->pose = 13;
    } else {
        player->pose = 14;
    }
    Player_UpdateViewAngles(player, actor, &g_playerFloatViewAngleParameters);
    Player_UpdateFlyingThrustAndBoost(player, actor, &g_playerFloatMovementParameters);
    busy = 0;
    if (player->animation == 4420) {
        busy = player->actorParts[0].animationPending == 0;
    }
    if (player->objectId == g_fragTagModelId) {
        player->animation = 2210;
    } else if (!busy) {
        x = player->stick;
        if (g_playerFloatForwardAnimationThreshold <= x) {
            player->animation = 2210;
        } else if (x <= g_playerFloatReverseAnimationThreshold) {
            player->animation = 2215;
        } else {
            player->animation = 20;
        }
    }
    if (!(actor->motionState & 0x20000) && player->poseTimer > g_playerFloatPoseMinimumDuration) {
        Player_SetPlayerState(player, actor, 3);
    }
}

/**
 * Bring the player to a standstill on entering the swimming state.
 * @behavior Zeroes stick, lateralSpeed and the actor velocity and sets movementScale to
 * g_playerRoundEndWaitConstants[0] (about 0.017). It is the entry handler of state 15.
 * @param motionPlayerState Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 */
void Player_ResetMovementInput(void *motionPlayerState, LevelActor *actor)
{
  f32 roundEndMovementScale;
  f32 *movementScale;
  s8 *playerStateBytes;
  playerStateBytes = motionPlayerState;
  roundEndMovementScale = g_playerRoundEndWaitConstants[0];
  ((Player *)playerStateBytes)->stick = 0;
  movementScale = &((Player *)motionPlayerState)->movementScale;
  ((Player *)motionPlayerState)->lateralSpeed = 0;
  *movementScale = roundEndMovementScale;
  actor->position1.x = 0;
  actor->position1.y = 0;
  actor->position1.z = 0;
}

/**
 * Stop the actor's motion on entering state 16.
 * @behavior Zeroes the three components of the actor velocity.
 * @param ownerActor Unused.
 * @param object Actor whose velocity is cleared; MUST NOT be null.
 */
void Player_ResetObjectVelocity(void *ownerActor, void *object) {
    LevelActor *actor = object;
    actor->position1.x = 0.0f;
    actor->position1.y = 0.0f;
    actor->position1.z = 0.0f;
}

/**
 * Empty update handler of state 16.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerAfterResetObjectVelocity_de(void) {
}

/**
 * Empty entry handler of state 17.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerBeforeAimPreviousPositionAtReset_de(void) {
}

/**
 * Keep the movement destination 30 units from the aim point toward the reset position.
 * @behavior Normalizes resetPosition minus actorParts[1].aimPosition, scales it by 30 and writes aimPosition plus
 * that offset to previousPosition, which the camera update uses as the collision movement destination. It is the
 * update handler of state 17.
 * @param aimPlayerState Player record; MUST NOT be null.
 */
void Player_AimPreviousPositionAtReset(void *aimPlayerState) {
    CVector3 vector;
    CVector3 *weaponAimPositionPtr;

    weaponAimPositionPtr = &((Player *)aimPlayerState)->actorParts[1].aimPosition;
    Graphu64_SubtractVectors(&vector, &((Player *)aimPlayerState)->resetPosition, weaponAimPositionPtr);
    Graphu64_NormalizeVec3(&vector);
    Graphu64_ScaleVector(&vector, &vector, 30.0f);
    Graphu64_AddVec3(&((Player *)aimPlayerState)->previousPosition, weaponAimPositionPtr, &vector);
}

/**
 * Empty update handler of state 18.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerAfterAimPreviousPositionAtReset_de(void) {
}

/**
 * Clear the player's cooldown and zoom and silence its held sounds.
 * @behavior Clears actor flag 0x800000, sets flag 0x01000000, zeroes cooldown and zoom, and stops and clears the two
 * sound handles through Player_ReleaseObjectHandles. It is the entry handler of state 19.
 * @param widget Player record; MUST NOT be null.
 */
void Player_ResetStunAndReleaseHandles(void *widget) {
    LevelActor *actor = widget;
    Player *player = widget;
    actor->flags &= 0xFF7FFFFF;
    player->cooldown = 0;
    player->zoom = 0.0f;
    actor->flags |= 0x01000000;
    Player_ReleaseObjectHandles((s32) widget);
}

/**
 * Empty state handler stub.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerAfterResetStunAndReleaseHandles_de(void) {
}

/**
 * Clear the player's cooldown and zoom.
 * @behavior Clears actorParts[0].flags bit 0x800000, sets bit 0x01000000 and zeroes cooldown and the zoom word.
 * It is the entry handler of state 20 and leaves the animation and sounds alone.
 * @param actorState Player record; MUST NOT be null.
 */
void Player_ResetStunFlags(void *actorState) {
    Player *actor = actorState;
    actor->actorParts[0].flags &= 0xFF7FFFFF;
    actor->cooldown = 0;
    actor->idleAnimationState = 0;
    actor->actorParts[0].flags |= 0x01000000;
}

/**
 * Empty update handler of state 20.
 * @behavior Does nothing.
 */
void Player_EmptyHandlerAfterResetStunFlags_de(void) {
}

/* Resets an actor's motion state, advances its wait timer, and fires action 0x13 or 0x14 once the timer passes its limit or the game mode allows it. */




/**
 * Freeze the player as it enters the round end wait.
 * @behavior Zeroes roundEndWait, stops the two sound handles, clears actor flag 0x800000, sets 0x01000000, zeroes the
 * velocity words, cooldown and zoom, and selects animation 24100 (g_playerSpecialAnimationTable) or 1. It is the
 * entry handler of state 21.
 * @param widget Player record; MUST NOT be null.
 */
void Playerai_BeginRoundEndWait(Player *widget) {
    s32 clearedActorFlags;

    widget->roundEndWait = 0;
    Player_ReleaseObjectHandles((s32) widget);
    clearedActorFlags = widget->actorParts[0].flags & 0xFF7FFFFF;
    widget->actorParts[0].flags = clearedActorFlags;
    widget->actorMotionWords[0] = 0;
    widget->actorMotionWords[1] = 0;
    widget->actorMotionWords[2] = 0;
    widget->cooldown = 0.0f;
    widget->actorParts[0].flags = clearedActorFlags | 0x01000000;
    widget->idleAnimationState = 0;
    widget->actorParts[0].flags = clearedActorFlags | 0x01000000;
    if (widget->animationTable == &g_playerSpecialAnimationTable) {
        widget->animation = 24100;
    } else {
        widget->animation = 1;
    }
}

/**
 * Hold the player idle until the round end wait finishes, then move it to its final state.
 * @behavior Reapplies the freeze of the entry handler and adds g_frameElapsedTime to roundEndWait. Leaves once that
 * exceeds 75, or earlier when counters round and elapsed are both nonzero. Requests state 20 when round is nonzero
 * and elapsed is 0, else state 19.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_UpdateRoundEndWait(Player *player) {
    f32 wait;
    f32 waitLimit;
    CGameStatus *mode;

    player->actorParts[0].flags &= 0xFF7FFFFF;
    player->actorMotionWords[0] = 0;
    player->actorMotionWords[1] = 0;
    player->actorMotionWords[2] = 0;
    player->cooldown = 0.0f;
    player->idleAnimationState = 0;
    player->actorParts[0].flags |= 0x01000000;
    if (player->animationTable == &g_playerSpecialAnimationTable) {
        player->animation = 24100;
    } else {
        player->animation = 1;
    }
    waitLimit = g_playerRoundEndWaitConstants[1];
    wait = player->roundEndWait + g_frameElapsedTime;
    player->roundEndWait = wait;
    if (wait > waitLimit) {
        goto fire;
    }
    if ((mode = &g_gameSettings.counters)->round != 0 && mode->elapsed != 0) {
        fire:
        if ((mode = &g_gameSettings.counters)->round != 0 && 0 == mode->elapsed) {
            Player_SetPlayerState(player, player, 20);
        } else {
            Player_SetPlayerState(player, player, 19);
        }

    }
}

/**
 * Empty entry handler of state 39.
 * @behavior Does nothing.
 */
void Playerai_NoopRoundEndWaitFirst_de(void) {
}

/**
 * Empty entry handler of state 40.
 * @behavior Does nothing.
 */
void Playerai_NoopRoundEndWaitSecond_de(void) {
}

/**
 * Keep view control working in state 40.
 * @behavior Calls Player_UpdateViewAngles with the airborne view parameters. It is the update handler of state 40.
 * @param player Address of the player record.
 * @param body Address of the player's actor.
 */
void Playerai_UpdateRoundEndViewAngles(s32 player, s32 body) {
    Player_UpdateViewAngles(player, body, &g_playerAirViewAngleParameters);
}

/**
 * Empty entry handler of state 41.
 * @behavior Does nothing.
 */
void Playerai_NoopRoundEndViewAngles_de(void) {
}

/**
 * Roll the view over during a timed wait with no cinema sequence, then end the run.
 * @behavior Does nothing when shortSequenceState is nonzero. Otherwise eases lean toward 1.309 radians unless
 * sequenceFlags bit 0x8000 is set, and calls Player_UpdateRunEndPlayer once poseTimer exceeds 7.5.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_UpdateShortSequenceWait(void *player) {
    Player *actor = player;
    if (actor->shortSequenceState == 0) {
        if ((actor->sequenceFlags & 0x8000) == 0) {
            Graphu64_EaseValueToward(&actor->lean, 1.308997f, 0.25f);
        }
        if (actor->poseTimer > g_playerShortSequenceWaitLimit) {
            Player_UpdateRunEndPlayer(player);
        }
    }
}

/**
 * Empty entry handler of the squat state (state 45).
 * @behavior Does nothing.
 */
void Playerai_NoopBastilleSquatStart(void) {
}

/**
 * Empty update handler of the squat state (state 45).
 * @behavior Does nothing.
 */
void Playerai_NoopBastilleSquatUpdate(void) {
}

/**
 * Raise the reaction flag that the run end transition later clears.
 * @behavior Sets bit 0x20 of the player's flags (the reactionFlags word).
 * @param player Player record; MUST NOT be null.
 */
void Playerai_SetRunEndFlag(struct Player *player) {
    player->flags |= 0x20;
}

/**
 * Suppress control for a delay, then shrink the player and end its run.
 * @behavior Until poseTimer exceeds 60, clears the controller input record and the AI controller's fireRequested and
 * actionFlagFrames. After that sets overkill to 1, the word at 0x1238 to -1 and the word at 0x1230 to 0, clears
 * reaction flag 0x20, calls Player_UpdateRunEndPlayer and sets all three scale components to 0.02.
 * @param runEndPlayer Player record; MUST NOT be null.
 * @hazard The controller pointer is written through without a null check.
 */
void Playerai_UpdateRunEndTransition(void *runEndPlayer)
{
  f32 elapsedTime;
  elapsedTime = ((Player *)(runEndPlayer))->poseTimer;
  if (g_playerRunEndTransitionDelay < elapsedTime)
  {
    ((Player *)(runEndPlayer))->overkill = 1;
    ((Player *)(runEndPlayer))->fxStage = -1;
    ((Player *)(runEndPlayer))->fxTime = 0;
    ((Player *)(runEndPlayer))->reactionFlags = (((Player *)(runEndPlayer))->reactionFlags) & (~0x20);
    Player_UpdateRunEndPlayer(runEndPlayer);
    ((Player *)(runEndPlayer))->scale.x = g_playerRunEndModelScale;
    ((Player *)(runEndPlayer))->scale.y = g_playerRunEndModelScale;
    ((Player *)(runEndPlayer))->scale.z = g_playerRunEndModelScale;
    return;
  }
  ContPad_ClearControllerInput(((Player *)runEndPlayer)->tuning);
  ((AiController *) ((char *) ((Player *) runEndPlayer)->controller))->fireRequested = 0;
  ((AiController *) ((char *) ((Player *) runEndPlayer)->controller))->actionFlagFrames = 0;
}

/**
 * Remember a player and request cinema track 80, finishing that player's run when the track calls back.
 * @behavior Stores the value in g_lifeRegenerationTrackRequest and calls CCinema_RequestTrackWithCallbacks with
 * Playerai_UpdateStoredRunEndPlayer as completion callback; the callback runs at once if the sequence state does not
 * take the request. It is the entry handler of state 34.
 * @param requestValue Address of the player record.
 * @note Only one request is stored; a later call replaces it.
 */
void Playerai_RequestLifeRegenerationTrack(s32 requestValue) {
    g_lifeRegenerationTrackRequest = requestValue;
    CCinema_RequestTrackWithCallbacks(80, 0, addrLow_Playerai_UpdateStoredRunEndPlayer);
}

/**
 * Roll the view over during a death wait with no cinema sequence, then end the run.
 * @behavior Does nothing when shortSequenceState is nonzero. Otherwise eases lean toward 1.309 radians unless
 * sequenceFlags bit 0x8000 is set, and calls Player_UpdateRunEndPlayer once poseTimer exceeds 7.5. The death sequence
 * wait handlers call it.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_UpdateSequenceWait(void *player) {
    Player *actor = player;
    f32 value;

    if (actor->shortSequenceState != 0) {
        return;
    }
    if ((actor->sequenceFlags & 0x8000) == 0) {
        Graphu64_EaseValueToward(&actor->lean, 1.308997f, 0.25f);
    }
    value = actor->poseTimer;
    if (g_playerSequenceWaitLimit < value) {
        Player_UpdateRunEndPlayer(player);
    }
}

/**
 * Start the death sequence used for a death on the ground.
 * @behavior Calls Playerai_TryStartPlayerSequence with sequence type 10. It is the entry handler of state 22.
 * @param player Player record.
 * @param body Player's actor.
 */
void Playerai_StartGroundDeathSequence(void *player, void *body) { Playerai_TryStartPlayerSequence(player, body, 10); }



/**
 * Forward a projectile hit on an actor to the player that controls it.
 * @behavior Calls Playerai_ApplyProjectileStatus with the actor's controller pointer as the player.
 * @param linkedActor Actor that was hit; MUST have a player in its controller field.
 * @param statusArg Passed through unchanged.
 * @param projectileEvent Address of the projectile record, passed through.
 * @hazard The controller pointer is not checked for null.
 */
void Playerai_ApplyLinkedProjectileStatus(void *linkedActor, s32 statusArg, s32 projectileEvent) {
    Playerai_ApplyProjectileStatus((s32) ((LevelActor *) linkedActor)->controller, linkedActor, statusArg, projectileEvent);
}

/**
 * Rebind the player's input to its controller profile and clear all accumulated motion and view offsets.
 * @behavior Initializes the input record with g_botControllerProfile or g_controllerProfiles[slot]. Zeroes speeds,
 * boost, jump delay, pitch, kick, lean, sway, weapon offsets, velocity and cameraOffset; sets active to 1, both
 * velocityScale and cameraScale to 1.0, baseHeight from the owner height, and both previous positions to pos.
 * @param player Player record; MUST NOT be null.
 * @hazard slot is not range checked.
 */
void Playerai_ResetControllerMotion(void *player) {
    Player *object = player;
    void *attributes;
    void *state = object->tuning;
    f32 zero;

    if (object->computer != 0) {
        attributes = g_botControllerProfile;
    } else {
        s32 index = object->slot;
        attributes = (void *)(index << 4);
        attributes = (char *)attributes + index;
        attributes = (void *)((s32)attributes << 3);
        attributes = (char *)attributes + index;
        attributes = (void *)((s32)attributes << 2);
        attributes = (char *)g_controllerProfiles + (s32)attributes;
    }
    ContPad_InitControllerInput(state, attributes);

    object->stick = 0;
    object->lateralSpeed = 0;
    object->landing = 0;
    object->landingLateral = 0;
    object->active = 1;
    object->activeElapsed = 0;
    object->activeBlend = 0;
    object->activeResidual = 0;
    object->jumpDelay = 0;
    object->state758 = 0;
    object->state75C = 0;
    object->locked = 0;
    object->lockState = 0;
    object->pitchBias = 0;
    object->pitchBlendStart = 0;
    object->pitchBlendTarget = 0;
    object->pitchBlendProgress = 0;
    object->pitchOffset = 0;
    object->kickYaw = 0;
    object->lean = 0;
    object->sway[0] = 0;
    object->sway[1] = 0;
    object->sway[2] = 0;
    object->sideOffset = 0;
    object->baseHeight = Playerai_GetObjectOwnerHeight(object);
    object->forwardOffset = 0;
    zero = object->forwardOffset;
    (&object->velocity)->x = (&object->velocity)->y = (&object->velocity)->z = zero;
    object->velocityScale = g_playerMotionResetAndProbeScales;
    object->cameraOffset = zero;
    object->cameraScale = g_playerMotionResetAndProbeScales;
    object->previousPosition = object->pos;
    object->previousTarget = object->pos;
}

/**
 * Tell whether a weapon lists a given class type in the entry list that applies to the player.
 * @behavior Uses the weaponClass list for a human when g_playerWeaponClassMode is 1, else the computerClasses list.
 * Checks up to three entries and stops at the first null. Writes nothing.
 * @param player Player record that selects the list.
 * @param weaponId Index into g_weaponInfoByType; MUST be valid.
 * @param classType Value compared with the third 16-bit field of each entry.
 * @return 1 when an entry matches, otherwise 0.
 */
s32 Playerai_HasWeaponClassType(Player *player, s32 weaponId, s32 classType) {
    s16 **entry;
    s16 **scan;
    WeaponInfo *resource;
    s16 *item;
    s32 i;

    resource = g_weaponInfoByType[weaponId];
    if (player->computer != 0) {
        entry = resource->computerClasses;
        goto scan_setup;
    }
    if (g_playerWeaponClassMode != 1) {
        entry = resource->computerClasses;
        goto scan_setup;
    }
    entry = &resource->weaponClass;

scan_setup:
    i = 0;
    scan = entry;
loop:
    item = *scan;
    if (item == 0) {
        goto null_item;
    }
    if (item[2] != classType) {
        goto mismatch;
    }
    return 1;
null_item:
    return 0;
mismatch:
    i += 1;
    if (i < 3) {
        scan += 1;
        goto loop;
    }
    return 0;
}

/**
 * Test how far an actor could move toward a point without actually moving it.
 * @behavior Saves the first 0x50 bytes of the actor, raises its position by half its height plus eyeHeight, runs
 * Unicol_MoveActorWithCollision toward the target, writes the reached point to position and restores those bytes.
 * @param actor Actor used for the probe; MUST NOT be null.
 * @param position In: target point. Out: reached point.
 * @return 1 when the reached point differs from the target in any component, otherwise 0.
 * @hazard Actor fields beyond offset 0x50 that the collision move changes are not restored.
 */
s32 Playerai_ProbeCollisionAdjustedPosition(LevelActor *actor, CVector3 *position) {
    /* The movement probe changes only the 0x50-byte actor prefix. */
    u8 saved[0x50];
    s32 moved;

    __builtin_memcpy(saved, actor, sizeof(saved));
    ((struct LevelActor *)actor)->position0.y += Gobjinst_GetActorHeight(actor) * (&g_playerMotionResetAndProbeScales)[1];
    ((struct LevelActor *)actor)->position0.y += ((struct LevelActor *)actor)->eyeHeight;
    Unicol_MoveActorWithCollision(actor, *position, &g_defaultProbeMotionSettings);

    moved = (position->x != ((struct LevelActor *)actor)->position0.x) ||
            (position->y != ((struct LevelActor *)actor)->position0.y) ||
            (position->z != ((struct LevelActor *)actor)->position0.z);
    *position = ((struct LevelActor *)actor)->position0;
    __builtin_memcpy(actor, saved, sizeof(saved));

    return moved;
}

/**
 * Measure how far a point is from all players that have a camera, as a total.
 * @behavior Walks the player list and adds the distance from position to each player with a nonzero camera. Writes
 * nothing.
 * @param roundContext Round record that holds the player list.
 * @param position Three floats giving the point to measure from.
 * @return The sum of the distances, 0 when no player qualifies.
 */
f32 Playerai_SumActivePlayerDistances(void *roundContext, f32 *position) {
    f32 result;
    Round *round = roundContext;
    Player *actorView;

    actorView = ((Shared_MenuData *)round)->transientPlayers;
    result = 0.0f;
    if (actorView != 0) {
        do {
            if (actorView->camera != 0) {
                result += Graphu64_GetPointDistance(position, &actorView->pos.x);
            }
            actorView = (Player *)actorView->next;
        } while (actorView != 0);
    }
    return result;
}

/* Returns whether a record in state 3 carries type 0x5E2A or 0x5E5A, or a type in the range 0x7DF to 0x7E3. */

/**
 * Tell whether a walking player is playing an animation of the higher numbered walk group.
 * @behavior Requires pose 3 and animation 24106, 24154 or 2015 through 2019. Writes nothing.
 * @param player Player record; MUST NOT be null.
 * @return 1 when both conditions hold, otherwise 0.
 */
s32 Playerai_IsStateThreeUpperAnimationGroup(struct Player *player) {
    s32 type;

    if (player->pose == 3) {
        type = player->animation;
        if (type == 24106 || type == 24154) {
            return 1;
        }
    }
    return player->pose == 3 && player->animation >= 2015 && player->animation < 2020;
}

/* Returns whether a record in state 3 carries type 0x5E29 or 0x5E59, or a type in the range 0x7DA to 0x7DE.
 * Adapted from Playerai_IsStateThreeUpperAnimationGroup with the type constants changed. */

/**
 * Tell whether a walking player is playing an animation of the lower numbered walk group.
 * @behavior Requires pose 3 and animation 24105, 24153 or 2010 through 2014. Writes nothing.
 * @param player Player record; MUST NOT be null.
 * @return 1 when both conditions hold, otherwise 0.
 */
s32 Playerai_IsStateThreeLowerAnimationGroup(struct Player *player) {
    s32 type;

    if (player->pose == 3) {
        type = player->animation;
        if (type == 24105 || type == 24153) {
            return 1;
        }
    }
    return player->pose == 3 && player->animation >= 2010 && player->animation < 2015;
}

/**
 * Tell whether the player is swimming.
 * @behavior Compares pose with 15, the swimming state. Writes nothing.
 * @param player Player record; MUST NOT be null.
 * @return 1 when pose is 15, otherwise 0.
 */
int Playerai_IsStateFifteen(struct Player *player) {
    return player->pose == 15;
}

/**
 * Keep the player inside the level and track its last grounded position.
 * @behavior When the actor's model record has flag 0x4000, zeroes the vertical velocity. Otherwise, when the actor is
 * more than 5120 below g_sceneMinimumActorHeight, calls Player_PlacePlayerAtSpawnPoint. When the actor has a ground
 * motion state, copies its position to previousTarget.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 */
void Playerai_RecoverOutOfBoundsActor(Player *player, LevelActor *actor) {
    void *actorModelEntryResult;

    actorModelEntryResult = InstHdr_FindActorModelEntry(actor);
    if ((actorModelEntryResult != 0) && (((struct RegionSet *)actorModelEntryResult)->flags & 0x4000)) {
        actor->position1.y = 0;
    } else if (actor->position0.y < (g_sceneMinimumActorHeight - g_playerOutOfBoundsAndMarkerHeightConstants)) {
        Player_PlacePlayerAtSpawnPoint(player, player->model, 0, 0);
    }
    if (InstHdr_GetActorMotionState(actor) != 0) {
        player->previousTarget = actor->position0;
    }
}

/* Places a marker in front of an actor: takes the node in *slot or allocates one from pool
   g_dynamicLightPool, turns the offset (0, 0, distance) into world space by the actor's facing through
   Gobjinst_TransformVectorByActorAim, adds the actor's position and stores it as short coordinates, the height raised by
   the actor's size scaled by (&g_playerOutOfBoundsAndMarkerHeightConstants)[1], with scale g_playerOffsetMarkerScale and the node marked active. */






/* Returns whether the entity registered under an id in g_weaponInfoByType has flag 1 (mode 0) or flag 2
   (mode 1) set in its word; other modes give 0. The interval also holds the empty function
   Playerai_EmptyImpactSoundHook that follows. */




/**
 * Decide whether an impact sound may play under the current settings.
 * @behavior Returns g_gameSettings.bonusIcon for sound 730 when g_gameSettings.local is nonzero. Writes nothing.
 * @param soundContext Unused.
 * @param soundId Sound id being checked.
 * @return The bonusIcon byte for that case (0 disables), otherwise 1.
 */
u8 Playerai_GetImpactSoundEnabled(s32 soundContext, s32 soundId) {
    if (soundId == 730) {
        if (g_gameSettings.local != 0) {
            return g_gameSettings.bonusIcon;
        }
    }
    return 1;
}

/**
 * Keep a dynamic light at a set distance along the player's aim.
 * @behavior Reuses the light in the slot or allocates one from g_dynamicLightPool and stores it there. Enables it at
 * the player position plus the aim rotated (0, 0, distance), raised by half the actor height, and sets its color fade
 * to g_playerOffsetMarkerScale. Does nothing when allocation fails.
 * @param actor Player the light follows; MUST NOT be null.
 * @param slot Holds the light between calls; MUST NOT be null.
 * @param kind Light record descriptor given to Gdynlight_AllocateLightNode on allocation.
 * @param distance Distance along the aim direction in world units.
 */
void Playerai_UpdateOffsetMarker(Player *actor, CDLight **slot, s32 kind, f32 distance) {
    CDLight *marker;
    CVector3 offset;
    CVector3 pos;

    marker = *slot;
    if (marker == 0) {
        marker = Gdynlight_AllocateLightNode(&g_dynamicLightPool, kind);
        if (marker == 0) {
            return;
        }
    }
    *slot = marker;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    Gobjinst_TransformVectorByActorAim(&pos, actor, offset);
    Graphu64_AddVec3(&pos, &pos, &actor->pos);
    marker->m_bEnabled = 1;
    marker->x = pos.x;
    marker->y = pos.y + Gobjinst_GetActorHeight(actor) * (&g_playerOutOfBoundsAndMarkerHeightConstants)[1];
    marker->z = pos.z;
    marker->m_ColorFade = g_playerOffsetMarkerScale;
}

/**
 * Return the light held in a slot to the pool.
 * @behavior When the slot is nonzero, releases it to g_dynamicLightPool and writes 0. Otherwise does nothing.
 * @param ownerActor Unused.
 * @param markerSlot Slot holding the light address; MUST NOT be null.
 */
void Playerai_ReleaseMarkerSlot(void *ownerActor, s32 *markerSlot) {
    s32 lightHandle;

    lightHandle = *markerSlot;
    if (lightHandle != 0) {
        Gdynlight_ReleaseLight(&g_dynamicLightPool, lightHandle);
        *markerSlot = 0;
    }
}

/**
 * Tell whether a weapon has the flag for a given mode.
 * @behavior Tests flags bit 1 for mode 0 and bit 2 for mode 1 of g_weaponInfoByType[id]. Writes nothing.
 * @param id Weapon index; MUST be valid for mode 0 or 1.
 * @param mode 0 or 1.
 * @return 1 when the selected bit is set; 0 when it is clear or mode is any other value.
 */
int Playerai_HasWeaponModeFlag(short id, int mode) {
    switch (mode) {
    case 0:
        if (!(((WeaponInfo *)g_weaponInfoByType[id])->flags & 1)) {
            break;
        }
        return 1;
    case 1:
        if (((WeaponInfo *)g_weaponInfoByType[id])->flags & 2) {
            return 1;
        }
        break;
    }
    return 0;
}

/**
 * Empty hook in the impact sound code.
 * @behavior Does nothing.
 */
void Playerai_EmptyImpactSoundHook(void) {
}

/**
 * Flip the player's toggle mode when its action input is present.
 * @behavior Only when settings.local is 0. Skips when suppressFlaggedActions is set and inputFlags bit 0x20 is set,
 * or when actionFlags bit 0x800 is clear. Otherwise sets toggle to 1 if it was 0, else to 0.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_ToggleActionFlagMode(Player *player) {

    if (g_frontendScreenStatus.settings.local != 0) {
        return;
    }
    if (g_frontendScreenStatus.suppressFlaggedActions != 0) {
        if (player->inputFlags & 0x20) {
            return;
        }
    }
    if (!(player->actionFlags & 0x800)) {
        return;
    }
    if (player->toggle != 0) {
        player->toggle = 0;
        return;
    }
    player->toggle = 1;
}

/**
 * Switch to the alternate of the current weapon when the player asks and owns it.
 * @behavior Only when settings.local is 0. Skips when the weapon is locked and busy, when suppressFlaggedActions and
 * inputFlags bit 0x20 are set, or when actionFlags bit 0x200 is clear. Writes the weapon's alternate to weapon if it
 * is not -1 and the first byte of actions[alternate] is nonzero.
 * @param player Player record; MUST NOT be null.
 * @hazard weapon indexes g_weaponInfoByType without a range check.
 */
void Playerai_SelectAlternateWeapon(Player *player) {
    WeaponInfo *weaponDefinition;
    s16 alternate;
    u16 alternateWeaponBits;

    if (g_frontendScreenStatus.settings.local != 0) {
        return;
    }
    if (player->weaponWheel.m_QuickSelect != 0) {
        if (player->weaponWheel.m_Mode != 0) {
            return;
        }
    }
    if (g_frontendScreenStatus.suppressFlaggedActions != 0) {
        if (player->inputFlags & 0x20) {
            return;
        }
    }
    if (!(player->actionFlags & 0x200)) {
        return;
    }
    weaponDefinition = g_weaponInfoByType[player->weapon];
    alternate = weaponDefinition->alternate;
    alternateWeaponBits = (u16)weaponDefinition->alternate;
    if (alternate == -1) {
        return;
    }
    if (player->actions[alternate][0] != 0) {
        player->weapon = (s16)alternateWeaponBits;
    }
}

/**
 * Set the sound system's clamped level from the height difference of a flagged surface at a point.
 * @behavior For a surface with flag 0x40, takes the whole part of triangle plane height minus polygon height and,
 * when below 1024, sets the level to 1.0 minus that value / 1024. Every other case sets the level to 0.
 * @param surface Collision surface, may be null.
 * @param position Point to sample, may be null.
 */
void Playerai_UpdateSurfaceHeightEffect(void *surface, CVector3 *position) {
    f32 first;
    f32 amount;

    if (surface != 0 && position != 0 &&
        (((Shared_CollisionSurface *)surface)->flags & 0x40)) {
        first = Graphu64_GetTrianglePlaneHeight(surface,
            position->x, position->z);
        amount = (f32)(s32)(first - Region_GetPolygonHeight(surface,
            position->x, position->z));
        if (amount < g_playerSurfaceAudioHeightThreshold) {
            SoundElement_SetClampedAudioLevel(g_playerSurfaceAudioBaseLevel - (amount * g_playerSurfaceAudioHeightScale));
            return;
        }
    }
    SoundElement_SetClampedAudioLevel(0.0f);
}

/**
 * Empty hook placed after the surface height effect.
 * @behavior Does nothing.
 */
void Playerai_EmptySurfaceHeightEffectHook(void) {
}

/**
 * Tell whether the player has enough ammo to use a weapon.
 * @behavior Types 0 and 18 to 21 always pass. Types 1, 2, 5 to 11 and 13 to 15 need the pool named by the weapon
 * class to hold at least its cost. Types 3 and 4 need 3 and 5 of ammo[0]. Type 12 passes with ammo[2] nonzero, else
 * returns the player's count of list 1 effects of types 1007 and 1054. Writes nothing.
 * @param player Player record; MUST NOT be null.
 * @param requestedWeaponType Weapon type 0 to 21.
 * @return Nonzero when usable (for type 12 possibly the effect count), 0 otherwise and for types 16, 17 and above 21.
 * @hazard g_weaponInfoByType is indexed before the type is range checked.
 */
s32 Playerai_PlayerHasAmmoForWeapon(void *player, s32 requestedWeaponType) {
    void *entry;
    s16 *condition;
    char *indexed;
    s32 offset;

    entry = g_weaponInfoByType[requestedWeaponType];
    {
        s32 sw_arg1_value = requestedWeaponType;
        if ((unsigned int)sw_arg1_value > 21) {
            goto sw_arg1_default;
        }
        switch (sw_arg1_value) {
        case 0: goto sw_arg1_0;
        case 1: goto sw_arg1_1;
        case 2: goto sw_arg1_1;
        case 3: goto sw_arg1_3;
        case 4: goto sw_arg1_4;
        case 5: goto sw_arg1_1;
        case 6: goto sw_arg1_1;
        case 7: goto sw_arg1_1;
        case 8: goto sw_arg1_1;
        case 9: goto sw_arg1_1;
        case 10: goto sw_arg1_1;
        case 11: goto sw_arg1_1;
        case 12: goto sw_arg1_12;
        case 13: goto sw_arg1_1;
        case 14: goto sw_arg1_1;
        case 15: goto sw_arg1_1;
        case 16: goto sw_arg1_default;
        case 17: goto sw_arg1_default;
        case 18: goto sw_arg1_0;
        case 19: goto sw_arg1_0;
        case 20: goto sw_arg1_0;
        case 21: goto sw_arg1_0;
        }
    }
    do {
    sw_arg1_1:
    sw_arg1_2:
    sw_arg1_5:
    sw_arg1_6:
    sw_arg1_7:
    sw_arg1_8:
    sw_arg1_9:
    sw_arg1_10:
    sw_arg1_11:
    sw_arg1_13:
    sw_arg1_14:
    sw_arg1_15:
        condition = ((WeaponInfo *)(entry))->weaponClass;
        offset = condition[0] * 2;
        indexed = player;
        indexed += offset;
        return ((Player *)player)->ammo[condition[0]] >= condition[3];
    sw_arg1_3:
        return ((Player *)player)->ammo[0] >= 3;
    sw_arg1_4:
        return ((Player *)player)->ammo[0] >= 5;
    sw_arg1_12:
        if (((Player *)player)->ammo[2] == 0) {
            goto check_external;
        }
    sw_arg1_0:
    sw_arg1_18:
    sw_arg1_19:
    sw_arg1_20:
    sw_arg1_21:
        return 1;
    check_external:
        return Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem[0], player);
    sw_arg1_default:
        return 0;

    } while (0);
}

/**
 * Stub that reports zero.
 * @behavior Changes nothing.
 * @return Always 0.
 */
int Playerai_ReturnZero(void) {
    char unusedStackPadding[0x10]; /* reserves the original stack frame size */
    return 0;
}

/**
 * Return the player to standing once its actor has landed.
 * @behavior When the vertical velocity is at or below 0 and the actor has a ground motion state, requests state 2
 * through Player_SetPlayerState.
 * @param player Player record; MUST NOT be null.
 * @param actor Player's actor; MUST NOT be null.
 * @return 1 when the state change was requested, otherwise 0.
 */
s32 Playerai_TryEnterLandedState(void *player, LevelActor *actor) {
    if (actor->position1.y <= 0.0f && InstHdr_GetActorMotionState(actor) != 0) {
        Player_SetPlayerState(player, actor, 2);
        return 1;
    }
    return 0;
}

/**
 * Pick the movement animation from the forward speed without cutting off animation 4420.
 * @behavior Sets animation 2210 for g_fragTagModelId in all cases. Otherwise, unless animation 4420 is unfinished,
 * sets 2210 when stick is at least 1.024, 2215 when at most -1.024, else 20.
 * @param object Player record; MUST NOT be null.
 */
void Playerai_SelectMovementAnimation(Player *object) {
    int suppress = 0;
    float value;

    if (object->animation == 4420) {
        suppress = object->actorParts[0].animationPending == 0;
    }
    if (object->objectId == g_fragTagModelId) {
        object->animation = 2210;
        return;
    }
    if (!suppress) {
        value = object->stick;
        if (g_playerMovementForwardAnimationThreshold <= value) {
            object->animation = 2210;
            return;
        }
        if (value <= g_playerMovementReverseAnimationThreshold) {
            object->animation = 2215;
            return;
        }
        object->animation = 20;
    }
}

/**
 * Empty hook placed after the movement animation choice.
 * @behavior Does nothing.
 */
void Playerai_EmptyMovementAnimationHook(void) {
}

/**
 * Move the player of the current cinema sequence on to its next run end step.
 * @behavior Calls Player_UpdateRunEndPlayer on g_playerSequenceActor when its respawnHealth is 1, else requests state
 * 34. Then sets g_playerSequenceWindowEnabled to 1 and g_playerSequenceCompletionPending to 0.
 * @hazard g_playerSequenceActor is not checked for null.
 */
void Playerai_AdvanceCurrentRunEndState(void) {
    if (g_playerSequenceActor->respawnHealth == 1) {
        Player_UpdateRunEndPlayer((s32)g_playerSequenceActor);
    } else {
        Player_SetPlayerState(g_playerSequenceActor, g_playerSequenceActor, 34);
    }
    g_playerSequenceWindowEnabled = 1;
    g_playerSequenceCompletionPending = 0;
}

/**
 * Finish the run of the player remembered for the life regeneration track.
 * @behavior Calls Player_UpdateRunEndPlayer on g_lifeRegenerationTrackRequest.
 * @hazard The stored player address MUST still be valid; it is not checked.
 */
void Playerai_UpdateStoredRunEndPlayer(void) {
    Player_UpdateRunEndPlayer(g_lifeRegenerationTrackRequest);
}

/**
 * Stop the player and put it in its idle animation.
 * @behavior Clears actor flag 0x800000, sets 0x01000000, zeroes the velocity words, cooldown and zoom, and selects
 * animation 24100 for g_playerSpecialAnimationTable, else 1.
 * @param player Player record; MUST NOT be null.
 */
void Playerai_ResetMotionAndSelectIdleAnimation(Player *player)
{
  s32 clearedActorFlags;
  clearedActorFlags = player->actorParts[0].flags & 0xFF7FFFFF;
  player->actorParts[0].flags = clearedActorFlags;
  player->actorMotionWords[0] = 0;
  player->actorMotionWords[1] = 0;
  player->actorMotionWords[2] = 0;
  player->cooldown = 0.0f;
  player->actorParts[0].flags = clearedActorFlags | 0x01000000;
  player->idleAnimationState = 0;
  player->actorParts[0].flags = clearedActorFlags | 0x01000000;
  if (player->animationTable == (&g_playerSpecialAnimationTable))
  {
    player->animation = 24100;
    return;
  }
  player->animation = 1;
}

/**
 * Stop controller activity, compact the resource cache and drop the resource held by a load state.
 * @behavior Sets all controller profiles to mode 0, which resets the paks and frees rumble nodes, then drains and
 * compacts the cache. When handle is nonzero, releases it and zeroes handle, state4 and state8.
 * @param resourceLoadState Load state to empty; MUST NOT be null.
 */
void Playerai_ReleasePlayerResource(ResourceLoadState *resourceLoadState) {
    s32 handle;

    Control_SetControllerMode(0);
    Cache_DrainAndCompactResources(0);
    handle = resourceLoadState->handle;
    if (handle != 0) {
        Cache_ReleaseResource(0, handle);
        resourceLoadState->handle = 0;
        resourceLoadState->state4 = 0;
        resourceLoadState->state8 = 0;
    }
}

/**
 * Empty hook placed after the player resource release.
 * @behavior Does nothing.
 */
void Playerai_EmptyPlayerResourceHook(void) {
}

/**
 * Turn a player into the frag tag target and respawn it.
 * @behavior Sets profile->bonus to 1, plays sound 6305, 6505 or 6405 for frag tag skin 0, 1 or 2, clears locked, puts
 * actorParts[1] in actor state 1, places the player at a spawn point and reinitializes its health and definition.
 * @param player Player record; MUST NOT be null and MUST have a profile.
 */
void Playerai_RespawnFragTagPlayer(void *player) {
    s32 mode;

    ((Player *)player)->profile->bonus = 1;
    mode = g_gameSettings.counters.m_nFragTagSkin;
    switch (mode) {
    case 0:
        SoundElement_PlaySoundAtPosition(6305,
                      ((Player *)player)->pos,
                      (s32)&((Player *)player)->pos, -1);
        break;
    case 1:
        SoundElement_PlaySoundAtPosition(6505,
                      ((Player *)player)->pos,
                      (s32)&((Player *)player)->pos, -1);
        break;
    case 2:
        SoundElement_PlaySoundAtPosition(6405,
                      ((Player *)player)->pos,
                      (s32)&((Player *)player)->pos, -1);
        break;
    }
    TeamSelect_EmptyWeaponWheelHook(&((Player *)player)->weaponWheel);
    ((Player *)player)->locked = 0;
    Actor_RequestActorState(&((Player *)player)->actorParts[1], &((Player *)player)->actorParts[1].behaviorFlags, 1);
    Player_PlacePlayerAtSpawnPoint(player, ((Player *)player)->model, 0, 1);
    Playerai_InitializePlayerHealth(player);
}

/**
 * Count the spaces that end a text.
 * @behavior Scans backward from the last character while it is a space and the start has not been reached. Writes
 * nothing.
 * @param textAddress Address of the first character.
 * @param length Number of characters; MUST be at least 1.
 * @return Number of trailing spaces, equal to length for an all space text.
 * @hazard A length of 0 reads the byte before the text.
 */
s32 Playerai_CountTrailingSpaces(s32 textAddress, s32 length) {
    s32 characterIndex;
    s32 result;
    s32 space;

    result = 0;
    space = 32;
    characterIndex = length;
loop_1:
    characterIndex -= 1;
    if (*((u8 *)textAddress + characterIndex) == space) {
        result += 1;
        if (characterIndex > 0) {
            goto loop_1;
        }
    }
    return result;
}

/* The packed state tables store selected callbacks without the KSEG0 base. */
#define ENCODE_MOVEMENT_CALLBACK(callback) ((unsigned int)(callback) - 0x80000000U)

#if defined(VERSION_EU)
struct {
    unsigned int words0[11];
    float floats1[1];
    unsigned int words2[23];
    char text3[4];
    unsigned int words4[5];
    char text5[4];
    unsigned int words6[620];
} g_playerMovementStateWordsDe = {
    {
        0x3FDD2F1C, 0x4030F27C, 0x41A5E354, 0x3F84B5DE, 0x00000000, 0x00000000, 0x00000000, 0x403851EC,
        0x41ACCCCC, 0x3F8A3D71, 0x3FDD2F1C, 0x414F5C2A, 0x3F25E355, 0x00000000, 0x00000000, 0x00000000,
    },
    { 12.960001f },
    {
        0x3F25E355, 0x00000000, 0x00000000, 0x00000000, 0x4123D70A, 0x41F5C28F, 0x41570A3D, 0x4123D70A,
        0x420F5C29, 0x41570A3D, 0x00000000, 0x00000000, 0x00000000, 0x40A3D70A, 0x4175C28F, 0x4075C28F,
        0x40A3D70A, 0x418F5C29, 0x4075C28F, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x3F666666,
    },
    "\?fff",
    {
        0x3F19999A, 0x3E99999A, 0xBFC90FDC, 0x3FC90FDC, 0x3E800000, 0x3F666666, 0x3F19999A, 0x3E99999A,
    },
    "\?fff",
    {
        0x3F19999A, 0x3E99999A, 0xBF490FDC, 0x3FC90FDC, 0x00000000, 0x00000000, 0x3F000000, 0x3E800000,
        0xBD8EFA36, 0x3FC90FDC, 0x40F5C28F, 0x41B851EB, 0x40B851EB, 0x40F5C28F, 0x41D70A3E, 0x40B851EB,
        0x4123D70A, 0x3F449BA6, 0x00000001, 0x4003126F, 0x4175C28F, 0x3F83126F, 0x41A3D70A, 0x3FC49BA6,
        0x41A3D70A, 0x43199999, 0x42CCCCCC, 0x00000001, 0x3ECCCCCD, 0x3F000000, 0x3F800000, 0x3E800000,
        0xBFC90FDC, 0x3FC90FDC, 0x3E4CCCCD, 0x3E800000, 0x3F000000, 0x3E000000, 0xBFC90FDC, 0x3FC90FDC,
        0x3F83126F, 0x40F5C28F, 0x3F03126F, 0x4123D70A, 0x3F449BA6, 0x4123D70A, 0x42999999, 0x424CCCCC,
        0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_ZeroBodyVelocity), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode),
            (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001, 0x00020000, 0x00000000,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Player_StartMovingOnStickInput), ENCODE_MOVEMENT_CALLBACK(Player_UpdateStandingState),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00000001, 0x00020000, (unsigned int)Playerai_StartWalkingMovement_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateWalkingMovement), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000007DA,
        0x00030000, (unsigned int)Player_StartGroundMoveState_eu_AddressWord, ENCODE_MOVEMENT_CALLBACK(Player_UpdateGroundMoveState),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000A64, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_BeginJump),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAscent), (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x000007EE,
            0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAirMotion),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry,
        0x00000800, 0x000007EE, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_BeginLateralLeap), ENCODE_MOVEMENT_CALLBACK(Player_UpdateLateralLeap),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000007EE,
        0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateLeapMotion), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x000007EE, 0x00020000, (unsigned int)g_Player_DampMotionCallbackAddressDe,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState), (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00020000,
            (unsigned int)g_Player_DampMotionCallbackAddressDe, ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState),
            (unsigned int)&g_globalGameplayFlags,
        0x00000080, 0x000008A2, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
        (unsigned int)g_Player_ResetMovementInputCallbackAddressUs, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
            0x00000000, 0x000007DA, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
            (unsigned int)g_Player_ResetMovementInputCallbackAddressUs, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
        0x00000000, 0x000007DA, 0x00020000, (unsigned int)&g_playerStateNoOperationCallbackWords[0x265],
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateSwimmingState), (unsigned int)&g_supportingPlatformCollisionQuery[1].info, 0x00000100,
            0x00000A3C,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ResetObjectVelocity), (unsigned int)g_PlayerResetStunAndMotionCallbackAddressDe,
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00080000, 0x00000001, 0x00020000,
            (unsigned int)Player_StartAimPreviousPositionAtReset_eu_AddressWord,
        ENCODE_MOVEMENT_CALLBACK(Player_AimPreviousPositionAtReset), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00100000, 0x00000001,
            0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerAfterDeath),
            (unsigned int)Playerai_UpdateAfterResetPlayerAfterDeath_eu_AddressWord, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunAndReleaseHandles), 0x00000000,
            (unsigned int)g_defaultActorCollisionInfo, 0x00000000, 0x00000000,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunFlags), ENCODE_MOVEMENT_CALLBACK(Player_EmptyHandlerAfterResetStunFlags_de),
            (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_BeginRoundEndWait),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndWait), (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartGroundDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateGroundDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B58, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartQuicksandDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateQuicksandDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001BBC,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartPrimagenDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdatePrimagenDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001BBD, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartExplosiveDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateExplosiveDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001C20,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartImpalementDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateImpalementDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001C21, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartLavaDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateLavaDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001CE8,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartDisabledCrawlDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateCrawlDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B5D, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartRunningDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRunningDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001D4C,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartBackwardMovingDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateBackwardMovingDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001D51, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartViewSavingDrowningDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateDrowningDeathSequenceWait),
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B6C,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartFallingDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateFallingDeathSequenceWait),
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B62, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartClimbingDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateClimbingDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B5C,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_RequestLifeRegenerationTrack), 0x00000000,
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_InitializeActorModelEffect),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTravelSequence), (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry, 0x00000000,
            0x000007EE,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_ClearPlayerWeaponLock),
            (unsigned int)Playerai_StartMovingSequenceState_eu_x_AddressWord, (unsigned int)&g_portalDefaultCollisionQueryTail,
            0x00008000, 0x000007DA, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerWeaponLock),
        (unsigned int)Playerai_StartStoppedSequenceState_eu_x_AddressWord, (unsigned int)&g_portalDefaultCollisionQueryTail,
            0x00008000, 0x000007DA, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Playerai_OffsetActorForForceMarker),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateHazardDamage), (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x000023F0, 0x00020000, (unsigned int)Playerai_StartTargetFacingEntryVariant1_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTargetFacing), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000001,
        0x00020000, (unsigned int)Playerai_StartRoundEndViewAngles_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndViewAngles), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00000001, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartChestbursterDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B83,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingChestbursterDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingChestbursterDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B84, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartRaptorChestbursterDeathSequence),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRaptorChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001B85,
        0x00010000, (unsigned int)g_Playerai_EnterMovingSequenceStateCallbackAddressDe,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001B86, 0x00010000, (unsigned int)Playerai_StartEntry5B04_eu_AddressWord,
        (unsigned int)Playerai_UpdateEntry5B04_eu_AddressWord, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005B04, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_SetRunEndFlag), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRunEndTransition),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005B05, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ZeroBodyVelocity), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode),
            (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001,
        0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000,
            0x00000001, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_StartMovingOnStickInput),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateStandingState), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005E24,
            0x00020000, (unsigned int)Playerai_StartWalkingMovement_eu_AddressWord, ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateWalkingMovement),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E29, 0x00030000, (unsigned int)Player_StartGroundMoveState_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateGroundMoveState), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000A64,
        0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_BeginJump), ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAscent),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x00005E2D, 0x00020000, 0x00000000,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAirMotion), (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x00005E2D,
            0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_BeginLateralLeap), ENCODE_MOVEMENT_CALLBACK(Player_UpdateLateralLeap),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E2D, 0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateLeapMotion),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005E2D,
        0x00020000, (unsigned int)g_Player_DampMotionCallbackAddressDe, ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState),
            (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00020000,
            (unsigned int)g_Player_DampMotionCallbackAddressDe,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState), (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00030000,
            ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState), (unsigned int)&g_pagerPageCounters[8],
        0x00000040, 0x000008A2, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2,
        0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion), (unsigned int)g_Player_ResetMovementInputCallbackAddressUs,
            (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry, 0x00000000, 0x00005E29, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
        (unsigned int)g_Player_ResetMovementInputCallbackAddressUs, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
            0x00000000, 0x00005E29, 0x00020000, (unsigned int)&g_playerStateNoOperationCallbackWords[0x265],
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateSwimmingState), (unsigned int)&g_supportingPlatformCollisionQuery[1].info,
        0x00000100, 0x00005E28, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ResetObjectVelocity),
            (unsigned int)g_PlayerResetStunAndMotionCallbackAddressDe, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00080000,
            0x00005E24,
        0x00020000, (unsigned int)Player_StartAimPreviousPositionAtReset_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Player_AimPreviousPositionAtReset), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00100000,
            0x00005E24, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerAfterDeath),
        (unsigned int)Playerai_UpdateAfterResetPlayerAfterDeath_eu_AddressWord, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunAndReleaseHandles), 0x00000000,
            (unsigned int)&g_defaultActorCollisionInfo,
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunFlags), ENCODE_MOVEMENT_CALLBACK(Player_EmptyHandlerAfterResetStunFlags_de),
            (unsigned int)g_defaultActorCollisionInfo, 0x00000000, 0x00000000,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_BeginRoundEndWait), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndWait),
            (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartGroundDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateGroundDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B58,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartQuicksandDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateQuicksandDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001BBC, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartPrimagenDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdatePrimagenDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001BBD,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartExplosiveDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateExplosiveDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001C20, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartImpalementDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateImpalementDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001C21,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartLavaDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateLavaDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001CE8, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartDisabledCrawlDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateCrawlDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B5D,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartRunningDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRunningDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001D4C, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_StartBackwardMovingDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateBackwardMovingDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001D51,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartViewSavingDrowningDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateDrowningDeathSequenceWait),
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info,
        0x00000000, 0x00001B6C, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartFallingDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateFallingDeathSequenceWait),
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B62,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartClimbingDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateClimbingDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B63, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_RequestLifeRegenerationTrack),
        0x00000000, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_InitializeActorModelEffect), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTravelSequence),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
        0x00000000, 0x00005E2D, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_ClearPlayerWeaponLock),
            (unsigned int)Playerai_StartMovingSequenceState_eu_x_AddressWord, (unsigned int)&g_portalDefaultCollisionQueryTail,
            0x00008000, 0x00005E29,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerWeaponLock),
            (unsigned int)Playerai_StartStoppedSequenceState_eu_x_AddressWord, (unsigned int)&g_portalDefaultCollisionQueryTail,
            0x00008000, 0x00005E29, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Playerai_OffsetActorForForceMarker),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateHazardDamage), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000023F0,
            0x00020000, (unsigned int)Playerai_StartTargetFacingEntryVariant1_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTargetFacing), (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E24, 0x00020000, (unsigned int)Playerai_StartRoundEndViewAngles_eu_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndViewAngles), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005E24,
        0x00020000, (unsigned int)Playerai_StartRequestCinemaTrack_eu_x_AddressWord,
            (unsigned int)g_PlayerRequestCinemaTrackCallbackAddressUs, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00001B83, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingChestbursterDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B84,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartRaptorChestbursterDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRaptorChestbursterDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B85, 0x00010000, (unsigned int)g_Playerai_EnterMovingSequenceStateCallbackAddressDe,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001B86,
        0x00010000, (unsigned int)Playerai_StartEntry5B04_eu_AddressWord, (unsigned int)Playerai_UpdateEntry5B04_eu_AddressWord,
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005B04, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_SetRunEndFlag),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRunEndTransition), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005B05,
            0x00020000, 0x0000012B, 0x012B012B, 0x012B012B,
        0x012B012B, 0x012B012B, 0x012B0000, 0xBE800000,
    },
};
#endif


#if defined(VERSION_EU_X)
struct {
    unsigned int words0[11];
    float floats1[1];
    unsigned int words2[23];
    char text3[4];
    unsigned int words4[5];
    char text5[4];
    unsigned int words6[620];
} g_playerMovementStateWordsUs = {
    {
        0x3FDD2F1C, 0x4030F27C, 0x41A5E354, 0x3F84B5DE, 0x00000000, 0x00000000, 0x00000000, 0x403851EC,
        0x41ACCCCC, 0x3F8A3D71, 0x3FDD2F1C, 0x414F5C2A, 0x3F25E355, 0x00000000, 0x00000000, 0x00000000,
    },
    { 12.960001f },
    {
        0x3F25E355, 0x00000000, 0x00000000, 0x00000000, 0x4123D70A, 0x41F5C28F, 0x41570A3D, 0x4123D70A,
        0x420F5C29, 0x41570A3D, 0x00000000, 0x00000000, 0x00000000, 0x40A3D70A, 0x4175C28F, 0x4075C28F,
        0x40A3D70A, 0x418F5C29, 0x4075C28F, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x3F666666,
    },
    "\?fff",
    {
        0x3F19999A, 0x3E99999A, 0xBFC90FDC, 0x3FC90FDC, 0x3E800000, 0x3F666666, 0x3F19999A, 0x3E99999A,
    },
    "\?fff",
    {
        0x3F19999A, 0x3E99999A, 0xBF490FDC, 0x3FC90FDC, 0x00000000, 0x00000000, 0x3F000000, 0x3E800000,
        0xBD8EFA36, 0x3FC90FDC, 0x40F5C28F, 0x41B851EB, 0x40B851EB, 0x40F5C28F, 0x41D70A3E, 0x40B851EB,
        0x4123D70A, 0x3F449BA6, 0x00000001, 0x4003126F, 0x4175C28F, 0x3F83126F, 0x41A3D70A, 0x3FC49BA6,
        0x41A3D70A, 0x43199999, 0x42CCCCCC, 0x00000001, 0x3ECCCCCD, 0x3F000000, 0x3F800000, 0x3E800000,
        0xBFC90FDC, 0x3FC90FDC, 0x3E4CCCCD, 0x3E800000, 0x3F000000, 0x3E000000, 0xBFC90FDC, 0x3FC90FDC,
        0x3F83126F, 0x40F5C28F, 0x3F03126F, 0x4123D70A, 0x3F449BA6, 0x4123D70A, 0x42999999, 0x424CCCCC,
        0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_ZeroBodyVelocity), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode),
            (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001, 0x00020000, 0x00000000,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Player_StartMovingOnStickInput), ENCODE_MOVEMENT_CALLBACK(Player_UpdateStandingState),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00000001, 0x00020000, (unsigned int)Playerai_StartWalkingMovement_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateWalkingMovement), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000007DA,
        0x00030000, (unsigned int)Player_StartGroundMoveState_eu_x_AddressWord, ENCODE_MOVEMENT_CALLBACK(Player_UpdateGroundMoveState),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000A64, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_BeginJump),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAscent), (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x000007EE,
            0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAirMotion),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry,
        0x00000800, 0x000007EE, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_BeginLateralLeap), ENCODE_MOVEMENT_CALLBACK(Player_UpdateLateralLeap),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000007EE,
        0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateLeapMotion), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x000007EE, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ClearGlobalFlagBit),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState), (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Player_ClearGlobalFlagBit), ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState), (unsigned int)&g_globalGameplayFlags,
        0x00000080, 0x000008A2, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
        (unsigned int)g_Player_ResetMovementInputCallbackAddressDe, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
            0x00000000, 0x000007DA, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
            (unsigned int)g_Player_ResetMovementInputCallbackAddressDe, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
        0x00000000, 0x000007DA, 0x00020000, (unsigned int)g_Player_ResetMovementInputAddress,
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateSwimmingState), (unsigned int)&g_supportingPlatformCollisionQuery[1].info, 0x00000100,
            0x00000A3C,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ResetObjectVelocity),
            (unsigned int)Player_UpdateAfterResetObjectVelocity_eu_x_AddressWord, (unsigned int)&g_secondaryCollisionContext[1].info,
            0x00080000, 0x00000001, 0x00020000, (unsigned int)Player_StartAimPreviousPositionAtReset_eu_x_AddressWord,
        ENCODE_MOVEMENT_CALLBACK(Player_AimPreviousPositionAtReset), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00100000, 0x00000001,
            0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerAfterDeath),
            (unsigned int)Playerai_UpdateAfterResetPlayerAfterDeath_eu_x_AddressWord,
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunAndReleaseHandles), 0x00000000,
            (unsigned int)g_defaultActorCollisionInfo, 0x00000000, 0x00000000,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunFlags), (unsigned int)Player_UpdateAfterResetStunFlags_eu_x_AddressWord,
            (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_BeginRoundEndWait),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndWait), (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            (unsigned int)addrLow_Playerai_StartRunningDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[5], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B58, 0x00010000, (unsigned int)addrLow_Playerai_StartClimbingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[7], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001BBC,
        0x00010000, (unsigned int)g_Playerai_InitializeActorModelEffectCallbackAddressUs,
            (unsigned int)addrLow_Playerai_InitializeActorModelEffect, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001BBD, 0x00010000, (unsigned int)addrLow_Playerai_StartPrimagenDeathSequence_us,
        (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[9], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001C20, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartImpalementDeathSequence),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateImpalementDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001C21, 0x00010000, (unsigned int)addrLow_Playerai_StartFallingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[8], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001CE8,
        0x00010000, (unsigned int)addrLow_Playerai_StartImpalementDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateImpalementDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001B5D, 0x00010000, (unsigned int)addrLow_Playerai_StartChestbursterDeathSequence_us,
        (unsigned int)addrLow_Playerai_UpdateChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001D4C, 0x00010000, (unsigned int)addrLow_Playerai_StartSwimmingChestbursterDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateSwimmingChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001D51, 0x00010000, (unsigned int)addrLow_Playerai_StartBackwardMovingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[6],
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B6C,
        0x00010000, (unsigned int)addrLow_Playerai_StartSwimmingRaptorChestbursterDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait_us,
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B62, 0x00010000,
            (unsigned int)addrLow_Playerai_StartRaptorChestbursterDeathSequence_us,
        (unsigned int)addrLow_Playerai_UpdateRaptorChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001B5C, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_RequestLifeRegenerationTrack), 0x00000000,
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_InitializeActorModelEffect),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTravelSequence), (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry, 0x00000000,
            0x000007EE,
        0x00010000, (unsigned int)Playerai_StartMovingSequenceState_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_EnterMovingSequenceState), (unsigned int)&g_portalDefaultCollisionQueryTail, 0x00008000,
            0x000007DA, 0x00020000, (unsigned int)Playerai_StartStoppedSequenceState_eu_x_AddressWord,
        ENCODE_MOVEMENT_CALLBACK(Playerai_EnterStoppedSequenceState), (unsigned int)&g_portalDefaultCollisionQueryTail, 0x00008000, 0x000007DA,
            0x00030000, ENCODE_MOVEMENT_CALLBACK(Playerai_OffsetActorForForceMarker), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateHazardDamage),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x000023F0, 0x00020000, (unsigned int)Playerai_StartTargetFacing_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTargetFacing), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000001,
        0x00020000, (unsigned int)Playerai_StartRequestCinemaTrack_eu_x_AddressWord,
            (unsigned int)g_PlayerRequestCinemaTrackCallbackAddressUs, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00000001, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartChestbursterDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B83,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingChestbursterDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingChestbursterDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B84, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartRaptorChestbursterDeathSequence),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRaptorChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001B85,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingRaptorChestbursterDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B86, 0x00010000,
            (unsigned int)Playerai_StartEntry5B04_eu_x_AddressWord,
        (unsigned int)Playerai_UpdateEntry5B04_eu_x_AddressWord, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005B04, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_SetRunEndFlag),
            (unsigned int)addrLow_Playerai_UpdateGroundDeathSequenceWait_us, (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005B05, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ZeroBodyVelocity), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode),
            (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000, 0x00000001,
        0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateFlyMode), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00000000,
            0x00000001, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_StartMovingOnStickInput),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateStandingState), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005E24,
            0x00020000, (unsigned int)Playerai_StartWalkingMovement_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateWalkingMovement), (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E29, 0x00030000, (unsigned int)Player_StartGroundMoveState_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateGroundMoveState), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00000A64,
        0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_BeginJump), ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAscent),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x00005E2D, 0x00020000, 0x00000000,
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateJumpAirMotion), (unsigned int)&g_collisionSurfaceExcludedFromTraceJumpEntry, 0x00000800, 0x00005E2D,
            0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_BeginLateralLeap), ENCODE_MOVEMENT_CALLBACK(Player_UpdateLateralLeap),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E2D, 0x00020000, 0x00000000, ENCODE_MOVEMENT_CALLBACK(Player_UpdateLeapMotion),
            (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x00005E2D,
        0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ClearGlobalFlagBit), ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState),
            (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ClearGlobalFlagBit),
        ENCODE_MOVEMENT_CALLBACK(Player_UpdateWadingState), (unsigned int)&g_globalGameplayFlags, 0x00000080, 0x000008A2, 0x00030000,
            ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState), (unsigned int)&g_pagerPageCounters[8],
        0x00000040, 0x000008A2, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_AbsorbImpact), ENCODE_MOVEMENT_CALLBACK(Player_UpdateFloatingState),
            (unsigned int)&g_pagerPageCounters[8], 0x00000040, 0x000008A2,
        0x00030000, ENCODE_MOVEMENT_CALLBACK(Player_DampMotion), (unsigned int)g_Player_ResetMovementInputCallbackAddressDe,
            (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry, 0x00000000, 0x00005E29, 0x00020000,
            ENCODE_MOVEMENT_CALLBACK(Player_DampMotion),
        (unsigned int)g_Player_ResetMovementInputCallbackAddressDe, (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
            0x00000000, 0x00005E29, 0x00020000, (unsigned int)g_Player_ResetMovementInputAddress,
            ENCODE_MOVEMENT_CALLBACK(Player_UpdateSwimmingState), (unsigned int)&g_supportingPlatformCollisionQuery[1].info,
        0x00000100, 0x00005E28, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Player_ResetObjectVelocity),
            (unsigned int)Player_UpdateAfterResetObjectVelocity_eu_x_AddressWord, (unsigned int)&g_secondaryCollisionContext[1].info,
            0x00080000, 0x00005E24,
        0x00020000, (unsigned int)Player_StartAimPreviousPositionAtReset_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Player_AimPreviousPositionAtReset), (unsigned int)&g_secondaryCollisionContext[6].info, 0x00100000,
            0x00005E24, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_ResetPlayerAfterDeath),
        (unsigned int)Playerai_UpdateAfterResetPlayerAfterDeath_eu_x_AddressWord, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunAndReleaseHandles), 0x00000000,
            (unsigned int)&g_defaultActorCollisionInfo,
        0x00000000, 0x00000000, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Player_ResetStunFlags),
            (unsigned int)Player_UpdateAfterResetStunFlags_eu_x_AddressWord, (unsigned int)&g_defaultActorCollisionInfo,
            0x00000000, 0x00000000,
        0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_BeginRoundEndWait), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRoundEndWait),
            (unsigned int)&g_defaultActorCollisionInfo, 0x00000000, 0x00000000, 0x00010000,
            (unsigned int)addrLow_Playerai_StartRunningDeathSequence_us,
        (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[5], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001B58, 0x00010000, (unsigned int)addrLow_Playerai_StartClimbingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[7], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001BBC, 0x00010000, (unsigned int)g_Playerai_InitializeActorModelEffectCallbackAddressUs,
            (unsigned int)addrLow_Playerai_InitializeActorModelEffect, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001BBD,
        0x00010000, (unsigned int)addrLow_Playerai_StartPrimagenDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[9], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001C20, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartImpalementDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateImpalementDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001C21,
            0x00010000, (unsigned int)addrLow_Playerai_StartFallingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[8], (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001CE8, 0x00010000, (unsigned int)addrLow_Playerai_StartImpalementDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateImpalementDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001B5D,
        0x00010000, (unsigned int)addrLow_Playerai_StartChestbursterDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001D4C, 0x00010000, (unsigned int)addrLow_Playerai_StartSwimmingChestbursterDeathSequence_us,
        (unsigned int)addrLow_Playerai_UpdateSwimmingChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001D51, 0x00010000, (unsigned int)addrLow_Playerai_StartBackwardMovingDeathSequence_us,
            (unsigned int)g_playerSequenceRunEndUpdateCallbackRecords[6],
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info,
        0x00000000, 0x00001B6C, 0x00010000, (unsigned int)addrLow_Playerai_StartSwimmingRaptorChestbursterDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait_us,
            (unsigned int)&g_supportingPlatformCollisionQuery[4].info, 0x00000000, 0x00001B62,
        0x00010000, (unsigned int)addrLow_Playerai_StartRaptorChestbursterDeathSequence_us,
            (unsigned int)addrLow_Playerai_UpdateRaptorChestbursterDeathSequenceWait_us, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
            0x00000000, 0x00001B63, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_RequestLifeRegenerationTrack),
        0x00000000, (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00000000, 0x00010000,
            ENCODE_MOVEMENT_CALLBACK(Playerai_InitializeActorModelEffect), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTravelSequence),
            (unsigned int)&g_collisionSurfaceExcludedFromTraceTravelEntry,
        0x00000000, 0x00005E2D, 0x00010000, (unsigned int)Playerai_StartMovingSequenceState_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_EnterMovingSequenceState), (unsigned int)&g_portalDefaultCollisionQueryTail, 0x00008000,
            0x00005E29,
        0x00020000, (unsigned int)Playerai_StartStoppedSequenceState_eu_x_AddressWord,
            ENCODE_MOVEMENT_CALLBACK(Playerai_EnterStoppedSequenceState), (unsigned int)&g_portalDefaultCollisionQueryTail, 0x00008000,
            0x00005E29, 0x00030000, ENCODE_MOVEMENT_CALLBACK(Playerai_OffsetActorForForceMarker),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateHazardDamage), (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000, 0x000023F0,
            0x00020000, (unsigned int)Playerai_StartTargetFacing_eu_x_AddressWord, ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateTargetFacing),
            (unsigned int)&g_secondaryCollisionContext[1].info,
        0x00000000, 0x00005E24, 0x00020000, (unsigned int)Playerai_StartRequestCinemaTrack_eu_x_AddressWord,
            (unsigned int)g_PlayerRequestCinemaTrackCallbackAddressUs, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005E24,
        0x00020000, (unsigned int)Playerai_StartRequestCinemaTrackDe_eu_x_AddressWord,
            (unsigned int)g_PlayerRequestCinemaTrackCallbackAddressDe, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00001B83, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingChestbursterDeathSequence),
        ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000, 0x00001B84,
            0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartRaptorChestbursterDeathSequence), ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateRaptorChestbursterDeathSequenceWait),
            (unsigned int)((char *)&g_particleOwnerEffectFlags + 8),
        0x00000000, 0x00001B85, 0x00010000, ENCODE_MOVEMENT_CALLBACK(Playerai_StartSwimmingRaptorChestbursterDeathSequence),
            ENCODE_MOVEMENT_CALLBACK(Playerai_UpdateSwimmingRaptorChestbursterDeathSequenceWait), (unsigned int)((char *)&g_particleOwnerEffectFlags + 8), 0x00000000,
            0x00001B86,
        0x00010000, (unsigned int)Playerai_StartEntry5B04_eu_x_AddressWord,
            (unsigned int)Playerai_UpdateEntry5B04_eu_x_AddressWord, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005B04, 0x00020000, ENCODE_MOVEMENT_CALLBACK(Playerai_SetRunEndFlag),
        (unsigned int)addrLow_Playerai_UpdateGroundDeathSequenceWait_us, (unsigned int)&g_secondaryCollisionContext[1].info, 0x00000000,
            0x00005B05, 0x00020000, 0x0000012B, 0x012B012B, 0x012B012B,
        0x012B012B, 0x012B012B, 0x012B0000, 0xBE800000,
    },
};
#endif
#undef ENCODE_MOVEMENT_CALLBACK

/* Retained data for this translation unit. */

#if defined(VERSION_EU_X)
char s_PlayeraiSelectmovementanimationElsIndeText[8] =
    "els inde";
#endif
#if defined(VERSION_EU)
unsigned int k_playeraiSelectMovementAnimationInstructionWords[2] = {
    0x2694FFFF, 0x8EA20024,
};
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/* Damage scaling: 8.8 fixed-point amount to float, base and difficulty scales, the primary and secondary attack-mode scales, and the final damage multiplier. */
float g_playerDamageFixedPointScale = 0.00390625f;
float g_playerDamageBaseScale = 0.25f;
float g_playerDamageDifficultyScale = 256.0f;
float g_playerDamagePrimaryFixedPointScale = 0.00390625f;
float g_playerDamagePrimaryModeScale = 0.6f;
float g_playerDamageSecondaryFixedPointScale = 0.00390625f;
float g_playerDamageSecondaryModeScale = 0.8f;
float g_playerDamageAndDistanceConstants = 256.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerWalkingCrouchThreshold = 5.11999989f;
float g_playerWalkingCrouchReleaseThreshold = 5.11999989f;
float g_playerWalkingJumpDelayLimit = 11.25f;
float g_playerWalkingStepSpeedThreshold = 5.11999989f;
float g_playerWalkingStepInterval = 6.0f;
float g_playerWalkAnimationSwapTime = 10.0f;
float g_playerWalkFireDurations[10] = {8.0f, 12.0f, 8.0f, 23.0f, 8.0f, 23.0f, 8.0f, 23.0f, 7.0f, 23.0f};
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerAimDefaultRotationW = 1.0f;
float g_playerAimConeAngleScale = 0.5f;
float g_playerAimForwardDistance = 1.0f;
float g_playerAimPrimaryTurnScale = 0.75f;
float g_playerAimSecondaryTurnScale = 0.75f;
float g_playerAimFallbackTurnScale = 0.5f;
float g_playerAimTurnRootBase = 1.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerMovementForwardAnimationThreshold = 1.02400005f;
float g_playerMovementReverseAnimationThreshold = -1.02400005f;
#endif

f32 g_playerRideInitialSpeedHalf = 34.5599976f;

float g_playerDefaultOwnerHeight = 82.9439926f;
float g_playerOwnerHeightScale = 0.899999976f;
float g_playerUndefinedActorHeight = 92.159996f;

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
f32 g_playerDamageTimerDurationScale = 15.0f;
#endif
#if defined(VERSION_DE)
float g_playerReactionReserveTarget = 1.0f;
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerImpulseScale = 15.0f;
f32 g_playerSourceEffectDuration = 105.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
float g_playerModelBlendRate = 0.200000003f;
float g_playerHudSprite1FCOffset = -50.0f;
float g_playerHudSprite1FBCenterScale = 0.5f;
float g_playerHudSprite1FBOffset = 32.0f;
float g_playerHudSprite201Offset = -50.0f;
float g_playerHudSprite201HeightScale = 1.5f;
const struct ScalarPair g_playerEyeMarkerYawAndHeight = { 0.0174532942f, 20.0f };
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/* de only: the jump input delay limit and initial speed scales sit before the ascent table. */
float g_playerJumpInputDelayLimit = 11.25f;
float g_playerJumpInitialSpeedScale = 389.119995f;
float g_playerJumpInitialSpeedScaleSpecial = 481.279999f;
#endif

/* Jump landing limits, lateral leap speeds and impact damping. */
f32 g_playerJumpLandingHeightLimits[2] = { 61.4399986f, 61.4399986f };
float g_playerLateralLeapNegativeInputSpeed = -30.7199993f;
float g_playerLateralLeapPositiveInputSpeed = 30.7199993f;
float g_playerLateralLeapInitialVerticalSpeed = 307.199982f;
float g_playerLateralLeapDuration = 1.5f;
float g_playerLateralLeapVerticalSpeed = 307.199982f;
const f32 g_playerImpactHorizontalDamping = 0.5f;
const f32 g_playerImpactVerticalDamping = 0.75f;
const f32 g_playerImpactMinimumVerticalSpeed = -51.1999969f;

/* Motion animation thresholds, round-end and sequence waits, force marker, crouch clearance, action blend and weapon charge blend constants. */
float g_playerFloatForwardAnimationThreshold = 1.02400005f;
float g_playerFloatReverseAnimationThreshold = -1.02400005f;
float g_playerFloatPoseMinimumDuration = 2.0f;
f32 g_playerRoundEndWaitConstants[2] = { 0.0170442332f, 75.0f };
float g_playerShortSequenceWaitLimit = 7.5f;
float g_playerRunEndTransitionDelay = 60.0f;
float g_playerRunEndModelScale = 0.0199999996f;
float g_playerSequenceWaitLimit = 7.5f;
float k_playeraiForceMarkerActorOffset = 18.75f;
float g_playerForceMarkerTilt = 6.28318548f;
float g_playerForceMarkerBasisScale = 384.0f;
float g_playerStateBlendTarget = 0.401425779f;
float g_playerSpeedThreshold = 5.11999989f;
f32 g_playerCrouchDepthAndMinimumFall[2] = { 40.9599991f, 0.00100000005f };
f32 g_playerCrouchMinimumRiseAndBaseClearance[2] = { 0.00100000005f, 40.9599991f };
f32 g_playerCrouchClearanceMinimum = -10.2399998f;
f32 g_playerCrouchClearanceMaximum = 10.2399998f;
f32 g_playerActionBlendTargetAndMinimumStep[2] = { 66.5599976f, 0.00100000005f };
float g_playerActionBlendMinimumRise = 0.00100000005f;
float g_playerWeaponChargeBlendTarget = 0.699999988f;
float g_playerWeaponChargeBlendCutoff = 0.00999999978f;
float g_playerBodyFlagStatePitchOffset = 1.57079649f;

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/* The match countdown digit layout: digit scales, limits, centring, positions and digit offsets. */
float g_playerMatchCountdownDigitScales = 0.0166666675f;
float g_playerMatchCountdownSecondsPerMinute = 60.0f;
float g_playerMatchCountdownDigitLimit = 1.0f;
float g_playerMatchCountdownFractionLimit = 30.0f;
float g_playerMatchCountdownCenterXScale = 0.5f;
float g_playerMatchCountdownSpriteScale = 0.800000012f;
f32 g_playerMatchCountdownStandardPosition[2] = { 10.0f, 0.5f };
f32 g_playerMatchCountdownAlternatePosition[2] = { 20.0f, 0.5f };
float g_playerMatchCountdownDigitOffsets = 7.0f;
float g_playerMatchCountdownSecondDigitOffset = 6.0f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/* Countdown sprite offset and the force marker unit, reach, strength and projection scale. */
f32 g_playerMatchCountdownSpriteOffsets[1] = { 12.0f };
float g_playerForceMarkerUnit = 1.0f;
float g_playerForceMarkerMaximumDistance = 9.99999975e-06f;
float g_playerForceMarkerStrength = 100000000.0f;
float g_playerForceMarkerProjectionScale = 0.5f;
#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X) || defined(VERSION_US) || defined(VERSION_US_REV1)
/* The damage timer unit scale (g_playerDamageTimerConstants[1]), frame scale and frame default. */
float k_PlayerDrawtintedplayerEncodedWordsBlock2 = 256.0f;
struct ScalarFloat g_playerDamageTimerFrameScale = { 11.0f };
struct ScalarFloat g_playerDamageTimerFrameDefault = { 255744.0f };
#endif

/* US light heights and ammo icon offsets player.cpp reads; the reference holds them at the fact addresses (v7). */
#if defined(VERSION_US)
float g_playerPrimaryLightHeight = 0.5f;
float g_playerSecondaryLightHeight = 0.5f;
float g_playerSecondaryLightRadiusUs = 1.0f;
float g_playerRangeLightHeight = 0.5f;
float g_playerAmmoIconHalfWidth = 32.0f;
float g_playerAmmoCounterAIconYOffset = 8.0f;
float g_playerAmmoCounterBIconYOffset = 8.0f;
float g_playerAmmoCounterCIconYOffset = 8.0f;
#endif
