#include "Common/actorresourceheader.h"
#include "Common/rec.h"
#include "Ai/Weapon/weapon.h"
#include "Common/player_record_and_fragtag_views.h"
#include "Engine/Audio/channel.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Ai/weaponai.h"
#include "Weapon/weapon.h"
#include "Common/playerprofiles.h"
#include "Common/ai_behaviour_types.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "World/playerprofile.h"
#include "Common/player_sequence_state.h"
#include "Engine/Audio/T2SoundElement.h"
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
#include "Render/weapon_initializechargeandstartupcues_data.h"
#include "Menu/pak_load.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Ai/player_alternate_fire.h"
#include "Weapons/player_updatefragtagselection.h"
#include "Camera/camera.h"

/**
 * Draws a red translucent marker shape at a node's matrix.
 * @behavior If the node's `overlayState` is set, appends matrix and render state commands to g_displayListCursor,
 * rewrites the
 * four g_weaponRedMarkerVertices and draws two triangles; when its `aimTarget` is set also draws a red particle
 * quad. Uses the g_lightingBufferIndex matrix copy.
 * @param object Marker actor holding the node.
 * @param drawContext Unused.
 */
void Weaponai_DrawRedMarkerQuad(void *object, void *drawContext) {
    MarkerActor *actor = object;
    MarkerNode *node;
    s32 red, alpha;
    node = (MarkerNode *)actor->record.actorParts[0].linkedPlayer;
    if (node->record.overlayState) {
        gSPMatrix(g_displayListCursor++, (uintptr_t)&node->record.beams[g_lightingBufferIndex], G_MTX_LOAD);
        gDPPipeSync(g_displayListCursor++);
        Geometry_InvalidateMaterialKeys();
        Geometry_SetModePreset(14);
        Geometry_SetCombineMode(28);
        red = 200; alpha = 150;
        gSPGeometryMode(g_displayListCursor++, G_CULL_BACK | G_FOG | G_LIGHTING | G_TEXTURE_GEN | 0x80, 0);
        gSPGeometryMode(g_displayListCursor++, 0, G_SHADE | G_SHADING_SMOOTH);
        g_weaponRedMarkerVertices[0].x = 1;
        g_weaponRedMarkerVertices[0].y = 1;
        g_weaponRedMarkerVertices[0].z = 0;
        g_weaponRedMarkerVertices[0].flag = 0;
        g_weaponRedMarkerVertices[0].s = 0;
        g_weaponRedMarkerVertices[0].t = 0;
        g_weaponRedMarkerVertices[0].r = red;
        g_weaponRedMarkerVertices[0].g = 0;
        g_weaponRedMarkerVertices[0].b = 0;
        g_weaponRedMarkerVertices[0].a = red;
        g_weaponRedMarkerVertices[1].x = -1;
        g_weaponRedMarkerVertices[1].y = 1;
        g_weaponRedMarkerVertices[1].z = 0;
        g_weaponRedMarkerVertices[1].flag = 0;
        g_weaponRedMarkerVertices[1].s = 0;
        g_weaponRedMarkerVertices[1].t = 0;
        g_weaponRedMarkerVertices[1].r = red;
        g_weaponRedMarkerVertices[1].g = 0;
        g_weaponRedMarkerVertices[1].b = 0;
        g_weaponRedMarkerVertices[1].a = red;
        g_weaponRedMarkerVertices[2].x = 15;
        g_weaponRedMarkerVertices[2].y = 1;
        g_weaponRedMarkerVertices[2].z = -1;
        g_weaponRedMarkerVertices[2].flag = 0;
        g_weaponRedMarkerVertices[2].s = 0;
        g_weaponRedMarkerVertices[2].t = 0;
        g_weaponRedMarkerVertices[2].r = red;
        g_weaponRedMarkerVertices[2].g = 0;
        g_weaponRedMarkerVertices[2].b = 0;
        g_weaponRedMarkerVertices[2].a = alpha;
        g_weaponRedMarkerVertices[3].x = -15;
        g_weaponRedMarkerVertices[3].y = 1;
        g_weaponRedMarkerVertices[3].z = -1;
        g_weaponRedMarkerVertices[3].flag = 0;
        g_weaponRedMarkerVertices[3].s = 0;
        g_weaponRedMarkerVertices[3].t = 0;
        g_weaponRedMarkerVertices[3].r = red;
        g_weaponRedMarkerVertices[3].g = 0;
        g_weaponRedMarkerVertices[3].b = 0;
        g_weaponRedMarkerVertices[3].a = alpha;
        gSPVertex(g_displayListCursor++, (u32)g_weaponRedMarkerVertices, 4, 0);
        gSP1Triangle(g_displayListCursor++, 0, 1, 2, 0);
        gSP1Triangle(g_displayListCursor++, 1, 2, 3, 0);
        if ((s32)node->record.aimTarget) Fx_DrawRedParticleQuad((uintptr_t)&node->record.dots[g_lightingBufferIndex]);
    }
}

/**
 * Finds a replacement weapon with ammo, searching slot categories above the current one, then below.
 * @behavior Takes the selected weapon's category (0 if outside 0 to 7), checks the first slot of each category
 * from one higher up to 7, then from one lower down to 1. Slot 6 needs at least 11 ammo[0]. In the upward pass
 * computer players skip slots 18 and up.
 * @param player Player to search.
 * @return The weapon index, or 0 when none qualifies.
 */
s32 Weaponai_FindNextUsableWeapon(void *player)
{
    s32 slot;
    s32 category;
    s32 special;
    Player *actor;
    char *indexed;
    char *scan;

    actor = player;
    category = actor->weaponSlots[actor->selectedAction].action;
    if (category < 0) {
        category = 0;
    }
    if (category >= 8) {
        category = 0;
    }

    category++;
    if (category < 8) {
        special = 6;
        do {
            for (slot = 0; slot < 22; slot++) {
                if (category == actor->weaponSlots[slot].action) {
                    break;
                }
            }
            if ((slot < 22) && Playerai_PlayerHasAmmoForWeapon(actor, slot)) {
                if ((slot != special) || (actor->ammo[0] >= 11)) {
                    if ((actor->computer == 0) || (slot < 18)) {
                        return slot;
                    }
                }
            }
            category++;
            slot = 0;
        } while (category < 8);
    }

    category = actor->weaponSlots[actor->selectedAction].action;
    if (category < 0) {
        category = 0;
    }
    if (category >= 8) {
        category = 0;
    }

    category--;
    if (category > 0) {
        special = 6;
        do {
            for (slot = 0; slot < 22; slot++) {
                if (category == actor->weaponSlots[slot].action) {
                    break;
                }
            }
            if ((slot < 22) && Playerai_PlayerHasAmmoForWeapon(actor, slot)) {
                if ((slot != special) || (actor->ammo[0] >= 11)) {
                    return slot;
                }
            }
            category--;
            slot = 0;
        } while (category > 0);
    }
    return 0;
}

/**
 * Cycles to the next weapon with ammo in slot category order, wrapping around.
 * @behavior Checks categories above the selected one up to 7, then from 1 up to below it. If none has ammo plays
 * sound 3405.
 * @param player View of the player's weapon category table and selection.
 * @return The new weapon index, or the current selection when none qualifies.
 */
s32 Weaponai_NextAvailableWeapon(ObjectWeaponsNextAvailableWeapon *player) {
    s32 value;
    s32 number;
    s32 index;
    s32 result;

    value = player->record.actions[player->record.selectedAction][1];
    if (value < 0) {
        value = 0;
    }
    if (value >= 8) {
        value = 0;
    }
    value++;
    while (value < 8) {
        number = 0;
        while ((number < 22) && (value != player->record.actions[number][1])) {
            number++;
        }
        if ((number < 22) && (Playerai_PlayerHasAmmoForWeapon(player, number) != 0)) {
            return number;
        }
        value++;
    }
    value = player->record.actions[player->record.selectedAction][1];
    number = 1;
    while (number < value) {
        index = 0;
        while ((index < 22) && (number != player->record.actions[index][1])) {
            index++;
        }
        if ((index < 22) && (Playerai_PlayerHasAmmoForWeapon(player, index) != 0)) {
            return index;
        }
        number++;
    }
    SoundElement_PlayFlatSound(3405);
    result = player->record.selectedAction;
    return result;
}

/**
 * Per-frame weapon update: ticks timers, handles a pending switch and runs the weapon callbacks.
 * @behavior Returns while the owner is stunned. Reaction flag 0x2000 scales the frame time for this update.
 * Counts down cooldown and charge, clears the actor's `team`, requests state 1 for action code 1 or a changed
 * weapon, calls the hook and weapon callbacks, updates the held model and restores the frame time.
 * @param actorStorage Weapon marker actor with its owner.
 * @param stateController Weapon fire state.
 */
