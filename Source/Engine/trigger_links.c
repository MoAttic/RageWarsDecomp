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
 * Runs the actions of a trigger.
 *
 * @behavior Looks up the dispatch table of the trigger. In world mode 4 it posts the trigger's message and plays its dialog group when its sound is set, and requests its track when the action is 2 or more. It then runs the primary callback of the table entry with the navigation platform when the trigger belongs to the active link sequence, and the secondary callback otherwise.
 * @param trigger Trigger to run.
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
 * Dispatches the triggers placed on an actor.
 *
 * @behavior Does nothing for an actor flagged 0x80000. Otherwise it finds the actor's trigger range and, when it holds triggers, dispatches them with the event masked by 0x3FC1FF as enter mask and bit 0x400000 as exclude mask.
 * @param actor Actor that owns the triggers.
 * @param event Event mask.
 * @param context Player or actor that caused the event.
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
 * Dispatches the triggers placed on an object.
 *
 * @behavior Does nothing for a null actor address. Otherwise it finds the alternate trigger range of the object and, when it holds triggers, dispatches them with the low event bits as enter mask and bits 0x3800 as exclude mask.
 * @hazard The actor address and the trigger range carry 32-bit guest pointers in s32 values, so native pointers on a 64-bit host lose their upper 32 bits unless converted through a 32-bit guest handle. The width is kept to match the ROM.
 * @param actorAddress Address of the object.
 * @param event Event mask.
 * @param actor Player or actor that caused the event.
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
 * Fires a trigger.
 *
 * @behavior Flags the trigger enabled with 0x10 and records its state bit. In world mode 4 a trigger flagged 2 is queued on the trigger timer. Any other trigger is dispatched at once.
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
 * Runs the exit action of a trigger.
 *
 * @behavior Sets flag 0x20 on the trigger. An active trigger is copied with mode 2 and state 0 and the copy is dispatched.
 * @param trigger Trigger that was left.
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
 * Advances an actor's root motion and sets its flags.
 *
 * @behavior Advances the actor's root motion, then sets flag bits 0x2000 and 0x100.
 * @param actor Actor to change.
 */
void Link_SetActorFlagMask(LevelActor *actor) {
    Gobjinst_AdvanceActorRootMotion(actor);
    actor->flags = (s32) (actor->flags | 0x2100);
}

/**
 * Requests a track for an owner.
 *
 * @behavior In world mode 4 it resets the transition viewport and requests the track for the owner. Other modes do nothing.
 * @param owner Owner id.
 * @param triggerEvent Event code, not used.
 * @param trackId Track id.
 */
void Link_RequestOwnerTrack(s32 owner, s32 triggerEvent, s32 trackId) {
    if (g_world.mode == 4) {
        Scene_ResetTransitionViewport();
        Track_RequestTrackByIds(owner, trackId);
    }
}

/**
 * Requests a track with no owner.
 *
 * @behavior In world mode 4 it resets the transition viewport and requests the track with owner 0. Other modes do nothing.
 * @param trackId Track id.
 */
void Link_RequestGlobalTrack(s32 trackId) {
    if (g_world.mode == 4) {
        Scene_ResetTransitionViewport();
        Track_RequestTrackByIds(0, trackId);
    }
}

/**
 * Records an actor's position and yaw into a target transform.
 *
 * @behavior Sets flag 0x40000000 on the actor and copies its position and yaw into the transform as floats.
 * @param actor Actor to read.
 * @param transform Target that receives the captured values.
 */
void Link_CaptureActorTransform(LevelActor *actor, ActorMotionState *transform) {
    ((actor)->flags) = (s32) (((actor)->flags) | 0x40000000);
    ((transform)->position.x) = (f32) ((actor)->position0.x);
    ((transform)->position.y) = (f32) ((actor)->position0.y);
    ((transform)->position.z) = (f32) ((actor)->position0.z);
    ((transform)->height) = (f32) ((actor)->yaw); /* the capture keeps the yaw in the word after the carried vector */
}

