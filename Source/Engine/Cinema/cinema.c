#include "Menu/track_updatetrackcamera.h"
#include "Engine/Cinema/cinema.h"
#include "Camera/ccinema_updatesequence.h"
#include "Menu/track.h"
#include "Ui/XFiles/x_plus.h"
#include "Common/viewflags.h"
#include "Cache/cache_allocateresourceat.h"

/* CINEMA.CPP */

/**
 * Read the word from the globally selected record.
 *
 * @behavior Does nothing unless a sequence is active. It runs the one time initialization and close of the
 *    sequence, releases the owner's cached resource and clears the owner, resource, active, pause and fade
 *    request fields.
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
 * Requests the fade of the active sequence.
 *
 * @behavior When a sequence is active, fading is allowed and no fade was requested yet, it sets the fade
 *    request flag and stores the fade value.
 */
void Cinema_RequestSequenceFade(void) {
    if (Cinema_IsSequenceActive() != 0 && Cinema_IsFadeAllowed() != 0 && g_cinemaSequenceState->fadeRequested == 0) {
        f32 requestedFade = k_cinemaFadeRequestValue_de;
        g_cinemaSequenceState->fadeRequested = 1;
        g_cinemaSequenceState->fade = requestedFade;
    }
}

/**
 * Return the constant success result used by callers.
 *
 * @behavior Always returns 1.
 * @return 1.
 */
int Cinema_IsFadeAllowed(void) {
    return 1;
}

/**
 * Tests whether the sequence has a resource.
 *
 * @behavior Returns whether the resource word is different from -1.
 * @return 1 when a resource is set, otherwise 0.
 */
int Cinema_HasSequenceResource(void) {
    return g_cinemaSequenceState->resourceDC != -1;
}

/**
 * Tests whether a sequence is active.
 *
 * @behavior Returns the active flag of the sequence state.
 * @return The active flag.
 */
int Cinema_IsSequenceActive(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    return record->active;
}

/**
 * Tests whether the sequence time is inside its start and end window.
 *
 * @behavior Returns 1 for an active sequence whose time is between its start and end, inclusive.
 * @return 1 or 0.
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
 * Tests whether the active sequence ran past its end.
 *
 * @behavior For an active sequence returns whether its time is beyond the end, and 0 for an inactive one.
 * @return 1 or 0.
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

/** Clear the global word. */

/* Reports whether Cinema_IsSequenceInWindow accepts the globally selected record and bit 2 of its flags word
   is set. */

/** Clear the word in the active object. */


/* Returns the state object's word at its measured value field. */

/**
 * Tests whether the sequence system is idle.
 *
 * @behavior Returns 1 when no sequence is active and no sequence resource is held.
 * @return 1 or 0.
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
 * Return the word of the current global object.
 *
 * @behavior Reads the pause field of the sequence state.
 * @return The pause state.
 */
unsigned int Cinema_GetPlaybackPauseState(void) {
    return g_cinemaSequenceState->state3C;
}

/**
 * Updates the camera track of the active sequence.
 *
 * @behavior For an active sequence it forwards the camera to Track_UpdateTrackCamera.
 * @param camera Camera to update.
 */
void Cinema_UpdateSequenceTrack(void *camera) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    if (record->active != 0) {
        Track_UpdateTrackCamera(camera);
    }
}

/**
 * Draws the overlay of the active sequence.
 *
 * @behavior For an active sequence it draws the track overlay in the view.
 * @param view View rectangle.
 */
void Cinema_DrawSequenceOverlay(ScreenRectangle *view) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    if (record->active != 0) {
        Track_DrawTrackOverlay(view);
    }
}

/**
 * Set the global word to one.
 *
 * @behavior Stores 1 in the playback flag.
 */
void Cinema_SetPlaybackFlag(void) {
    g_cinemaPlaybackFlag = 1;
}

/**
 * Clears the playback flag.
 *
 * @behavior Stores 0 in the playback flag.
 */
void Cinema_ClearPlaybackFlag(void) {
    g_cinemaPlaybackFlag = 0;
}

/**
 * Return the current global object word.
 *
 * @behavior Reads the playback flag.
 * @return The flag.
 */
unsigned int Cinema_GetPlaybackFlag(void) {
    return g_cinemaPlaybackFlag;
}

/**
 * Clears the playback pause state.
 *
 * @behavior Stores 0 in the pause field of the sequence state.
 */
void Cinema_ClearPlaybackPauseState(void) {
    g_cinemaSequenceState->state3C = 0;
}

/**
 * Tests flag 2 of the sequence in its window.
 *
 * @behavior Returns 0 outside the sequence window, otherwise whether flag 2 of the sequence spec is set.
 * @return 1 or 0.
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
 * Returns the second setting of the active sequence.
 *
 * @behavior Returns settings entry 1 of the sequence spec while a sequence is active, and 0 otherwise.
 * @return The setting.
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
 * Returns the first setting of the active sequence.
 *
 * @behavior Returns settings entry 0 of the sequence spec while a sequence is active, and 0 otherwise.
 * @return The setting.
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
 * Sets the letterbox state.
 *
 * @behavior Stores the value in the letterbox flag.
 * @param letterboxEnabled Letterbox value.
 */