void Weaponai_UpdateCallbacksAndTimers(void *actorStorage, void *stateController) {
    void *actor;
    s16 index;
    s32 value;
    f32 old_delta;
    f32 scaled_delta;
    f32 zero;
    f32 timer;
    void *callback_owner;
    void (*callback)(void *, void *);

    actor = ((WeaponMarkerActorContext *)(actorStorage))->actor.controller;
    index = ((Player *)(actor))->pose;
    value = g_weaponActionRecords[index].action;

    if (0.0f < ((Player *)(actor))->cooldown) {
        return;
    }

    old_delta = g_frameElapsedTime;
    scaled_delta = old_delta * g_weaponMarkerDeltaScale;
    if (actor != 0 && (((Player *)(actor))->reactionFlags & 0x2000)) {
        g_frameElapsedTime = scaled_delta;
    } else {
        g_frameElapsedTime = old_delta;
    }

    timer = ((WeaponFireState *)(stateController))->cooldown;
    zero = 0.0f;
    if (zero < timer) {
        ((WeaponFireState *)(stateController))->cooldown = timer - g_frameElapsedTime;
        ((WeaponMarkerActorContext *)(actorStorage))->actor.team = 0;
    } else {
        ((WeaponMarkerActorContext *)(actorStorage))->actor.team = 0;
    }

    if (zero < ((WeaponFireState *)(stateController))->charge) {
        ((WeaponFireState *)(stateController))->charge -= g_frameElapsedTime;
    }

    if (value == 1) {
        Actor_RequestActorState(actorStorage, stateController, 1);
    }
    if (((Player *)(actor))->weapon != ((Player *)(actor))->selectedAction) {
        ((Player *)(actor))->chargeEnabled = 0;
        Actor_RequestActorState(actorStorage, stateController, 1);
    }

    callback_owner = ((WeaponFireState *)(stateController))->ai.modeInfo;
    if (callback_owner != 0) {
        callback = ((struct InteractionModeInfo *) callback_owner)->update;
        if (callback != 0) {
            callback(actorStorage, stateController);
        }
    }

    callback = ((WeaponInfo *) g_weaponInfoByType[((Player *) actor)->selectedAction])->callback;
    if (callback != 0) {
        callback(actorStorage, stateController);
    }
    Playerai_UpdateHeldWeaponModel(actor);
    g_frameElapsedTime = old_delta;
}

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))


/**
 * Equips the pending weapon and requests weapon state 0 (non-European builds).
 * @behavior Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction,
 * loads the animation table and count, posts the weapon name after frame 5 and clears spin, charge and actor
 * color. Always requests state 0.
 * @param actor Weapon actor whose controller is the player.
 * @param weaponFireState Weapon fire state.
 */
void Weaponai_InitializeSwitchAndRequestIdle(void *actor, void *weaponFireState) {
    s16 index;
    u16 unsigned_index;
    void *owner;
    void *state;

    state = ((LevelActor *)actor)->controller;
    index = ((Player *)state)->weapon;
    unsigned_index = (u16)((Player *)state)->weapon;
    if ((((Player *)state)->selectedAction != index) || (g_world.mode != 4)) {
        if (Weapon_IsPrimarySwitchGroup(index) != 0) {
            ((Player *)state)->weaponChanged = 1;
        } else if (Weapon_IsSecondarySwitchGroup(index) != 0) {
            ((Player *)state)->secondaryChanged = 1;
        } else if (Weapon_IsSpecialSwitchGroup(index) != 0) {
            ((Player *)state)->specialChanged = 1;
        }
        ((Player *)state)->selectedAction = unsigned_index;
        ((WeaponFireState *)weaponFireState)->ai.modeTable = ((WeaponInfo *)g_weaponInfoByType[(s16)unsigned_index])->animation;
        ((WeaponFireState *)weaponFireState)->animationCount = ((WeaponInfo *)(g_weaponInfoByType[((Player *)state)->selectedAction]))->animationCount;
        owner = ((Player *)state)->camera;
        if ((owner != 0) && ((u32)g_gameLoopFrameCount >= 5U)) {
            Camera_PostScreenMessage(&g_frontendScreenStatus, owner,
                *(void **)*(void **)g_weaponInfoByType[((Player *)state)->selectedAction]);
        }
        ((WeaponFireState *)weaponFireState)->spinStep = 0;
        ((WeaponFireState *)weaponFireState)->spin = 0;
        ((LevelActor *)actor)->team = 0;
        ((WeaponFireState *)weaponFireState)->charge = 0;
    }
    Actor_RequestActorState(actor, weaponFireState, 0);
}

/**
 * Equips the pending weapon and resets the fire state to single fire (non-European builds).
 * @behavior Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction,
 * loads the animation, posts the weapon name after frame 5 and clears spin, charge and actor color. Always sets
 * mode and rounds to 1.
 * @param actor Weapon actor whose controller is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_InitializeSwitchForSingleRound(void *actor, WeaponFireState *fireState) {
    s16 nextWeapon;
    u16 nextWeaponUnsigned;
    void *messageOwner;
    char *player;

    player = ((LevelActor *)actor)->controller;
    nextWeapon = ((Player *)player)->weapon;
    nextWeaponUnsigned = (u16)((Player *)player)->weapon;
    if ((((Player *)player)->selectedAction != nextWeapon) || (g_world.mode != 4)) {
        if (Weapon_IsPrimarySwitchGroup(nextWeapon) != 0) {
            ((Player *)player)->weaponChanged = 1;
        } else if (Weapon_IsSecondarySwitchGroup(nextWeapon) != 0) {
            ((Player *)player)->secondaryChanged = 1;
        } else if (Weapon_IsSpecialSwitchGroup(nextWeapon) != 0) {
            ((Player *)player)->specialChanged = 1;
        }
        ((Player *)player)->selectedAction = nextWeaponUnsigned;
        fireState->ai.modeTable = ((WeaponInfo *)(g_weaponInfoByType[(s16)nextWeaponUnsigned]))->animation;
        fireState->animationCount = ((WeaponInfo *)(g_weaponInfoByType[((Player *)player)->selectedAction]))->animationCount;
        messageOwner = ((Player *)player)->camera;
        if ((messageOwner != 0) && ((u32)g_gameLoopFrameCount >= 5U)) {
            Camera_PostScreenMessage(&g_frontendScreenStatus, messageOwner,
                          **(void ***)g_weaponInfoByType[((Player *)player)->selectedAction]);
        }
        fireState->spinStep = 0;
        fireState->spin = 0;
        ((LevelActor *)actor)->team = 0;
        fireState->charge = 0;
    }
    fireState->mode = 1;
    fireState->rounds = 1;
}
#endif


#if defined(VERSION_EU)
const unsigned int k_weaponIdleSelectionPad[1] = { 0x00000000 };
#endif
/**
 * Applies the general and weapon-specific conditions for starting a shot.
 * @behavior Refuses while charge is positive, without ammo, when the player is the frag tag marked one, stunned or
 * busy. Extra rules: weapon 1 needs rounds; weapon 9 limits mode 2 by cooldown and 50 ammo and mode 1 by 10;
 * weapon 11 is blocked by flag 0x4000; weapon 12 allows under 3 live effects; weapon 18 needs controller mode 2.
 * @param owner Weapon actor whose controller is the player.
 * @param slot Weapon fire state.
 * @return 1 when firing may start, otherwise 0.
 */
s32 Weaponai_CanStartFiring(void *owner, void *slot) {
    WeaponFireState *weaponSlot = (WeaponFireState *)slot;
    Player *player = ((Player *)owner)->actorParts[0].controller;
    if (weaponSlot->charge > 0.0f || !Player_HasAmmoForMode(player, player->selectedAction)) return 0;
    if ((player->profile->bonus == 1 && g_gameSettings.counters.m_bFragTagOn != 0) || player->cooldown > 0.0f || player->locked != 0) return 0;
    switch ((s16)(player->selectedAction - 1)) {
    case 10:
        if (player->inputFlags & 0x4000) return 0;
        break;
    case 17:
        if (player->controllerMode != 2) return 0;
        break;
    case 8:
        if (weaponSlot->cooldown > 0.0f && weaponSlot->mode == 2) return 0;
        if (player->ammo[1] < 50 && weaponSlot->mode == 2) return 0;
        if (player->ammo[1] < 10) {
            if (weaponSlot->mode == 1) return 0;
        }
        break;
    case 11:
        if (Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem, player) >= 3) return 0;
        break;
    case 0:
        if (weaponSlot->rounds == 0) return 0;
        break;
    }
    return 1;
}

/* Handles a player's attack trigger: nothing while cooling down past g_weaponTriggerCooldownLimit; the trigger is the
 * controller latch (cleared when read) for a flagged controlled player, else flag 0x2000; when it
 * fires and Weaponai_CanStartFiring accepts the attack, a ranged attack (type 2) that may fire takes action 8 and
 * returns 2, otherwise action 4 starts with the combo byte cleared and returns 1. Adapted from
 * Weaponai_TryEnterAlternateFireState with the fire check as the same static helper. */
/* The weapon actor links to its Player and AiController; attack is its WeaponFireState. */


/**
 * Unlock gate used when a repeating shot is requested.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for
 * g_alternateFireMessageDuration.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_TryRequestFiringState(char *player) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot], ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->camera != 0) {
            Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, ((Player *)(player))->camera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                          Player_GetPlayerIndex(&g_playerViewRenderContext, player), g_alternateFireMessageDuration);
        }
    }
    return ammo;
}

/**
 * Starts a firing state when the trigger is down and the weapon can fire.
 * @behavior Returns 0 while cooldown exceeds g_weaponTriggerCooldownLimit. The trigger is the AI fire request
 * (cleared on read) for AI-driven computer players, else the fire input. In repeat mode, if unlocked, requests
 * the repeat state; otherwise requests the single state and clears triggerMode.
 * @param actor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 * @return 2 for the repeat state, 1 for a single shot, 0 when nothing starts.
 */
