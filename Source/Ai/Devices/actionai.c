#include "Common/game_session.h"
#include "Common/obj.h"
#include "Render/material_color_and_fog_views.h"
#include "Common/breakable_hits.h"
#include "Common/listheader.h"
#include "Common/gameplay_sound_table.h"
#include "Common/navigation_node_and_route_views.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Ai/player_team_score.h"
#include "Gobjinst/player_drawtintedplayer_data.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "Common/animationtriggerdefinition.h"
#include "types.h"
#include "Common/world.h"
#include "Engine/actor_state_bits.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Camera/camera.h"
#include "Rsp/random_direction_and_affine_math.h"


#if defined(VERSION_EU_X)
#define Action_UpdateBreakableProximity Action_UpdateBreakableProximityEuropeanExtended
#elif defined(VERSION_EU)
#define Action_UpdateBreakableProximity Action_UpdateBreakableProximityEuropean
#endif


/**
 * Handles proximity pickups for flag actors, then clears the actor flags and requests state changes when its action is pending.
 * @param self Breakable actor being updated.
 * @param hit Motion state with the owner team, mode and pending action.
 * @behavior A flag actor picks up nearby items, and its flags clear and its state changes when its action is pending.
 */
void Action_UpdateBreakableProximity(u8 *self, u8 *hit) {
    u8 *state = (u8 *)&((ActorDefinitionHeader *)((Player *)self)->definition)->flags;
    u16 kind = ((Player *)self)->objectId;
    u8 *player;
    u8 *table;
    u8 *table2;
    u8 *record;
    u8 *node;
    CVector3 playerOffset;
    u8 *list;
    f32 distance;
    u32 clearedFlags;
    switch (kind) {
    case 1614:
        player = Playerai_FindTransientPlayer((u8 *)&g_playerViewRenderContext);
        if (player != 0 && ((Player *)player)->health != 0
                && ((ActorMotionState *)hit)->ownerTeam != ((ActorMotionState *)hit)->mode) {
            table = (u8 *)&((Shared_MenuData *)&g_playerViewRenderContext)->game.counters;
            if (((CGameStatus *)table)->m_FragTagFlipTimer == 0 && ((ActorMotionState *)hit)->reservedWord12C == 0) {
                if (((Player *)player)->profile->bonus == 1) {
                    ((Player *)player)->profile->bonus = 0;
                    ((Player *)player)->profile->state90 = 1;
                    ((CGameStatus *)table)->m_FragTagMode = 1;
                    ((ActorMotionState *)hit)->reservedWord12C = 1;
                    SoundElement_PlayFlatSound(3597);
                }
            }
        }
        break;
    case 1619:
    case 1620:
    case 1621:
    case 1622:
        if (((ActorMotionState *)hit)->ownerTeam == ((ActorMotionState *)hit)->mode) {
            return;
        }
        player = Playerai_FindTransientPlayer((u8 *)&g_playerViewRenderContext);
        if (player == 0 || ((Player *)player)->profile->bonus == 0) {
            return;
        }
        playerOffset.x = ((Player *)player)->pos.x - ((Player *)self)->pos.x;
        playerOffset.y = ((Player *)player)->pos.y - ((Player *)self)->pos.y;
        playerOffset.z = ((Player *)player)->pos.z - ((Player *)self)->pos.z;
        distance = Gu_Sqrtf(playerOffset.x * playerOffset.x + playerOffset.y * playerOffset.y + playerOffset.z * playerOffset.z);
        if ((f32)(s32)distance < 122.88f) {
            ((Player *)player)->profile->bonus = 0;
            ((Player *)player)->profile->state90 = 1;
            ((u16 *)((Player *)player)->profile->roundTotals)[4] += 1;
            Playerai_UpdateTeamScore(player, player, 3);
            table2 = (u8 *)&((Shared_MenuData *)&g_playerViewRenderContext)->game.counters;
            ((CGameStatus *)table2)->m_CTFMode = 0;
            ((CGameStatus *)table2)->m_CTFPlayerWithFlag = 0;
            switch (((Player *)player)->profile->team) {
            case 0:
                SoundElement_PlayFlatSound(742);
                break;
            case 1:
                SoundElement_PlayFlatSound(740);
                break;
            case 2:
                SoundElement_PlayFlatSound(744);
                break;
            case 3:
                SoundElement_PlayFlatSound(748);
                break;
            case 4:
                SoundElement_PlayFlatSound(746);
                break;
            }
#if defined(VERSION_EU) || defined(VERSION_EU_X)
            /* The transient player list sits inside the menu data block; recover the block from it. */
            list = (u8 *)&g_transientPlayerList;
            node = *(u8 **)list;
            if (node != 0) {
                u8 *status = list + offsetof(Shared_MenuData, object) - offsetof(Shared_MenuData, transientPlayers);
                struct Shared_Game *game = (struct Shared_Game *)(list + offsetof(Shared_MenuData, game) - offsetof(Shared_MenuData, transientPlayers));
                for (; node != 0; node = (u8 *)((Player *)node)->next) {
                    if (((Player *)node)->camera != 0) {
                        Camera_PostScreenMessage(status, ((Player *)node)->camera, g_breakableNotificationText[game->language]);
                    }
                }
            }
#else
            for (node = g_transientPlayerList.actorList; node != 0; node = (u8 *)((Player *)node)->next) {
                if (((Player *)node)->camera != 0) {
                    Camera_PostScreenMessage((u8 *)&g_frontendScreenStatus, ((Player *)node)->camera, g_breakableNotificationText[0]);
                }
            }
#endif
        } else {
            return;
        }
        break;
    }
    if (((ActorMotionState *)hit)->actionPending != 0) {
        if (*(u32 *)state & 2) {
            clearedFlags = ((Player *)self)->weaponFlags & ~0x2000;
            ((Player *)self)->weaponFlags = clearedFlags & ~0x100;
        }
        if (((ActorMotionState *)hit)->remainingCount != 0) {
            Actor_RequestActorState(self, hit, 0);
        }
        if (((Player *)self)->objectId == 1612) {
            Actor_RequestActorState(self, hit, 2);
        }
    }
}

