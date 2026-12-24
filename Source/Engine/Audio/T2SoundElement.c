#include "Common/game_session.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Texture/sound_updateaudiocontext.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"

/* T2SOUNDELEMENT.CPP */

/**
 * Brings up the game's single audio context and the audio system behind it.
 *
 * @behavior Passes the global context to Sound_InitializeContext, which sets up the lock, heap, synthesizer and
 *    sound player, loads the sound tables and marks audio as initialized.
 */
void SoundElement_InitializeContext(void) {
    Sound_InitializeContext(&g_soundElementContext);
}

/**
 * Plays a game sound at a world position, unless the session is blocking transitions.
 *
 * @behavior When blocked nothing plays. Otherwise it plays the sound on the global context, which takes a new
 *    play id and starts or queues the sound's voices.
 * @param track Sound id.
 * @param soundPosition Starting world position.
 * @param position Address of a CVector3 the voices follow, or 0 to stay at soundPosition.
 * @param ownerId Owner key later matched by StopAudioBySecondaryValue, or -1 for none.
 * @return The play id, or -1 when nothing plays.
 * @hazard A followed position address MUST stay valid while the sound plays.
 */
s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Sound_PlaySoundAtPosition(&g_soundElementContext, track, soundPosition, position, ownerId);
}

/**
 * Plays a game sound at a world position with its own volume scale.
 *
 * @behavior When the session blocks transitions nothing plays. Otherwise it plays on the global context with the
 *    gain scale set to playbackScale for the call, then restored.
 * @param trackId Sound id, truncated to 16 bits.
 * @param soundPosition Starting world position.
 * @param spatialMode Address of a CVector3 the voices follow, or 0.
 * @param ownerId Owner key, or -1 for none.
 * @param playbackScale Volume scale of this sound.
 * @return The play id, or -1 when nothing plays.
 * @hazard A followed position address MUST stay valid while the sound plays.
 */
s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Audio_PlayPositionedSoundWithScale(&g_soundElementContext, (s16)trackId, soundPosition, spatialMode, ownerId, playbackScale);
}

/**
 * Plays a sound at the origin, following nothing and with no owner, as used for interface cues.
 *
 * @behavior When the session blocks transitions nothing plays. Otherwise it sets the voice mix value to 1 for
 *    the call, plays the sound at the zero vector and restores the previous value.
 * @param track Sound id, truncated to 16 bits.
 * @return The play id, or -1 when nothing plays.
 */
s32 SoundElement_PlayFlatSound(s32 track) {
    s32 playbackResult;
    s32 previousMixValue;

    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    {
        CVector3 vec;
        register f32 zero = 0.0f;

        vec.z = zero;
        vec.y = zero;
        vec.x = zero;
        previousMixValue = Audio_GetVoiceMixValue(&g_soundElementContext);
        Audio_SetVoiceMixValue(&g_soundElementContext, 1);
        playbackResult = Sound_PlaySoundAtPosition(&g_soundElementContext, (s16)track, vec, 0, -1);
        Audio_SetVoiceMixValue(&g_soundElementContext, previousMixValue);
    }
    return playbackResult;
}

/**
 * Plays an entry of the instrument table at a world position.
 *
 * @behavior When the session blocks transitions nothing plays. Otherwise it plays the instrument's voices on
 *    the global context.
 * @param index Instrument index.
 * @param position Starting world position.
 * @param voiceParameter Address of a CVector3 the voices follow, or 0.
 * @return The play id, or -1 when blocked, out of range or the entry has no voices.
 * @hazard A followed position address MUST stay valid while the sound plays.
 */
s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Sound_PlayInstrumentAtPosition(&g_soundElementContext, index, position, voiceParameter);
}

/**
 * Plays an instrument table entry at the origin, following nothing.
 *
 * @behavior When the session blocks transitions nothing plays. Otherwise it sets the voice mix value to 1 for
 *    the call, plays the instrument at the zero vector and restores the previous value.
 * @param index Instrument index.
 * @return The play id, or -1 when blocked, out of range or the entry has no voices.
 */
int SoundElement_PlayFlatInstrument(int index) {
    int playbackResult;
    int previousMixValue;

    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    {
        CVector3 vec;
        register float zero = (float)0;

        vec.z = zero;
        vec.y = zero;
        vec.x = zero;
        previousMixValue = Audio_GetVoiceMixValue(&g_soundElementContext);
        Audio_SetVoiceMixValue(&g_soundElementContext, 1);
        playbackResult = Sound_PlayInstrumentAtPosition(&g_soundElementContext, index, vec, 0);
        Audio_SetVoiceMixValue(&g_soundElementContext, previousMixValue);
    }
    return playbackResult;
}

/**
 * Counts the voices still carrying a play id, so a caller can tell when a sound has ended.
 *
 * @behavior Under the context lock it counts matching voice slots of the global context.
 * @param owner Play id returned when the sound was started.
 * @return The number of matching voices.
 */
