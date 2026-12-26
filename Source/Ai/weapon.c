#include "Common/actorresourceheader.h"
#include "Common/rec.h"
#include "Common/ai_behaviour_types.h"
#include "Render/rangenode.h"
#include "Common/playerprofiles.h"
#include "Common/model_render.h"
#include "Common/player_sequence_state.h"
#include "Common/animationtriggerdefinition.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Weapons/player_movement_interfaces.h"
#include "Game/builddirectionmatrix.h"
#include "Weapons/pitch_translation_and_spin_actions.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Ai/Player/player_startplayeranimation.h"
#include "Ai/player_alternate_fire.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "Particle/particle_releaseownerlistoneeffects.h"
#include "Weaponai/weaponai_drawredmarkerquad__weaponai.h"
#include "World/playerprofile.h"
#include "Ai/player_symbols.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#include "Graphu64/graphu64_buildlookatmatrix.h"
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#endif
#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
#include "Weapon/weapon.h"
#endif
#include "Ai/weaponai.h"
#include "Ai/ai_functions.h"
#include "Ai/Weapon/weapon.h"
#include "Render/weapon_initializechargeandstartupcues_data.h"

/**
 * Fires a weapon effect for the player behind an event's actor.
 * @behavior Calls Playerai_DispatchWeaponFireEffect with the target's player and effect, which can spend ammo,
 * spawn particles and count the shot.
 * @param aiTarget Actor record whose player field fires.
 * @param behaviorFlags Unused.
 * @param effect Fire effect group id.
 */
void Weapon_SpawnTargetPlayerFireEffect(void *aiTarget, s32 behaviorFlags, s32 effect) {
    AiTarget *target = aiTarget;
    Playerai_DispatchWeaponFireEffect(target->record.actorParts[0].linkedPlayer, effect);
}

/**
 * Reads one value through the weapon value pointer table.
 * @behavior Returns the word addressed by g_weaponIndexedValueTable[tableIndex]; the caller in ai.c appends it to
 * a message as a string address.
 * @param tableIndex Table index.
 * @return The word read through the entry.
 * @hazard tableIndex is not range checked.
 */
int Weapon_GetIndexedTableValue(int tableIndex) {
    return *g_weaponIndexedValueTable[tableIndex];
}

/**
 * Tests whether a weapon belongs to the first switch group, weapons 3 to 6.
 * @behavior Range test with no side effects; the switch code then sets the player's weaponChanged flag.
 * @param weaponType Weapon index.
 * @return 1 for 3 to 6, otherwise 0.
 */
s32 Weapon_IsPrimarySwitchGroup(s32 weaponType) {
    if (weaponType < 7) {
        if (weaponType >= 3) {
            return 1;
        }
    }
    return 0;
}

/**
 * Tests whether a weapon belongs to the second switch group: 2, 7 to 9 and 13 to 15.
 * @behavior Membership test with no side effects; the switch code then sets the player's secondaryChanged flag.
 * @param weaponType Weapon index.
 * @return 1 for a member, otherwise 0.
 */
s32 Weapon_IsSecondarySwitchGroup(s32 weaponType) {
    {
        weaponType -= 2;
        if ((unsigned int)weaponType >= 14) {
            goto case_default;
        }
        switch (weaponType) {
        case 0: goto case_2;
        case 1: goto case_default;
        case 2: goto case_default;
        case 3: goto case_default;
        case 4: goto case_default;
        case 5: goto case_2;
        case 6: goto case_2;
        case 7: goto case_2;
        case 8: goto case_default;
        case 9: goto case_default;
        case 10: goto case_default;
        case 11: goto case_2;
        case 12: goto case_2;
        case 13: goto case_2;
        }
    }
case_2:
case_7:
case_8:
case_9:
case_13:
case_14:
case_15:
    return 1;
case_default:
    return 0;
}

/**
 * Tests whether a weapon belongs to the third switch group, weapons 10 to 12.
 * @behavior Range test with no side effects; the switch code then sets the player's specialChanged flag.
 * @param weaponType Weapon index.
 * @return 1 for 10 to 12, otherwise 0.
 */
s32 Weapon_IsSpecialSwitchGroup(s32 weaponType) {
    if (weaponType < 13) {
        if (weaponType >= 10) {
            return 1;
        }
    }
    return 0;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)


/**
 * Decides whether a player may fire the selected weapon under profile unlock rules (European builds).
 * @behavior A stunned player is refused; computer players and controller modes other than 1 are allowed.
 * Otherwise returns the profile's unlock bit for the weapon; when it is 0 plays sound 3405 and posts the
 * localized weapon notice to the player's view.
 * @param pThis Player to test.
 * @return Nonzero when firing is allowed, otherwise 0.
 */
s32 Weapon_CheckProfileFirePermission(Player *pThis) {
    s32 result;
    Shared_Game *settings;
    if (pThis->cooldown > 0.0f) {
        return 0;
    }
    if (pThis->computer != 0) {
        return 1;
    }
    settings = &g_playerViewRenderContext.game;
    if (settings->controllerMode != 1) {
        return 1;
    }
    result = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[pThis->slot], pThis->selectedAction);
    if (result == 0) {
        SoundElement_PlayFlatSound(3405);
        if (pThis->hud5DC != 0) {
            s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, pThis);
            Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, pThis->hud5DC,

#if defined(VERSION_EU_X)
                            g_weaponLockedNoticeTextEuX[settings->language],
#else
                            g_weaponLockedNoticeTextEu[settings->language],
#endif
                            player, g_weaponPermissionNoticeDuration);
        }
    }
    return result;
}
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)

/**
 * Applies the pending weapon switch and requests weapon state 0 (European builds).
 * @behavior Calls Weaponai_ApplyWeaponSwitch, then Actor_RequestActorState with state 0.
 * @param actor Weapon actor.
 * @param fireState Weapon fire state.
 */