/**
 * Posts the trigger's message and plays its dialog sound when the player's weapon flags allow it.
 * @param object Navigation platform whose motion record holds the sound index.
 * @param guard Motion state, its mode must be zero.
 * @param player Player that must be kind 1 with weapon flags 0x300000.
 * @return 0 when the message was posted, otherwise 1.
 * @note The early exits use gotos to one label because that shape builds the ROM word in all versions.
 * @behavior A trigger shows its message to the player who walked into it and plays its dialog sound.
 */
s32 Action_ShowTriggerMessage(struct NavigationPlatform *object, ActorMotionState *guard, struct Player *player) {
    ActorMotionDefinition *record;
    Player *parent;
    void *emitter, *fallback;
    s16 index;
    s32 callback;
    record = &object->resource->motion;
    if (record->soundEnabled == 0) goto out1;
    if (guard->mode != 0) goto out1;
    if (((Player *)player)->kind != 1) goto out1;
    if ((((Player *)player)->weaponFlags & 0x300000) == 0) goto out1;
    index = record->soundIndex;
    parent = (Player *)((Player *)player)->actorParts[0].controller;
    if (index != 0) {
        emitter = parent->camera;
        fallback = &g_fallbackScreenMessageEmitter;
        if (emitter != 0) fallback = emitter;
        Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, fallback, gameplaySoundValue(index), object, gameplaySoundWeight());
        index = record->soundIndex;
        callback = gameplaySoundHook(index);
        if (callback != 0) SoundElement_PlayDialogGroup(callback);
    }
    return 0;
out1:
    return 1;
}

typedef struct Owner Owner;


struct RibbonWorld;
extern void Fx_RecycleOwnerParticles(struct RibbonWorld *, s32);



/* Supplies the nonnegative blend remaining after the incoming strength is
 * scaled, then applies the actor animation using the original lookup. */
#include "Ai/Devices/actionai_layouts.h"


/** Run the object's optional update hook, then copy one of two byte pairs into the record header. */

/**
 * Runs the motion state's step hook, then copies one of two byte pairs of the track segment into the record header by mode.
 * @param ownerRecord Owner record that receives the bytes.
 * @param eventRecord Motion state with the hooks and mode.
 * @behavior The record header takes the track bytes of the current segment, chosen by mode, after the motion step runs.
 */
void Actionai_CopyTrackBytes(char *ownerRecord, char *eventRecord) {
    Owner *owner = (void *)ownerRecord;
    ActorMotionState *event = (void *)eventRecord;
    char *base = &((struct NavigationTrack *)owner->track)->segment;
    ActorMotionHooks *hooks = event->hooks;

    if (hooks != 0 && hooks->onStep != 0) {
        hooks->onStep(ownerRecord, eventRecord);
    }
    if (((ActorMotionState *)eventRecord)->mode == 0) {
        ownerRecord[1] = base[14];
        ownerRecord[3] = base[15];
    } else {
        ownerRecord[1] = base[26];
        ownerRecord[3] = base[27];
    }
}