/**
 * Plays the audio a trigger names.
 *
 * @behavior A track argument of 256 or more plays that dialog group. A smaller argument sets music playback.
 * @param actorAddress Actor address, not used.
 * @param event Event code, not used.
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
 * Shuts down the link state of an actor.
 *
 * @behavior Stops the actor's looping sound, flags the state word with 0x20, clears the actor weapon flag bits 0x10000, 0x2000 and 0x100, and releases the actor's scene effect when flag 0x80000 is set.
 * @param actor Actor to shut down.
 * @param stateFlags State word that receives flag 0x20.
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
 * @behavior Plays the trigger's sound id as a flat sound.
 * @param platform Navigation platform, not used.
 * @param triggerEvent Event code, not used.
 * @param trigger Trigger record.
 */
void Link_PlayTriggerSoundCallback(int platform, int triggerEvent, LinkTriggerRecord *trigger) {
    SoundElement_PlayFlatSound(trigger->soundId);
}

/**
 * Selects the music a trigger names.
 *
 * @behavior Sets music playback from the trigger's track argument.
 * @param trigger Trigger record.
 */
void Link_SelectTriggerMusic(struct LinkTriggerRecord *trigger) {
    SoundElement_SetMusicPlaybackEnabled((s32) (((struct Trigger *) ((s8 *) trigger))->trackArgument));
}

/**
 * Plays the flat sound of a trigger.
 *
 * @behavior Plays the trigger's sound id as a flat sound.
 * @param trigger Trigger record.
 */
void Link_PlayTriggerSound(LinkTriggerRecord *trigger) {
    SoundElement_PlayFlatSound(trigger->soundId);
}

/**
 * Trigger callback that starts a track with periodic playback.
 *
 * @behavior Sets the sound track and periodic playback from the trigger's track argument.
 * @param platform Navigation platform, not used.
 * @param triggerEvent Event code, not used.
 * @param trigger Trigger record.
 */
void Link_SetTriggerTrackCallback(int platform, int triggerEvent, struct LinkTriggerRecord *trigger) {
    Trigger *triggerRecord = trigger;
    SoundElement_SetTrackAndPeriodicPlayback(triggerRecord->trackArgument);
}

/**
 * Starts the track a trigger names, with periodic playback.
 *
 * @behavior Sets the sound track and periodic playback from the trigger's track argument.
 * @param trigger Trigger record.
 */
void Link_SetTriggerTrack(struct LinkTriggerRecord *trigger) {
    SoundElement_SetTrackAndPeriodicPlayback((((struct Trigger *) ((s8 *) trigger))->trackArgument));
}

/**
 * Clears the state bit of an actor.
 *
 * @behavior Clears flag 0x10000 in the actor's weapon flags.
 * @param actor Actor to change.
 */
void Link_ClearActorStateBit(struct Shared_Actor *actor) {
    actor->weaponFlags &= ~0x10000;
}

/**
 * Sets the state bit of an actor.
 *
 * @behavior Sets flag 0x10000 in the actor's weapon flags.
 * @param object Actor to change.
 */
void Link_SetActorStateBit(Shared_Actor *object) {
    object->weaponFlags |= 0x10000;
}

/**
 * Updates a table of triggers against event masks.
 *
 * @behavior Skips a trigger the world refuses (outside mode 4 when its state bit is set). A trigger not yet entered whose mask meets the enter mask is marked entered and runs its enter action. It then counts as active when its mask meets the require mask and the enter mask, passes the paired exclude masks, is not flagged 0x1000 without 0x100, and passes Link_CheckTriggerMessage. An active trigger runs its fire action once: a trigger with an id sets its state bit, lowers the counter of its kind and activates the kind when the counter reaches zero, and a trigger without an id activates through Link_ActivateTrigger.
 * @param triggers First trigger.
 * @param count Number of triggers.
 * @param require Mask a trigger must meet, or 0.
 * @param enter Mask that marks a trigger entered, or 0.
 * @param exclude Mask of excluded bits within the group.
 * @param group Mask of the grouped bits.
 * @param arg Player that caused the event, or 0.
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
 * Checks whether a trigger's message condition allows it to fire.
 *
 * @behavior A trigger of the active link sequence with a player present and message kind 10 in state 1 asks the navigation platform to show its trigger message and returns that answer. Every other trigger passes.
 * @param trigger Trigger with its message fields.
 * @param player Player that caused the event, or 0.
 * @return Nonzero when the trigger may fire.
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