void Weapon_ApplySwitchAndRequestIdle(void *actor, void *fireState) {
    Weaponai_ApplyWeaponSwitch(actor, fireState);
    Actor_RequestActorState(actor, fireState, 0);
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/**
 * Decides whether a lone human player may fire the selected weapon (non-European builds).
 * @behavior A stunned player is refused; computer players, and any game where g_gameSettings.players is not 1,
 * are allowed. Otherwise returns the profile's unlock bit for the weapon; when it is 0 plays sound 3405 and posts
 * the weapon notice to the player's view.
 * @param player Player to test.
 * @return Nonzero when firing is allowed, otherwise 0.
 */
int Weapon_CheckSinglePlayerFirePermission(Player *player) {
    struct Shared_Game *rules;
    int result;

    if (player->cooldown > 0.0f) {
        return 0;
    }
    if (player->computer != 0) {
        return 1;
    }
    rules = &g_gameSettings;
    if (rules->controllerMode != 1) {
        return 1;
    }
    result = Player_GetProfileAchievementFlag((char *)&g_localPlayerProfiles[player->slot], player->selectedAction);
    if (result == 0) {
        SoundElement_PlayFlatSound(3405);
        if (player->hud5DC != 0) {
            Gsky_PostTargetedScreenMessage((char *)rules - (((char *)&((Shared_MenuData *)0)->game - (char *)0) - ((char *)&((Shared_MenuData *)0)->object - (char *)0)), player->hud5DC, g_weaponLockedNoticeText[0],
                          Player_GetPlayerIndex((char *)rules - ((char *)&((Shared_MenuData *)0)->game - (char *)0), player), g_weaponPermissionNoticeDuration);
        }
    }
    return result;
}
#endif

/* 80231F5C_7.CPP */
/**
 * Starts the weapon's refire delay and, for weapon 5, its looping sound.
 * @behavior Sets charge to the selected weapon's chargeRate times g_heldFireWeaponChargeRateScale. For weapon 5
 * with no secondary sound playing, starts sound 1130 on that handle.
 * @param actorView Weapon actor whose controller is the owning player.
 * @param fireState Fire state whose charge is set.
 */
void Weapon_InitializeChargeAndLoopSound(Player *actorView, WeaponFireState *fireState) {
    Player *weaponOwner;
    s16 idx;

    weaponOwner = actorView->actorParts[0].controller;
    idx = weaponOwner->selectedAction;
    fireState->charge = ((WeaponInfo *)g_weaponInfoByType[idx])->chargeRate * g_heldFireWeaponChargeRateScale;
    if ((weaponOwner->selectedAction == 5) && (weaponOwner->secondHandle == 0)) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 1130);
    }
}


/**
 * Draws the held weapon model in the owner's first-person view.
 * @behavior Draws nothing without a camera, with live menu nodes on it in local matches, for weapon 1 while
 * fireEnabled is 0, or for weapons 18 and up with no ammo. Otherwise draws lookup->value with the actor's matrices
 * and lighting, passing fireFrame for weapons 0, 1 and 14 and -1 for others.
 * @param actorStorage Weapon level actor.
 * @param weaponState Fire state supplying fireEnabled.
 * @param lookup Holds the model resource.
 */
void Weapon_DrawWeaponLookupModel(void *actorStorage, Dest *weaponState, Lookup *lookup) {
    void *actor;
    void *resource;
    s32 result;
    s32 one;
    s16 state;

    actor = ((LevelActor *)actorStorage)->controller;
    resource = ((Player *)actor)->camera;
    result = -1;
    if (resource == 0) {
        return;
    }
    if (g_gameSettings.local != 0) {
        if (Menu_CountLiveNodes((char *)&((GameplayCamera *)resource)->messageList) != 0) {
            return;
        }
    }
    state = ((Player *)actor)->selectedAction;
    one = 1;
    if ((state == one) && (weaponState->fireEnabled == 0)) {
        return;
    }
    if ((state >= 18) && (Playerai_GetWeaponAmmo(actor, (s16) state) <= 0)) {
        return;
    }
    state = ((Player *)actor)->selectedAction;
    if ((state == 14) || (state == one) || (state == 0)) {
        result = ((Player *)actor)->fireFrame;
    }
    Geometry_DrawModelResource(lookup->value,
                  ((LevelActor *)actorStorage)->animationMatrices, 1,
                  (char *)(char *)&((LevelActor *)actorStorage)->lighting[g_lightingBufferIndex], 0, result);
}


/**
 * Initializes a weapon fire state with its callbacks and defaults and equips the pending weapon.
 * @behavior Installs g_weaponFireStateCallbackTable and the enter and draw callbacks, clears counters and
 * charge, sets fireMode and fireEnabled to 1 and initialCharge, clears actor->team, then calls the
 * version's switch-and-idle routine (Weapon_ApplySwitchAndRequestIdle in European builds, otherwise
 * Weaponai_InitializeSwitchAndRequestIdle).
 * @param actor Weapon actor.
 * @param fireState Fire state to initialize.
 */
void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState) {
    f32 initialCharge = g_weaponFireInitialValue;

    ((Dest *)fireState)->table = &g_weaponFireStateCallbackTable;
    ((Dest *)fireState)->enter = &Weapon_FireStateEnterCallbackEntry;
    ((Dest *)fireState)->draw = &Weapon_FireStateDrawCallbackEntry;
    ((Dest *)fireState)->definitionHealth = 0;
    ((Dest *)fireState)->charge = 0;
    ((Dest *)fireState)->clearedAfterCharge = 0;
    ((Dest *)fireState)->fireCounter = 0;
    ((Dest *)fireState)->fireMode = 1;
    ((Dest *)fireState)->initialCharge = initialCharge;
    ((LevelActor *)actor)->team = 0;
    ((Dest *)fireState)->clearedAfterFireEnabled = 0;
    ((Dest *)fireState)->fireEnabled = 1;
    ((Dest *)fireState)->clearedFireSecond = 0;
    ((Dest *)fireState)->clearedFireThird = 0;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
Weapon_ApplySwitchAndRequestIdle
#else
Weaponai_InitializeSwitchAndRequestIdle
#endif
(actor, fireState);
}


/**
 * Picks a random weapon among those 0 to 15 that the player has ammo for.
 * @behavior Draws 0 to 21 from Graphu64_NextRandom, then walks forward from the selected weapon, wrapping from 15
 * to 0, until that many plus one usable weapons have been passed.
 * @param player Player whose weapons are walked.
 * @return The weapon index reached; the selected weapon if the random remainder is negative.
 */
