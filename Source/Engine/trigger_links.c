#include "Common/runtime_declarations.h"
#include "Common/rec.h"
#include "Engine/link.h"
#include "Common/trigger_and_float_value_operations.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Common/navigation_node_and_route_views.h"
#include "Common/gameplay_sound_table.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Animpool/animpool_spawndescribedsceneeffect.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Menu/Items/Scene/scene_registeractorinscenelists.h"
#include "Track/track_drawtrackoverlay.h"
#include "Render/timed_session_transitions.h"
#include "Engine/trigger_links.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"

/* LINK_DISPATCHMATCHINGTRIGGERS.CPP */

typedef void (*NavPrimaryFn)(NavigationPlatform *, void *, Trigger *);
typedef void (*NavSecondaryFn)(Trigger *);
typedef struct NavCallbackPair { NavPrimaryFn primary; NavSecondaryFn secondary; } NavCallbackPair;



/**
 * Runs the handler that a trigger's table and entry select.
 *
 * @behavior Does nothing without a dispatch table. In world mode 4 it posts the message of a nonzero sound id on a player screen, plays its dialog group and requests the track of an action of 2 or more. It then calls the primary callback when the trigger owner is the active link sequence, else the secondary one.
 * @param trigger Trigger to run; its table and entry MUST index g_actorTriggerDispatchTables.
 */
void Link_DispatchTrigger(Trigger *trigger) {
    NavCallbackPair *table;
    void *fallback;
    u8 index;
    s32 callback;
    table = g_actorTriggerDispatchTables[trigger->table];
    if (table != 0) {
        if (g_frontendScreenStatus.settings.local == 0) {
            fallback = g_frontendScreenStatus.cameras;
            if (fallback == 0) fallback = &g_frontendScreenStatus.fallbackCamera;
        } else {
            fallback = &g_frontendScreenStatus.fallbackCamera;
        }
        if (g_world.mode == 4) {
            index = trigger->sound;
            if (index != 0) {
                Gsky_PostTargetedScreenMessage(&g_frontendScreenStatus, fallback,
#if defined(VERSION_EU) || defined(VERSION_EU_X)
                                             g_gameplayEventMessageTable[trigger->sound].sound[g_languageIndex],
#else
                                             gameplaySoundValue(index),
#endif
                                             g_gameLoopFrameCount, triggerSoundWeight());
                callback = gameplaySoundHook(trigger->sound);
                if (callback != 0) SoundElement_PlayDialogGroup(callback);
            }
            if (trigger->action >= 2) Track_RequestTrackByKey(trigger->action);
        }
        table += trigger->entry;
        if (trigger->owner == g_activeLinkSequenceId) {
            NavPrimaryFn fn;
            NavigationPlatform *actor;
            fn = table->primary;
            actor = &g_navigationPlatformActors[trigger->actor];
            if (fn != 0) fn(actor, &actor->motion, trigger);
        } else {
            NavSecondaryFn fn;
            fn = table->secondary;
            if (fn != 0) fn(trigger);
        }
    }
}


/**
 * Dispatches an event to the triggers placed on an actor.
 *
 * @behavior Does nothing for an actor flagged 0x80000. Otherwise it looks up the actor's trigger range in g_world and matches it with enter mask event and 0x3FC1FF, and with bit 0x400000 as a grouped bit the event must also carry.
 * @param actor Actor that owns the triggers.
 * @param event Event mask.
 * @param context Player that caused the event.
 */
void Link_DispatchActorLinks(struct Shared_Actor *actor, s32 event, void *context) {
    s32 triggers;
    s32 triggerCount;

    if (!(actor->weaponFlags & 0x80000)) {
        Scene_FindActorTriggerRange(&g_world, actor, &triggers, &triggerCount);
        if (triggerCount != 0) {
            Link_DispatchMatchingTriggers(triggers, triggerCount, 0, event & 0x3FC1FF, event & 0x400000, 0x400000, context);
        }
    }
}

/**
 * Dispatches an event to the triggers of an alternate trigger group.
 *
 * @behavior Does nothing for a null address. Otherwise it looks up the group's range in g_world and matches it with enter mask event and 0x7FF, with bits 0x3800 as grouped bits the event must share.
 * @param actorAddress Address of the u16 trigger group id.
 * @param event Event mask.
 * @param actor Player that caused the event.
 * @hazard The id address and the trigger range travel as 32-bit guest pointers in s32 values; a native 64-bit host MUST pass them through guest handles.
 * @note The 32-bit width of actorAddress and the range is kept to match the ROM.
 */