s32 Weaponai_TryRequestFiringState(void *actor, void *attack) {
    char *player;
    s32 trigger;
    char *control;

    player = ((LevelActor *)(actor))->controller;
    if (((Player *)(player))->cooldown > g_weaponTriggerCooldownLimit) {
        return 0;
    }
    if ((((LevelActor *)(actor))->flags & ACTOR_FLAGS_AI_DRIVEN) && ((Player *)(player))->computer != 0) {
        control = ((Player *)(player))->controller;
        trigger = ((AiController *)(control))->fireRequested;
        ((AiController *)(control))->fireRequested = 0;
    } else {
        trigger = ((Player *)(player))->inputFlags & PLAYER_INPUT_FIRE;
    }
    if (trigger != 0 && Weaponai_CanStartFiring(actor, attack) != 0) {
        if (((WeaponFireState *)(attack))->mode == WEAPON_FIRE_MODE_REPEAT && can_fire_Weaponai_TryRequestFiringState(player)) {
            Actor_RequestActorState(actor, attack, ACTOR_STATE_FIRE_REPEAT);
            return 2;
        }
        Actor_RequestActorState(actor, attack, ACTOR_STATE_FIRE_SINGLE);
        ((WeaponFireState *)(attack))->ai.animationPlayed = 0;
        return 1;
    }
    return 0;
}

/* Updates alternate fire, falling back to another weapon when neither mode has
 * ammunition. Reports unavailable modes, preserves the selected action captured
 * on entry, then processes the attack trigger. */
/**
 * Unlock gate for toggling the fire mode.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_toggle_mode(Player *player) {
    s32 allowed;
    if (player->cooldown > 0.0f) return 0;
    if (player->computer != 0) return 1;
    if (g_gameSettings.controllerMode != 1) return 1;
    allowed = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[player->slot], player->selectedAction);
    if (allowed == 0) {
        SoundElement_PlayFlatSound(3405);
        if (player->camera) {
            Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, player->camera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                                             Player_GetPlayerIndex(&g_playerViewRenderContext, player), 1.0f);
        }
    }
    return allowed;
}
/**
 * Updates a two-mode weapon: ammo fallback, mode toggle, then firing.
 * @behavior Without ammo, mode 2 drops to 1; if still empty or already in mode 1, selects the next weapon and
 * returns. Action flag 0x4000 on weapons below 18, if unlocked, toggles modes 1 and 2, with a refusal notice when
 * mode 2 lacks ammo; weapon flag 0x20 mirrors it into chargeEnabled. Then tries to fire, else requests the
 * pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_UpdateAlternateFire(void *actor, void *attack) {
    Player *player = (Player *)((LevelActor *)actor)->controller;
    s32 action = g_weaponActionRecords[player->pose].action;
    WeaponInfo *info = (WeaponInfo *)g_weaponInfoByType[player->selectedAction];
    if (!Player_HasAmmoForMode(player, player->selectedAction)) {
        if (((WeaponFireState *)attack)->mode != 2) {
            player->weapon = Weaponai_FindNextUsableWeapon(player);
            return;
        }
        ((WeaponFireState *)attack)->mode = 1;
        if (info->flags & 0x20) player->chargeEnabled = 0;
        if (!Player_HasAmmoForMode(player, player->selectedAction)) {
            player->weapon = Weaponai_FindNextUsableWeapon(player);
            return;
        }
    }
    if ((player->actionFlags & 0x4000) && player->selectedAction < 18 && can_toggle_mode(player)) {
        if (((WeaponFireState *)attack)->mode == 1) {
            ((WeaponFireState *)attack)->mode = 2;
            if (!Player_HasAmmoForMode(player, player->selectedAction)) {
                SoundElement_PlayFlatSound(3405);
                if (player->camera) {
                    Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, player->camera,
                                                     RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu,
                                                         g_weaponLockedNoticeTextEuX, g_playerViewRenderContext.game.language),
                                                     Player_GetPlayerIndex(&g_playerViewRenderContext, player), 1.0f);
                }
                ((WeaponFireState *)attack)->mode = 1;
            } else if (info->flags & 0x20) {
                player->chargeEnabled = 1;
            }
        } else {
            ((WeaponFireState *)attack)->mode = 1;
            if (info->flags & 0x20) player->chargeEnabled = 0;
        }
    }
    if (Weaponai_TryRequestFiringState(actor, attack) == 0 && !(((AiTarget *)actor)->record.actorParts[0].flags & 0x400)) {
        Actor_RequestActorState(actor, attack, action);
    }
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)


/* The PAL copy of Weapon_UpdateIdleWeaponSelection: the weapon switch and the idle request are two calls here. */
#endif


#if !(defined(VERSION_EU) || defined(VERSION_EU_X))


/**
 * Settles an idle weapon: ammo fallback, end held fire, then taunt or re-equip (non-European builds).
 * @behavior With count set and no ammo in fire mode 2, drops to mode 1 and selects the next weapon if still empty.
 * Ends held alternate fire and clears animation state, speed and fireCounter. A frag tag marked player plays a
 * skin sound on action flag 0x2000; others, for action codes other than 1 and 7 with count set, go through
 * Weaponai_InitializeSwitchAndRequestIdle.
 * @param levelActor Weapon actor whose controller is the player.
 * @param weaponFireState Weapon fire state.
 */
