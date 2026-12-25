#include "Common/triple.h"
#include "Camera/collision_sweep_views.h"
#include "Camera/ccinema_updatesequence.h"
#include "Menu/track_loadtracksequence.h"
#include "Menu/teammenu.h"
#include "Gsky/sky_posttargetedscreenmessage.h"
#include "Menu/Items/Scene/ovlscene_findplacedobjectsbykey.h"
#include "Engine/Cinema/cinema.h"
#include "Common/game_session.h"
#include "Engine/Cinema/sequence.h"
#include "Cache/cache_allocateresourceat.h"

/* CCINEMA_RESETSEQUENCECONTEXT.CPP */

/**
 * Returns the cinema sequence state to idle.
 *
 * @behavior Zeroes the resource, callback, timing, fade, request and position fields of the sequence state, sets targetD8, resourceDC, requestE0 and the first two reserved elements to -1, then resets the view rectangle to the whole HUD viewport and the message count to 0. The loaded track record and the message text are not cleared.
 */
void CCinema_ResetSequenceContext(void)
{
    Shared_MenuContext *p = g_cinemaSequenceState;

    p->owner = 0;
    p->resource = 0;
    p->unknown08 = 0;
    p->onClose = 0;
    p->callback10 = 0;
    p->reservedWord1 = 0;
    p->target = 0;
    p->time = 0;
    p->time20 = 0;
    p->time24 = 0;
    p->clipStart = 0;
    p->clipEnd = 0;
    p->start = 0;
    p->end = 0;
    p->active = 0;
    p->state3C = 0;
    p->sequenceStarted = 0;
    p->initialized44 = 0;
    p->closed = 0;
    p->pendingStartFlag = 0;
    p->sequenceAdvanceRequested = 0;
    p->pending = 0;
    p->pendingTrackId = 0;
    p->noPendingTrackRequests = 0;
    p->fadeRequested = 0;
    p->fade = 0;
    p->sequenceEndRequested = 0;
    p->mode = 0;
    p->reservedElements[0] = -1;
    p->reservedElements[1] = -1;
    p->reservedElements[2] = 0;
    p->reservedElements[3] = 0;
    p->reservedElements[4] = 0;
    p->reservedElements[5] = 0;
    p->reservedElements[6] = 0;
    p->targetD8 = -1;
    p->resourceDC = -1;
    p->requestE0 = -1;
    p->callbackE4 = 0;
    p->callbackE8 = 0;
    p->reservedWord2 = 0;
    p->position.x = 0;
    p->position.y = 0;
    p->position.z = 0;
    p->yaw = 0;
    p->response = 0;
    p->loopBounds[0] = 0;

    Cinema_ResetViewport();
    Cinema_ClearMessageCount();
}

/* CCINEMA_UPDATESEQUENCE.CPP */

#include "Common/viewflags.h"
#include "Menu/track_angles.h"

/**
 * Starts the scene of the current cinema sequence once.
 *
 * @behavior Returns when the sequence already started. For a pending track it resets the lead player's controller motion and weapon spin, gathers the cameras' screen messages and frees the rumble nodes. A new target id other than the active one loads that target's level resources. It then records the track request state, marks the sequence started, clears the target id and copies the stored view rectangle into the first gameplay camera.
 */
