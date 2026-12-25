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
#include "Ai/Devices/actionai.h"


#if defined(VERSION_EU_X)
#define Action_UpdateBreakableProximity Action_UpdateBreakableProximityEuropeanExtended
#elif defined(VERSION_EU)
#define Action_UpdateBreakableProximity Action_UpdateBreakableProximityEuropean
#endif


/**
 * Runs the pickup and capture rules of the flag and frag tag action objects, then applies the pending state change.
 * @behavior Switches on `self->objectId`. 1614: if the marker carrier (profile `bonus` 1) is alive, `hit->ai.ownerTeam`
 * differs from `hit->ai.mode`, `m_FragTagFlipTimer` is 0 and `hit->taken` is 0, clears the carrier's `bonus`,
 * sets `state90`, `m_FragTagMode` and `taken` to 1 and plays sound 3597. 1619 to 1622: returns at once when
 * `ownerTeam` equals `ai.mode`, there is no carrier or the carrier is 122.88 units away or more (distance truncated
 * to an integer). Otherwise clears `bonus`, sets `state90`, increments `roundTotals` entry 4, calls
 * Playerai_UpdateTeamScore with mode 3, clears `m_CTFMode` and `m_CTFPlayerWithFlag`, plays sound 742, 740, 744, 748
 * or 746 for team 0 to 4 and posts a message to every listed player that has a camera. Then, when
 * `hit->animationPlayed` is nonzero: clears actor flags 0x2000 and 0x100 if definition flag 2 is set, requests state 0
 * if `hit->remainingCount` is nonzero, and requests state 2 for type 1612. EU and EU X post the message in the
 * current language; other builds post entry 0.
 * @param self Actor being updated (a level actor).
 * @param hit The actor's state record.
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
                && ((ActorMotionState *)hit)->ai.ownerTeam != ((ActorMotionState *)hit)->ai.mode) {
            table = (u8 *)&((Shared_MenuData *)&g_playerViewRenderContext)->game.counters;
            if (((CGameStatus *)table)->m_FragTagFlipTimer == 0 && ((ActorMotionState *)hit)->taken == 0) {
                if (((Player *)player)->profile->bonus == 1) {
                    ((Player *)player)->profile->bonus = 0;
                    ((Player *)player)->profile->state90 = 1;
                    ((CGameStatus *)table)->m_FragTagMode = 1;
                    ((ActorMotionState *)hit)->taken = 1;
                    SoundElement_PlayFlatSound(3597);
                }
            }
        }
        break;
    case 1619:
    case 1620:
    case 1621:
    case 1622:
        if (((ActorMotionState *)hit)->ai.ownerTeam == ((ActorMotionState *)hit)->ai.mode) {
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
    if (((ActorMotionState *)hit)->ai.animationPlayed != 0) {
        if (*(u32 *)state & 2) {
            clearedFlags = ((Player *)self)->actorParts[0].flags & ~0x2000;
            ((Player *)self)->actorParts[0].flags = clearedFlags & ~0x100;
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
 * Posts a trigger's targeted screen message and plays its dialog group for a qualifying player.
 * @behavior Requires a nonzero definition `soundEnabled`, `guard->ai.mode` 0, `player->kind` 1 and player weapon flags
 * sharing a bit with 0x300000. With a nonzero `soundIndex`, posts that gameplay table entry's text through
 * Gsky_PostTargetedScreenMessage to the camera of the player linked at `actorParts[0].controller` (the fallback
 * emitter when it has none), targeting `object`, then plays the entry's hook as a dialog group when nonzero. EU and
 * EU X take the text for the current language and the size from their sound table; other builds use a constant size.
 * @param object Trigger object whose definition holds the enable flag and the message index.
 * @param guard State record of `object`.
 * @param player Actor that touched the trigger.
 * @return 0 when all the conditions hold (even when `soundIndex` is 0 and nothing is posted), otherwise 1.
 * @hazard `soundIndex` is not range checked against the gameplay table, and the linked player pointer is not NULL
 * checked.
 */