void Weapon_UpdateIdleWeaponSelection(LevelActor *levelActor, void *weaponFireState) {
    s32 state;
    void *actor;
    CGameStatus *audio;
    s32 mode;

    actor = levelActor->controller;
    state = g_weaponActionRecords[((Player *)actor)->pose].action;
    if ((s8)((Dest *)weaponFireState)->count != 0) {
        if (Player_HasAmmoForMode(actor, ((Player *)actor)->selectedAction) == 0) {
            if (((Dest *)weaponFireState)->fireMode == 2) {
                ((Dest *)weaponFireState)->fireMode = 1;
                if (Player_HasAmmoForMode(actor, ((Player *)actor)->selectedAction) == 0) {
                    ((Player *)actor)->weapon = Weaponai_FindNextUsableWeapon(actor);
                }
            }
        }
    }
    Playerai_EndHeldAlternateFire(actor);
    ((Player *)actor)->idleAnimationState = 0;
    ((ControllerProfile *)((Player *)actor)->weaponAnimation)->effectPool.baseLevel = 0;
    ((Dest *)weaponFireState)->fireCounter = 0;

    audio = &g_gameSettings.counters;
    if ((audio->m_bFragTagOn != 0) &&
        (((Player *)actor)->profile->bonus != 0)) {
        if (((Player *)actor)->actionFlags & 0x2000) {
            mode = audio->m_nFragTagSkin;
            switch (mode) {
            case 0:
                SoundElement_PlaySoundAtPosition(6305,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            case 1:
                SoundElement_PlaySoundAtPosition(6505,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            case 2:
                SoundElement_PlaySoundAtPosition(6405,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            }
        }
    } else if ((state != 1) && (state != 7) &&
               ((s8)((Dest *)weaponFireState)->count != 0)) {
        Weaponai_InitializeSwitchAndRequestIdle(levelActor, weaponFireState);
    }
}
#endif

/* Runs a charge weapon's fire for its holder: picks the holder's next weapon through
   Weaponai_FindNextUsableWeapon when the current one cannot be used; while the fire input 0x4000 is held on a weapon
   that can fire (not stunned, with ammunition, clicking and showing the empty message otherwise) in
   ready state 1, a full charge of at least 50 fires action 5 and enters state 2,
   while a partial charge clicks and shows the not-ready message; otherwise it fires the state's action
   from g_weaponActionRecords unless Weaponai_TryRequestFiringState handles the weapon or the actor has flag 0x400, and when
   Weaponai_TryRequestFiringState handles it the barrel spin grows, drives the model's animation speed
   (capped at 1), returns the weapon to state 1 and sets the spin step. */





/**
 * Unlock gate for the charged alternate shot.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_UpdateSpinAndAlternateFire(char *player) {
    s32 ammo;
    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          1.0f);
        }
    }
    return ammo;
}


/* Advances a player's second charging action: when the trigger is released (as in Weaponai_UpdateSpinAndRepeatCue) or the
 * cooldown is past g_weaponAlternateStunLimit, it switches to action 2, runs Playerai_StopPrimaryAttachedSound and
 * Playerai_StopSecondaryAttachedSound, plays sound
 * 0x794 at the player's target or position and pushes the charge by the release amount; otherwise
 * it grows the charge by the charge rate and each time the cue timer runs out adds the cue period
 * back and plays the charge cue (0x3F9 in a multiplayer match without controller, 0x4CB otherwise).
 * Adapted from Weaponai_UpdateSpinAndRepeatCue. */


/**
 * Tests whether a charging weapon's trigger counts as released.
 * @behavior Returns 1 when cooldown exceeds g_weaponAlternateStunLimit. AI-driven computer players read and clear
 * the AI fire request. Others need input 0x2000, not locked, and ammo.
 * @param actor Weapon actor.
 * @param player Owning player.
 * @return 1 when released, otherwise 0.
 */
static inline s32 released_Weaponai_UpdateSpinAndAlternateFire(void *actor, char *player) {
    char *control;
    s32 latch;

    if (((Player *)player)->cooldown > g_weaponAlternateStunLimit) {
        return 1;
    }
    if ((((LevelActor *)actor)->flags & 0x300000) && ((Player *)player)->computer != 0) {
        control = ((Player *)player)->controller;
        latch = ((AiController *)control)->fireRequested;
        ((AiController *)control)->fireRequested = 0;
        return latch == 0;
    }
    if (!(((Player *)player)->inputFlags & 0x2000)) {
        return 1;
    }
    if (((Player *)player)->locked != 0) {
        return 1;
    }
    return Player_HasAmmoForMode(player, ((Player *)player)->selectedAction) == 0;
}

/**
 * Updates a spin-up weapon: charged alternate shot on demand, otherwise spin grows as it fires.
 * @behavior Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked, requests state 5 and mode
 * 2 with at least 50 ammo[1], else refuses with sound and notice. Otherwise, if a firing state starts, grows spin,
 * sets the model animation speed (capped at 1), spinStep and mode 1; if not, requests the pose's action unless
 * actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fire Weapon fire state.
 */
void Weaponai_UpdateSpinAndAlternateFire(LevelActor *actor, WeaponFireState *fire) {
    char *player;
    s32 action;
    char *model;
    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
    }
    if ((((Player *)(player))->actionFlags & 0x4000) && can_fire_Weaponai_UpdateSpinAndAlternateFire(player) && fire->mode == 1) {
        if (((Player *)(player))->ammo[1] >= 50) {
            Actor_RequestActorState(actor, fire, 5);
            fire->mode = 2;
        } else {
            SoundElement_PlayFlatSound(3405);
            if (((Player *)(player))->messageCamera != 0) {
                Gsky_PostTargetedScreenMessage((&((Shared_MenuData *)&g_playerViewRenderContext)->object),
                    ((Player *)(player))->messageCamera,
                    RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                        g_playerViewRenderContext.object.language),
                              Player_GetPlayerIndex(&g_playerViewRenderContext, player), 1.0f);
            }
            fire->mode = 1;
        }
        return;
    }
    if (Weaponai_TryRequestFiringState(actor, fire) == 0) {
        if (!(actor->weaponFlags & 0x400)) {
            Actor_RequestActorState(actor, fire, action);
        }
    } else {
        fire->spin += fire->spin * g_frameElapsedTime * 2.0f;
        model = ((Player *)(player))->emitter;
        if (!(fire->spin < 0.0f ? 1.0f < -fire->spin * 1.7904929f
                                                     : 1.0f < fire->spin * 1.7904929f)) {
            if (fire->spin < 0.0f) {
                ((ControllerProfile *)(model))->effectPool.baseLevel = -fire->spin * 1.7904929f;
            } else {
                ((ControllerProfile *)(model))->effectPool.baseLevel = fire->spin * 1.7904929f;
            }
        } else {
            ((ControllerProfile *)(model))->effectPool.baseLevel = 1.0f;
        }
        fire->spinStep = fire->spin * g_frameElapsedTime * 2.0f;
        fire->mode = 1;
    }
}

/**
 * Picks the follow-up state once the fire input is released.
 * @behavior Does nothing while input 0x2000 is held. Weapon 0, and weapon 2 outside modes 1 and 2, use state 5 if
 * releaseLevel exceeds g_weaponAlternateFireDelayLimit, else 9. Weapon 2 uses 5 in mode 1 and 9 in mode 2. Other
 * weapons use 7 when exactly 1 ammo remains, else 5.
 * @param actor Weapon actor whose controller is the player.
 * @param stateController Weapon fire state.
 */
void Weaponai_SelectReleasedFireState(Player *actor, void *stateController) {
    s16 weaponMode;
    s32 fireMode;
    void *value;

    value = actor->actorParts[0].controller;
    if (!(((Player *)(value))->inputFlags & 0x2000)) {
        weaponMode = ((Player *)(value))->selectedAction;
        if (weaponMode != 0) {
            if (weaponMode == 2) {
                fireMode = ((WeaponFireState *)(stateController))->mode;
                if (fireMode == 1) {
                    Actor_RequestActorState(actor, stateController, 5);
                } else if (fireMode == weaponMode) {
                    Actor_RequestActorState(actor, stateController, 9);
                } else {
                    goto check_height;
                }
            } else {
                goto check_state;
            }
        } else {
check_height:
            if (!(((WeaponFireState *)(stateController))->ai.modeTime > g_weaponAlternateFireDelayLimit)) {
                Actor_RequestActorState(actor, stateController, 9);
            } else {
                Actor_RequestActorState(actor, stateController, 5);
            }
        }
        goto done;
check_state:
        if (Playerai_GetWeaponAmmo(value, (s16) weaponMode) == 1) {
            Actor_RequestActorState(actor, stateController, 7);
        } else {
            Actor_RequestActorState(actor, stateController, 5);
        }
done:
        ;
    }
}

/**
 * Sustains a charge weapon, repeating its fire effect until the trigger is released.
 * @behavior On release requests state 2, stops both attached sounds, plays sound 1940 and eases charge toward the
 * first alternate scale. Otherwise eases it toward the second and, each time cueTimer runs out, adds the interval
 * back and dispatches effect 1017 (human with class mode 1) or 1227.
 * @param actor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_UpdateChargeAndRepeatCue(LevelActor *actor, WeaponFireState *attack) {
    char *player;
    CVector3 *position;
    char *target;

    player = actor->controller;
    target = ((Player *)player)->camera;
    if (target != 0) {
        position = &((GameplayCamera *)target)->position;
    } else {
        position = &((Player *)player)->pos;
    }
    if (released_Weaponai_UpdateSpinAndAlternateFire(actor, player)) {
        Actor_RequestActorState(actor, attack, 2);
        Playerai_StopPrimaryAttachedSound(player);
        Playerai_StopSecondaryAttachedSound(player);
        SoundElement_PlaySoundAtPosition(1940, *position, position, -1);
        Graphu64_EaseValueToward(&attack->spin, (f32)g_weaponEasedSpinSpinTarget * g_weaponAlternateChargeScales[0], 0.4f);
        return;
    }
    Graphu64_EaseValueToward(&attack->spin, (f32)g_weaponEasedSpinSpinTarget * g_weaponAlternateChargeScales[1], 0.4f);
    attack->ai.cueTimer -= g_frameElapsedTime;
    if (attack->ai.cueTimer <= 0.0f) {
        attack->ai.cueTimer += g_weaponAlternateChargeCueInterval;
        if (((Player *)player)->computer == 0 && g_playerWeaponClassMode == 1) {
            Playerai_DispatchWeaponFireEffect(actor->controller, 1017);
        } else {
            Playerai_DispatchWeaponFireEffect(actor->controller, 1227);
        }
    }
}

/* Runs a spinning weapon's barrel for its holder: unless the weapon is in state 4 the spin
   speed decays, the spin angle advances by twice the speed per frame, and the
   holder's model animation speed follows the spin speed, capped at 1; while the fire input
   0x4000 is held and the holder is not stunned, a single player game (g_gameControllerMode) without infinite
   ammunition checks the ammunition through Player_GetProfileAchievementFlag and, when it is empty, clicks
   (sound 0xD4D) and shows the empty message on the holder's view; with ammunition and a loaded
   weapon it plays the wind-up sound 0x7BC unless already firing, sets the firing flags
   0x18400 and restarts the firing timer at 25. Written with the fire check as the static
   helper shared with Weaponai_TryEnterAlternateFireState. */


/**
 * Unlock gate for activating the spin weapon's effect.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_DecaySpinAndActivateEffect(char *player) {
    s32 ammo;
    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          1.0f);
        }
    }
    return ammo;
}
/**
 * Winds down the barrel spin and activates the timed player effect on the alternate input.
 * @behavior Decays spin unless variant is 4, advances spinStep and sets the model animation speed (capped at 1).
 * With input 0x4000, permission and ammo[1] above 0, plays sound 1980 if the effect is off, sets reactionFlags
 * 0x18400 and fxTime 25. No ammo is deducted here.
 * @param actor Weapon actor whose entity is the player.
 * @param weapon Weapon fire state.
 */
void Weaponai_DecaySpinAndActivateEffect(LevelActor *actor, WeaponFireState *weapon) {
    char *player;
    char *model;
    player = actor->entity;
    if (weapon->ai.mode != 4) {
        weapon->spin = Graphu64_DecayToZero(weapon->spin, 0.013613569f);
    }
    weapon->spinStep += weapon->spin * g_frameElapsedTime * 2.0f;
    model = ((Player *)(player))->emitter;
    if (!(weapon->spin < 0.0f ? 1.0f < -weapon->spin * 1.7904929f
                                                   : 1.0f < weapon->spin * 1.7904929f)) {
        if (weapon->spin < 0.0f) {
            ((ControllerProfile *)(model))->effectPool.baseLevel = -weapon->spin * 1.7904929f;
        } else {
            ((ControllerProfile *)(model))->effectPool.baseLevel = weapon->spin * 1.7904929f;
        }
    } else {
        ((ControllerProfile *)(model))->effectPool.baseLevel = 1.0f;
    }
    if ((((Player *)(player))->inputFlags & 0x4000) && can_fire_Weaponai_DecaySpinAndActivateEffect(player)
            && ((Player *)(player))->ammo[1] > 0) {
        if (!(((Player *)(player))->reactionFlags & 0x18400)) {
            SoundElement_PlayFlatSound(1980);
        }
        ((Player *)(player))->reactionFlags |= 0x18400;
        ((Player *)(player))->fxTime = 25.0f;
    }
}

/* Runs a weapon's two-shot alternate fire for its holder: when the holder cannot use the
   alternate mode of its weapon (Player_HasAmmoForMode) a pending switch is cancelled and, if still
   unusable, the holder picks its next weapon through Weaponai_FindNextUsableWeapon; otherwise, while the
   alternate input 0x4000 is held and the weapon can fire (not stunned, and with ammunition in a single
   player game, clicking and showing the empty message when out), mode 1 with a second shot available
   arms mode 2, clicking and showing the unavailable message and falling back to mode 1 when mode 2
   cannot be used, and any other state resets to mode 1; finally, unless Weaponai_TryRequestFiringState handled the
   weapon or the actor has flag 0x400, it fires through Actor_RequestActorState_Damageai with the holder's state's fire
   mode from g_weaponActionRecords. */


/**
 * Unlock gate for toggling between two fire modes.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(char *player) {
    s32 ammo;
    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          1.0f);
        }
    }
    return ammo;
}
/**
 * Updates a two-mode weapon: ammo fallback, mode toggle, then firing.
 * @behavior Without ammo, mode 2 drops to 1; if still empty or already in mode 1, selects the next weapon and
 * returns. Action flag 0x4000, if unlocked, toggles modes 1 and 2, refusing with sound and notice when mode 2
 * lacks ammo. Then tries to fire, else requests the pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_ToggleFiringModeWithAmmoCheck(LevelActor *actor, WeaponFireState *fireState) {
    char *player;
    s32 action;
    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        if (fireState->mode != 2) {
            ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
            return;
        }
        fireState->mode = 1;
        if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
            ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
            return;
        }
    }
    if ((((Player *)(player))->actionFlags & 0x4000) && can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(player)) {
        if (fireState->mode == 1 && can_fire_Weaponai_ToggleFiringModeWithAmmoCheck(player)) {
            fireState->mode = 2;
            if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
                SoundElement_PlayFlatSound(3405);
                if (((Player *)(player))->messageCamera != 0) {
                    Gsky_PostTargetedScreenMessage((&((Shared_MenuData *)&g_playerViewRenderContext)->object),
                        ((Player *)(player))->messageCamera,
                        RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                            g_playerViewRenderContext.object.language),
                                  Player_GetPlayerIndex(&g_playerViewRenderContext, player), 1.0f);
                }
                fireState->mode = 1;
            }
        } else {
            fireState->mode = 1;
        }
    }
    if (Weaponai_TryRequestFiringState(actor, fireState) == 0 && !(actor->weaponFlags & 0x400)) {
        Actor_RequestActorState(actor, fireState, action);
    }
}

/* Advances a player's charging action: when the trigger is released (controller latch for a controlled
 * player, otherwise flag 0x2000 with no hold and a disallowed action) or the cooldown is past g_weaponChargeCooldownLimit, it
 * switches to action 2, runs Playerai_StopPrimaryAttachedSound and Playerai_StopSecondaryAttachedSound and plays sound 0x978 at the player's target or
 * position; otherwise it grows the charge by the charge rate and, each time the cue timer
 * runs out, restarts it and plays the charge cue (0x3FB in a multiplayer match without controller, 0x4CD
 * otherwise). */




/**
 * Tests whether a spin-charge weapon's trigger counts as released.
 * @behavior Returns 1 when cooldown exceeds g_weaponChargeCooldownLimit. AI-driven computer players read and clear
 * the AI fire request. Others need input 0x2000, not locked, and ammo.
 * @param actor Weapon actor.
 * @param player Owning player.
 * @return 1 when released, otherwise 0.
 */
static inline s32 released_Weaponai_UpdateSpinAndRepeatCue(void *actor, Player *player) {
    AiController *control;
    s32 latch;

    if (player->cooldown > g_weaponChargeCooldownLimit) {
        return 1;
    }
    if ((((LevelActor *)actor)->weaponFlags & 0x300000) && player->computer != 0) {
        control = player->controller;
        latch = control->fireRequested;
        control->fireRequested = 0;
        return latch == 0;
    }
    if (!(player->inputFlags & 0x2000)) {
        return 1;
    }
    if (player->locked != 0) {
        return 1;
    }
    return Player_HasAmmoForMode(player, player->selectedAction) == 0;
}

/**
 * Sustains a spin-charge weapon, repeating its fire effect until the trigger is released.
 * @behavior On release requests state 2, stops both attached sounds and plays sound 2424. Otherwise eases spin
 * toward g_weaponChargeSpinTarget times its scale and, each time cueTimer runs out, restarts it and dispatches
 * effect 1019 (human with class mode 1) or 1229.
 * @param actor Weapon actor whose entity is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_UpdateSpinAndRepeatCue(LevelActor *actor, WeaponFireState *attack) {
    Player *player;
    CVector3 *position;
    GameplayCamera *target;

    player = actor->entity;
    target = player->camera;
    if (target != 0) {
        position = &target->position;
    } else {
        position = &player->pos;
    }
    if (released_Weaponai_UpdateSpinAndRepeatCue(actor, player)) {
        Actor_RequestActorState(actor, attack, 2);
        Playerai_StopPrimaryAttachedSound(player);
        Playerai_StopSecondaryAttachedSound(player);
        SoundElement_PlaySoundAtPosition(2424, *position, (s32)position, -1);
        return;
    }
    Graphu64_EaseValueToward(&attack->spin, (f32)g_weaponChargeSpinTarget * g_weaponChargeSpinScale, 0.4f);
    attack->ai.cueTimer -= g_frameElapsedTime;
    if (attack->ai.cueTimer <= 0.0f) {
        attack->ai.cueTimer = g_weaponChargeCueInterval;
        if (player->computer == 0 && g_playerWeaponClassMode == 1) {
            Playerai_DispatchWeaponFireEffect(actor->entity, 1019);
        } else {
            Playerai_DispatchWeaponFireEffect(actor->entity, 1229);
        }
    }
}


/**
 * Spins down a three-barrel style spin and parks its angle on a third of a turn.
 * @behavior Unless variant is 4, decays a positive spin; once spin is not positive, zeroes it, wraps spinStep
 * below 2 pi and eases it to the nearest of 0, 2pi/3, 4pi/3 or 2pi. Then advances spinStep by the spin and sets
 * the controller record's speed from the spin magnitude, capped at 1.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_SettleSpinToThirdTurn(LevelActor *actor, WeaponFireState *fireState) {
    f32 spin;
    f32 remainingSpin;
    f32 animationSpin;
    Player *entity;
    void *weaponAnimation;

    entity = (Player *)actor->entity;
    if (fireState->ai.mode != 4) {
        spin = fireState->spin;
        if (spin > 0.0f) {
            fireState->spin = Graphu64_DecayToZero(spin, g_weaponAnimatedFiringSpinDecay);
        } else {
            f32 value = fireState->spinStep;
            f32 period = g_weaponAnimatedFiringSpinPeriod;
            fireState->spin = 0.0f;
            if (period <= value) {
                do {
                    value -= period;
                    fireState->spinStep = value;
                } while (period <= value);
            }
            period = fireState->spinStep;
            if (period < g_weaponSpinEaseToZeroLimit) {
                Graphu64_EaseValueToward(&fireState->spinStep, 0.0f, 0.125f);
            } else if (period < g_weaponSpinEaseToMiddleSectorLimit) {
                Graphu64_EaseValueToward(&fireState->spinStep, 2.0943952f, 0.125f);
            } else if (period < g_weaponSpinEaseToLastSectorLimit) {
                Graphu64_EaseValueToward(&fireState->spinStep, 4.1887903f, 0.125f);
            } else {
                Graphu64_EaseValueToward(&fireState->spinStep, 6.2831855f, 0.125f);
            }
        }
    }
    fireState->spinStep += (fireState->spin * g_frameElapsedTime) * 2.0f;
    remainingSpin = fireState->spin;
    weaponAnimation = entity->weaponAnimation;
    if (!(remainingSpin < 0.0f
              ? g_weaponNegativeSpinSpeedLimit < (-remainingSpin * g_weaponNegativeSpinSpeedScale)
              : g_weaponPositiveSpinSpeedLimit < (remainingSpin * g_weaponPositiveSpinSpeedScale))) {
        animationSpin = fireState->spin;
        if (animationSpin < 0.0f) {
            ((ControllerProfile *)weaponAnimation)->effectPool.baseLevel = (f32) (-animationSpin * g_weaponReverseAnimationSpinScale);
            return;
        }
        ((ControllerProfile *)weaponAnimation)->effectPool.baseLevel = (f32) (animationSpin * g_weaponForwardAnimationSpinScale);
        return;
    }
    ((ControllerProfile *)weaponAnimation)->effectPool.baseLevel = (f32) g_weaponStoppedAnimationSpeed;
}

/* Runs a player's rapid-fire action: when the current action is not allowed a type 2 request drops to type 1
 * and retries once before the idle state is refreshed; a player flagged 0x4000 that may fire with rounds at
 * 0x144 turns a type 1 request into type 2 (reporting the empty weapon and staying type 1 when firing is
 * not allowed) or any other request into type 1, and holds one round; the barrel spin then winds
 * down by 0.5 to 1 while type 1 or up by 0.05 to 2 while type 2 and turns the barrel frame (of
 * 8); finally the default action for the player's state starts unless Weaponai_TryRequestFiringState handled the request
 * or the actor is flagged 0x400. Adapted from Weaponai_TryEnterAlternateFireState with the same static fire check. */


/**
 * Unlock gate used by the animated fire mode toggle.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_UpdateSpinAndRepeatCue(Player *player) {
    s32 ammo;
    if (player->cooldown > 0.0f) {
        return 0;
    }
    if (player->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[player->slot], player->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (player->camera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, player->camera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          1.0f);
        }
    }
    return ammo;
}
/**
 * Updates a rotating-frame weapon with single and fast fire modes.
 * @behavior Falls back to mode 1 or the next weapon when out of ammo. Action flag 0x4000 with rounds left, if
 * unlocked, toggles mode and sets rounds to 1. Eases fireSpin down to 1 (mode 1) or up to 2 (mode 2), advances
 * fireFrame modulo 8, then tries to fire, else requests the pose's action unless WEAPON_FLAG_HOLD_ACTION is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_UpdateAnimatedFiringMode(LevelActor *actor, WeaponFireState *fireState) {
    Player *player;
    s32 action;
    s32 single;
    player = actor->entity;
    action = g_weaponActionRecords[player->pose].action;
    if (Player_HasAmmoForMode(player, player->selectedAction) == 0) {
        if (fireState->mode != 2) {
            goto idle;
        }
        fireState->mode = 1;
        if (Player_HasAmmoForMode(player, player->selectedAction) == 0) {
        idle:
            player->weapon = Weaponai_FindNextUsableWeapon(player);
            return;
        }
    }
    if ((player->actionFlags & 0x4000) && can_fire_Weaponai_UpdateSpinAndRepeatCue(player) && fireState->rounds > 0) {
        single = 1;
        if (fireState->mode == single) {
            fireState->mode = 2;
            if (Player_HasAmmoForMode(player, player->selectedAction) == 0) {
                SoundElement_PlayFlatSound(3405);
                if (player->camera != 0) {
                    Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, player->camera,
                        RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                            g_playerViewRenderContext.object.language),
                                  Player_GetPlayerIndex(&g_playerViewRenderContext, player), 1.0f);
                }
                fireState->mode = single;
                goto spin;
            }
        } else {
            fireState->mode = single;
        }
        fireState->rounds = single;
    }
spin:
    if (fireState->mode == 1) {
        if (player->fireSpin > 1.0f) {
            player->fireSpin -= 0.5f;
        }
        if (player->fireSpin < 1.0f) {
            player->fireSpin = 1.0f;
        }
    } else if (fireState->mode == 2) {
        if (player->fireSpin < 2.0f) {
            player->fireSpin += 0.05f;
        }
        if (player->fireSpin > 2.0f) {
            player->fireSpin = 2.0f;
        }
    }
    player->fireFrame = (player->fireFrame + (s32)player->fireSpin) % 8;
    if (Weaponai_TryRequestFiringState(actor, fireState) == 0 && !(actor->weaponFlags & WEAPON_FLAG_HOLD_ACTION)) {
        Actor_RequestActorState(actor, fireState, action);
    }
}

/* Starts a player's secondary action: sets the request type to 1, refreshes the idle state when the current
 * action is not allowed, and when the player is flagged 0x4000, may fire and holds a charge either releases
 * a charged shot (sound 0x42E at the player, action 0xB) once charged past 24 or reports the empty weapon;
 * otherwise the default action for the player's state is started unless Weaponai_TryRequestFiringState handled the request
 * or the actor is flagged 0x400. Adapted from Weaponai_TryEnterAlternateFireState with the same static fire check. */





/**
 * Unlock gate for the 25-ammo shot.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for
 * g_ammoCostScreenMessageDuration.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_TryEnterAmmoCostState(char *player) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          g_ammoCostScreenMessageDuration);
        }
    }
    return ammo;
}

/**
 * Starts a shot that requires 25 ammo on the alternate input.
 * @behavior Sets mode 1; without ammo selects the next weapon and returns. With input 0x4000, permission and
 * health, at least 25 ammo[0] plays sound 1070 and requests state 11; less refuses with sound and notice when the
 * input is newly in actionFlags. Without that input, tries to fire, else requests the pose's action unless flag
 * 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_TryEnterAmmoCostState(LevelActor *actor, WeaponFireState *fireState) {
    char *player;
    s32 action;

    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    fireState->mode = 1;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
        return;
    }
    if ((((Player *)(player))->inputFlags & 0x4000) && can_fire_Weaponai_TryEnterAmmoCostState(player)
            && ((Player *)(player))->health != 0) {
        if (((Player *)(player))->ammo[0] >= 25) {
            SoundElement_PlaySoundAtPosition(1070, ((Player *)player)->pos,
                (s32)&((Player *)player)->pos, -1);
            Actor_RequestActorState(actor, fireState, 11);
        } else if (((Player *)(player))->actionFlags & 0x4000) {
            SoundElement_PlayFlatSound(3405);
            if (((Player *)(player))->messageCamera != 0) {
                Gsky_PostTargetedScreenMessage(&((Shared_MenuData *)&g_playerViewRenderContext)->object,
                    ((Player *)(player))->messageCamera,
                    RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                        g_playerViewRenderContext.object.language),
                              Player_GetPlayerIndex(&g_playerViewRenderContext, player), g_ammoCostPlayerViewMessageDuration);
            }
        }
        return;
    }
    if (Weaponai_TryRequestFiringState(actor, fireState) == 0 && !(actor->weaponFlags & 0x400)) {
        Actor_RequestActorState(actor, fireState, action);
    }
}

/* Starts a player's action: when the current action is not allowed the idle state is refreshed; a player
 * flagged 0x4000 with no cooldown, no lock and the ammo option enabled checks its weapon's ammo, playing sound
 * 0xD4D and reporting the empty weapon when it is out, and takes action 8 when it may fire; otherwise the
 * default action for the player's state is started unless Weaponai_TryRequestFiringState handled the request or the actor is
 * flagged 0x400. */




/**
 * Unlock gate for alternate fire state 8.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the version's weapon notice for
 * g_alternateFireLockedNoticeDuration.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_TryEnterAlternateFireState(char *player) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
#if defined(VERSION_EU)
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                ((g_weaponLockedNoticeTextEu)[g_languageIndex]), Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#elif defined(VERSION_EU_X)
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                ((g_weaponLockedNoticeTextEuX)[g_languageIndex]), Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#else
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                (g_weaponLockedNoticeText[0]), Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#endif
                          g_alternateFireLockedNoticeDuration);
        }
    }
    return ammo;
}

/**
 * Enters alternate fire state 8 on the alternate input, otherwise handles ordinary firing.
 * @behavior Without ammo selects the next weapon and returns. Action flag 0x4000, if unlocked, requests state 8.
 * Otherwise tries to fire, else requests the pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_TryEnterAlternateFireState(LevelActor *actor, void *attack) {
    char *player;
    s32 action;

    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
        return;
    }
    if ((((Player *)(player))->actionFlags & 0x4000) && can_fire_Weaponai_TryEnterAlternateFireState(player)) {
        Actor_RequestActorState(actor, attack, 8);
        return;
    }
    if (Weaponai_TryRequestFiringState(actor, attack) == 0 && !(actor->weaponFlags & 0x400)) {
        Actor_RequestActorState(actor, attack, action);
    }
}

/* Continues a player's secondary action: refreshes the idle state when the current action is not allowed;
 * a player flagged 0x4000 that may fire with a type 1 request takes action 5 and marks the request type 2,
 * unless it is in state 4 with a charge under 48, which reports the empty weapon; otherwise a request
 * Weaponai_TryRequestFiringState handles is marked type 1 and the default action for the player's state is started unless
 * the actor is flagged 0x400. Adapted from Weaponai_TryEnterAlternateFireState with the same static fire check. */





/**
 * Unlock gate for switching to the second fire mode.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for
 * g_alternateAmmoScreenMessageDuration.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_TryEnterAlternateAmmoMode(char *player) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          g_alternateAmmoScreenMessageDuration);
        }
    }
    return ammo;
}

/**
 * Starts the second fire mode on the alternate input, requiring 48 ammo for weapon 4.
 * @behavior Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked, requests state 5 and mode
 * 2, or for weapon 4 with ammo[0] under 48 refuses with sound and notice. Otherwise a started firing state sets
 * mode 1; else requests the pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_TryEnterAlternateAmmoMode(LevelActor *actor, WeaponFireState *fireState) {
    char *player;
    s32 action;

    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
    }
    if ((((Player *)(player))->actionFlags & 0x4000) && can_fire_Weaponai_TryEnterAlternateAmmoMode(player) && fireState->mode == 1) {
        if (((Player *)(player))->ammo[0] >= 48 || ((Player *)(player))->selectedAction != 4) {
            Actor_RequestActorState(actor, fireState, 5);
            fireState->mode = 2;
            return;
        } else {
            SoundElement_PlayFlatSound(3405);
            if (((Player *)(player))->messageCamera != 0) {
                Gsky_PostTargetedScreenMessage(&((Shared_MenuData *)&g_playerViewRenderContext)->object,
                    ((Player *)(player))->messageCamera,
                    RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                        g_playerViewRenderContext.object.language),
                              Player_GetPlayerIndex(&g_playerViewRenderContext, player), g_alternateAmmoPlayerViewMessageDuration);
            }
        }
        return;
    }
    if (Weaponai_TryRequestFiringState(actor, fireState) == 0) {
        if (!(actor->weaponFlags & 0x400)) {
            Actor_RequestActorState(actor, fireState, action);
        }
        return;
    }
    fireState->mode = 1;
}

/* Handles a player's charged secondary action: refreshes the idle state when the action is not allowed and
 * picks the effect position (the weapon's, else the player's); a player flagged 0x4000 that may
 * fire with a type 1 request marks it type 2 and, once charged to 50, plays sound 0xB23 at that position and
 * takes action 5, otherwise reports the empty weapon and restores type 1; any other request Weaponai_TryRequestFiringState
 * handles becomes type 1 with 0x124 cleared, else the state's default action starts unless the actor is
 * flagged 0x400. Adapted from Weaponai_TryEnterAlternateFireState with the same static fire check. */





/**
 * Unlock gate for the 50-ammo alternate shot.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the weapon notice for
 * g_chargedAlternateScreenMessageDuration.
 * @param player Player to test.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_TryEnterChargedAlternateMode(char *player) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX, g_languageIndex),
                Player_GetPlayerIndex(&g_playerViewRenderContext, player),
                          g_chargedAlternateScreenMessageDuration);
        }
    }
    return ammo;
}

/**
 * Starts an alternate shot requiring 50 ammo on the alternate input.
 * @behavior Selects the next weapon if empty. Action flag 0x4000 in mode 1, if unlocked: with ammo[1] at least 50
 * sets mode 2, plays sound 2851 and requests state 5; else refuses with sound and notice. Otherwise a started
 * firing state sets mode 1 and clears spinStep; else requests the pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param fireState Weapon fire state.
 */
void Weaponai_TryEnterChargedAlternateMode(LevelActor *actor, WeaponFireState *fireState) {
    char *player;
    s32 action;
    s32 *pos;
    s32 type;

    player = actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
    }
    if (((Player *)(player))->messageCamera != 0) {
        pos = (s32 *)((char *)&((GameplayCamera *)((Player *)(player))->messageCamera)->position);
    } else {
        pos = (s32 *)&((Player *)(player))->pos;
    }
    if ((((Player *)(player))->actionFlags & 0x4000) && can_fire_Weaponai_TryEnterChargedAlternateMode(player) && (type = fireState->mode) == 1) {
        fireState->mode = 2;
        if (((Player *)(player))->ammo[1] >= 50) {
            SoundElement_PlaySoundAtPosition(2851, *(CVector3 *)pos, (s32)pos, (s32)player);
            Actor_RequestActorState(actor, fireState, 5);
        } else {
            SoundElement_PlayFlatSound(3405);
            if (((Player *)(player))->messageCamera != 0) {
                Gsky_PostTargetedScreenMessage(&((Shared_MenuData *)&g_playerViewRenderContext)->object,
                    ((Player *)(player))->messageCamera,
                    RW_LOCALIZED_TEXT(g_weaponLockedNoticeText[0], g_weaponLockedNoticeTextEu, g_weaponLockedNoticeTextEuX,
                        g_playerViewRenderContext.object.language),
                              Player_GetPlayerIndex(&g_playerViewRenderContext, player), g_chargedAlternatePlayerViewMessageDuration);
            }
            fireState->mode = type;
        }
        return;
    }
    if (Weaponai_TryRequestFiringState(actor, fireState) == 0) {
        if (!(actor->weaponFlags & 0x400)) {
            Actor_RequestActorState(actor, fireState, action);
        }
        return;
    }
    fireState->mode = 1;
    fireState->spinStep = 0.0f;
}