s32 Weapon_PickRandomArmedWeapon(void *player) {
    s32 weapon;
    s32 remainingArmedSteps;

    weapon = ((Player *)player)->selectedAction;
    remainingArmedSteps = Graphu64_NextRandom() % 22;
    if (remainingArmedSteps >= 0) {
        do {
            weapon += 1;
            if (weapon >= 16) {
                weapon = 0;
            }
            if (Playerai_PlayerHasAmmoForWeapon(player, weapon) != 0) {
                remainingArmedSteps -= 1;
            }
        } while (remainingArmedSteps >= 0);
    }
    return weapon;
}

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Applies the pending weapon switch and resets the fire state to single fire (European builds).
 * @behavior Calls Weaponai_ApplyWeaponSwitch, then sets mode and rounds to 1.
 * @param part Weapon actor.
 * @param body Weapon fire state.
 */
void Weapon_ApplySwitchAndSetSingleRound(void *part, WeaponFireState *body) {
    Weaponai_ApplyWeaponSwitch(part, body);
    body->mode = 1;
    body->rounds = 1;
}
#endif


/**
 * Resets the owner's controller mode and the weapon spin, then resolves a latched trigger.
 * @behavior Sets controllerMode to 1, clears controllerOwner, controllerTimer, spin and spinStep. If triggerMode
 * is set and Weaponai_TryRequestFiringState starts nothing, requests weapon state 2.
 * @param actor Weapon actor whose controller is the player.
 * @param fireState Weapon fire state.
 */
void Weapon_ResetControllerAndSpin(LevelActor *actor, WeaponFireState *fireState) {
    void *controller;

    controller = actor->controller;
    ((Player *)controller)->controllerMode = 1;
    ((Player *)controller)->controllerOwner = 0;
    ((Player *)controller)->controllerTimer = 0;
    fireState->spinStep = 0;
    fireState->spin = 0;
    if ((fireState->ai.animationPlayed != 0) && (Weaponai_TryRequestFiringState(actor, fireState) == 0)) {
        Actor_RequestActorState(actor, fireState, 2);
    }
}

/**
 * Tests whether sustained fire must stop.
 * @behavior Returns 1 when the owner's cooldown exceeds g_weaponTriggerStunThreshold. For an AI-driven computer
 * player it reads and clears the AI fire request and returns 1 if there was none. Otherwise returns 1 unless
 * input flag 0x2000 is set, the player is not locked and has ammo.
 * @param actor Weapon actor.
 * @param unusedFireState Unused.
 * @param actorView Owning player.
 * @return 1 to stop, 0 to keep firing.
 */
s32 Weapon_IsTriggerReleasedOrBlocked(LevelActor *actor, void *unusedFireState, Player *actorView) {
    s32 wasActionReady;
    void *owner;

    {
        f32 field = actorView->cooldown;
        if (g_weaponTriggerStunThreshold < field) {
            return 1;
        }
    }
    if ((actor->flags & 0x300000) && (actorView->computer != 0)) {
        owner = actorView->controller;
        wasActionReady = ((LevelActor *)owner)->actionReady;
        ((LevelActor *)owner)->actionReady = 0;
        return wasActionReady == 0;
    }
    if (actorView->inputFlags & 0x2000) {
        if (actorView->locked != 0) {
            return 1;
        }
        return Player_HasAmmoForMode(actorView, actorView->selectedAction) == 0;
    }
    return 1;
}

/**
 * Silences the weapon owner's attached sounds.
 * @behavior Calls Player_ReleaseObjectHandles on the actor's controller, stopping and clearing both handles.
 * @param weaponActor Weapon actor whose controller is the player.
 */
void Weapon_ReleaseLinkedActorHandles(void *weaponActor) {
    Player_ReleaseObjectHandles((s32) ((LevelActor *) weaponActor)->controller);
}

/**
 * Starts the weapon's refire delay and, for weapon 8, its looping sound.
 * @behavior Sets charge to the selected weapon's chargeRate times g_spinWeaponChargeRateScale. For weapon 8 with
 * no secondary sound playing, starts sound 2620 on that handle.
 * @param actorView Weapon actor whose controller is the owning player.
 * @param fireState Fire state whose charge is set.
 */
void Weapon_InitializeChargeForWeaponEight(Player *actorView, WeaponFireState *fireState) {
    void *weaponOwner;
    s16 idx;

    weaponOwner = actorView->actorParts[0].controller;
    idx = ((Player *)weaponOwner)->selectedAction;
    fireState->charge = ((WeaponInfo *)g_weaponInfoByType[idx])->chargeRate * g_spinWeaponChargeRateScale;
    if ((((Player *)weaponOwner)->selectedAction == 8) && (((Player *)weaponOwner)->secondHandle == 0)) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2620);
    }
}

/**
 * Resolves a latched trigger by firing or returning the weapon to rest.
 * @behavior With triggerMode set, a successful Weaponai_TryRequestFiringState clears it and sets queuedAction to
 * -1; otherwise requests state 2, first stopping the secondary sound for weapons 0, 8 and 14 (weapon 8 also plays
 * sound 2622). Then resets the controller mode and timer. With it clear, weapon 12 with input 0x4000 releases
 * the player's particle emitters.
 * @param actor Weapon actor.
 * @param attack Weapon fire state.
 */
void Weapon_UpdateTriggerReleaseState(void *actor, void *attack) {
    Player *state;

    state = ((LevelActor *)actor)->entity;
    if (((WeaponFireState *)attack)->ai.animationPlayed != 0) {
        if (Weaponai_TryRequestFiringState(actor, attack) != 0) {
            ((WeaponFireState *)attack)->ai.animationPlayed = 0;
            ((WeaponFireState *)attack)->ai.modeLastFrame = -1;
        } else {
            switch (state->selectedAction) {
            case 8:
                SoundElement_PlaySoundAtPosition(2622, state->pos,
                              (intptr_t)&state->pos, -1);
            case 0:
            case 14:
                Playerai_StopSecondaryAttachedSound(state);
                Actor_RequestActorState(actor, attack, 2);
                break;
            default:
                Actor_RequestActorState(actor, attack, 2);
                break;
            }
        }
        state->controllerMode = 1;
        state->controllerTimer = 0;
    } else if ((state->selectedAction == 12) &&
               ((state->inputFlags & 0x4000) != 0)) {
        Player_ReleasePlayerParticleEmitters((s32)state);
    }
}


