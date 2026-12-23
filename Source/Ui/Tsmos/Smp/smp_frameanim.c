#include "Common/frustum.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/smpframeanim_registerframeanimclass.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Menu/smp_frameanim.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/frontend.h"
extern char addrLow_SmpFlicker_DestroyController[];
extern char addrLow_SmpFlicker_UpdateFlicker[];
extern char addrLow_SmpSlider_DestroyController[];
extern char addrLow_Smp_UpdateFadeProgress[];
extern char addrLow_SmpFrameAnim_DestroyController[];
extern char addrLow_SmpFrameAnim_UpdateFrameSequence[];

/* Advances a frame sequence after its duration expires, honoring pause, forward/reverse, ping-pong and finite/infinite loop modes, and publishes the selected frame to its target. Reuses the matched FrameSequence contract from SmpFrameAnim_HasSequenceFlags. */

/* Tests whether any of the given playback mode bits are set; SmpFrameAnim_UpdateFrameSequence asks it about bit 1
   (forward), 0x10 (ping-pong), 0x20 (counted loop) and 8 (loop) on every tick. */

/**
 * Advances a frame sequence by the elapsed time and, when a frame's duration passes, steps forward or backward and applies the ping pong, loop or repeat flags at the ends.
 * @param sequence frame sequence to update.
 * @param eventId unused event identifier.
 * @param elapsed time added to the sequence.
 * @return always zero.
 * @behavior Plays a frame animation forward in time. Frames change when their duration passes, and the loop, ping pong and repeat flags decide what happens at either end.
 */
s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed) {
    if (SmpFrameAnim_HasSequenceFlags(sequence, 4) == 0) {
        sequence->elapsed += elapsed;
        sequence->target->archiveHandle = sequence->frames[sequence->frame];
        if (sequence->elapsed > sequence->duration) {
            sequence->elapsed = 0;
            if (SmpFrameAnim_HasSequenceFlags(sequence, 1)) {
                if (sequence->frame < sequence->count - 1) {
                    sequence->frame++;
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 16)) {
                    SmpFrameAnim_ClearSequenceFlags(sequence, 1);
                    SmpFrameAnim_AddSequenceFlags(sequence, 2);
                    SmpFrameAnim_SetSequenceFrame(sequence, sequence->count - 2);
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 32)) {
                    if (sequence->loops > 0) {
                        sequence->loops--;
                        SmpFrameAnim_SetSequenceFrame(sequence, 0);
                    }
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 8)) {
                    SmpFrameAnim_SetSequenceFrame(sequence, 0);
                }
            } else {
                if (sequence->frame > 0) {
                    sequence->frame--;
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 16)) {
                    SmpFrameAnim_ClearSequenceFlags(sequence, 2);
                    SmpFrameAnim_AddSequenceFlags(sequence, 1);
                    SmpFrameAnim_SetSequenceFrame(sequence, 1);
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 32)) {
                    if (sequence->loops > 0) {
                        sequence->loops--;
                        SmpFrameAnim_SetSequenceFrame(sequence, sequence->count - 1);
                    }
                } else if (SmpFrameAnim_HasSequenceFlags(sequence, 8)) {
                    SmpFrameAnim_SetSequenceFrame(sequence, sequence->count - 1);
                }
            }
        }
    }
    return 0;
}

/* Creates a frame animation for widget id of the current screen: finds the widget through
   Node_FindWidgetByResourceId, allocates and clears a 0x64-byte animation, sets its type fields, widget and
   -1-terminated frame list, counts the frames, initialises its playback state through
   SmpFrameAnim_AddSequenceFlags, SmpFrameAnim_SetSequenceFrame, SmpFrameAnim_SetSequenceDuration and SmpFrameAnim_SetLoopCount, attaches it to the widget through
   Node_InsertWidgetBefore and returns it. */

/**
 * Registers the event and draw handlers of the frame animation class, 2911, with the screen manager.
 * @behavior Makes the screen manager route kind 2911 widgets to the frame animation handlers.
 */
void SmpFrameAnim_RegisterFrameAnimClass(void) {
    SmSmngr_RegisterElementHandlers(2911, g_SmpFrameAnim_DispatchEventAddress, g_SmpFrameAnim_IgnoreEventAddress, 3);
}

/**
 * Creates a frame animation widget of kind 2911 over a resource widget, counts the frames up to the -1 terminator and starts it forward at frame 0.
 * @param id resource id of the widget that is animated.
 * @param frames frame handles ending with -1.
 * @return the new animation.
 * @behavior Builds a frame animation from a list of frame ids ending in minus one, positioned at the first frame and playing forward.
 */