/**
 * Installs the motion dispatch table and update entry, clears the counters and sets flag 0x10000 from the definition.
 * @param actor Level actor whose flags are set.
 * @param motionState Motion state to initialize.
 * @behavior A breakable gets its motion handlers and starts with cleared counters.
 */
void Actionai_InitBreakableMotion(LevelActor *actor, ActorMotionState *motionState) {
    motionState->table = &g_actionMotionDispatchTable;
    motionState->update = &g_actionUpdateRomEntry;
    motionState->animation = 0;
    motionState->remainingCount = 0;
    motionState->reservedWord12C = 0;
    if (((BreakableDefinition *)actor->definition)->flags & 1) {
        actor->flags = actor->flags | 0x10000;
        return;
    }
    actor->flags = actor->flags & 0xFFFEFFFF;
}

/**
 * Requests state 1 and clears actor flags by its kind when its world state bit is set, otherwise requests state 0.
 * @param actor Actor to change.
 * @param state State controller passed to the state request.
 * @behavior A breakable that is on starts its active state and loses the flags of its kind, and one that is off goes idle.
 */
void Action_ActivateBreakableState(Player *actor, void *state) {
    s32 flags;

    if (Rumble_TestActorStateBit(&g_world, actor) == 1) {
        Actor_RequestActorState(actor, state, 1);
        switch (actor->objectId) {
        case 1612:
            flags = actor->weaponFlags & ~0x2000;
            actor->weaponFlags = flags & ~0x100;
            break;
        case 1611:
        case 1614:
            actor->weaponFlags &= 0xF7FFFFFF;
            break;
        }
    } else {
        g_actionStateTransitionPending = 1;
        Actor_RequestActorState(actor, state, 0);
        g_actionStateTransitionPending = 0;
    }
}

/**
 * Sets or clears flag 0x2000 from the definition's trigger value.
 * @param actor Level actor whose definition is read.
 * @return The trigger value.
 * @behavior The actor is solid or not according to the trigger value of its definition.
 */
s32 Actionai_UpdateTriggerFlag(LevelActor *actor) {
    void *resource = actor->definition;
    BreakableDefinition *definition = resource;
    s32 triggerValue;

    triggerValue = definition->triggerValue;
    if (triggerValue != 0) {
        actor->flags = actor->flags | 0x2000;
    } else {
        actor->flags = actor->flags & ~0x2000;
    }
    return triggerValue;
}

/**
 * Clears the actor's world state bit, dispatches its links and clears the reserved word of the motion state.
 * @param actor Actor to change.
 * @param actorMotionState Motion state whose reserved word is cleared.
 * @behavior A breakable switches off and tells its links.
 */
void Action_ClearBreakableState(void *actor, void *actorMotionState) {
    ActorMotionState *state = actorMotionState;
    Rumble_SetActorStateBit(&g_world, actor, 0);
    Link_DispatchActorLinks(actor, 0x200000, actor);
    state->reservedWord12C = 0;
}

/**
 * Sets flag 0x2000 when the definition has health, otherwise clears flags 0x2000 and 0x100.
 * @param actor Level actor whose definition is read.
 * @return The definition's health.
 * @behavior An actor with health is solid, and one without is not solid and not visible.
 */
s32 Actionai_UpdateHealthFlag(LevelActor *actor) {
    s32 health;

    health = ((BreakableDefinition *)actor->definition)->health;
    if (health != 0) {
        actor->flags = actor->flags | 0x2000;
    } else {
        s32 flags = actor->flags & ~0x2000;
        flags &= ~0x100;
        actor->flags = flags;
    }
    return health;
}

/**
 * Sets the actor's world state bit, dispatches its links, recycles its particles and updates its flags outside play mode.
 * @param actor Breakable actor to change.
 * @behavior A breakable switches on, tells its links and releases its particles, and outside play it also updates its flags.
 */
