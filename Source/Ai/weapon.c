#include "Common/ai_behaviour_types.h"
#include "Render/rangenode.h"
#include "Common/playerprofiles.h"
#include "Common/model_render.h"
#include "Common/player_sequence_state.h"
#include "Common/animationtriggerdefinition.h"
#include "Render/playerai_toggleforcemarker.h"
#include "Weapons/player_movement_interfaces.h"
#include "Weapons/weapon_charge_latch.h"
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

/**
 * Dispatches a weapon fire effect for the target's player.
 * @param aiTarget AI target whose player fires the effect.
 * @param behaviorFlags Behavior flags, unused.
 * @param effect Fire effect id.
 * @behavior A shot from the computer player shows its weapon effect at the target player.
 */
void Weapon_SpawnTargetPlayerFireEffect(void *aiTarget, s32 behaviorFlags, s32 effect) {
    AiTarget *target = aiTarget;
    Playerai_DispatchWeaponFireEffect(target->player, effect);
}

/**
 * Returns the value pointed to by the indexed entry of the weapon value table.
 * @param tableIndex Index into the table.
 * @return The value read through the entry.
 * @behavior The caller reads one value of the weapon value table by its index.
 */
int Weapon_GetIndexedTableValue(int tableIndex) {
    return *g_weaponIndexedValueTable[tableIndex];
}

/**
 * Reports whether a weapon type is in the primary switch group, types 3 to 6.
 * @param weaponType Weapon type to test.
 * @return 1 when in the group, otherwise 0.
 * @behavior A nonzero result means the weapon belongs to the first group that shares one switch behavior.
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
 * Reports whether a weapon type is in the secondary switch group, types 2, 7 to 9 and 13 to 15.
 * @param weaponType Weapon type to test.
 * @return 1 when in the group, otherwise 0.
 * @behavior A nonzero result means the weapon belongs to the second group that shares one switch behavior.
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
 * Reports whether a weapon type is in the special switch group, types 10 to 12.
 * @param weaponType Weapon type to test.
 * @return 1 when in the group, otherwise 0.
 * @behavior A nonzero result means the weapon belongs to the special group that shares one switch behavior.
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
 * Checks whether the player may fire the weapon in a profile controlled game, playing a refusal sound and posting a notice when it is locked.
 * @param pThis Player permission view with the shield, bot flag, character and weapon.
 * @return 1 when firing is allowed, otherwise 0.
 * @behavior A player whose profile locks the weapon cannot fire it, hears a refusal sound and sees a notice.
 */