Animation *SmpFrameAnim_CreateFrameSequence(s32 id, s32 *frames) {
    s32 widget;
    Animation *anim;

    widget = (s32)Node_FindWidgetByResourceId(Node_GetScreenData(GetMenuScreenOwner()), (u16)id);
    Node_GetScreenData(GetMenuScreenOwner());
    anim = Cache_AllocateMemory(100);
    XPlus_FillBytes(anim, 0, 100);
    anim->kindB = 2911;
    anim->flags = 8;
    anim->kindA = 2911;
    anim->widget = widget;
    anim->reservedWordA = 0;
    anim->frames = frames;
    anim->reservedWordB = 0;
    anim->count = 0;
    while (frames[anim->count] != -1) {
        anim->count++;
    }
    SmpFrameAnim_AddSequenceFlags(anim, 1);
    SmpFrameAnim_SetSequenceFrame(anim, 0);
    SmpFrameAnim_SetSequenceDuration(anim, 0);
    SmpFrameAnim_SetLoopCount(anim, 0);
    Node_InsertWidgetBefore(widget, anim);
    return anim;
}

/* Dispatches event eventId to the first row of this widget's event handler table whose event matches and whose actor kind
   equals the widget's actor kind or is ANY_ACTOR_KIND; returns that handler's result, or 0 when no row matches. */

/* Calls Cache_FreeMemory with the arguments it was given and returns zero. */

/* SmpFrameAnim_UpdateFrameSequence advances a frame sequence: it adds elapsed time to the sequence timer and, once that
   exceeds the frame duration, moves the frame index through the -1 terminated frame array. SmpFrameAnim_CreateFrameSequence resets the index through here after counting the frames. */

/**
 * Sets the current frame of a sequence.
 * @param sequence frame sequence.
 * @param frame frame index.
 * @behavior Jumps the animation to the given frame.
 */
void SmpFrameAnim_SetSequenceFrame(struct FrameSequence *sequence, s32 frame) {
    sequence->frame = frame;
}

/* Sets how long each frame of a sequence is shown; SmpFrameAnim_UpdateFrameSequence advances the frame once the
   accumulated time exceeds this. SmpFrameAnim_CreateFrameSequence clears it when it builds the sequence. */

/**
 * Sets how long each frame of a sequence is shown.
 * @param sequence frame sequence.
 * @param duration frame duration.
 * @behavior Sets how long each frame stays on screen, which changes the playback speed.
 */
void SmpFrameAnim_SetSequenceDuration(struct FrameSequence *sequence, s32 duration) {
    sequence->duration = duration;
}

/* Returns a frame sequence's current frame index, which SmpFrameAnim_SetSequenceFrame sets. */

/**
 * Reads the current frame of a sequence.
 * @param sequence frame sequence.
 * @return the frame index.
 * @behavior Reports the frame the animation is showing.
 */
s32 SmpFrameAnim_GetSequenceFrame(struct FrameSequence *sequence) {
    return sequence->frame;
}

/* Returns how many frames a sequence holds, counted by SmpFrameAnim_CreateFrameSequence up to the -1 terminator. */

/**
 * Reads the number of frames of a sequence.
 * @param sequence frame sequence.
 * @return the frame count.
 * @behavior Reports how many frames the animation holds.
 */
s32 SmpFrameAnim_GetFrameCount(struct FrameSequence *sequence) {
    return sequence->count;
}

/* Sets how many more times a counted-loop sequence repeats; SmpFrameAnim_UpdateFrameSequence decrements it each
   time the sequence wraps and stops when it reaches zero. SmpFrameAnim_CreateFrameSequence clears it on creation. */

/**
 * Sets the number of loops left in a sequence.
 * @param sequence frame sequence.
 * @param loops loop count.
 * @behavior Sets how many more loops the animation plays.
 */
void SmpFrameAnim_SetLoopCount(struct FrameSequence *sequence, s32 loops) {
    sequence->loops = loops;
}

/* Returns how many more times a counted-loop sequence repeats, which SmpFrameAnim_SetLoopCount sets. */

/**
 * Reads the number of loops left in a sequence.
 * @param sequence frame sequence.
 * @return the loop count.
 * @behavior Reports how many more loops the animation plays.
 */
s32 SmpFrameAnim_GetLoopCount(struct FrameSequence *sequence) {
    return sequence->loops;
}

/* Sets playback mode bits in a frame sequence; SmpFrameAnim_CreateFrameSequence sets bit 1 and SmpFrameAnim_UpdateFrameSequence sets
   bit 2 when it reverses a ping-pong sequence. */

/**
 * Sets flag bits on a sequence.
 * @param sequence frame sequence.
 * @param bits flag bits to set.
 * @behavior Turns on the given playback flags and leaves the other flags as they were.
 */
void SmpFrameAnim_AddSequenceFlags(struct FrameSequence *sequence, s32 bits) {
    sequence->flags |= bits;
}

/* Clears playback mode bits in a frame sequence; SmpFrameAnim_AddSequenceFlags sets them and SmpFrameAnim_UpdateFrameSequence clears
   bit 1 or 2 when it reverses a ping-pong sequence. */

/**
 * Clears flag bits on a sequence.
 * @param sequence frame sequence.
 * @param bits flag bits to clear.
 * @behavior Turns off the given playback flags and leaves the other flags as they were.
 */
void SmpFrameAnim_ClearSequenceFlags(struct FrameSequence *sequence, s32 bits) {
    sequence->flags &= ~bits;
}

/* Tests whether any of the given playback mode bits are set; SmpFrameAnim_UpdateFrameSequence asks it about bit 1
   (forward), 0x10 (ping-pong), 0x20 (counted loop) and 8 (loop) on every tick. */

