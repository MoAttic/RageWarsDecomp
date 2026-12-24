#include "Menu/track_updatetrackcamera.h"
#include "Engine/Cinema/cinema.h"
#include "Camera/ccinema_updatesequence.h"
#include "Menu/track.h"
#include "Ui/XFiles/x_plus.h"
#include "Common/viewflags.h"
#include "Cache/cache_allocateresourceat.h"

/* CINEMA.CPP */

/**
 * Ends the active cinema sequence at once and releases its resource.
 *
 * @behavior Does nothing unless a sequence is active. Otherwise it runs the completion callback once, closes the
 *    sequence once (which releases the owner resource and calls the close callback), releases the owner again if one
 *    is set and clears the owner, resource, active, pause and fade request fields.
 */
void Cinema_EndSequence(void) {
    if (Cinema_IsSequenceActive() != 0) {
        s32 owner;
        Shared_MenuContext *record;

        Cinema_InitializeSequenceOnce(1);
        Cinema_CloseSequenceOnce();
        owner = (s32)g_cinemaSequenceState->owner;
        if (owner != 0) {
            Cache_ReleaseResource(0, owner);
        }
        record = g_cinemaSequenceState;
        record->owner = 0;
        record->resource = 0;
        record->active = 0;
        record->state3C = 0;
        record->fadeRequested = 0;
    }
}

/**
 * Starts fading out the active cinema sequence.
 *
 * @behavior When a sequence is active, fading is allowed and no fade was requested, sets fadeRequested and loads
 *    the fade level from k_cinemaFadeRequestValue_de. CCinema_UpdateSequence then lowers the level and closes the
 *    sequence.
 */
void Cinema_RequestSequenceFade(void) {
    if (Cinema_IsSequenceActive() != 0 && Cinema_IsFadeAllowed() != 0 && g_cinemaSequenceState->fadeRequested == 0) {
        f32 requestedFade = k_cinemaFadeRequestValue_de;
        g_cinemaSequenceState->fadeRequested = 1;
        g_cinemaSequenceState->fade = requestedFade;
    }
}

/**
 * Gates fade requests; this build always permits them.
 *
 * @behavior Returns a constant and touches no state.
 * @return Always 1.
 */
int Cinema_IsFadeAllowed(void) {
    return 1;
}

/**
 * Reports whether a track resource is waiting to be loaded.
 *
 * @behavior Reads resourceDC, which is -1 when no track is pending.
 * @return 1 when resourceDC is not -1, otherwise 0.
 */
int Cinema_HasSequenceResource(void) {
    return g_cinemaSequenceState->resourceDC != -1;
}

/**
 * Reports whether a cinema sequence is running.
 *
 * @behavior Reads the active field of the sequence state.
 * @return The active field; 0 when no sequence runs.
 */
int Cinema_IsSequenceActive(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    return record->active;
}

/**
 * Reports whether the active sequence has reached its visible time window.
 *
 * @behavior Compares the sequence time with the start and end times. Changes nothing.
 * @return 1 when a sequence is active and start <= time <= end, otherwise 0.
 */
int Cinema_IsSequenceInWindow(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    float time;
    int inSequenceWindow = 0;

    if (record->active != 0) {
        time = record->time;
        if (record->start <= time && time <= record->end) {
            inSequenceWindow = 1;
        }
    }
    return inSequenceWindow;
}

/**
 * Reports whether no sequence time is left to play.
 *
 * @behavior Compares the sequence time with the end time of an active sequence. Changes nothing.
 * @return 1 when no sequence is active or its time is greater than end, otherwise 0.
 */
s32 Cinema_HasSequenceEnded(void) {
    if (g_cinemaSequenceState->active != 0) {
        if (g_cinemaSequenceState->time > g_cinemaSequenceState->end) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/**
 * Reports whether the cinema system has neither a running sequence nor a pending track.
 *
 * @behavior Reads the active and pending resource fields.
 * @return 1 when no sequence is active and resourceDC is -1, otherwise 0.
 */
s32 Cinema_IsSequenceIdle(void) {
    s32 result;
    result = 0;
    if (Cinema_IsSequenceActive() == 0) {
        result = Cinema_HasSequenceResource() == 0;
    }
    return result;
}

/**
 * Reports whether the sequence is held paused.
 *
 * @behavior Reads the state3C pause field of the sequence state.
 * @return 0 while running; non-zero when paused (1 is set at the clip end after an end request).
 */
unsigned int Cinema_GetPlaybackPauseState(void) {
    return g_cinemaSequenceState->state3C;
}

/**
 * Lets the active sequence drive the camera from its track.
 *
 * @behavior For an active sequence calls Track_UpdateTrackCamera, which moves the camera while the time is inside
 *    the window.
 * @param camera Camera to update.
 */
void Cinema_UpdateSequenceTrack(void *camera) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    if (record->active != 0) {
        Track_UpdateTrackCamera(camera);
    }
}

/**
 * Draws the screen overlay of the active sequence.
 *
 * @behavior For an active sequence calls Track_DrawTrackOverlay, which appends display list commands.
 * @param view Screen rectangle of the view being drawn.
 */
void Cinema_DrawSequenceOverlay(ScreenRectangle *view) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    if (record->active != 0) {
        Track_DrawTrackOverlay(view);
    }
}