/* Runs a player's aiming action: refreshes the idle state when the action is not allowed; while the aim
 * flag 0x4000 is held and the weapon may fire (as in Weaponai_TryEnterAlternateFireState) the attack enters aiming and, for scoped
 * weapons, zooms in through Playerai_ToggleForceMarker_WeaponaiUpdateheldfire; when aiming stops it zooms back out unless the zoom was already
 * cancelled; then the default action for the player's state starts unless Weaponai_TryRequestFiringState handled the
 * request or the actor is flagged 0x400. Adapted from Weaponai_TryEnterAlternateFireState with the aiming state.
 */




/**
 * Unlock gate with a caller-supplied notice duration.
 * @behavior Refuses a stunned player; allows computer players and controller modes other than 1. Otherwise
 * checks the profile unlock bit, and when clear plays sound 3405 and posts the version's weapon notice.
 * @param player Player to test.
 * @param scale Pointer to the notice display duration.
 * @return Nonzero when allowed, otherwise 0.
 */
static inline s32 can_fire_Weaponai_UpdateForceMarkerTrigger(char *player, f32 *scale) {
    s32 ammo;

    if (((Player *)(player))->cooldown > 0.0f) {
        return 0;
    }
    if (((Player *)(player))->computer != 0) {
        return 1;
    }
    if (g_gameSettings.controllerMode != 1) {
        return 1;
    }
    ammo = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[((Player *)(player))->slot],
        ((Player *)(player))->selectedAction);
    if (ammo == 0) {
        SoundElement_PlayFlatSound(3405);
        if (((Player *)(player))->messageCamera != 0) {
#if defined(VERSION_EU)
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                ((g_weaponLockedNoticeTextEu)[g_languageIndex]), Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#elif defined(VERSION_EU_X)
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                ((g_weaponLockedNoticeTextEuX)[g_languageIndex]), Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#else
            Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, ((Player *)(player))->messageCamera,
                g_weaponLockedNoticeText[0], Player_GetPlayerIndex(&g_playerViewRenderContext, player),
#endif
                          *scale);
        }
    }
    return ammo;
}