void Cinema_SetLetterboxState(void *letterboxEnabled) {
    g_cinemaLetterboxEnabled = letterboxEnabled;
}

/**
 * Returns the response value of the sequence.
 *
 * @behavior Returns the inactive default while no sequence is active. When the stored response is not above the
 *    threshold it returns the track scalar at the sequence time, otherwise the stored response.
 * @return The response.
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
 * Sets the response value.
 *
 * @behavior Stores the value in the sequence state.
 * @param responseValue Response value.
 */
void Cinema_SetResponse(float responseValue) {
    g_cinemaSequenceState->response = responseValue;
}

/**
 * Clears the response value.
 *
 * @behavior Stores 0.0 in the response field.
 */
void Cinema_ClearResponse(void) {
    g_cinemaSequenceState->response = 0.0f;
}

/**
 * Sets the loop mode of the sequence.
 *
 * @behavior Stores the mode in the first loop bound entry.
 * @param loopMode Loop mode, 1 to loop.
 */
void Cinema_SetLoopMode(int loopMode) {
    g_cinemaSequenceState->loopBounds[0] = loopMode;
}

/**
 * Copy a two-word record into the global record and clear two trailing fields.
 *
 * @behavior Sets the width and height from the HUD reference viewport and the left and top to 0.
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
 * Store four incoming words into the global record's tail fields.
 *
 * @behavior Stores the width, height, left and top in the loop bound entries.
 * @param viewportWidth Width.
 * @param viewportHeight Height.
 * @param viewportLeft Left edge.
 * @param viewportTop Top edge.
 */
void Cinema_SetViewport(int viewportWidth, int viewportHeight, int viewportLeft, int viewportTop) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    record->loopBounds[2] = viewportHeight;
    record->loopBounds[1] = viewportWidth;
    record->loopBounds[3] = viewportLeft;
    record->loopBounds[4] = viewportTop;
}

/**
 * Adds a message to the sequence.
 *
 * @behavior Copies the string into the next message slot and raises the message count.
 * @param goal Message string address.
 */
void Cinema_AddMessage(int goal) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    int idx = record->messageCount;
    XPlus_CopyString(record->messages[idx], goal);
    record = g_cinemaSequenceState;
    record->messageCount = record->messageCount + 1;
}

/**
 * Clears the message count.
 *
 * @behavior Stores 0 in the message count.
 */
void Cinema_ClearMessageCount(void) {
    g_cinemaSequenceState->messageCount = 0;
}

/**
 * Returns a scaled value of the sequence spec.
 *
 * @behavior Returns the spec's scale value times the track scale constant.
 * @return The scaled value.
 */
float Cinema_GetScaledSequenceValue(void) {
    Shared_MenuContext *record = g_cinemaSequenceState;
    return (record->spec.scaleA0) * (g_cinemaTrackScalarScale);
}

/**
 * Return the word of the current global object.
 *
 * @behavior Reads the spec's property word.
 * @return The property.
 */
unsigned int Cinema_GetSequenceProperty(void) {
    return g_cinemaSequenceState->spec.unknown48;
}

/**
 * Returns the request word of the sequence.
 *
 * @behavior Reads the request field of the sequence state.
 * @return The request.
 */
s32 Cinema_GetSequenceRequest(void) {
    return g_cinemaSequenceState->requestE0;
}

/* Returns the word of the object g_cinemaSequenceState points to. The interval also holds an
   empty function with no symbol of its own, compiled here as the file-local stub after it. */

/**
 * Does nothing. It stands for a function of the original that has an empty body.
 */
static void Cinema_NoOperation(void) {
}

/**
 * Releases the owner of the sequence.
 *
 * @behavior Releases the owner's cached resource when one is held and clears the owner, resource, active, pause
 *    and fade request fields.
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
 * Runs the sequence completion callback once.
 *
 * @behavior When the sequence is not yet marked initialized, it clears and calls the stored callback if there
 *    is one, and marks the sequence initialized.
 * @param sequenceMode Unused.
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
 * Closes the sequence once.
 *
 * @behavior Does nothing when already closed. Otherwise it releases the owner's resource, clears the owner,
 *    resource, active, pause and fade request fields, calls the close callback when one is stored and marks the
 *    sequence closed.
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
 * Read the word from the globally selected record.
 *
 * @behavior For an active sequence that is not paused it saves the previous time, adds the frame time scaled
 *    and enters the sequence scene once the start is reached. At the clip end it wraps the time for a looping
 *    sequence, otherwise clamps it and raises the pause state when an end was requested. A paused sequence
 *    keeps its time.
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
 * Returns the active state of the sequence.
 *
 * @behavior Returns the active flag of the sequence state.
 * @return The active flag.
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