s32 Action_ShowTriggerMessage(struct NavigationPlatform *object, ActorMotionState *guard, struct Player *player) {
    CPlatformIntelligence *record;
    Player *parent;
    void *emitter, *fallback;
    s16 index;
    s32 callback;
    record = &object->resource->motion;
    if (record->soundEnabled == 0) goto out1;
    if (guard->ai.mode != 0) goto out1;
    if (((Player *)player)->kind != 1) goto out1;
    if ((((Player *)player)->actorParts[0].flags & 0x300000) == 0) goto out1;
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

typedef struct LevelActor Owner;


struct RibbonWorld;

/* Supplies the nonnegative blend remaining after the incoming strength is
 * scaled, then applies the actor animation using the original lookup. */
#include "Ai/Devices/actionai_layouts.h"


/**
 * Runs the current state's update callback, then loads the actor's team and render pass bytes from its definition.
 * @behavior Calls `hooks->update(ownerRecord, eventRecord)` when both are set. Then writes `ownerRecord[1]` and
 * `ownerRecord[3]` from bytes 14 and 15 of the definition's track segment when the state record's `mode` is 0, and
 * from bytes 26 and 27 otherwise.
 * @param ownerRecord Actor; its definition pointer supplies the bytes.
 * @param eventRecord The actor's state record.
 * @hazard The actor's definition pointer is not NULL checked.
 */
void Actionai_CopyTrackBytes(char *ownerRecord, char *eventRecord) {
    LevelActor *owner = (void *)ownerRecord;
    ActorMotionState *event = (void *)eventRecord;
    char *base = &((struct NavigationTrack *)owner->definition)->segment;
    InteractionModeInfo *hooks = event->ai.modeInfo;

    if (hooks != 0 && hooks->update != 0) {
        hooks->update(ownerRecord, eventRecord);
    }
    if (((ActorMotionState *)eventRecord)->ai.mode == 0) {
        ownerRecord[1] = base[14];
        ownerRecord[3] = base[15];
    } else {
        ownerRecord[1] = base[26];
        ownerRecord[3] = base[27];
    }
}

/**
 * Initializes the state record of an action object.
 * @behavior Installs `g_actionMotionDispatchTable` and `g_actionUpdateRomEntry`, zeroes `animation`,
 * `remainingCount` and `taken`, and sets actor flag 0x10000 when definition flag 1 is set, else clears it.
 * @param actor Actor being initialized.
 * @param motionState The actor's state record.
 */
void Actionai_InitBreakableMotion(LevelActor *actor, ActorMotionState *motionState) {
    motionState->ai.modeTable = &g_actionMotionDispatchTable;
    motionState->ai.advance = &g_actionUpdateRomEntry;
    motionState->animation = 0;
    motionState->remainingCount = 0;
    motionState->taken = 0;
    if (((BreakableDefinition *)actor->definition)->flags & 1) {
        actor->flags = actor->flags | 0x10000;
        return;
    }
    actor->flags = actor->flags & 0xFFFEFFFF;
}

/**
 * Restores an action object to the state saved in its world state bit.
 * @behavior When the bit is set, requests state 1 and then clears actor flags 0x2000 and 0x100 for type 1612, or flag
 * 0x08000000 for types 1611 and 1614. Otherwise requests state 0 with `g_actionStateTransitionPending` set to 1 for
 * the duration, which keeps Action_SetBreakableState from dispatching links, then resets it to 0.
 * @param actor Actor to restore.
 * @param state The actor's state record.
 */
void Action_ActivateBreakableState(Player *actor, void *state) {
    s32 flags;

    if (Rumble_TestActorStateBit(&g_world, actor) == 1) {
        Actor_RequestActorState(actor, state, 1);
        switch (actor->objectId) {
        case 1612:
            flags = actor->actorParts[0].flags & ~0x2000;
            actor->actorParts[0].flags = flags & ~0x100;
            break;
        case 1611:
        case 1614:
            actor->actorParts[0].flags &= 0xF7FFFFFF;
            break;
        }
    } else {
        g_actionStateTransitionPending = 1;
        Actor_RequestActorState(actor, state, 0);
        g_actionStateTransitionPending = 0;
    }
}

/**
 * Makes actor flag 0x2000 follow the definition's idle animation.
 * @behavior Sets flag 0x2000 when `idleAnimation` is nonzero and clears it when it is 0.
 * @param actor Actor whose definition is read and whose flags are written.
 * @return The sign-extended 16-bit `idleAnimation`.
 */
s32 Actionai_UpdateTriggerFlag(LevelActor *actor) {
    void *resource = actor->definition;
    BreakableDefinition *definition = resource;
    s32 idleAnimation;

    idleAnimation = definition->idleAnimation;
    if (idleAnimation != 0) {
        actor->flags = actor->flags | 0x2000;
    } else {
        actor->flags = actor->flags & ~0x2000;
    }
    return idleAnimation;
}

/**
 * Switches an action object off and fires its off links.
 * @behavior Clears the actor's world state bit, dispatches its links with event 0x200000 and the actor as context,
 * and zeroes `taken` of the state record.
 * @param actor Actor to switch off.
 * @param actorMotionState The actor's state record.
 */
void Action_ClearBreakableState(void *actor, void *actorMotionState) {
    ActorMotionState *state = actorMotionState;
    Rumble_SetActorStateBit(&g_world, actor, 0);
    Link_DispatchActorLinks(actor, 0x200000, actor);
    state->taken = 0;
}

/**
 * Makes actor flags 0x2000 and 0x100 follow the definition's go animation.
 * @behavior With a nonzero go animation, sets flag 0x2000. With zero, clears flags 0x2000 and 0x100.
 * @param actor Actor whose definition is read and whose flags are written.
 * @return The definition's sign-extended 16-bit `goAnimation`.
 */
s32 Actionai_UpdateHealthFlag(LevelActor *actor) {
    s32 goAnimation;

    goAnimation = ((BreakableDefinition *)actor->definition)->goAnimation;
    if (goAnimation != 0) {
        actor->flags = actor->flags | 0x2000;
    } else {
        s32 flags = actor->flags & ~0x2000;
        flags &= ~0x100;
        actor->flags = flags;
    }
    return goAnimation;
}

/**
 * Switches an action object on: saves the state bit, fires its on links and releases its particles.
 * @behavior Sets the actor's world state bit, dispatches links with event 0x80000 unless
 * `g_actionStateTransitionPending` is set, and recycles the particles the actor owns. When `g_world.mode` is not 4 it
 * also sets actor flag 0x08000000, clears flags 0x2000 and 0x100 if definition flag 2 is set, and clears flag 0x100
 * if the definition's go animation is 0.
 * @param actor Level actor to switch on.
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
        if (((BreakableDefinition *)((LevelActor *)actor)->definition)->goAnimation == 0) {
            ((LevelActor *)actor)->flags = ((LevelActor *)actor)->flags & ~0x100;
        }
    }
}

/**
 * Installs the draw handler of an action object.
 * @behavior Stores `g_actionDrawRomEntry` in the state record's `draw` slot.
 * @param ownerActor Unused.
 * @param motionState State record that receives the handler.
 */
void Actionai_SetDrawHandler(void *ownerActor, void *motionState) {
    Dest *state = motionState;
    state->draw = &g_actionDrawRomEntry;
}

/**
 * Removes an action object once its current state has lasted long enough.
 * @behavior When `motionThreshold` (actor offset 0x1B0, the state record's timer) exceeds
 * `k_actionMotionThreshold`, clears actor flags 0x2000 and 0x100.
 * @param object Actor to test and change.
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
 * Requests the on state of an action object.
 * @behavior Calls Actor_RequestActorState with state 1.
 * @param actor Actor to change.
 * @param eventSource The actor's state record.
 */
void Action_RequestStateOn(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 1); }