/**
 * Turns alternate-input gestures into force marker placement, then handles ordinary firing.
 * @behavior Selects the next weapon if empty. While input 0x4000 is held and unlocked, arms triggered; action flag
 * 0x2000 then toggles a repulse marker. Releasing without that toggles an attract marker. EU_X builds use the
 * European toggle. Then tries to fire, else requests the pose's action unless actor flag 0x400 is set.
 * @param actor Weapon actor whose entity is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_UpdateForceMarkerTrigger(LevelActor *actor, WeaponFireState *attack) {
    char *player;
    s32 action;

    player = (char *)actor->entity;
    action = g_weaponActionRecords[((Player *)(player))->pose].action;
    if (Player_HasAmmoForMode(player, ((Player *)(player))->selectedAction) == 0) {
        ((Player *)(player))->weapon = Weaponai_FindNextUsableWeapon(player);
    }
    if ((((Player *)(player))->inputFlags & 0x4000) && can_fire_Weaponai_UpdateForceMarkerTrigger(player, &k_forceMarkerLockedNoticeScale)) {
        attack->triggered = 1;
        if (((Player *)(player))->actionFlags & 0x2000) {

#if defined(VERSION_EU_X)
            Playerai_ToggleForceMarkerEuropean(player, 0);
#else
            Playerai_ToggleForceMarker(player, 0);
#endif

            attack->alternate = 1;
        }
    } else if (attack->triggered != 0) {
        if (attack->alternate == 0) {

#if defined(VERSION_EU_X)
            Playerai_ToggleForceMarkerEuropean(player, 1);
#else
            Playerai_ToggleForceMarker(player, 1);
#endif

        } else {
            attack->alternate = 0;
        }
        attack->triggered = 0;
    }
    if (Weaponai_TryRequestFiringState(actor, attack) == 0 && !(actor->weaponFlags & 0x400)) {
        Actor_RequestActorState(actor, attack, action);
    }
}
/**
 * Resolves a latched trigger according to the weapon, firing or ending the action.
 * @behavior With triggerMode set: weapons 4, 14 and 15 always end; weapon 10 succeeds with input 0x4000 and
 * ammo[2]; weapon 3 with inputs 0x6000, ammo[0] and ammo[1]; others try the firing state. Success clears
 * triggerMode. Failure requests state 2 (weapon 5 first silences and plays sound 1120), or for an unlocked
 * weapon 3 with gear 2 state 11 and held alternate fire. Then resets the controller mode and timer.
 * @param actor Weapon actor whose entity is the player.
 * @param attack Weapon fire state.
 */