/**
 * Raises the global cinema playback flag.
 *
 * @behavior Writes 1 to g_cinemaPlaybackFlag.
 */
void Cinema_SetPlaybackFlag(void) {
    g_cinemaPlaybackFlag = 1;
}

/**
 * Lowers the global cinema playback flag.
 *
 * @behavior Writes 0 to g_cinemaPlaybackFlag.
 */
void Cinema_ClearPlaybackFlag(void) {
    g_cinemaPlaybackFlag = 0;
}

/**
 * Reads the global cinema playback flag.
 *
 * @behavior Returns g_cinemaPlaybackFlag without changing it.
 * @return The flag, 1 when set and 0 when clear.
 */
unsigned int Cinema_GetPlaybackFlag(void) {
    return g_cinemaPlaybackFlag;
}

/**
 * Releases the pause of the sequence.
 *
 * @behavior Writes 0 to the state3C pause field.
 */
void Cinema_ClearPlaybackPauseState(void) {
    g_cinemaSequenceState->state3C = 0;
}

/**
 * Tests option bit 2 of the sequence while it is in its time window.
 *
 * @behavior Reads the flags word of the sequence's track entry. Changes nothing.
 * @return 1 when the sequence is inside its window and flag 2 is set, otherwise 0.
 */
int Cinema_IsSequenceFlagTwoSet(void) {
    Shared_MenuContext *record;
    if (Cinema_IsSequenceInWindow() == 0) {
        return 0;
    }
    record = g_cinemaSequenceState;
    if ((record->spec.flags & 2) != 0) {
        return 1;
    }
    return 0;
}

/**
 * Reads the second setting word of the active sequence.
 *
 * @behavior Returns spec.settings[1] of the sequence state while a sequence is active. Changes nothing.
 * @return The setting word, or 0 when no sequence is active.
 */
int Cinema_GetActiveSettingOne(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    int cond = record->active != 0;
    if (cond) {
        if (record) {
            return record->spec.settings[1];
        } else {
            return record->spec.settings[1];
        }
    }
    return 0;
}

/**
 * Reads the first setting word of the active sequence.
 *
 * @behavior Returns spec.settings[0] of the sequence state while a sequence is active. Changes nothing.
 * @return The setting word, or 0 when no sequence is active.
 */
int Cinema_GetActiveSettingZero(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    int cond = record->active != 0;
    if (cond) {
        if (record) {
            return record->spec.settings[0];
        } else {
            return record->spec.settings[0];
        }
    }
    return 0;
}

/**
 * Turns the letterbox bands of the sequence overlay on or off.
 *
 * @behavior Writes g_cinemaLetterboxEnabled, which the track overlay tests before drawing the bands.
 * @param letterboxEnabled Zero hides the bands, any other value shows them.
 */
void Cinema_SetLetterboxState(void *letterboxEnabled) {
    g_cinemaLetterboxEnabled = letterboxEnabled;
}

/**
 * Supplies the camera field of view while a sequence may override it.
 *
 * @behavior Returns k_cinemaInactiveResponse_de when no sequence is active. Otherwise returns the stored response
 *    when it is above k_cinemaResponseThreshold_de, else the value Track_EvaluateTrackScalar reads from the track at
 *    the sequence time.
 * @return The vertical field of view used by the camera.
 */
f32 Cinema_GetSequenceResponse(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    f32 response;

    if (record->active == 0) {
        return k_cinemaInactiveResponse_de;
    }
    response = record->response;
    if (!(k_cinemaResponseThreshold_de < response)) {
        return Track_EvaluateTrackScalar(record->time);
    }
    return response;
}