/**
 * Tests whether any of the given flag bits is set on a sequence.
 * @param sequence frame sequence.
 * @param bits flag bits to test.
 * @return 1 when one is set, otherwise 0.
 * @behavior Answers whether at least one of the given playback flags is on.
 */
s32 SmpFrameAnim_HasSequenceFlags(struct FrameSequence *sequence, s32 bits) {
    return (sequence->flags & bits) != 0;
}

/* EU and EU-X lay this table out inside a larger record. */
#if defined(VERSION_EU) || defined(VERSION_EU_X)
#define FRAME_ANIM_EVENTS ((ResidentEventHandlerEntry *)&g_smpEventHandlerTables)
#else
#define FRAME_ANIM_EVENTS g_smpEventHandlerTables
#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/**
 * Calls the frame animation handler whose event matches and whose actor kind equals the widget's resource or any kind, walking the handler column by row offset.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the frame animation handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 SmpFrameAnim_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    ResidentEventHandler *handler;
    s32 offset;
    s32 wildcard;
    s32 actorKind;
    s32 tableKind;

    if (g_frameAnimationEventHandlers != 0) {
        wildcard = ANY_ACTOR_KIND;
        handler = &g_frameAnimationEventHandlers;
        offset = 0;
        do {
            if (*(s32 *)((char *)&FRAME_ANIM_EVENTS[0].event + offset) == eventId) {
                actorKind = ((struct MenuWidget *)widget)->resource;
                tableKind = *(s32 *)((char *)&FRAME_ANIM_EVENTS[0].actorKind + offset);
                if (tableKind == actorKind || tableKind == wildcard) {
                    return (*handler)(widget, eventId, eventData0, eventData1, eventData2);
                }
            }
            handler = (ResidentEventHandler *)((char *)handler + sizeof(ResidentEventHandlerEntry));
            offset += sizeof(ResidentEventHandlerEntry);
        } while (*handler != 0);
    }
    return 0;
}
#else
/**
 * Calls the frame animation handler whose event matches and whose actor kind equals the widget's resource or any kind.
 * @param widget widget the event targets.
 * @param eventId event identifier to match.
 * @param eventData0 first event argument passed to the handler.
 * @param eventData1 second event argument passed to the handler.
 * @param eventData2 third event argument passed to the handler.
 * @return the handler's result, or zero when none matches.
 * @behavior Runs the frame animation handler that accepts the event for this widget and returns its result, or zero when none does.
 */
s32 SmpFrameAnim_DispatchEvent(void *widget, s32 eventId, s32 eventData0, s32 eventData1, s32 eventData2) {
    s32 i;

    /* The table ends at the first entry without a handler. */
    for (i = 0; FRAME_ANIM_EVENTS[i].handler != 0; i++) {
        if (FRAME_ANIM_EVENTS[i].event == eventId) {
            s32 actorKind = ((struct MenuWidget *)widget)->resource;

            if (FRAME_ANIM_EVENTS[i].actorKind == actorKind || FRAME_ANIM_EVENTS[i].actorKind == ANY_ACTOR_KIND) {
                return FRAME_ANIM_EVENTS[i].handler(widget, eventId, eventData0, eventData1, eventData2);
            }
        }
    }
    return 0;
}
#endif

/* Does nothing: an unreferenced empty stub that ignores its arguments. */

/**
 * Draw handler placeholder that does nothing.
 * @param widget unused widget.
 * @param eventData unused event data.
 * @behavior Accepts a draw call and does nothing, because a frame animation widget draws through its child.
 */
void SmpFrameAnim_IgnoreEvent(s32 widget, struct Triple eventData) {
}

/**
 * Frees a frame animation controller allocation.
 * @param allocation memory to free.
 * @return always zero.
 * @behavior Returns the frame animation controller's memory to the allocator and reports zero.
 */
s32 SmpFrameAnim_DestroyController(void *allocation) {
    Cache_FreeMemory(allocation);
    return 0;
}

#if defined(VERSION_US_REV1)
SmpFrameControllerEventRecords g_smpFrameControllerEventRecords = {
    3587,
    30000,
    (unsigned int)addrLow_SmpFrameAnim_DestroyController,
    3592,
    30000,
    (unsigned int)addrLow_SmpFrameAnim_UpdateFrameSequence,
    { 0x00000000, 0x00000000, 0x00000000 },
};
SmpControllerEventRecordTails g_smpControllerEventRecordTails = {
    { 199, 179, 181, 3587, 30000 },
    (void *)addrLow_SmpFlicker_DestroyController,
    { 3592, 30000 },
    { (void *)addrLow_SmpFlicker_UpdateFlicker, 0, 0, 0 },
    { 154, 158, 159, 3587, 30000 },
    (void *)addrLow_SmpSlider_DestroyController,
    { 3592, 30000 },
    { (void *)addrLow_Smp_UpdateFadeProgress, 0, 0, 0, (void *)&g_selection_HandleCharacterVariantCycleEntry },
    { 3594, 7 }
};
#endif