void Link_DispatchObjectLinks(s32 actorAddress, s32 event, void *actor) {
    s32 triggers;
    s32 triggerCount;

    if (actorAddress != 0) {
        Scene_FindAlternateTriggerRange(&g_world, actorAddress, &triggers, &triggerCount);
        if (triggerCount != 0) {
            Link_DispatchMatchingTriggers(triggers, triggerCount, 0, event & 0x7FF, event & 0x3800, 14336, actor);
        }
    }
}

/**
 * Fires a trigger, now or through the trigger timer.
 *
 * @behavior Sets trigger state bit 0x10 and the trigger's world state bit. In world mode 4 a trigger with state bit 0x2 is queued on the trigger timer; any other is dispatched at once.
 * @param trigger Trigger to fire.
 */
void Link_ActivateTrigger(Trigger *trigger) {

    trigger->flags.bytes.state |= 0x10;
    Scene_SetTriggerStateBit(&g_world, trigger, 1);
    if ((g_world.mode == 4) && (trigger->flags.bytes.state & 2)) {
        Scene_QueueTriggerTimer(&g_world, trigger);
        return;
    }
    Link_DispatchTrigger(trigger);
}

/**
 * Marks a trigger entered and runs its enter or exit handler.
 *
 * @behavior Sets flag 0x20 on the trigger. When its table byte (active) is 1, dispatches a stack copy with entry (mode) 2 and sound byte (state) 0.
 * @param trigger Trigger record, viewed as a WorldTrigger.
 */
void Link_DispatchTriggerExit(WorldTrigger *trigger) {
    WorldTrigger copy;

    trigger->flags |= 0x20;
    if (trigger->active == 1) {
        copy = *trigger;
        copy.mode = 2;
        copy.state = 0;
        Link_DispatchTrigger(&copy);
    }
}

/**
 * Clears two flag bits of an actor.
 *
 * @behavior Clears flag bits 0x2000 and 0x100 of the actor flag word.
 * @param object Actor to change.
 */
void Link_ClearActorFlagMask(struct LevelActor *object) {
    object->flags &= ~0x2000;
    object->flags &= ~0x100;
}

/**
 * Advances an actor's root motion and raises two flag bits.
 *
 * @behavior Advances the actor's animation root motion, then sets flag bits 0x2000 and 0x100.
 * @param actor Actor to change.
 */
void Link_SetActorFlagMask(LevelActor *actor) {
    Gobjinst_AdvanceActorRootMotion(actor);
    actor->flags = (s32) (actor->flags | 0x2100);
}

/**
 * Trigger callback that requests a track for the triggering platform.
 *
 * @behavior In world mode 4 it resets the transition viewport and requests the track resources with the platform as owner. Other modes do nothing.
 * @param owner Address of the owning platform.
 * @param triggerEvent Platform motion state, not used.
 * @param trackId Address of the trigger record, read as the track request ids.
 */
void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId) {
    if (g_world.mode == 4) {
        Scene_ResetTransitionViewport();
        Track_RequestTrackByIds(owner, trackId);
    }
}

/**
 * Trigger callback that requests a track with no owner.
 *
 * @behavior In world mode 4 it resets the transition viewport and requests the track resources with a null owner. Other modes do nothing.
 * @param trackId Address of the trigger record, read as the track request ids.
 */
void Link_RequestGlobalTrack(s32 trackId) {
    if (g_world.mode == 4) {
        Scene_ResetTransitionViewport();
        Track_RequestTrackByIds(0, trackId);
    }
}

/**
 * Records an actor's position and yaw into a motion state.
 *
 * @behavior Sets actor flag 0x40000000 and stores position0 and the yaw, converted to float, into the transform's position and height.
 * @param actor Actor to read.
 * @param transform Motion state that receives the values.
 */