void Action_SetBreakableState(void *actor) {
    BreakableDefinition *breakableDefinition;
    s32 hitFlags;
    s32 masked;
    Shared_World *pFlag;

    breakableDefinition = (BreakableDefinition *)((LevelActor *)actor)->definition;
    pFlag = &g_world;
    Rumble_SetActorStateBit(pFlag, actor, 1);
    if (g_actionStateTransitionPending == 0) {
        Link_DispatchActorLinks(actor, 0x80000, actor);
    }
    Fx_RecycleOwnerParticles(&g_gameSession.hud.actors, actor);
    if (pFlag->mode != 4) {
        hitFlags = ((LevelActor *)actor)->flags | 0x08000000;
        ((LevelActor *)actor)->flags = hitFlags;
        if (breakableDefinition->flags & 2) {
            masked = hitFlags & ~0x2000;
            masked = masked & ~0x100;
            ((LevelActor *)actor)->flags = masked;
        }
        if (((BreakableDefinition *)((LevelActor *)actor)->definition)->health == 0) {
            ((LevelActor *)actor)->flags = ((LevelActor *)actor)->flags & ~0x100;
        }
    }
}

/**
 * Installs the action draw entry in the state.
 * @param ownerActor Owner actor, unused.
 * @param motionState State that receives the draw handler.
 * @behavior An action actor gets its draw routine.
 */
void Actionai_SetDrawHandler(void *ownerActor, void *motionState) {
    Dest *state = motionState;
    state->draw = &g_actionDrawRomEntry;
}

/**
 * Clears flags 0x2000 and 0x100 when the object's motion threshold exceeds the tunable.
 * @param object Level actor to change.
 * @behavior An object that moves fast enough stops colliding and is hidden.
 */
void Actionai_ClearMotionFlags(LevelActor *object) {
    if (object->motionThreshold > k_actionMotionThreshold) {
        int flags = object->flags;
        flags &= ~0x2000;
        flags &= ~0x100;
        object->flags = flags;
    }
}

/**
 * Requests actor state 1.
 * @param actor Actor to change.
 * @param eventSource State controller passed to the state request.
 * @behavior The actor is asked to switch on.
 */
void Action_RequestStateOn(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 1); }

/**
 * Sets the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched on.
 */
void Actionai_EnableTrigger(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Requests actor state 0.
 * @param actor Actor to change.
 * @param eventSource State controller passed to the state request.
 * @behavior The actor is asked to switch off.
 */
void Action_RequestStateOff(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 0); }

/**
 * Clears the world state bit of the trigger's actor.
 * @param trigger Trigger with the owner and actor.
 * @behavior The actor the trigger controls is switched off.
 */
void Actionai_DisableTrigger(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Draws the actor with a fill alpha that fades with the input strength.
 * @param actor Actor to draw.
 * @param input Fade input with the strength.
 * @param lookup Animation lookup passed to the draw.
 * @behavior The actor looks more or less see through depending on the strength of its input.
 */
void Actionai_DrawFadedActor(LevelActor *actor, struct ActionFadeInput *input, Lookup *lookup) {
    f32 remaining = k_actionFadeMaximum - input->strength * k_actionFadeStrengthScale;
    g_menuModelFillEnabled = 1;
    if (remaining < 0.0f) {
        remaining = 0.0f;
    }
    g_menuModelFillColor[3] = remaining;
    Gobjinst_DrawActorModelWithViewEffects(actor, input, lookup);
}


#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
const float k_actionUpdateBreakableProximityLiteral[1] = {
    4.0f,
};
#endif

#undef Action_UpdateBreakableProximity

const float k_actionClearMotionFlagsLiteral[1] = {
    3e+01f,
};

#if defined(VERSION_EU_X)
unsigned int k_actionResolvebreakablehitFragment[2] = {
    0x40490FDC, 0xBFC90FDC,
};
#endif

#if defined(VERSION_EU)
unsigned int k_actionResolvebreakablehitFragment[2] = {
    0x3C021000, 0x8E030010,
};
#endif

#if defined(VERSION_DE)
unsigned int k_ActionResolvebreakablehitData[2] = {
    0x0C0AC6AC, 0x02803021,
};
#endif

#if !(defined(VERSION_DE) || defined(VERSION_US))
#ifdef VERSION_EU
const float k_actionUpdateBreakableProximityLiteral[1] = {
    4.0f,
};
#endif
#ifdef VERSION_EU_X
const float k_actionUpdateBreakableProximityLiteral[1] = {
    4.0f,
};
#endif
#ifdef VERSION_US_REV1
#endif
#endif

#if defined(VERSION_US_REV1)
unsigned int g_actionFloatConstants[2] = {
    0x40490FDC, 0xBFC90FDC,
};
#endif

/* The fade ceiling actionai.cpp reads; the reference holds it at the fact address (v7). */
float k_actionFadeMaximum = 255.0f;