/* Applies the negated, scaled speed of the event's source (float, scaled by g_weaponSideYawSpeedScale) to an
   object through YawMatrixLocal when the event side matches the mode: side 2 in mode 1, side 0
   otherwise. */



/**
 * Silences the owner and ends held alternate fire state 39.
 * @behavior Stops both attached sounds; if the player state is 39, switches the player to state 2.
 * @param weaponActor Weapon actor whose controller is the player.
 */
void Weapon_ReleaseHandlesAndExitState39(void *weaponActor) {
    s32 weaponOwner;
    weaponOwner = (s32) ((LevelActor *) weaponActor)->controller;
    Player_ReleaseObjectHandles(weaponOwner);
    if ((((Player *) weaponOwner)->pose) == 39) {
        Player_SetPlayerState((void *) weaponOwner, (void *) weaponOwner, 2);
    }
}

/**
 * Starts attached sound 2530 (0x9E2) if the owner has no secondary sound.
 * @behavior Calls Playerai_StartSecondaryAttachedSound only when secondHandle is 0.
 * @param weaponActor Weapon actor whose controller is the player.
 */
void Weapon_PlayStartupCue9E2(void *weaponActor) {
    void *weaponOwner;
    weaponOwner = (((struct LevelActor *) ((s8 *) weaponActor))->controller);
    if (((Player *) ((s8 *) weaponOwner))->secondHandle == 0) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2530);
    }
}

/**
 * Advances the weapon spin, drives the controller record's spin rate and resolves a latched trigger.
 * @behavior Adds twice spin times frame time to spinStep and writes a rate proportional to the spin magnitude,
 * or a clamp value past the limit, to the owner's controller record. With triggerMode set, sets mode 2 and
 * tries the firing state; on success sets mode 1 and stops the secondary sound.
 * @param actor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weapon_AdvanceSpinAndTriggerMode(Player *actor, WeaponFireState *attack) {
    f32 spinStep;
    f32 feedbackSpinStep;
    void *value;
    ControllerProfile *controller;

    value = actor->actorParts[0].controller;
    attack->spinStep += (attack->spin * g_frameElapsedTime) * 2.0f;
    spinStep = attack->spin;
    controller = ((Player *)(value))->controllerProfile;
    if (!(spinStep < 0.0f
              ? g_weaponSpinNegativeFeedbackLimit < (-spinStep * *(&g_spinWeaponChargeRateScale + 1))
              : g_weaponSpinFeedbackConstants[0] < (spinStep * g_weaponSpinPositiveFeedbackScale))) {
        feedbackSpinStep = attack->spin;
        if (feedbackSpinStep < 0.0f) {
            controller->effectPool.baseLevel = (f32) (-feedbackSpinStep * g_weaponSpinFeedbackConstants[1]);
        } else {
            controller->effectPool.baseLevel = (f32) (feedbackSpinStep * g_weaponSpinPositiveOutputScale);
        }
    } else {
        controller->effectPool.baseLevel = (f32) g_weaponSpinClampedFeedback;
    }

    if (attack->ai.animationPlayed != 0) {
        attack->mode = 2;
        if (Weaponai_TryRequestFiringState(actor, attack) != 0) {
            attack->mode = 1;
            Playerai_StopSecondaryAttachedSound(value);
        }
    }
}

/**
 * Yaws a matrix opposite to an event source's speed when the event side matches the weapon class mode.
 * @behavior Turns by minus speed times g_weaponSideYawSpeedScale when g_playerWeaponClassMode is 1 and side is 2,
 * or the mode is not 1 and side is 0.
 * @param obj Matrix to turn.
 * @param event Event with source speed and side.
 */
void Weapon_ApplyScaledSideYaw(void *obj, Event *event) {
    float v = event->source->speed * g_weaponSideYawSpeedScale;

    if (g_playerWeaponClassMode == 1) {
        if (event->side == 2) {
            YawMatrixLocal(obj, -v);
        }
    } else if (event->side == 0) {
        YawMatrixLocal(obj, -v);
    }
}

/**
 * Runs the ordinary fire update: switch when empty, otherwise try to fire or continue the pose's action.
 * @behavior Without ammo selects Weaponai_FindNextUsableWeapon into weapon. Otherwise sets mode 1 and, if no
 * firing state starts and the actor lacks WEAPON_FLAG_HOLD_ACTION, requests the state from
 * g_weaponActionRecords for the player's pose.
 * @param actor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weapon_UpdateNormalFireAction(void *actor, WeaponFireState *attack) {
    char *weaponActorView = (char *) actor;
    void *weaponOwner;
    s16 idx;
    s32 action;

    weaponOwner = (void *)((Player *)actor)->actorParts[0].controller;
    idx = ((Player *)weaponOwner)->pose;
    action = g_weaponActionRecords[idx].action;

    if (Player_HasAmmoForMode(weaponOwner, ((Player *)weaponOwner)->selectedAction) == 0) {
        ((Player *)weaponOwner)->weapon = Weaponai_FindNextUsableWeapon(weaponOwner);
    } else {
        attack->mode = 1;
        if (Weaponai_TryRequestFiringState(actor, attack) == 0 && !(((Player *)actor)->actorParts[0].flags & WEAPON_FLAG_HOLD_ACTION)) {
            Actor_RequestActorState(actor, attack, action);
        }
    }
}

/**
 * Fires the startup effect and sounds of a charge weapon and starts its refire delay.
 * @behavior Clears cueTimer, dispatches effect 1017 (human with class mode 1) or 1227, starts sounds 1930 and
 * 1920, and sets charge from the weapon's chargeRate times g_weaponStartupChargeRateScale. Weapon 8 without a
 * secondary sound also starts 2620.
 * @param actorView Weapon actor whose controller is the player.
 * @param fireState Fire state whose cueTimer and charge are set.
 */