void Link_CaptureActorTransform(LevelActor *actor, ActorMotionState *transform) {
    ((actor)->flags) = (s32) (((actor)->flags) | 0x40000000);
    ((transform)->ai.positionLastFrame.x) = (f32) ((actor)->position0.x);
    ((transform)->ai.positionLastFrame.y) = (f32) ((actor)->position0.y);
    ((transform)->ai.positionLastFrame.z) = (f32) ((actor)->position0.z);
    ((transform)->ai.height) = (f32) ((actor)->yaw); /* the capture keeps the yaw in the word after the carried vector */
}

/**
 * Trigger callback that plays the audio a trigger names.
 *
 * @behavior A track argument of 256 or more plays that dialog group; a smaller one is passed to SoundElement_SetMusicPlaybackEnabled.
 * @param actorAddress Platform address, not used.
 * @param event Platform motion state, not used.
 * @param trigger Trigger record.
 */
void Link_DispatchTriggerAudio(s32 actorAddress, s32 event, Trigger *trigger) {
    if (trigger->trackArgument >= 256) {
        SoundElement_PlayDialogGroup(trigger->trackArgument);
        return;
    }
    SoundElement_SetMusicPlaybackEnabled(trigger->trackArgument);
}

/**
 * Trigger callback that switches an actor off.
 *
 * @behavior Stops the actor's looping sound, sets bit 0x20 in the state word, clears actor weapon flags 0x10000, 0x2000 and 0x100 and releases the scene effect when flag 0x80000 is set.
 * @param actor Actor to shut down.
 * @param stateFlags Actor state word, also the looping sound state.
 */
void Link_DeactivateActorState(struct Shared_Actor *actor, s32 *stateFlags) {
    s32 flags;

    Barrel_StopActorLoopingSound(actor, stateFlags);
    *stateFlags |= 0x20;
    flags = actor->weaponFlags & 0xFFFEFFFF;
    flags = flags & ~0x2000;
    flags = flags & ~0x100;
    actor->weaponFlags = flags;
    if (flags & 0x80000) {
        Animpool_ReleaseSceneEffect(actor);
    }
}

/**
 * Trigger callback that plays the trigger's flat sound.
 *
 * @behavior Plays the trigger's sound id as a non-positional sound.
 * @param platform Navigation platform, not used.
 * @param triggerEvent Platform motion state, not used.
 * @param trigger Trigger record.
 */
void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, LinkTriggerRecord *trigger) {
    SoundElement_PlayFlatSound(trigger->soundId);
}

/**
 * Secondary trigger callback that toggles music from the trigger.
 *
 * @behavior Passes the trigger's track argument to SoundElement_SetMusicPlaybackEnabled; 0 fades the music out.
 * @param trigger Trigger record.
 */
void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger) {
    SoundElement_SetMusicPlaybackEnabled((s32) (((struct Trigger *) ((s8 *) trigger))->trackArgument));
}

/**
 * Secondary trigger callback that plays the trigger's flat sound.
 *
 * @behavior Plays the trigger's sound id as a non-positional sound.
 * @param trigger Trigger record.
 */
void Link_PlayTriggerSound(LinkTriggerRecord *trigger) {
    SoundElement_PlayFlatSound(trigger->soundId);
}

/**
 * Trigger callback that starts a sound track with periodic playback.
 *
 * @behavior Passes the trigger's track argument to SoundElement_SetTrackAndPeriodicPlayback.
 * @param platform Navigation platform, not used.
 * @param triggerEvent Platform motion state, not used.
 * @param trigger Trigger record.
 */
void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger) {
    Trigger *triggerRecord = trigger;
    SoundElement_SetTrackAndPeriodicPlayback(triggerRecord->trackArgument);
}

/**
 * Secondary trigger callback that starts a sound track with periodic playback.
 *
 * @behavior Passes the trigger's track argument to SoundElement_SetTrackAndPeriodicPlayback.
 * @param trigger Trigger record.
 */
void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger) {
    SoundElement_SetTrackAndPeriodicPlayback((((struct Trigger *) ((s8 *) trigger))->trackArgument));
}

/**
 * Clears the 0x10000 state bit of an actor.
 *
 * @behavior Clears bit 0x10000 of the actor's weapon flags.
 * @param actor Actor to change.
 */
void Link_ClearActorStateBit(struct Shared_Actor *actor) {
    actor->weaponFlags &= ~0x10000;
}

