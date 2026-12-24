#include "Common/frustum.h"
#include "Math/smsmngr_initializescreenmanager.h"
#include "Menu/smpframeanim_registerframeanimclass.h"
#include "Resmgr/resmgr_string_memory.h"
#include "Menu/smp_frameanim.h"
#include "Scene/cache_allocateresourceat.h"
#include "Frontend/frontend.h"

/**
 * A frame animation widget of kind 2911.
 * @behavior Plays a -1 terminated frame list on a target widget, advancing one frame whenever the elapsed time passes the duration.
 */
struct FrameSequence {
    struct Widget widget; /* 0x00: tree links, id, kind 2911 and geometry */
    s32 linkedScreen; /* 0x3C: screen the default select action opens when widget flag 0x10 is set, 0 for none */
    MenuElementHandler handler; /* 0x40: the widget's own event handler, or 0 */
    struct MenuWidget *target; /* 0x44: widget that shows the current frame */
    s32 *frames; /* 0x48: frame handles ending with -1 */
    s32 frame; /* 0x4C: index of the current frame */
    s32 count; /* 0x50: number of frames before the terminator */
    s32 elapsed; /* 0x54: time spent on the current frame */
    s32 duration; /* 0x58: time a frame stays before the next one */
    s32 flags; /* 0x5C: playback mode bits (forward, ping pong, loop) */
    s32 loops; /* 0x60: repeats left in counted loop mode */
};

/**
 * Plays a frame animation for one tick: shows the current frame and advances the index once the frame duration is exceeded.
 *
 * @behavior Does nothing while flag 4 is set. Otherwise it adds `elapsed`, stores the current frame handle in the target widget and, past `duration`, resets the timer and steps forward (flag 1) or backward. At an end, flag 16 reverses direction; else flag 32 restarts while `loops` is positive, decrementing it; else flag 8 restarts; else the frame holds.
 * @param sequence Frame animation controller.
 * @param eventId Not read.
 * @param elapsed Time passed since the last tick, in the units of `duration`.
 * @return Always 0.
 * @note The widget shows a new index from the following tick.
 * @hazard Ping-pong on a one-frame sequence sets an index outside the frames, -1 or 1.
 */