s32 Weapon_CheckProfileFirePermission(WeaponPlayerPermissionView *pThis) {
    s32 result;
    Shared_Game *settings;
    if (pThis->shield > 0.0f) {
        return 0;
    }
    if (pThis->isBot != 0) {
        return 1;
    }
    settings = &g_playerViewRenderContext.game;
    if (settings->controllerMode != 1) {
        return 1;
    }
    result = Player_GetProfileAchievementFlag(&g_localPlayerProfiles[pThis->character], pThis->weapon);
    if (result == 0) {
        SoundElement_PlayFlatSound(3405);
        if (pThis->hud != 0) {
            s32 player = Player_GetPlayerIndex(&g_playerViewRenderContext, pThis);
            Gsky_PostTargetedScreenMessage(&g_playerViewRenderContext.object, pThis->hud,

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
 * Applies the weapon switch and requests actor state 0.
 * @param actor Weapon actor.
 * @param fireState Fire state passed to the requests.
 * @behavior The weapon swap takes effect and the player returns to the idle weapon state.
 */
void Weapon_ApplySwitchAndRequestIdle(void *actor, void *fireState) {
    Weaponai_ApplyWeaponSwitch(actor, fireState);
    Actor_RequestActorState(actor, fireState, 0);
}
#endif

#if !(defined(VERSION_EU) || defined(VERSION_EU_X))
/** Check whether a human player in mode 1 may select a weapon; when refused play the refusal sound and post a notice. */



/**
 * Checks whether a single human player may fire the weapon, playing a refusal sound and posting a notice when it is locked.
 * @param player Player permission view with the shield, bot flag, character and weapon.
 * @return 1 when firing is allowed, otherwise 0.
 * @behavior A single player who has not unlocked the weapon cannot fire it, hears a refusal sound and sees a notice.
 */
int Weapon_CheckSinglePlayerFirePermission(WeaponPlayerPermissionView *player) {
    SettingsE *rules;
    int result;

    if (player->shield > 0.0f) {
        return 0;
    }
    if (player->isBot != 0) {
        return 1;
    }
    rules = &g_gameSettings;
    if (rules->players != 1) {
        return 1;
    }
    result = Player_GetProfileAchievementFlag((char *)&g_localPlayerProfiles[player->character], player->weapon);
    if (result == 0) {
        SoundElement_PlayFlatSound(3405);
        if (player->hud != 0) {
            Gsky_PostTargetedScreenMessage((char *)rules - (((char *)&((Shared_MenuData *)0)->game - (char *)0) - ((char *)&((Shared_MenuData *)0)->object - (char *)0)), player->hud, g_weaponLockedNoticeText[0],
                          Player_GetPlayerIndex((char *)rules - ((char *)&((Shared_MenuData *)0)->game - (char *)0), player), g_weaponPermissionNoticeDuration);
        }
    }
    return result;
}
#endif

/* 80231F5C_7.CPP */
extern void Playerai_StartSecondaryAttachedSound(Player *actor, s32 soundId);

/**
 * Sets the fire state's charge from the weapon's charge rate and starts the looping sound for weapon 5.
 * @param actorView Weapon part whose controller is the owning player.
 * @param fireState Fire state whose charge is set.
 * @behavior A charging weapon starts at its own charge rate and plays its charge loop.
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
 * Draws the weapon's model for the player's camera unless a menu is open or the weapon is out of ammo.
 * @param actorStorage Weapon actor with the matrices and lighting.
 * @param weaponState Weapon fire state with the fire enabled flag.
 * @param lookup Lookup holding the model resource.
 * @behavior The weapon appears in the player's view, but not while a menu is open or when the weapon is out of ammo.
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
 * Installs the fire state callbacks and default values and requests the idle state.
 * @param actor Weapon actor whose team is cleared.
 * @param fireState Fire state to initialize.
 * @behavior A weapon's fire state gets its handlers and default values, and the player begins in the idle weapon state.
 */
void Weapon_InitializeFireStateCallbacks(void *actor, void *fireState) {
    f32 initialCharge = g_weaponFireInitialValue;

    ((Dest *)fireState)->table = &g_weaponFireStateCallbackTable;
    ((Dest *)fireState)->enter = &Weapon_FireStateEnterCallbackEntry;
    ((Dest *)fireState)->draw = &Weapon_FireStateDrawCallbackEntry;
    ((Dest *)fireState)->definitionHealth = 0;
    ((Dest *)fireState)->charge = 0;
    ((Dest *)fireState)->reserved130 = 0;
    ((Dest *)fireState)->fireCounter = 0;
    ((Dest *)fireState)->fireMode = 1;
    ((Dest *)fireState)->initialCharge = initialCharge;
    ((LevelActor *)actor)->team = 0;
    ((Dest *)fireState)->reserved148 = 0;
    ((Dest *)fireState)->fireEnabled = 1;
    ((Dest *)fireState)->reserved14C = 0;
    ((Dest *)fireState)->reserved150 = 0;

#if defined(VERSION_EU) || defined(VERSION_EU_X)
Weapon_ApplySwitchAndRequestIdle
#else
Weaponai_InitializeSwitchAndRequestIdle
#endif
(actor, fireState);
}


/**
 * Steps through the weapons from the current one a random number of armed steps and returns the weapon reached.
 * @param player Player whose weapons are walked.
 * @return The chosen weapon index.
 * @behavior The caller gets a randomly chosen weapon that the player holds ammo for.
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
 * Applies the weapon switch and sets both single round flags.
 * @param part Weapon part passed to the switch.
 * @param body Switch action view whose single round flags are set.
 * @behavior The weapon swap takes effect and both single round flags are raised, so the next shot fires once.
 */
void Weapon_ApplySwitchAndSetSingleRound(void *part, WeaponSwitchActionView *body) {
    Weaponai_ApplyWeaponSwitch(part, body);
    body->singleRoundFlag = 1;
    body->singleRoundFlagSecondary = 1;
}
#endif


/**
 * Resets the owner's controller state and the spin, then requests state 2 when the trigger is held and no firing state starts.
 * @param actor Weapon actor whose controller is reset.
 * @param fireState Fire state whose spin is cleared.
 * @behavior The weapon stops spinning and its controller resets, and a held trigger moves the player on to the next weapon state.
 */
void Weapon_ResetControllerAndSpin(LevelActor *actor, WeaponFireState *fireState) {
    void *controller;

    controller = actor->controller;
    ((Player *)controller)->controllerMode = 1;
    ((Player *)controller)->controllerOwner = 0;
    ((Player *)controller)->controllerTimer = 0;
    fireState->spinStep = 0;
    fireState->spin = 0;
    if ((fireState->triggerMode != 0) && (Weaponai_TryRequestFiringState(actor, fireState) == 0)) {
        Actor_RequestActorState(actor, fireState, 2);
    }
}

/**
 * Reports whether the trigger counts as released or firing is blocked by a stun, a missing ammo supply or an input flag.
 * @param actor Weapon actor.
 * @param unusedFireState Fire state, unused.
 * @param actorView Weapon owner player.
 * @return 1 when released or blocked, otherwise 0.
 * @behavior A nonzero result means the weapon should stop firing, because the trigger came up or stun, empty ammo or an input flag blocks it.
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
 * Releases the sound handles of the weapon actor's controller.
 * @param weaponActor Weapon actor whose controller is released.
 * @behavior The weapon's sounds are cut and its sound handles are free.
 */
void Weapon_ReleaseLinkedActorHandles(void *weaponActor) {
    Player_ReleaseObjectHandles((s32) ((LevelActor *) weaponActor)->controller);
}

/**
 * Sets the fire state's charge from the weapon's charge rate and starts the looping sound for weapon 8.
 * @param actorView Weapon part whose controller is the owning player.
 * @param fireState Fire state whose charge is set.
 * @behavior A charging weapon starts at its own charge rate and plays its charge loop.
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
 * On trigger release, tries the firing state or requests state 2 with weapon specific sounds, and resets the controller mode.
 * @param actor Weapon actor with its owning entity.
 * @param attack Fire state with the trigger mode.
 * @behavior Letting go of the trigger either fires the held shot or returns the weapon to rest, with each weapon's own sounds.
 */
void Weapon_UpdateTriggerReleaseState(void *actor, void *attack) {
    Player *state;

    state = ((Shared_Actor *)actor)->entity;
    if (((WeaponFireState *)attack)->triggerMode != 0) {
        if (Weaponai_TryRequestFiringState(actor, attack) != 0) {
            ((WeaponFireState *)attack)->triggerMode = 0;
            ((WeaponFireState *)attack)->queuedAction = -1;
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
 * Releases the owner's handles and returns it to state 2 when it is in state 39.
 * @param weaponActor Weapon actor whose controller is released.
 * @behavior The weapon's sounds stop, and a player in the special firing state returns to rest.
 */
void Weapon_ReleaseHandlesAndExitState39(void *weaponActor) {
    s32 weaponOwner;
    weaponOwner = (s32) ((LevelActor *) weaponActor)->controller;
    Player_ReleaseObjectHandles(weaponOwner);
    if ((((struct PlayerWeaponStateView *) weaponOwner)->action) == 39) {
        Player_SetPlayerState((void *) weaponOwner, (void *) weaponOwner, 2);
    }
}

/**
 * Starts the startup sound 2530 when the owner has none playing.
 * @param weaponActor Weapon actor whose controller is the owner.
 * @behavior The weapon plays its startup sound unless one is already playing.
 */
void Weapon_PlayStartupCue9E2(void *weaponActor) {
    void *weaponOwner;
    weaponOwner = (((struct LevelActor *) ((s8 *) weaponActor))->controller);
    if ((((struct PlayerStartupSoundView *) ((s8 *) weaponOwner))->startupSoundNode) == 0) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2530);
    }
}

/**
 * Advances the spin charge, sets the spin feedback rate on the controller and, when the trigger is latched, tries the firing state.
 * @param actor Weapon actor state view.
 * @param attack Fire state with the spin and trigger values.
 * @behavior A spinning weapon winds up while the trigger is held, the controller rumbles with the spin, and a latched trigger starts firing.
 */
void Weapon_AdvanceSpinAndTriggerMode(struct WeaponActorStateView *actor, void *attack) {
    f32 spinStep;
    f32 feedbackSpinStep;
    void *value;
    void *controller;

    value = actor->value;
    ((struct WeaponChargeAccumulatorView *)(attack))->value += (((struct WeaponOriginScalarView *)(attack))->value * g_frameElapsedTime) * 2.0f;
    spinStep = ((struct WeaponOriginScalarView *)(attack))->value;
    controller = ((struct PlayerHeldWeaponView *)(value))->value;
    if (!(spinStep < 0.0f
              ? g_weaponSpinNegativeFeedbackLimit < (-spinStep * *(&g_spinWeaponChargeRateScale + 1))
              : g_weaponSpinFeedbackConstants[0] < (spinStep * g_weaponSpinPositiveFeedbackScale))) {
        feedbackSpinStep = ((struct WeaponOriginScalarView *)(attack))->value;
        if (feedbackSpinStep < 0.0f) {
            ((struct WeaponSpinRateView *)(controller))->value = (f32) (-feedbackSpinStep * g_weaponSpinFeedbackConstants[1]);
        } else {
            ((struct WeaponSpinRateView *)(controller))->value = (f32) (feedbackSpinStep * g_weaponSpinPositiveOutputScale);
        }
    } else {
        ((struct WeaponSpinRateView *)(controller))->value = (f32) g_weaponSpinClampedFeedback;
    }

    if (((struct WeaponFireLatchView *)(attack))->value != 0) {
        ((struct WeaponAttackPhaseView *)(attack))->value = 2;
        if (Weaponai_TryRequestFiringState(actor, attack) != 0) {
            ((struct WeaponAttackPhaseView *)(attack))->value = 1;
            Playerai_StopSecondaryAttachedSound(value);
        }
    }
}

/**
 * Applies a yaw by the negated scaled event speed when the event side matches the weapon class mode.
 * @param obj Matrix to turn.
 * @param event Event with the source speed and side.
 * @behavior A weapon event turns the player sideways, scaled by the event speed, when the event side suits the weapon.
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
 * Updates a weapon with the normal fire action: switches weapon when out of
 * ammo, otherwise flags a fire request and requests the firing state or the
 * pose's default action.
 *
 * @param actor Weapon actor whose first part's controller is the owning player.
 * @param attack Fire action state of the weapon.
 * @behavior A normal weapon fires while the trigger is held and switches to another weapon when its ammo runs out.
 */
void Weapon_UpdateNormalFireAction(void *actor, WeaponNormalFireActionView *attack) {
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
        attack->fireRequestFlag = 1;
        if (Weaponai_TryRequestFiringState(actor, attack) == 0 && !(((Player *)actor)->weaponFlags & WEAPON_FLAG_HOLD_ACTION)) {
            Actor_RequestActorState(actor, attack, action);
        }
    }
}

/**
 * Dispatches the startup fire effect and sounds and sets the fire state's charge from the weapon's charge rate.
 * @param actorView Weapon part whose controller is the owning player.
 * @param fireState Fire state whose charge and cue timer are set.
 * @behavior A charging weapon shows its startup effect and sounds and starts at its own charge rate.
 */
void Weapon_InitializeChargeAndStartupCues(Player *actorView, WeaponFireState *fireState) {
    Player *cueOwner;
    Player *weaponOwner;
    s16 index;

    cueOwner = actorView->actorParts[0].controller;
    fireState->cueTimer = 0;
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
 * Applies a yaw by the event speed, the scale depending on the event side and the weapon class mode.
 * @param object Matrix to turn.
 * @param event Event with the source speed and side.
 * @behavior A weapon event turns the player sideways, with a strength that depends on the event side and the weapon mode.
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
 * Enters the charge state with its effect and sounds, or returns the owner to state 2 when the mode is 2.
 * @param actor Weapon part whose controller is the owning player.
 * @param fireState Fire state whose cue timer and charge are set.
 * @behavior The weapon begins charging with its effect and sounds, or drops back to rest in the mode that cannot charge.
 */
void Weapon_EnterChargeStateWithCues(Player *actor, WeaponFireState *fireState) {
    void *player;
    void *weaponOwner;
    s16 index;

    player = actor->actorParts[0].controller;
    if (fireState->mode == 2) {
        Player_SetPlayerState(player, player, 2);
    } else {
        fireState->cueTimer = g_weaponChargeEntryCueAndRate[0];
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
 * Empty charge state hook.
 * @behavior Does nothing, so the charge state has no extra step.
 */
void Weapon_EmptyChargeStateHook(void) {
}

/**
 * Sets the particle lifetime and requests actor state 8.
 * @param actor Weapon actor.
 * @param particle Particle whose lifetime is set.
 * @behavior The particle lives for the given delay and the player enters the alternate fire state.
 */
void Weapon_SetDelayAndRequestAlternateFireState(void *actor, struct Shared_Particle *particle) {
    particle->lifetime = g_weaponDelayStateLifetime;
    Actor_RequestActorState(actor, particle, 8);
}

/** Perform the no-op callback. */
/**
 * Empty hook of the alternate fire state.
 * @behavior Does nothing, so the alternate fire state has no extra step.
 */
void Weapon_EmptyAlternateFireHook(void) {
}

/**
 * Runs held alternate fire: switches weapon when out of ammo, begins and ends the held fire by the animation time and input, and tries the firing state.
 * @param weaponActor Weapon actor whose controller is the owner.
 * @param attack Fire state whose mode is set.
 * @behavior Held alternate fire runs for as long as the input and the animation allow, and the weapon switches when it runs dry.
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
 * Releases the owner's particle emitters when the special fire ends, then picks the next weapon when out of ammo or requests the fire action state.
 * @param weaponActor Weapon actor with the owner.
 * @param attack Fire state.
 * @behavior When the special fire ends its particles stop, and the player moves to the next weapon when out of ammo or fires again.
 */
void Weapon_UpdateSpecialFireAndAmmo(void *weaponActor, void *attack) {
    void *actor;
    s16 idx;
    s32 value;

    actor = ((ActorAnimationResourceView *)weaponActor)->owner;
    idx = ((WeaponSpecialFirePlayerView *)(actor))->weaponActionIndex;
    value = g_weaponActionRecords[idx].action;

    if (((WeaponSpecialFirePlayerView *)(actor))->delay <= 0.0f) {
        if ((((struct Ctrl *) ((WeaponSpecialFirePlayerView *) actor)->controller)->flag == 0 ||
             g_gameSettings.counters.m_bFragTagOn == 0) &&
            (((WeaponSpecialFirePlayerView *)(actor))->actionFlags & 0x4000)) {
            Player_ReleasePlayerParticleEmitters(actor);
        }
    }

    if (Player_HasAmmoForMode(actor, ((WeaponSpecialFirePlayerView *)(actor))->ammoMode) == 0) {
        if (Particle_CountOwnerListOneEffects(&g_actorParticleEffectSystem[0], actor) == 0) {
            ((WeaponSpecialFirePlayerView *)(actor))->nextUsableWeapon = Weaponai_FindNextUsableWeapon(actor);
        }
    } else if (Weaponai_TryRequestFiringState(weaponActor, attack) == 0 &&
               !(((ActorAnimationResourceView *)weaponActor)->flags & 0x400)) {
        Actor_RequestActorState(weaponActor, attack, value);
    }
}

/**
 * Requests actor state 2 when the event source is enabled.
 * @param actor Weapon actor.
 * @param eventSource Event source whose enabled flag is read.
 * @behavior An enabled event source returns the player to the rest state.
 */
void Weapon_RequestReleaseOnEnabledEvent(void *actor, struct WeaponEventSource *eventSource) {
    if (eventSource->eventEnabled != 0) {
        Actor_RequestActorState(actor, eventSource, 2);
    }
}

/**
 * Starts the startup sound 2060 when the owner has none playing.
 * @param weaponActor Weapon actor whose controller is the owner.
 * @behavior The weapon plays its startup sound unless one is already playing.
 */
void Weapon_PlayStartupCue80C(void *weaponActor) {
    void *weaponOwner;
    weaponOwner = (((struct LevelActor *) ((s8 *) weaponActor))->controller);
    if ((((struct PlayerStartupSoundView *) ((s8 *) weaponOwner))->startupSoundNode) == 0) {
        Playerai_StartSecondaryAttachedSound(weaponOwner, 2060);
    }
}

/**
 * Sets mode 2 while the trigger is held and stops the secondary sound when the firing state is entered.
 * @param actor Weapon actor whose controller is the owner.
 * @param fireState Fire state with the trigger mode.
 * @behavior While the trigger is held the weapon stays in its firing mode, and the secondary sound stops when firing starts.
 */
void Weapon_UpdateAlternateTriggerCompletion(LevelActor *actor, WeaponFireState *fireState) {
    void *controller;

    controller = actor->controller;
    if (fireState->triggerMode != 0) {
        fireState->mode = 2;
        if (Weaponai_TryRequestFiringState(actor, fireState) != 0) {
            fireState->mode = 1;
            Playerai_StopSecondaryAttachedSound(controller);
        }
    }
}

/**
 * Eases the spin toward its target by mode and sets the controller's spin feedback rate.
 * @param actor Weapon actor state view.
 * @param fireState Fire state with the mode, spin and spin step.
 * @behavior A spinning weapon speeds up or slows down smoothly, and the controller rumbles in step with the spin.
 */
void Weapon_EaseSpinAndUpdateFeedback(struct WeaponActorStateView *actor, void *fireState) {
    f32 spinStep;
    f32 feedbackSpinStep;
    void *value;
    void *controller;

    value = actor->value;
    if (((struct WeaponModeByteView *)(fireState))->value == 5) {
        Graphu64_EaseValueToward(&((WeaponFireState *)fireState)->spin, (f32) g_weaponEasedSpinSpinTarget * g_weaponEasedSpinSpinTargetScale, 0.4f);
    } else {
        Graphu64_EaseValueToward(&((WeaponFireState *)fireState)->spin, 0.0f, 0.4f);
    }
    spinStep = ((struct WeaponOriginScalarView *)(fireState))->value;
    controller = ((struct PlayerHeldWeaponView *)(value))->value;
    if (!(spinStep < 0.0f
              ? g_weaponEasedSpinNegativeFeedbackLimit < (-spinStep * g_weaponEasedSpinNegativeFeedbackScale)
              : g_weaponEasedSpinFeedbackConstants[0] < (spinStep * g_weaponEasedSpinPositiveFeedbackScale))) {
        feedbackSpinStep = ((struct WeaponOriginScalarView *)(fireState))->value;
        if (feedbackSpinStep < 0.0f) {
            ((struct WeaponSpinRateView *)(controller))->value = (f32) (-feedbackSpinStep * g_weaponEasedSpinFeedbackConstants[1]);
            return;
        }
        ((struct WeaponSpinRateView *)(controller))->value = (f32) (feedbackSpinStep * g_weaponEasedSpinPositiveOutputScale);
        return;
    }
    ((struct WeaponSpinRateView *)(controller))->value = (f32) g_weaponEasedSpinClampedFeedback;
}

/**
 * Approaches the release spin target and requests state 2 once it is reached.
 * @param actor Weapon actor.
 * @param fireState Fire state whose spin step is advanced.
 * @behavior The spin winds down to its release target, and the player returns to rest when it gets there.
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
 * Translates the matrix by the actor's pitch for effect event 6.
 * @param matrix Matrix to translate.
 * @param eventStorage Effect event with the index and actor.
 * @behavior Effect event six lands shifted by the actor's pitch, so the effect follows where the weapon points.
 */
void Weapon_TranslateEventSixByPitch(void *matrix, void *eventStorage) {
    ActorEffectEventView *event = eventStorage;
    if (event->eventIndex == 6) {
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