/**
 * Overrides the field of view of the sequence.
 *
 * @behavior Writes the response field of the sequence state.
 * @param responseValue Field of view; a value not above k_cinemaResponseThreshold_de leaves the track in control.
 */
void Cinema_SetResponse(float responseValue) {
    g_cinemaSequenceState->response = responseValue;
}

/**
 * Removes the field of view override.
 *
 * @behavior Writes 0.0 to the response field.
 */
void Cinema_ClearResponse(void) {
    g_cinemaSequenceState->response = 0.0f;
}

/**
 * Selects whether the sequence loops at its clip end.
 *
 * @behavior Writes loopBounds[0] of the sequence state.
 * @param loopMode 1 loops the sequence, 0 plays it once.
 */
void Cinema_SetLoopMode(int loopMode) {
    g_cinemaSequenceState->loopBounds[0] = loopMode;
}

/**
 * Restores the sequence view rectangle to the full HUD reference screen.
 *
 * @behavior Sets the stored width and height from the HUD reference viewport and the left and top offsets to 0.
 *    The camera takes them when the sequence scene starts.
 */
void Cinema_ResetViewport(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    int hi = g_hudReferenceViewportHeight;
    int lo = g_hudReferenceViewportWidth;
    record->loopBounds[2] = hi;
    record->loopBounds[1] = lo;
    record->loopBounds[3] = 0;
    record->loopBounds[4] = 0;
}

/**
 * Sets the view rectangle the next sequence scene gives the camera.
 *
 * @behavior Stores the four values in loopBounds[1] to loopBounds[4] of the sequence state.
 * @param viewportWidth View width in screen units.
 * @param viewportHeight View height in screen units.
 * @param viewportLeft Left offset of the view.
 * @param viewportTop Top offset of the view.
 */
void Cinema_SetViewport(int viewportWidth, int viewportHeight, int viewportLeft, int viewportTop) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    record->loopBounds[2] = viewportHeight;
    record->loopBounds[1] = viewportWidth;
    record->loopBounds[3] = viewportLeft;
    record->loopBounds[4] = viewportTop;
}

/**
 * Queues a text line on the sequence.
 *
 * @behavior Copies the string into the next of the five 0x28-byte message slots and raises the message count.
 * @param goal Address of a zero-terminated string; MUST fit in 0x28 bytes including the terminator.
 * @hazard Neither the slot count nor the string length is checked; a sixth message or a long string overwrites the
 *    following state.
 */
void Cinema_AddMessage(int goal) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    int idx = record->messageCount;
    XPlus_CopyString(record->messages[idx], goal);
    record = g_cinemaSequenceState;
    record->messageCount = record->messageCount + 1;
}

/**
 * Empties the sequence message queue.
 *
 * @behavior Writes 0 to the message count; the slot text is left in place.
 */
void Cinema_ClearMessageCount(void) {
    g_cinemaSequenceState->messageCount = 0;
}

/**
 * Supplies the camera far plane distance of the sequence.
 *
 * @behavior Multiplies the track entry's scaleA0 by g_cinemaTrackScalarScale. Changes nothing and does not test
 *    whether a sequence is active.
 * @return The scaled distance.
 */
float Cinema_GetScaledSequenceValue(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    return (record->spec.scaleA0) * (g_cinemaTrackScalarScale);
}

/**
 * Supplies the color word of the sequence's track entry to the camera.
 *
 * @behavior Reads the last word of the track entry. Does not test whether a sequence is active.
 * @return The word.
 */
unsigned int Cinema_GetSequenceProperty(void) {
    return g_cinemaSequenceState->spec.unknown48;
}

/**
 * Identifies which track request the sequence state last accepted.
 *
 * @behavior Reads the requestE0 field.
 * @return The request id, or -1 after initialization with none requested.
 */
s32 Cinema_GetSequenceRequest(void) {
    return g_cinemaSequenceState->requestE0;
}

/**
 * Placeholder for an empty function of the original that has no symbol of its own.
 *
 * @behavior Returns at once and touches no state.
 */
static void Cinema_NoOperation(void) {
}

/**
 * Drops the sequence without running any of its callbacks.
 *
 * @behavior Releases the owner resource when one is held and clears the owner, resource, active, pause and fade
 *    request fields.
 */
void Cinema_ReleaseSequenceContext(void) {
    int owner = (s32)g_cinemaSequenceState->owner;
    Shared_MenuContext *record;
    if (owner != 0) {
        Cache_ReleaseResource(0, owner);
    }
    record = g_cinemaSequenceState;
    record->owner = 0;
    record->resource = 0;
    record->active = 0;
    record->state3C = 0;
    record->fadeRequested = 0;
}