void Weapon_InitializeChargeAndStartupCues(Player *actorView, WeaponFireState *fireState) {
    Player *cueOwner;
    Player *weaponOwner;
    s16 index;

    cueOwner = actorView->actorParts[0].controller;
    fireState->ai.cueTimer = 0;
    if ((cueOwner->computer == 0) &&
        (g_playerWeaponClassMode == 1)) {
        Playerai_DispatchWeaponFireEffect(actorView->actorParts[0].controller, 1017);
    } else {
        Playerai_DispatchWeaponFireEffect(actorView->actorParts[0].controller, 1227);
    }
    Playerai_StartPrimaryAttachedSound(cueOwner, 1930);
    Playerai_StartSecondaryAttachedSound(cueOwner, 1920);

    weaponOwner = actorView->actorParts[0].controller;
    index = weaponOwner->selectedAction;
    fireState->charge =
        ((WeaponInfo *)g_weaponInfoByType[index])->chargeRate *
        g_weaponStartupChargeRateScale;
    if ((weaponOwner->selectedAction == 8) &&
        (weaponOwner->secondHandle == 0)) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2620);
    }
}

/**
 * Yaws a matrix by an event source's speed with a sign and scale chosen by event side and weapon class mode.
 * @behavior In class mode 1, side 1 turns by -speed and side 2 by 2*speed; otherwise only side 0 turns, by
 * -2*speed.
 * @param object Matrix to turn.
 * @param event Event with source speed and side.
 */
void Weapon_ApplySideDependentYaw(void *object, Event *event) {
    f32 speed;
    s32 mode;

    speed = event->source->speed;
    mode = g_playerWeaponClassMode;
    if (mode == 1) {
        switch (event->side) {
        case 1:
            YawMatrixLocal(object, -speed);
            break;
        case 2:
            YawMatrixLocal(object, speed * 2.0f);
            break;
        }
    } else if (event->side == 0) {
        YawMatrixLocal(object, -speed * 2.0f);
    }
}


/**
 * Enters the weapon charge state with its effect and sounds, unless the fire mode is 2.
 * @behavior Mode 2 switches the player to state 2. Otherwise sets cueTimer, dispatches effect 1019 (human with
 * class mode 1) or 1229, requests weapon state 4, starts sounds 2423 and 2420 and sets charge from the weapon's
 * chargeRate. Weapon 8 without a secondary sound also starts 2620.
 * @param actor Weapon actor whose controller is the player.
 * @param fireState Weapon fire state.
 */
void Weapon_EnterChargeStateWithCues(Player *actor, WeaponFireState *fireState) {
    void *player;
    void *weaponOwner;
    s16 index;

    player = actor->actorParts[0].controller;
    if (fireState->mode == 2) {
        Player_SetPlayerState(player, player, 2);
    } else {
        fireState->ai.cueTimer = g_weaponChargeEntryCueAndRate[0];
        if ((((Player *)player)->computer == 0) &&
            (g_playerWeaponClassMode == 1)) {
            Playerai_DispatchWeaponFireEffect(actor->actorParts[0].controller, 1019);
        } else {
            Playerai_DispatchWeaponFireEffect(actor->actorParts[0].controller, 1229);
        }
        Actor_RequestActorState(actor, fireState, 4);
        Playerai_StartPrimaryAttachedSound(player, 2423);
        Playerai_StartSecondaryAttachedSound(player, 2420);

        weaponOwner = actor->actorParts[0].controller;
        index = ((Player *)weaponOwner)->selectedAction;
        fireState->charge =
            ((WeaponInfo *)g_weaponInfoByType[index])->chargeRate *
            g_weaponChargeEntryCueAndRate[1];
        if ((((Player *)weaponOwner)->selectedAction == 8) &&
            (((Player *)weaponOwner)->secondHandle == 0)) {
            Playerai_StartSecondaryAttachedSound(weaponOwner, 2620);
        }
    }
}

/**
 * Fills a charge state callback slot with no work.
 * @behavior Does nothing.
 */
void Weapon_EmptyChargeStateHook(void) {
}

/**
 * Starts a timed delay and moves the weapon to state 8.
 * @behavior Writes g_weaponDelayStateLifetime (300) to the record's lifetime field and requests weapon state 8,
 * passing the same record as the state controller.
 * @param actor Weapon actor.
 * @param particle Record used both for the timer and as the state controller.
 */
void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle) {
    particle->lifetime = g_weaponDelayStateLifetime;
    Actor_RequestActorState(actor, particle, 8);
}

/**
 * Fills an alternate fire callback slot with no work.
 * @behavior Does nothing.
 */
void Weapon_EmptyAlternateFireHook(void) {
}

/**
 * Sustains a held alternate fire while input, health and ammo allow.
 * @behavior Sets mode 2; without ammo selects the next usable weapon and returns. Once animationTime reaches the
 * threshold begins held alternate fire. Without input 0x4000 or with health 0, requests state 2, ends it and sets
 * mode 1. A successful firing request also ends it.
 * @param weaponActor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weapon_UpdateHeldAlternateFire(void *weaponActor, void *attack) {
    void *actor;

    actor = ((LevelActor *)weaponActor)->controller;
    ((WeaponFireState *)attack)->mode = 2;
    if (Player_HasAmmoForMode(actor, ((Player *)actor)->selectedAction) == 0) {
        ((Player *)actor)->weapon = Weaponai_FindNextUsableWeapon(actor);
        return;
    }

    if (((LevelActor *)weaponActor)->animationTime >= g_weaponAlternateFireAnimationThreshold) {
        if (Playerai_IsAlternateFireHeld(actor) == 0) {
            Playerai_BeginHeldAlternateFire(actor);
        }
    }

    if (!((((Player *)actor)->inputFlags & 0x4000) &&
          (((Player *)actor)->health != 0))) {
        Actor_RequestActorState(weaponActor, attack, 2);
        Playerai_EndHeldAlternateFire(actor);
        ((WeaponFireState *)attack)->mode = 1;
    }

    if (Weaponai_TryRequestFiringState(weaponActor, attack) != 0) {
        Playerai_EndHeldAlternateFire(actor);
    }
}

/**
 * Updates a particle-emitting weapon: releases emitters, switches when empty, otherwise fires or continues.
 * @behavior When not stunned, input 0x4000 releases the player's emitters unless a set profile flag coincides
 * with frag tag. Without ammo it selects the next weapon once no list-one effects remain. Otherwise, if no firing
 * state starts and actor flag 0x400 is clear, requests the pose's action.
 * @param weaponActor Weapon actor whose controller is the player.
 * @param attack Weapon fire state.
 */