void CCinema_EnterSequenceScene(void) {
    Vec3Words origin;
    struct GameplayCamera *camera;
    Player *player;
    Group *group;
    s32 target;
    s32 found;
    Shared_World *table;

    target = g_cinemaSequenceState->targetD8;
    if (g_cinemaSequenceState->sequenceStarted != 0) {
        return;
    }
    if (g_cinemaSequenceState->pending != 0) {
        group = &g_transientPlayerList;
        player = group->lead;
        if (player != 0) {
            Playerai_ResetControllerMotion(player);
            player->actorParts[1].pitch = 0.0f;
            player->actorParts[1].weaponSpin = 0.0f;
            player->actorParts[1].weaponReset = 0;
        }
        Gsky_ActivateAllMessagePools(group->members);
        Rumble_FreeAllPoolNodes(&g_controllerRumblePool);
    }
    if (target != -1) {
        table = &g_world;
        if (g_activeLinkSequenceId != target) {
            origin.w[0] = 0;
            origin.w[1] = 0;
            origin.w[2] = 0;
            found = Scene_FindNearestPlacedObject(table, &origin, target, &g_nearestPlacedObjectResult);
            g_activeActorKind = found;
            g_activeSequenceTargetFound.value = found != 0;
            Scene_LoadLevelResources(table, target, found != 0);
        }
    }
    g_cinemaSequenceState->noPendingTrackRequests = Track_HasNoTrackRequestItems();
    g_cinemaSequenceState->sequenceAdvanceRequested = 1;
    g_cinemaSequenceState->targetD8 = -1;
    g_cinemaSequenceState->sequenceStarted = 1;
    camera = g_gameplayCameraList.camera;
    if (camera != 0) {
        camera->viewWidth = g_cinemaSequenceState->loopBounds[1];
        camera->viewHeight = g_cinemaSequenceState->loopBounds[2];
        camera->viewLeft = g_cinemaSequenceState->loopBounds[3];
        camera->viewTop = g_cinemaSequenceState->loopBounds[4];
    }
}

/**
 * Loads the track the sequence state has pending and advances it one step.
 *
 * @behavior With resourceDC at -1 it does nothing. Otherwise it loads that track sequence and clears the id. An active unpaused sequence adds the scaled frame time, enters the scene past its start time and, past its clip end, wraps when looping or holds there. The track item events then run.
 * @return 1 when a pending track was processed, otherwise 0.
 */
s32 CCinema_ProcessPendingTrack(void) {
    s32 none;
    f32 value;
    f32 limit;
    Shared_MenuContext *record;

    none = -1;
    if (g_cinemaSequenceState->resourceDC == none) {
        return 0;
    }
    Track_LoadTrackSequence(g_cinemaSequenceState->resourceDC);
    g_cinemaSequenceState->resourceDC = none;
    if (Cinema_IsSequenceActive() != 0) {
        if (Cinema_GetPlaybackPauseState() != 0) {
            g_cinemaSequenceState->time20 = g_cinemaSequenceState->time;
        } else {
            record = g_cinemaSequenceState;
            record->time20 = *(volatile f32 *)&record->time;
            record->time += g_frameElapsedTime * g_cinemaSequenceTimeScale;
            if (record->start <= record->time) {
                CCinema_EnterSequenceScene();
            }
            value = g_cinemaSequenceState->time;
            limit = g_cinemaSequenceState->clipEnd;
            if (limit <= value) {
                if (g_cinemaSequenceState->loopBounds[0] == 1) {
                    g_cinemaSequenceState->time = value - limit;
                } else {
                    g_cinemaSequenceState->time = limit;
                    if (g_cinemaSequenceState->sequenceEndRequested != 0) {
                        g_cinemaSequenceState->state3C = 1;
                        g_cinemaSequenceState->sequenceEndRequested = 0;
                    }
                }
            }
        }
    }
    Menu_ProcessTrackItemEvents();
    return 1;
}

/**
 * Advances the current cinema sequence once per new frame.
 *
 * @behavior Returns when this frame was already updated. With no track to load it steps an active unpaused sequence and runs the track item events. A fade that drops below -0.5 closes the sequence and releases its resource. Otherwise a non-looping sequence with the game not busy or paused fires its completion callback past the end time and, past the clip end, releases its resource and fires its close callback. An active sequence sets the resource activity state to 10.
 * @note CCinema_ProcessPendingTrack is called again between the steps, so a track requested by a callback loads in the same frame.
 */