/**
 * Sets the 0x10000 state bit of an actor.
 *
 * @behavior Sets bit 0x10000 of the actor's weapon flags.
 * @param object Actor to change.
 */
void Link_SetActorStateBit(Shared_Actor *object) {
    object->weaponFlags |= 0x10000;
}

/**
 * Matches triggers against event masks and fires those that qualify.
 *
 * @behavior Outside mode 4 it skips triggers whose world state bit is set. An enter-mask hit without state 0x20 sets 0x40 and runs exit handlers (all of its kind for a nonzero id). Qualifying triggers activate: with an id, once (0x80), lowering the kind counter and activating the kind at zero.
 * @param triggers First trigger of the range.
 * @param count Number of triggers.
 * @param require Mask of which a trigger MUST share a bit, or 0.
 * @param enter Event mask a trigger MUST share a bit with, or 0 to skip.
 * @param exclude Grouped bits present in the event.
 * @param group Grouped bits; a trigger carrying any MUST share one with exclude.
 * @param arg Player that caused the event, or null.
 * @note A trigger with state bit 0x10 but not 0x01 never qualifies, and Link_CheckTriggerMessage can veto one.
 */
void Link_DispatchMatchingTriggers(Trigger *triggers, s32 count, s32 require, s32 enter, s32 exclude, s32 group, struct Player *arg) {
    s32 i;
    s32 active;
    s32 usable;
    Shared_World *world;
    Trigger *trigger;

    for (trigger = triggers, i = 0; i < count; trigger++, i++) {
        world = &g_world;
        usable = 1;
        if (world->mode != 4) {
            usable = Scene_TestTriggerStateBit(world, trigger) == 0;
        }
        if (!usable) {
            continue;
        }
        active = 1;
        if (!(trigger->flags.bytes.state & 0x20) && enter != 0 && (trigger->mask & enter)) {
            trigger->flags.bytes.state |= 0x40;
            if (trigger->flags.bytes.id != 0) {
                if (Scene_TestTriggerKindFlags(world, trigger->flags.bytes.id) != 0) {
                    Scene_DispatchSecondaryTriggersOfKind(world, trigger->flags.bytes.id);
                }
            } else {
                Link_DispatchTriggerExit(trigger);
            }
            active = 1;
        }
        if (require != 0) {
            active = 0;
            if (trigger->mask & require) {
                active = 1;
            }
        }
        if (enter != 0 && !(trigger->mask & enter)) {
            active = 0;
        }
        if ((trigger->mask & group) && !(trigger->mask & group & exclude)) {
            active = 0;
        }
        if ((trigger->flags.word & 0x1100) == 0x1000) {
            active = 0;
        }
        if (Link_CheckTriggerMessage(trigger, arg) == 0) {
            active = 0;
        }
        if (!active) {
            continue;
        }
        if (trigger->flags.bytes.id != 0) {
            if (!(trigger->flags.bytes.state & 0x80)) {
                Scene_SetTriggerStateBit(world, trigger, 1);
                trigger->flags.bytes.state |= 0x80;
                Scene_DecrementTriggerCounter(world, trigger->flags.bytes.id);
                if (Scene_TestTriggerCounterZero(world, trigger->flags.bytes.id) != 0) {
                    Scene_ActivateTriggersOfKind(world, trigger->flags.bytes.id);
                }
            }
        } else {
            Link_ActivateTrigger(trigger);
        }
    }
}

/**
 * Tests whether a trigger's message handling lets it fire.
 *
 * @behavior For a trigger of the active link sequence with a player, table 10 and entry 1, calls Action_ShowTriggerMessage, which may post a message and dialog sound. Every other case passes.
 * @param trigger Trigger to test.
 * @param player Player that caused the event, or null.
 * @return 0 when the message path took the trigger, otherwise 1.
 */
s32 Link_CheckTriggerMessage(Trigger *trigger, struct Player *player) {
    Trigger *object = trigger;
    NavigationPlatform *platform;

    if (object->owner == g_activeLinkSequenceId) {
        if (player != 0) {
            platform = &g_navigationPlatformActors[object->actor];
            if ((*(u8 *)&object->table == 10) && (*(u8 *)&object->entry == 1)) {
                return Action_ShowTriggerMessage(platform, &platform->motion, player);
            }
        }
        return 1;
    }
    return 1;
}