s32 SmpFrameAnim_UpdateFrameSequence(struct FrameSequence *sequence, s32 eventId, s32 elapsed) {
    if (SmpFrameAnim_HasSequenceFlags(sequence, 4) == 0) {
        sequence->elapsed += elapsed;
        sequence->target->value = sequence->frames[sequence->frame];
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

/**
 * Registers the frame animation widget kind with the screen manager.
 *
 * @behavior Binds `SmpFrameAnim_DispatchEvent` as event handler and `SmpFrameAnim_IgnoreEvent` as draw handler of widget kind 2911, with handler flags 3.
 */
void SmpFrameAnim_RegisterFrameAnimClass(void) {
    SmSmngr_RegisterElementHandlers(2911, g_SmpFrameAnim_DispatchEventAddress, g_SmpFrameAnim_IgnoreEventAddress, 3);
}

/**
 * Creates a controller that animates a widget through a list of frame handles, playing forward once from frame 0.
 *
 * @behavior Allocates and zeroes a 100-byte kind 2911 widget, counts the frames up to the -1 terminator, sets flag 1, frame 0, duration 0 and loop count 0, and inserts the controller before the target widget.
 * @param id Resource id of the animated widget on the current menu screen.
 * @param frames Frame handles ending with -1. The pointer is kept, so the array MUST outlive the controller.
 * @return The new controller.
 * @hazard The lookup and the allocation are not checked for null.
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

/**
 * Sets the frame index of an animation.
 *
 * @behavior Stores the index; the widget shows it at the next unpaused tick. The frame timer is not reset.
 * @param sequence Frame animation controller.
 * @param frame Frame index; MUST be from 0 to the frame count minus 1. It is not checked.
 */
void SmpFrameAnim_SetSequenceFrame(struct FrameSequence *sequence, s32 frame) {
    sequence->frame = frame;
}

/**
 * Sets how long each frame of an animation is shown.
 *
 * @behavior Stores the duration; the index advances on the first tick whose accumulated time exceeds it.
 * @param sequence Frame animation controller.
 * @param duration Time per frame, in the units of the tick time.
 */
void SmpFrameAnim_SetSequenceDuration(struct FrameSequence *sequence, s32 duration) {
    sequence->duration = duration;
}

/**
 * Reads the frame index of an animation.
 *
 * @behavior Reads only.
 * @param sequence Frame animation controller.
 * @return The current frame index, counted from 0.
 */
s32 SmpFrameAnim_GetSequenceFrame(struct FrameSequence *sequence) {
    return sequence->frame;
}

/**
 * Reads the number of frames of an animation.
 *
 * @behavior Reads only.
 * @param sequence Frame animation controller.
 * @return The number of handles before the -1 terminator, counted at creation.
 */
s32 SmpFrameAnim_GetFrameCount(struct FrameSequence *sequence) {
    return sequence->count;
}

/**
 * Sets how many counted restarts an animation has left.
 *
 * @behavior Stores the count, which only takes effect with flag 32.
 * @param sequence Frame animation controller.
 * @param loops Number of restarts; 0 or less holds the end frame.
 */
void SmpFrameAnim_SetLoopCount(struct FrameSequence *sequence, s32 loops) {
    sequence->loops = loops;
}

/**
 * Reads how many counted restarts an animation has left.
 *
 * @behavior Reads only.
 * @param sequence Frame animation controller.
 * @return The remaining restart count.
 */
s32 SmpFrameAnim_GetLoopCount(struct FrameSequence *sequence) {
    return sequence->loops;
}

/**
 * Turns on playback flags of an animation.
 *
 * @behavior Sets the given bits and keeps the others.
 * @param sequence Frame animation controller.
 * @param bits Flags: 1 forward, 2 backward, 4 paused, 8 loop, 16 ping-pong, 32 counted loop.
 */
void SmpFrameAnim_AddSequenceFlags(struct FrameSequence *sequence, s32 bits) {
    sequence->flags |= bits;
}

/**
 * Turns off playback flags of an animation.
 *
 * @behavior Clears the given bits and keeps the others.
 * @param sequence Frame animation controller.
 * @param bits Flag bits to clear.
 */
void SmpFrameAnim_ClearSequenceFlags(struct FrameSequence *sequence, s32 bits) {
    sequence->flags &= ~bits;
}

/**
 * Tests whether an animation has any of the given playback flags.
 *
 * @behavior Reads only.
 * @param sequence Frame animation controller.
 * @param bits Flag bits to test.
 * @return 1 when at least one of the bits is set, otherwise 0.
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
 * Routes a widget event to the first handler in the frame animation event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_smpEventHandlerTables`, walking the handler column by row offset from `g_frameAnimationEventHandlers`, up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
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
 * Routes a widget event to the first handler in the frame animation event table that matches its id and the widget's resource id.
 *
 * @behavior Scans `g_smpEventHandlerTables` up to the first entry with a null handler and calls the first match, where an entry actor kind of `ANY_ACTOR_KIND` matches every widget. All side effects are those of the handler.
 * @param widget Widget that receives the event.
 * @param eventId Event id to match.
 * @param eventData0 First event argument, passed to the handler.
 * @param eventData1 Second event argument, passed to the handler.
 * @param eventData2 Third event argument, passed to the handler.
 * @return The handler's result, or 0 when no entry matches.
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

/**
 * Draws nothing for a frame animation controller widget, which has no picture of its own.
 *
 * @behavior Has no effect. It is the draw handler of the frame animation widget kind.
 * @param widget Not read.
 * @param eventData Not read.
 */
void SmpFrameAnim_IgnoreEvent(s32 widget, struct Triple eventData) {
}

/**
 * Releases the memory of a frame animation controller widget.
 *
 * @behavior Frees the block with `Cache_FreeMemory`; the pointer MUST NOT be used afterwards.
 * @param allocation Controller widget to free.
 * @return Always 0.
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