void CCinema_UpdateSequence(void) {
    Shared_MenuContext *record;
    f32 value;
    f32 limit;

    if (g_cinemaLastUpdatedFrame == g_gameFrameCounter) {
        return;
    }
    g_cinemaLastUpdatedFrame = g_gameFrameCounter;
    if (CCinema_ProcessPendingTrack() == 0) {
        if (Cinema_IsSequenceActive() != 0) {
            if (Cinema_GetPlaybackPauseState() != 0) {
                g_cinemaSequenceState->time20 = g_cinemaSequenceState->time;
            } else {
                record = g_cinemaSequenceState;
                record->time20 = *(volatile f32 *)&record->time;
                record->time += g_frameElapsedTime * 0.06666667f;
                if (record->start <= record->time) {
                    CCinema_EnterSequenceScene();
                }
                value = g_cinemaSequenceState->time;
                limit = g_cinemaSequenceState->clipEnd;
                if (limit <= value) {
                    if (g_cinemaSequenceState->loopBounds[0] == 1) {
                        g_cinemaSequenceState->time = value - limit;
                    } else {
                        g_cinemaSequenceState->time = limit;
                        if (g_cinemaSequenceState->sequenceEndRequested != 0) {
                            g_cinemaSequenceState->state3C = 1;
                            g_cinemaSequenceState->sequenceEndRequested = 0;
                        }
                    }
                }
            }
        }
        Menu_ProcessTrackItemEvents();
    }
    CCinema_ProcessPendingTrack();
    if (g_cinemaSequenceState->fadeRequested != 0 && (g_cinemaSequenceState->fade -= 2.0f * (g_frameElapsedTime * 0.06666667f)) < -0.5f) {
        g_cinemaSequenceState->fadeRequested = 0;
        g_cinemaSequenceState->fade = 0.0f;
        if (Cinema_IsSequenceActive() != 0) {
            Cinema_InitializeSequenceOnce(1);
            Cinema_CloseSequenceOnce();
            if (g_cinemaSequenceState->owner != 0) {
                Cache_ReleaseResource(0, g_cinemaSequenceState->owner);
            }
            g_cinemaSequenceState->owner = 0;
            g_cinemaSequenceState->resource = 0;
            g_cinemaSequenceState->active = 0;
            g_cinemaSequenceState->state3C = 0;
            g_cinemaSequenceState->fadeRequested = 0;
        }
        return;
    }
    CCinema_ProcessPendingTrack();
    if (Cinema_IsSequenceActive() != 0 && Cinema_GetPlaybackPauseState() == 0 && g_gameStateBlock.busy == 0 && g_gameStateBlock.paused == 0 &&
        g_cinemaSequenceState->loopBounds[0] == 0) {
        if (g_cinemaSequenceState->time >= g_cinemaSequenceState->end && g_cinemaSequenceState->initialized44 == 0) {
            Shared_MenuVoidCallback completion = g_cinemaSequenceState->callback10;

            if (completion != 0) {
                g_cinemaSequenceState->callback10 = 0;
                completion();
            }
            g_cinemaSequenceState->initialized44 = 1;
        }
        if (g_cinemaSequenceState->time >= g_cinemaSequenceState->clipEnd && g_cinemaSequenceState->closed == 0) {
            if (g_cinemaSequenceState->owner != 0) {
                Cache_ReleaseResource(0, g_cinemaSequenceState->owner);
            }
            {
                FuncPtr end = g_cinemaSequenceState->onClose;

                g_cinemaSequenceState->owner = 0;
                g_cinemaSequenceState->resource = 0;
                g_cinemaSequenceState->active = 0;
                g_cinemaSequenceState->state3C = 0;
                g_cinemaSequenceState->fadeRequested = 0;
                if (end != 0) {
                    g_cinemaSequenceState->onClose = 0;
/* The close callback is invoked without the cinema state. Both requesters pass none, so a
 * deferred close callback is never set here. */
                    end();
                }
            }
            g_cinemaSequenceState->closed = 1;
        }
    }
    CCinema_ProcessPendingTrack();
    if (g_cinemaSequenceState->active != 0) {
        Cache_SetResourceActivityState(10);
    }
}

/* CCINEMA_DRAWMESSAGES.CPP */

/**
 * Draws the queued cinema messages as centered lines of text.
 *
 * @behavior Draws nothing when no message is queued. Otherwise it sets up text rendering, sets the HUD text shadow offset to one pixel and draws the lines from y 180 on screens taller than 222 lines and y 110 otherwise, 26 scaled pixels apart. The first line and the later lines use different text scales. It changes the HUD text scale.
 */