/**
 * Sets the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 1.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Actionai_EnableTrigger(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 1);
}

/**
 * Requests the off state of an action object.
 * @behavior Calls Actor_RequestActorState with state 0.
 * @param actor Actor to change.
 * @param eventSource The actor's state record.
 */
void Action_RequestStateOff(void *actor, void *eventSource) {
    Actor_RequestActorState(actor, eventSource, 0); }

/**
 * Clears the saved state bit of the actor a trigger targets.
 * @behavior Calls Scene_SetLevelActorStateBit with level `trigger->owner`, actor index `trigger->actor` and value 0.
 * @param trigger Trigger naming the target level and actor.
 * @hazard The level and actor indices are not range checked here.
 */
void Actionai_DisableTrigger(Trigger *trigger) {
    Scene_SetLevelActorStateBit(&g_world, trigger->owner, trigger->actor, 0);
}

/**
 * Draws an action object fading out as its current state ages.
 * @behavior Computes `k_actionFadeMaximum - input->motion.ai.modeTime * k_actionFadeStrengthScale`, clamped below at 0, stores
 * it as the model fill alpha, sets `g_menuModelFillEnabled` to 1 and draws the actor through
 * Gobjinst_DrawActorModelWithViewEffects.
 * @param actor Actor to draw.
 * @param input The actor's state record; `motion.ai.modeTime` (offset 0x40) drives the fade.
 * @param lookup Draw settings passed to the model draw.
 */
void Actionai_DrawFadedActor(LevelActor *actor, struct ActionFadeInput *input, Lookup *lookup) {
    f32 remaining = k_actionFadeMaximum - input->motion.ai.modeTime * k_actionFadeStrengthScale;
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