/**
 * Runs the sequence completion callback if it has not yet run.
 *
 * @behavior When initialized44 is 0, takes callback10 out of the state and calls it if set, then sets
 *    initialized44 to 1.
 * @param sequenceMode Not read.
 */
void Cinema_InitializeSequenceOnce(s32 sequenceMode) {
    Shared_MenuContext *record;
    Shared_MenuVoidCallback completion;

    record = g_cinemaSequenceState;
    if (record->initialized44 == 0) {
        completion = record->callback10;
        if (completion != 0) {
            record->callback10 = 0;
            completion();
        }
        record = g_cinemaSequenceState;
        record->initialized44 = 1;
    }
}

/**
 * Releases the sequence and fires its close callback exactly once.
 *
 * @behavior Does nothing when closed is set. Otherwise it releases the owner resource, clears the owner, resource,
 *    active, pause and fade request fields, takes onClose out of the state and calls it if set, and sets closed to 1.
 * @hazard A stored onClose may expect the context as an argument but is called with none; every requester passes
 *    0, so the slot is never set.
 */
void Cinema_CloseSequenceOnce(void) {
    if (g_cinemaSequenceState->closed == 0) {
        {
            void *owner = g_cinemaSequenceState->owner;
            if (owner != 0) {
                Cache_ReleaseResource(0, owner);
            }
        }
        {
            Shared_MenuContext *record = g_cinemaSequenceState;
            FuncPtr fn = (record)->onClose;

            (record)->owner = 0;
            (record)->resource = 0;
            (record)->active = 0;
            (record)->state3C = 0;
            (record)->fadeRequested = 0;
            if (fn != 0) {
                (record)->onClose = 0;
                /* onClose holds callbackE4, a context callback (CCinema_RequestTrackWithCallbacks calls it with the
                 * cinema state when it runs at once); the original calls it with no argument, so a deferred one would
                 * read a stale $a0. No requester passes one (both pass 0), so the slot is only ever 0 here. Passing
                 * the state moves it to $a0 and changes the code, so the call keeps the original's form. */
                fn();
            }
        }
        g_cinemaSequenceState->closed = 1;
    }
}


/**
 * Steps the active sequence clock by one frame.
 *
 * @behavior Does nothing when no sequence is active; a paused sequence only copies time to time20. Otherwise it
 *    saves the previous time, adds g_frameElapsedTime * g_cinemaTimeScale and enters the sequence scene once start is
 *    reached. At clipEnd a looping sequence wraps by the clip end; otherwise the time is held there and a pending end
 *    request turns into a pause.
 */
void Cinema_AdvanceSequenceTime(void) {
    f32 value;
    f32 limit;
    Shared_MenuContext *record;

    if (Cinema_IsSequenceActive() != 0) {
        if (Cinema_GetPlaybackPauseState() != 0) {
            g_cinemaSequenceState->time20 = g_cinemaSequenceState->time;
            return;
        }
        record = g_cinemaSequenceState;
        record->time20 = *(volatile f32 *)&record->time;
        record->time += g_frameElapsedTime * g_cinemaTimeScale;
        if (record->start <= record->time) {
            CCinema_EnterSequenceScene();
        }
        value = g_cinemaSequenceState->time;
        limit = g_cinemaSequenceState->clipEnd;
        if (limit <= value) {
            if (g_cinemaSequenceState->loopBounds[0] == 1) {
                g_cinemaSequenceState->time = value - limit;
                return;
            }
            g_cinemaSequenceState->time = limit;
            if (g_cinemaSequenceState->sequenceEndRequested != 0) {
                g_cinemaSequenceState->state3C = 1;
                g_cinemaSequenceState->sequenceEndRequested = 0;
            }
        }
    }
}

/**
 * Reads the active field of the sequence state.
 *
 * @behavior Returns the same value as Cinema_IsSequenceActive. Changes nothing.
 * @return The active field; 0 when no sequence runs.
 */
int Cinema_GetSequenceActiveState(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    return record->active;
}

/* UNICOL.CPP */
#if defined(VERSION_US_REV1)
const float k_UnicolTailConstants[5] = {
    1.0f, 47.5f, 1.0f, 10.24f, 0.06666667f,
};
#endif

#if defined(VERSION_US_REV1)

float g_unicol[3] = {
    1.0f, 1.0f, 1.0f,
};
#endif