void CCinema_DrawMessages(void)
{
  f32 messageScaleY;
  f32 screenScaleX;
  int unusedMessageIndex;
  f32 messageLineAdvance;
  f32 followingMessageScale;
  f32 messageDrawScale;
  f32 resolutionScale;
  f32 messageScaleX;
  s32 messageIndex;
  s32 messageY;
  s32 firstMessageIndex;
  s32 screenHeight;
  void *sequenceContext;
  if ((g_cinemaSequenceState->messageCount) > 0)
  {
    s32 messageLineHeight;
    s32 messageCenterX;
    messageLineHeight = 26;
    messageCenterX = g_hudReferenceViewportWidth / 2;
    OnScreen_SetupTextRendering();
    screenScaleX = (f32) (g_hudReferenceViewportWidth / 284);
    messageScaleY = (f32) (g_hudReferenceViewportHeight / 222);
    screenHeight = g_hudReferenceViewportHeight;
    if (screenHeight >= 223)
    {
      messageY = 180;
      resolutionScale = g_cinemaHighResolutionMessageScale;
      messageScaleX = screenScaleX * resolutionScale;
      messageScaleY *= resolutionScale;
    }
    else
    {
      messageY = 110;
      resolutionScale = g_cinemaLowResolutionMessageScale;
      messageScaleX = screenScaleX * resolutionScale;
      messageScaleY *= resolutionScale;
    }
    firstMessageIndex = 0;
    OnScreen_SetTextScale(messageScaleX, messageScaleY);
    sequenceContext = g_cinemaSequenceState;
    g_gameSession.hud.shadowX = 1;
    g_gameSession.hud.shadowY = 1;
    messageIndex = firstMessageIndex;
    if ((((Shared_MenuContext *)(sequenceContext))->messageCount) > firstMessageIndex)
    {
      unusedMessageIndex = 0;
      messageDrawScale = g_cinemaLeadMessageScale;
      followingMessageScale = g_cinemaFollowingMessageScale;
      do
      {
        Onscrn_DrawText(((Shared_MenuContext *)sequenceContext)->messages[messageIndex], messageCenterX, messageY, 0xFF, 1, 1, messageDrawScale, messageDrawScale);
        messageLineAdvance = ((f32) messageLineHeight) * messageScaleY;
        screenScaleX = (f32) (g_hudReferenceViewportWidth / 284);
        messageScaleY = ((f32) (g_hudReferenceViewportHeight / 222)) * followingMessageScale;
        messageY = (s32) (((f32) messageY) + messageLineAdvance);
        OnScreen_SetTextScale(screenScaleX * followingMessageScale, messageScaleY);
        messageIndex += 1;
      }
      while (messageIndex < ((Shared_MenuContext *)(sequenceContext = g_cinemaSequenceState))->messageCount);
    }
  }
}

/**
 * Requests a track and registers what to run when it is reached.
 *
 * @behavior Requests the track by key. When the sequence state then holds that key, it stores both callbacks for the track load to pick up. Otherwise it at once calls the context callback with the sequence state and then the completion callback, each when given.
 * @param requestId Track request key.
 * @param requestContextCallback Callback that takes the sequence state, or 0.
 * @param completionCallback Callback with no arguments, or 0.
 * @return The result of Track_RequestTrackByKey: the state's target id, or 0 when cinema playback is off.
 * @hazard A stored context callback becomes the close callback, which CCinema_UpdateSequence calls with no argument.
 */
s32 CCinema_RequestTrackWithCallbacks(s32 requestId, ContextCallback requestContextCallback, VoidCallback completionCallback) {
    s32 result;

    result = Track_RequestTrackByKey(requestId);
    if (g_cinemaSequenceState->requestE0 == requestId) {
        g_cinemaSequenceState->callbackE4 = requestContextCallback;
        g_cinemaSequenceState->callbackE8 = completionCallback;
    } else {
        if (requestContextCallback != 0) {
            requestContextCallback(g_cinemaSequenceState);
        }
        if (completionCallback != 0) {
            completionCallback();
        }
    }
    return result;
}

/* CCINEMA_PROCESSPENDINGTRACK_DATA.CPP */

const float k_CcinemaProcesspendingtrack[1] = {
    0.06666667f,
};