void Weaponai_UpdateHeldFire(LevelActor *actor, WeaponFireState *attack) {
    Player *state;
    s32 finished;
    state = (Player *)actor->entity;
    if (attack->ai.animationPlayed != 0) {
        if (state->selectedAction == 4 || state->selectedAction == 14 || state->selectedAction == 15) {
            goto no;
        }
        if (state->selectedAction == 10) {
            if (!(state->inputFlags & 0x4000)) goto no;
            if (state->ammo[2] == 0) goto no;
            goto yes;
        } else if (state->selectedAction == 3) {
            if ((state->inputFlags & 0x6000) != 0x6000) goto no;
            if (state->ammo[0] == 0) goto no;
            if (state->ammo[1] != 0) goto yes;
        no:
            finished = 0;
            goto done;
        yes:
            finished = 1;
        done:;
        } else {
            finished = Weaponai_TryRequestFiringState(actor, attack);
        }
        if (finished != 0) {
            attack->ai.animationPlayed = 0;
            attack->ai.modeLastFrame = -1;
        } else {
            if (state->selectedAction == 5) {
                Playerai_StopSecondaryAttachedSound(state);
                SoundElement_PlaySoundAtPosition(1120, state->pos, &state->pos, -1);
            }
            if (state->selectedAction == 3 && can_fire_Weaponai_UpdateForceMarkerTrigger((char *)state, &k_heldFireLockedNoticeScale) != 0 && state->actorParts[1].gear == 2) {
                Actor_RequestActorState(actor, attack, 11);
                Playerai_BeginHeldAlternateFire(state);
            } else {
                Actor_RequestActorState(actor, attack, 2);
            }
        }
        state->controllerMode = 1;
        state->controllerTimer = 0.0f;
    }
}