s32 SoundElement_CountOwnerVoices(s32 owner)
{
    return Audio_CountSoundVoices((char *)&g_soundElementContext, owner);
}

/**
 * Requests a spoken line from a dialog group, unless the session is blocking transitions.
 *
 * @behavior Asks the global context's dialog player for a random song of the group at the dialog volume, capped
 *    at 1.
 * @param callback Dialog group id.
 */
void SoundElement_PlayDialogGroup(s32 callback) {
    if (g_gameSession.transitionBlocked == 0) {
        Audio_PlayDialogGroup(&g_soundElementContext, callback);
    }
}

/**
 * Silences the dialog line that is playing.
 *
 * @behavior Stops the dialog player's sound on the global context under its lock. A pending group is kept and
 *    MAY start again.
 */
void SoundElement_StopDialog(void) {
    Audio_StopContextDialog((intptr_t) &g_soundElementContext);
}

/**
 * Stops one started sound by its play id.
 *
 * @behavior Recycles pending sounds and stops the voices of the global context that carry the id. An id of -1
 *    does nothing.
 * @param soundId Play id returned when the sound was started.
 */
void SoundElement_StopSoundsByIdentifier(s32 soundId) {
    Sound_StopSoundsByIdentifier(&g_soundElementContext, soundId);
}

/**
 * Stops every playing or pending instance of a sound.
 *
 * @behavior Under the context lock it stops the matching voices and recycles the matching pending sounds.
 * @param matchingKey Sound id to stop.
 */
void SoundElement_StopAudioByKey(s32 matchingKey) {
    Audio_StopAudioByKey(&g_soundElementContext, matchingKey);
}

/**
 * Stops the sounds started for an owner, for use before the owner goes away.
 *
 * @behavior Under the context lock it stops the matching voices and recycles the matching pending sounds.
 * @param matchingValue Owner key given when the sounds were started.
 */
void SoundElement_StopAudioBySecondaryValue(s32 matchingValue) {
    Audio_StopAudioBySecondaryValue(&g_soundElementContext, matchingValue);
}

/**
 * Stops the sounds of whole categories selected by their voice flags.
 *
 * @behavior Under the context lock it stops voices whose flags intersect the mask and recycles the matching
 *    pending sounds.
 * @param matchingFlags Flag mask.
 */
void SoundElement_StopAudioByMask(s32 matchingFlags) {
    Audio_StopAudioByMask(&g_soundElementContext, matchingFlags);
}

/**
 * Silences all effects and dialog, optionally sparing one sound.
 *
 * @behavior Under the context lock it stops every voice and pending sound whose sound id differs from the key,
 *    then the dialog player.
 * @param retainedKey Sound id to keep, or -1 to stop everything.
 */
void SoundElement_StopAudioExceptKey(s32 retainedKey) {
    Audio_StopAudioExceptKey(&g_soundElementContext, retainedKey);
}

/**
 * Runs the per-frame upkeep of the game's audio.
 *
 * @behavior Calls Sound_UpdateAudioContext on the global context: volume settings, voices, pending sounds,
 *    dialog, music and the periodic track sound, and advances its frame counter.
 */
void SoundElement_UpdateContext(void) {
    Sound_UpdateAudioContext(&g_soundElementContext);
}

/* SOUND_CONTEXT_CONTROL.CPP */

void Audio_SetClampedAudioLevel(struct GameAudioContext *obj, float value);

/**
 * Chooses the ambient track sound that repeats at the listener, or turns it off.
 *
 * @behavior Stores the sound id in the global context and enables periodic playback when it is nonzero,
 *    otherwise disables it.
 * @param trackId Track sound id, 0 for none.
 */
void SoundElement_SetTrackAndPeriodicPlayback(int trackId)
{
    int hasTrack;
    hasTrack = trackId != 0;
    g_soundElementContext.track = (s32) trackId;
    if (hasTrack)
    {
        if (1)
        {
            SoundElement_EnablePeriodicSound();
        }
        return;
    }
    SoundElement_DisablePeriodicSound();
}

/**
 * Sets the mix value that newly queued sounds take from the global context.
 *
 * @behavior Stores the value in the context; sounds queued afterwards copy it.
 * @param mixValue Mix value; the game passes 0 or 1.
 */
void SoundElement_SetVoiceMixValue(s32 mixValue) {
    Audio_SetVoiceMixValue(&g_soundElementContext, mixValue);
}

/**
 * Gets the music sequence the game has asked for, which doubles as its music on/off state.
 *
 * @behavior Returns the global requested sequence word of the audio context's music state. No side effects.
 * @return The sequence number, 0 after a fade-out, or -1 after music was stopped.
 */
int SoundElement_GetMusicPlaybackEnabled(void) {
    return g_musicPlaybackEnabled;
}