void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack) {
    void *actor;
    s16 idx;
    s32 value;

    actor = ((NavActor *)weaponActor)->actor.controller;
    idx = ((Player *)(actor))->pose;
    value = g_weaponActionRecords[idx].action;

    if (((Player *)(actor))->cooldown <= 0.0f) {
        if ((((Player *) actor)->profile->bonus == 0 ||
             g_gameSettings.counters.m_bFragTagOn == 0) &&
            (((Player *)(actor))->inputFlags & 0x4000)) {
            Player_ReleasePlayerParticleEmitters(actor);
        }
    }

    if (Player_HasAmmoForMode(actor, ((Player *)(actor))->selectedAction) == 0) {
        if (Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem[0], actor) == 0) {
            ((Player *)(actor))->weapon = Weaponai_FindNextUsableWeapon(actor);
        }
    } else if (Weaponai_TryRequestFiringState(weaponActor, attack) == 0 &&
               !(((NavActor *)weaponActor)->actor.flags & 0x400)) {
        Actor_RequestActorState(weaponActor, attack, value);
    }
}

/**
 * Returns the weapon to state 2 when the record's event flag is enabled.
 * @behavior Requests state 2 if eventEnabled is nonzero, passing the record as the state controller.
 * @param actor Weapon actor.
 * @param eventSource Fire state record holding the flag.
 */
void Weapon_RequestReleaseOnEnabledEvent(void *actor, struct WeaponEventSource *eventSource) {
    if (eventSource->eventEnabled != 0) {
        Actor_RequestActorState(actor, eventSource, 2);
    }
}

/**
 * Starts attached sound 2060 (0x80C) if the owner has no secondary sound.
 * @behavior Calls Playerai_StartSecondaryAttachedSound only when secondHandle is 0.
 * @param weaponActor Weapon actor whose controller is the player.
 */
void Weapon_PlayStartupCue80C(void *weaponActor) {
    void *weaponOwner;
    weaponOwner = (((struct LevelActor *) ((s8 *) weaponActor))->controller);
    if (((Player *) ((s8 *) weaponOwner))->secondHandle == 0) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2060);
    }
}

/**
 * Fires in mode 2 once a trigger has been latched.
 * @behavior With triggerMode set, sets mode 2 and tries the firing state; on success sets mode 1 and stops the
 * owner's secondary sound.
 * @param actor Weapon actor whose controller is the player.
 * @param fireState Weapon fire state.
 */
void Weapon_UpdateAlternateTriggerCompletion(LevelActor *actor, WeaponFireState *fireState) {
    void *controller;

    controller = actor->controller;
    if (fireState->ai.animationPlayed != 0) {
        fireState->mode = 2;
        if (Weaponai_TryRequestFiringState(actor, fireState) != 0) {
            fireState->mode = 1;
            Playerai_StopSecondaryAttachedSound(controller);
        }
    }
}

/**
 * Eases the weapon spin toward its variant's target and drives the controller record's spin rate from it.
 * @behavior Variant 5 eases spin toward g_weaponEasedSpinSpinTarget times its scale, others toward 0, at rate
 * 0.4. Writes a rate proportional to the spin magnitude, or a clamp value past the limit, to the owner's
 * controller record.
 * @param actor Weapon actor whose controller is the player.
 * @param fireState Weapon fire state.
 */
void Weapon_EaseSpinAndUpdateFeedback(Player *actor, void *fireState) {
    f32 spinStep;
    f32 feedbackSpinStep;
    void *value;
    ControllerProfile *controller;

    value = actor->actorParts[0].controller;
    if (((WeaponFireState *)(fireState))->ai.mode == 5) {
        Graphu64_EaseValueToward(&((WeaponFireState *)fireState)->spin, (f32) g_weaponEasedSpinSpinTarget * g_weaponEasedSpinSpinTargetScale, 0.4f);
    } else {
        Graphu64_EaseValueToward(&((WeaponFireState *)fireState)->spin, 0.0f, 0.4f);
    }
    spinStep = ((WeaponFireState *)(fireState))->spin;
    controller = ((Player *)(value))->controllerProfile;
    if (!(spinStep < 0.0f
              ? g_weaponEasedSpinNegativeFeedbackLimit < (-spinStep * g_weaponEasedSpinNegativeFeedbackScale)
              : g_weaponEasedSpinFeedbackConstants[0] < (spinStep * g_weaponEasedSpinPositiveFeedbackScale))) {
        feedbackSpinStep = ((WeaponFireState *)(fireState))->spin;
        if (feedbackSpinStep < 0.0f) {
            controller->effectPool.baseLevel = (f32) (-feedbackSpinStep * g_weaponEasedSpinFeedbackConstants[1]);
            return;
        }
        controller->effectPool.baseLevel = (f32) (feedbackSpinStep * g_weaponEasedSpinPositiveOutputScale);
        return;
    }
    controller->effectPool.baseLevel = (f32) g_weaponEasedSpinClampedFeedback;
}

/**
 * Winds the spin step toward its release target and returns the weapon to rest on arrival.
 * @behavior Moves spinStep toward g_weaponReleaseSpinTarget (600) by frame time and requests state 2 once it is at
 * or above the target.
 * @param actor Weapon actor.
 * @param fireState Weapon fire state.
 */
void Weapon_ApproachSpinPhaseAndRelease(void *actor, struct WeaponFireState *fireState) {
    f32 nextSpinStep;
    f32 target;

    target = g_weaponReleaseSpinTarget;
    nextSpinStep = Graphu64_ApproachValue(fireState->spinStep, target, g_weaponReleaseSpinApproachRate);
    fireState->spinStep = nextSpinStep;
    if (target <= nextSpinStep) {
        Actor_RequestActorState(actor, fireState, 2);
    }
}

/**
 * Shifts a matrix vertically by the actor's pitch for pose event index 6.
 * @behavior When the event index is 6, applies a local translation of (0, actor pitch, 0); otherwise nothing.
 * @param matrix Matrix to translate.
 * @param eventStorage Pose context with the index and actor.
 */
void Weapon_TranslateEventSixByPitch(void *matrix, void *eventStorage) {
    Shared_PoseContext *event = eventStorage;
    if (event->index == 6) {
        LevelActor *actor = event->actor;
        TranslateMatrixLocal(matrix, 0.0f, actor->pitch, 0.0f);
    }
}