/**
 * Passes a weapon state request through to the actor state system.
 * @behavior Calls Actor_RequestActorState with the same arguments and discards its result.
 * @param actor Actor to change.
 * @param stateController State controller.
 * @param action State to request.
 */
void Weaponai_ForwardActorStateRequest(void *actor, void *stateController, s32 action) {
    Actor_RequestActorState(actor, stateController, action);
}

/**
 * Equips the owner's pending weapon without requesting a state.
 * @behavior Unless the weapon is unchanged and g_world.mode is 4, sets the switch group flag and selectedAction,
 * loads the animation table and count, posts the weapon name (localized in European builds) after frame 5 and
 * clears spin, charge and actor color.
 * @param part Weapon actor whose controller is the player.
 * @param body Weapon fire state.
 */
void Weaponai_ApplyWeaponSwitch(void *part, void *body) {
    s16 index;
    u16 unsigned_index;
    void *owner;
    void *state;

    state = ((LevelActor *)part)->controller;
    index = ((Player *)state)->weapon;
    unsigned_index = (u16)((Player *)state)->weapon;
    if ((((Player *)state)->selectedAction != index) || (g_world.mode != 4)) {
        if (Weapon_IsPrimarySwitchGroup(index) != 0) {
            ((Player *)state)->weaponChanged = 1;
        } else if (Weapon_IsSecondarySwitchGroup(index) != 0) {
            ((Player *)state)->secondaryChanged = 1;
        } else if (Weapon_IsSpecialSwitchGroup(index) != 0) {
            ((Player *)state)->specialChanged = 1;
        }
        ((Player *)state)->selectedAction = unsigned_index;
        ((WeaponFireState *)body)->ai.modeTable = ((WeaponInfo *)g_weaponInfoByType[(s16)unsigned_index])->animation;
        ((WeaponFireState *)body)->animationCount = ((WeaponInfo *)(g_weaponInfoByType[((Player *)state)->selectedAction]))->animationCount;
        owner = ((Player *)state)->camera;
        if ((owner != 0) && ((u32)g_gameLoopFrameCount >= 5U)) {
            Camera_PostScreenMessage(&g_frontendScreenStatus, owner,
                #if defined(VERSION_EU) || defined(VERSION_EU_X)
                (*(void ***)g_weaponInfoByType[((Player *)state)->selectedAction])[g_frontendScreenStatus.settings.language]);
#else
                *(void **)*(void **)g_weaponInfoByType[((Player *)state)->selectedAction]);
#endif
        }
        ((WeaponFireState *)body)->spinStep = 0;
        ((WeaponFireState *)body)->spin = 0;
        ((LevelActor *)part)->team = 0;
        ((WeaponFireState *)body)->charge = 0;
    }
}

/* Handles a player's attack trigger: nothing while cooling down past g_weaponTriggerCooldownLimit; the trigger is the
 * controller latch (cleared when read) for a flagged controlled player, else flag 0x2000; when it
 * fires and Weaponai_CanStartFiring accepts the attack, a ranged attack (type 2) that may fire takes action 8 and
 * returns 2, otherwise action 4 starts with the combo byte cleared and returns 1. Adapted from
 * Weaponai_TryEnterAlternateFireState with the fire check as the same static helper. */


/* Updates alternate fire, falling back to another weapon when neither mode has
 * ammunition. Reports unavailable modes, preserves the selected action captured
 * on entry, then processes the attack trigger. */
/* The adjacent exact can_fire supplies the same readiness check; this call site
 * owns its distinct message-duration literal and localized European strings. */

#if defined(VERSION_EU) || defined(VERSION_EU_X)


/**
 * Settles an idle weapon: ammo fallback, end held fire, then taunt or re-equip (European builds).
 * @behavior With count set and no ammo in fire mode 2, drops to mode 1 and selects the next weapon if still empty.
 * Ends held alternate fire and clears animation state, speed and fireCounter. A frag tag marked player plays a
 * skin sound on action flag 0x2000; others, for action codes other than 1 and 7 with count set, apply the switch
 * and request state 0.
 * @param levelActor Weapon actor whose controller is the player.
 * @param weaponSlot Weapon fire state.
 */
void Weaponai_UpdateAfterAmmoModeChange(LevelActor *levelActor, void *weaponSlot) {
    s32 state;
    void *actor;
    CGameStatus *audio;
    s32 mode;

    actor = levelActor->controller;
    state = *(s16 *)((char *)g_weaponActionRecords +
                     (((Player *)actor)->pose * sizeof(struct WeaponActionRecord)));
    if ((s8)((Dest *)weaponSlot)->count != 0) {
        if (Player_HasAmmoForMode(actor, ((Player *)actor)->selectedAction) == 0) {
            if (((Dest *)weaponSlot)->fireMode == 2) {
                ((Dest *)weaponSlot)->fireMode = 1;
                if (Player_HasAmmoForMode(actor, ((Player *)actor)->selectedAction) == 0) {
                    ((Player *)actor)->weapon = Weaponai_FindNextUsableWeapon(actor);
                }
            }
        }
    }
    Playerai_EndHeldAlternateFire(actor);
    ((Player *)actor)->idleAnimationState = 0;
    ((ControllerProfile *)((Player *)actor)->weaponAnimation)->effectPool.baseLevel = 0;
    ((Dest *)weaponSlot)->fireCounter = 0;

    audio = &g_gameSettings.counters;
    if ((audio->m_bFragTagOn != 0) &&
        (((Player *)actor)->profile->bonus != 0)) {
        if (((Player *)actor)->actionFlags & 0x2000) {
            mode = audio->m_nFragTagSkin;
            switch (mode) {
            case 0:
                SoundElement_PlaySoundAtPosition(6305,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            case 1:
                SoundElement_PlaySoundAtPosition(6505,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            case 2:
                SoundElement_PlaySoundAtPosition(6405,
                              ((Player *)actor)->pos,
                              (s32)&((Player *)actor)->pos, -1);
                break;
            }
        }
    } else if ((state != 1) && (state != 7) &&
               ((s8)((Dest *)weaponSlot)->count != 0)) {
        Weaponai_ApplyWeaponSwitch(levelActor, weaponSlot);
        Actor_RequestActorState(levelActor, weaponSlot, 0);
    }
}
#endif















const s32 g_weaponEasedSpinSpinTarget = 20;

/* Retained data for this translation unit. */

const float g_Weaponai_UpdateCallbacksAndTimersConstantWords[1] = {
    0.25f,
};

const float g_Weaponai_SelectReleasedFireStateConstantWords[1] = {
    3e+01f,
};

const float g_Weaponai_UpdateChargeAndRepeatCueConstantWords[4] = {
    0.1f, 0.017453294f, 0.017453294f, 1.125f,
};

const float g_Weaponai_TryEnterChargedAlternateModeConstantWords[2] = {
    1.0f, 1.0f,
};

const float g_Weaponai_UpdateForceMarkerTriggerConstantWords[1] = {
    1.0f,
};

const float g_Weaponai_UpdateHeldFireConstantWords[1] = {
    1.0f,
};

float g_weaponChargeCooldownLimit = 0.1f;
float g_weaponChargeSpinScale = 0.017453294f;
float g_weaponChargeCueInterval = 2.5f;

float g_weaponAnimatedFiringSpinDecay = 0.013613569f;
float g_weaponAnimatedFiringSpinPeriod = 6.2831855f;
float g_weaponSpinEaseToZeroLimit = 1.0471976f;
float g_weaponSpinEaseToMiddleSectorLimit = 3.1415927f;
float g_weaponSpinEaseToLastSectorLimit = 5.2359877f;
float g_weaponNegativeSpinSpeedScale = 1.7904929f;
float g_weaponNegativeSpinSpeedLimit = 1.0f;
float g_weaponPositiveSpinSpeedScale = 1.7904929f;
float g_weaponPositiveSpinSpeedLimit = 1.0f;
float g_weaponReverseAnimationSpinScale = 1.7904929f;
float g_weaponForwardAnimationSpinScale = 1.7904929f;
float g_weaponStoppedAnimationSpeed = 1.0f;

float g_ammoCostScreenMessageDuration = 1.0f;
float g_ammoCostPlayerViewMessageDuration = 1.0f;
float g_alternateFireLockedNoticeDuration = 1.0f;
float g_alternateAmmoScreenMessageDuration = 1.0f;
float g_alternateAmmoPlayerViewMessageDuration = 1.0f;

float g_weaponTriggerCooldownLimit = 0.100000001f;
float g_alternateFireMessageDuration = 1.0f;

/* The charge spin target weaponai.cpp reads; the reference holds it at the fact address (v7). */
s32 g_weaponChargeSpinTarget = 8;