/**
 * Requests a music sequence, or fades the music out.
 *
 * @behavior Does nothing while the session blocks transitions or the value is unchanged. Otherwise it stores
 *    the requested sequence, which the sequencer picks up on a later frame, and for 0 starts a fade-out.
 * @param a Music sequence number; 0 for none.
 */
void SoundElement_SetMusicPlaybackEnabled(s32 a) {
    if (g_gameSession.transitionBlocked == 0) {
        s32 *p = &g_musicPlaybackEnabled;
        if (*p != a) {
            *p = a;
            if (a == 0) {
                SoundElement_FadeOutMusic();
            }
        }
    }
}

/**
 * Lets the current music die away.
 *
 * @behavior Starts the fade-out of the global context's music, which also clears the requested sequence.
 */
void SoundElement_FadeOutMusic(void) {
    Audio_FadeOutContextMusic((intptr_t) &g_soundElementContext);
}

/**
 * Cuts the music off at once.
 *
 * @behavior Stops the sequence player of the global context's music and sets the requested sequence to -1.
 */
void SoundElement_StopMusic(void) {
    Audio_StopContextMusic((intptr_t) &g_soundElementContext);
}

/**
 * Ducks the music to silence without stopping it.
 *
 * @behavior Turns on the gain override of the global context's music with a target gain of 0.
 */
void SoundElement_EnableMusicGainOverride(void) {
    Audio_EnableContextMusicGainOverride((intptr_t) &g_soundElementContext);
}

/**
 * Lifts the music ducking.
 *
 * @behavior Clears the gain override of the global context's music and restores the default target gain.
 */
void SoundElement_DisableMusicGainOverride(void) {
    Audio_DisableContextMusicGainOverride((intptr_t) &g_soundElementContext);
}

/**
 * Stops the track sound from repeating.
 *
 * @behavior Clears the periodic (spatial audio) enable of the global context.
 */
void SoundElement_DisablePeriodicSound(void) {
    Audio_SetPeriodicSoundEnabled(&g_soundElementContext, 0);
}

/**
 * Lets the track sound repeat.
 *
 * @behavior Sets the periodic (spatial audio) enable of the global context.
 */
void SoundElement_EnablePeriodicSound(void) {
    Audio_SetPeriodicSoundEnabled(&g_soundElementContext, 1);
}

/**
 * Sets the camera that positional sound is heard from.
 *
 * @behavior Stores the camera address in the global context. Starting and updating voices overwrite it with the
 *    camera nearest the sound.
 * @param listenerCameraAddress Address of a gameplay camera.
 * @hazard The context keeps the address; the camera MUST outlive its use.
 */
void SoundElement_SetListenerCamera(s32 listenerCameraAddress) {
    Audio_SetListenerCamera(&g_soundElementContext, listenerCameraAddress);
}

/**
 * Turns the halving of effect volume, meant for dialog, on or off.
 *
 * @behavior Stores the flag in the global context; while set, voices that allow gain scaling play at half
 *    volume.
 * @param enabled Nonzero to enable.
 */
void SoundElement_SetMusicGainScalingEnabled(s32 enabled) {
    Audio_SetMusicGainScalingEnabled(&g_soundElementContext, enabled);
}

/**
 * Sets the extra effect (reverb) mix applied to voices.
 *
 * @behavior Clamps the level between 0 and the maximum and stores it, scaled to mixer units, as the global
 *    context's effect mix offset.
 * @param level Effect mix level.
 */
void SoundElement_SetClampedAudioLevel(f32 level) {
    Audio_SetClampedAudioLevel(&g_soundElementContext, level);
}

/**
 * Detaches every voice from the position it follows.
 *
 * @behavior Clears the tracked position address of all 17 voice slots of the global context; sounds play on
 *    where they are.
 */
void SoundElement_ClearVoiceFlags(void) {
    Audio_ClearContextVoiceFlags((intptr_t) &g_soundElementContext);
}

/**
 * Holds off other users of the audio context.
 *
 * @behavior Takes the global context's counted lock, blocking while another user holds it. Each call MUST be
 *    paired with SoundElement_ReleaseContextLock.
 */
void SoundElement_AcquireContextLock(void) {
    Sound_AcquireContextLock(&g_soundElementContext);
}

/**
 * Gives the audio context back after SoundElement_AcquireContextLock.
 *
 * @behavior Lowers the lock count of the global context and wakes the next waiter, if any.
 */
void SoundElement_ReleaseContextLock(void) {
    Sound_ReleaseContextLock(&g_soundElementContext);
}

struct GameAudioContext;

/**
 * Tells whether a sound is already playing or waiting, to avoid stacking it.
 *
 * @behavior Under the context lock it searches the global context's voices and pending sounds.
 * @param wantedKey Sound id to find.
 * @return 1 when found, otherwise 0.
 */
s32 SoundElement_HasActiveOrPendingSound(s32 wantedKey) {
    return Sound_HasActiveOrPendingSound(&g_soundElementContext, wantedKey);
}