#if !(defined(VERSION_US_REV1))
const float g_weaponPermissionNoticeDuration_StorageWords[1] = {
    1.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_Weapon_CheckSinglePlayerFirePermissionConstantWords[1] = {
    1.0f,
};
#endif

#if !(defined(VERSION_US_REV1))
const float g_heldFireWeaponChargeRateScale_StorageWords[1] = {
    15.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_heldFireWeaponChargeRateScaleWords[1] = {
    15.0f,
};
#endif

#if !(defined(VERSION_US_REV1))
const float g_weaponFireInitialValue_StorageWords[1] = {
    1.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_Weapon_InitializeFireStateCallbacksConstantWords[1] = {
    1.0f,
};
#endif

const float g_weaponTriggerStunThreshold_StorageWords[1] = {
    0.1f,
};

#if !(defined(VERSION_US_REV1))
const float g_spinWeaponChargeRateScale_StorageWords[1] = {
    15.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float k_WeaponData[1] = {
    15.0f,
};
#endif

const float g_spinWeaponSpinFeedbackScales[7] = {
    1.7904929f, 1.0f, 1.7904929f, 1.0f,
    1.7904929f, 1.7904929f, 1.0f,
};

const float g_weaponSideYawSpeedScale_StorageWords[1] = {
    1.5f,
};

#if !(defined(VERSION_US_REV1))
const float g_weaponStartupChargeRateScale_StorageWords[1] = {
    15.0f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_Weapon_InitializeChargeAndStartupCuesConstantWords[1] = {
    15.0f,
};
#endif

const float g_weaponChargeEntryCueAndRate_StorageWords[2] = {
    2.5f, 15.0f,
};

const float g_weaponDelayStateLifetime_StorageWords[1] = {
    3e+02f,
};

const float g_weaponAlternateFireAnimationThreshold_StorageWords[1] = {
    4.0f,
};

const float g_weaponEasedSpinSpinTargetScale_StorageWords[8] = {
    0.017453294f, 1.7904929f, 1.0f, 1.7904929f,
    1.0f, 1.7904929f, 1.7904929f, 1.0f,
};

const float g_weaponReleaseSpinTarget_StorageWords[1] = {
    6e+02f,
};

/* One word separates the release spin target from the camera shake angles. */
#if defined(VERSION_US)
const u16 g_weaponShakeHalfwordFill[2] = { 11, 0 };
#elif defined(VERSION_EU)
/* Copy of lldiv + 0x5C, five 4 KiB pages earlier. */
const u32 g_weaponShakeDivisionFill = 0x02603821;
#endif

#if defined(VERSION_DE)
unsigned int k_weaponScaleFloat[1] = {
    0x40C00000,
};
#endif

#if defined(VERSION_EU)
#if defined(VERSION_EU)
extern struct {
    f32 targetFacingEaseRate;
    f32 reactionReserveApproachRate;
    f32 aimRates[3];
    s16 weaponAnimationDurationPairs[30];
    s32 handMirrorAxesAndFlags[5];
    f32 weaponRestOffset;
    void * nextTable;
    u32 stateTableHeaderReserved[7];
    s32 state0Id;
    RomCallbackWord state0Enter;
    RomCallbackWord state0Update;
    u32 state0Reserved;
    s32 state0Animation;
    f32 state0Rate;
    s32 state0Threshold;
    u32 state0Flags;
    s32 state1Id;
    RomCallbackWord state1Enter;
    RomCallbackWord state1Update;
    u32 state1Reserved;
    s32 state1Animation;
    f32 state1Rate;
    s32 state1Threshold;
    u32 state1Flags;
    s32 state2Id;
    RomCallbackWord state2Enter;
    RomCallbackWord state2Update;
    u32 state2Reserved;
    s32 state2Animation;
    f32 state2Rate;
    s32 state2Threshold;
    u32 state2Flags;
    s32 state3Id;
    RomCallbackWord state3Enter;
    RomCallbackWord state3Update;
    u32 state3Reserved;
    s32 state3Animation;
    f32 state3Rate;
    s32 state3Threshold;
    u32 state3Flags;
    s32 state4Id;
    RomCallbackWord state4Enter;
    RomCallbackWord state4Update;
    u32 state4Reserved;
    void * state4AnimationList;
    f32 state4Rate;
    s32 state4Threshold;
    u32 state4Flags;
    s32 state5Id;
    RomCallbackWord state5Enter;
    RomCallbackWord state5Update;
    u32 state5Reserved;
    void * state5AnimationList;
    f32 state5Rate;
    s32 state5Threshold;
    u32 state5Flags;
    s32 state6Id;
    RomCallbackWord state6Enter;
    RomCallbackWord state6Update;
    u32 state6Reserved;
    s32 state6Animation;
    f32 state6Rate;
    s32 state6Threshold;
    u32 state6Flags;
    s32 state7Id;
    RomCallbackWord state7Enter;
    RomCallbackWord state7Update;
    u32 state7Reserved;
    s32 state7Animation;
    f32 state7Rate;
    s32 state7Threshold;
    u32 state7Flags;
    void * table8Next;
    u32 table8HeaderReserved[7];
    s32 state9Id;
    RomCallbackWord state9Enter;
    RomCallbackWord state9Update;
    u32 state9Reserved;
    s32 state9Animation;
    f32 state9Rate;
    s32 state9Threshold;
    u32 state9Flags;
    s32 state10Id;
    RomCallbackWord state10Enter;
    RomCallbackWord state10Update;
    u32 state10Reserved;
    s32 state10Animation;
    f32 state10Rate;
    s32 state10Threshold;
    u32 state10Flags;
    s32 state11Id;
    RomCallbackWord state11Enter;
    RomCallbackWord state11Update;
    u32 state11Reserved;
    s32 state11Animation;
    f32 state11Rate;
    s32 state11Threshold;
    u32 state11Flags;
    s32 state12Id;
    RomCallbackWord state12Enter;
    RomCallbackWord state12Update;
    u32 state12Reserved;
    s32 state12Animation;
    f32 state12Rate;
    s32 state12Threshold;
    u32 state12Flags;
    void * table13Next;
    u32 table13HeaderReserved[7];
    s32 state14Id;
    RomCallbackWord state14Enter;
    RomCallbackWord state14Update;
    u32 state14Reserved;
    s32 state14Animation;
    f32 state14Rate;
    s32 state14Threshold;
    u32 state14Flags;
    s32 state15Id;
    RomCallbackWord state15Enter;
    RomCallbackWord state15Update;
    u32 state15Reserved;
    s32 state15Animation;
    f32 state15Rate;
    s32 state15Threshold;
    u32 state15Flags;
    s32 state16Id;
    RomCallbackWord state16Enter;
    RomCallbackWord state16Update;
    u32 state16Reserved;
    s32 state16Animation;
    f32 state16Rate;
    s32 state16Threshold;
    u32 state16Flags;
    s32 state17Id;
    RomCallbackWord state17Enter;
    RomCallbackWord state17Update;
    u32 state17Reserved;
    s32 state17Animation;
    f32 state17Rate;
    s32 state17Threshold;
    u32 state17Flags;
    s32 state18Id;
    RomCallbackWord state18Enter;
    RomCallbackWord state18Update;
    u32 state18Reserved;
    s32 state18Animation;
    f32 state18Rate;
    s32 state18Threshold;
    u32 state18Flags;
} k_PlayeraiInitializeplayerhealthData __attribute__((aligned(4)));
typedef char k_PlayeraiInitializeplayerhealthDataSizeCheck[(sizeof(k_PlayeraiInitializeplayerhealthData) == 744) ? 1 : -1];
#endif
#endif

#if defined(VERSION_US)
#if defined(VERSION_US)
extern struct {
    f32 targetFacingEaseRate;
    f32 reactionReserveApproachRate;
    f32 aimRates[3];
    s16 weaponAnimationDurationPairs[30];
    s32 handMirrorAxesAndFlags[5];
    f32 weaponRestOffset;
    void * nextTable;
    u32 stateTableHeaderReserved[7];
    s32 state0Id;
    RomCallbackWord state0Enter;
    RomCallbackWord state0Update;
    u32 state0Reserved;
    s32 state0Animation;
    f32 state0Rate;
    s32 state0Threshold;
    u32 state0Flags;
    s32 state1Id;
    RomCallbackWord state1Enter;
    RomCallbackWord state1Update;
    u32 state1Reserved;
    s32 state1Animation;
    f32 state1Rate;
    s32 state1Threshold;
    u32 state1Flags;
    s32 state2Id;
    RomCallbackWord state2Enter;
    RomCallbackWord state2Update;
    u32 state2Reserved;
    s32 state2Animation;
    f32 state2Rate;
    s32 state2Threshold;
    u32 state2Flags;
    s32 state3Id;
    RomCallbackWord state3Enter;
    RomCallbackWord state3Update;
    u32 state3Reserved;
    s32 state3Animation;
    f32 state3Rate;
    s32 state3Threshold;
    u32 state3Flags;
    s32 state4Id;
    RomCallbackWord state4Enter;
    RomCallbackWord state4Update;
    u32 state4Reserved;
    void * state4AnimationList;
    f32 state4Rate;
    s32 state4Threshold;
    u32 state4Flags;
    s32 state5Id;
    RomCallbackWord state5Enter;
    RomCallbackWord state5Update;
    u32 state5Reserved;
    void * state5AnimationList;
    f32 state5Rate;
    s32 state5Threshold;
    u32 state5Flags;
    s32 state6Id;
    RomCallbackWord state6Enter;
    RomCallbackWord state6Update;
    u32 state6Reserved;
    s32 state6Animation;
    f32 state6Rate;
    s32 state6Threshold;
    u32 state6Flags;
    s32 state7Id;
    RomCallbackWord state7Enter;
    RomCallbackWord state7Update;
    u32 state7Reserved;
    s32 state7Animation;
    f32 state7Rate;
    s32 state7Threshold;
    u32 state7Flags;
    void * table8Next;
    u32 table8HeaderReserved[7];
    s32 state9Id;
    RomCallbackWord state9Enter;
    RomCallbackWord state9Update;
    u32 state9Reserved;
    s32 state9Animation;
    f32 state9Rate;
    s32 state9Threshold;
    u32 state9Flags;
    s32 state10Id;
    RomCallbackWord state10Enter;
    RomCallbackWord state10Update;
    u32 state10Reserved;
    s32 state10Animation;
    f32 state10Rate;
    s32 state10Threshold;
    u32 state10Flags;
    s32 state11Id;
    RomCallbackWord state11Enter;
    RomCallbackWord state11Update;
    u32 state11Reserved;
    s32 state11Animation;
    f32 state11Rate;
    s32 state11Threshold;
    u32 state11Flags;
    s32 state12Id;
    RomCallbackWord state12Enter;
    RomCallbackWord state12Update;
    u32 state12Reserved;
    s32 state12Animation;
    f32 state12Rate;
    s32 state12Threshold;
    u32 state12Flags;
    void * table13Next;
    u32 table13HeaderReserved[7];
    s32 state14Id;
    RomCallbackWord state14Enter;
    RomCallbackWord state14Update;
    u32 state14Reserved;
    s32 state14Animation;
    f32 state14Rate;
    s32 state14Threshold;
    u32 state14Flags;
    s32 state15Id;
    RomCallbackWord state15Enter;
    RomCallbackWord state15Update;
    u32 state15Reserved;
    s32 state15Animation;
    f32 state15Rate;
    s32 state15Threshold;
    u32 state15Flags;
    s32 state16Id;
    RomCallbackWord state16Enter;
    RomCallbackWord state16Update;
    u32 state16Reserved;
    s32 state16Animation;
    f32 state16Rate;
    s32 state16Threshold;
    u32 state16Flags;
    s32 state17Id;
    RomCallbackWord state17Enter;
    RomCallbackWord state17Update;
    u32 state17Reserved;
    s32 state17Animation;
    f32 state17Rate;
    s32 state17Threshold;
    u32 state17Flags;
    s32 state18Id;
    RomCallbackWord state18Enter;
    RomCallbackWord state18Update;
    u32 state18Reserved;
    s32 state18Animation;
    f32 state18Rate;
    s32 state18Threshold;
    u32 state18Flags;
} g_weaponSwitchStateWordsUs __attribute__((aligned(4)));
typedef char g_weaponSwitchStateWordsUsSizeCheck[(sizeof(g_weaponSwitchStateWordsUs) == 744) ? 1 : -1];
#endif
#endif
