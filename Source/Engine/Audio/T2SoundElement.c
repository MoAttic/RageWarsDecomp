#include "Common/game_session.h"
#include "Engine/Audio/T2SoundElement.h"
#include "Texture/sound_updateaudiocontext.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"

/* T2SOUNDELEMENT.CPP */

/**
 * Calls Sound_InitializeContext with &g_soundElementContext as its argument.
 *
 * @behavior Calls Sound_InitializeContext on the global context.
 */
void SoundElement_InitializeContext(void) {
    Sound_InitializeContext(&g_soundElementContext);
}

/**
 * Plays a sound at a position through the global context.
 *
 * @behavior Returns -1 while the session blocks transitions, otherwise plays the sound at the position.
 * @param track Sound id.
 * @param soundPosition Sound position.
 * @param position Spatial mode.
 * @param ownerId Owner key.
 * @return The play id, or -1.
 */
s32 SoundElement_PlaySoundAtPosition(s16 track, CVector3 soundPosition, s32 position, s32 ownerId) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Sound_PlaySoundAtPosition(&g_soundElementContext, track, soundPosition, position, ownerId);
}

/**
 * Plays a sound at a position with a volume scale.
 *
 * @behavior Returns -1 while the session blocks transitions, otherwise plays the sound with the scale.
 * @param trackId Sound id.
 * @param soundPosition Sound position.
 * @param spatialMode Spatial mode.
 * @param ownerId Owner key.
 * @param playbackScale Volume scale.
 * @return The play id, or -1.
 */
s32 SoundElement_PlayPositionedSoundWithScale(s32 trackId, CVector3 soundPosition, s32 spatialMode, s32 ownerId, f32 playbackScale) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Audio_PlayPositionedSoundWithScale(&g_soundElementContext, (s16)trackId, soundPosition, spatialMode, ownerId, playbackScale);
}

/**
 * Plays a sound without position at the origin.
 *
 * @behavior Returns -1 while the session blocks transitions. Otherwise it sets the voice mix value to 1, plays
 *    the sound at the zero vector and restores the previous mix value.
 * @param track Sound id.
 * @return The play id, or -1.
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
 * Plays an instrument sound at a position.
 *
 * @behavior Returns -1 while the session blocks transitions, otherwise plays the instrument.
 * @param index Instrument index.
 * @param position Sound position.
 * @param voiceParameter Spatial mode for the voices.
 * @return The play id, or -1.
 */
s32 SoundElement_PlayInstrumentAtPosition(s32 index, CVector3 position, s32 voiceParameter) {
    if (g_gameSession.transitionBlocked != 0) {
        return -1;
    }
    return Sound_PlayInstrumentAtPosition(&g_soundElementContext, index, position, voiceParameter);
}

/**
 * Plays an instrument at the origin.
 *
 * @behavior Returns -1 while the session blocks transitions. Otherwise it sets the voice mix value to 1, plays
 *    the instrument at the zero vector and restores the previous mix value.
 * @param index Instrument index.
 * @return The play id, or -1.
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

/* Return the existing owner-count result to callers that test it. */
/**
 * Counts the voices of an owner.
 *
 * @behavior Counts the voices that belong to the owner in the global context.
 * @param owner Owner key.
 * @return The number of voices.
 */
s32 SoundElement_CountOwnerVoices(s32 owner)
{
    return Audio_CountSoundVoices((char *)&g_soundElementContext, owner);
}

/**
 * Plays a dialog group.
 *
 * @behavior Does nothing while the session blocks transitions, otherwise starts the group.
 * @param callback Dialog group id.
 */
void SoundElement_PlayDialogGroup(s32 callback) {
    if (g_gameSession.transitionBlocked == 0) {
        Audio_PlayDialogGroup(&g_soundElementContext, callback);
    }
}

/**
 * Stops the dialog.
 *
 * @behavior Stops the dialog player of the global context.
 */
void SoundElement_StopDialog(void) {
    Audio_StopContextDialog((intptr_t) &g_soundElementContext);
}

/**
 * Stops the sounds of an identifier.
 *
 * @behavior Stops every voice and pending sound with the id in the global context.
 * @param soundId Sound identifier.
 */
void SoundElement_StopSoundsByIdentifier(s32 soundId) {
    Sound_StopSoundsByIdentifier(&g_soundElementContext, soundId);
}

/**
 * Stops the audio with a key.
 *
 * @behavior Stops the voices and pending sounds with the key.
 * @param matchingKey Key to match.
 */
void SoundElement_StopAudioByKey(s32 matchingKey) {
    Audio_StopAudioByKey(&g_soundElementContext, matchingKey);
}

/**
 * Stops the audio with a secondary key.
 *
 * @behavior Stops the voices with the secondary key.
 * @param matchingValue Secondary key to match.
 */
void SoundElement_StopAudioBySecondaryValue(s32 matchingValue) {
    Audio_StopAudioBySecondaryValue(&g_soundElementContext, matchingValue);
}

/**
 * Stops the audio that matches flags.
 *
 * @behavior Stops the voices whose flags intersect the mask.
 * @param matchingFlags Flag mask.
 */
void SoundElement_StopAudioByMask(s32 matchingFlags) {
    Audio_StopAudioByMask(&g_soundElementContext, matchingFlags);
}

/**
 * Stops all audio except a key.
 *
 * @behavior Stops every voice without the key and the dialog.
 * @param retainedKey Key to keep.
 */
void SoundElement_StopAudioExceptKey(s32 retainedKey) {
    Audio_StopAudioExceptKey(&g_soundElementContext, retainedKey);
}

/**
 * Runs the per-frame update of the global audio context.
 *
 * @behavior Calls Sound_UpdateAudioContext.
 */
void SoundElement_UpdateContext(void) {
    Sound_UpdateAudioContext(&g_soundElementContext);
}

/* SOUND_CONTEXT_CONTROL.CPP */

struct AudioLevelSettingView; void Audio_SetClampedAudioLevel(struct AudioLevelSettingView *obj, float value);

/**
 * Sets the repeating track sound.
 *
 * @behavior Stores the track id and enables periodic sound when it is not zero, or disables periodic sound when
 *    it is zero.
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
 * Sets the voice mix value.
 *
 * @behavior Stores the value in the global context.
 * @param mixValue Mix value.
 */
void SoundElement_SetVoiceMixValue(s32 mixValue) {
    Audio_SetVoiceMixValue(&g_soundElementContext, mixValue);
}

/**
 * Returns whether music playback is enabled.
 *
 * @behavior Returns the global music playback flag.
 * @return Nonzero when music is enabled.
 */
int SoundElement_GetMusicPlaybackEnabled(void) {
    return g_musicPlaybackEnabled;
}

/**
 * Enables or disables music playback.
 *
 * @behavior Does nothing while the session blocks transitions or the value is unchanged. It stores the value
 *    and fades the music out when it is turned off.
 * @param a Nonzero to enable.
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
 * Fades out the music.
 *
 * @behavior Fades out the music of the global context.
 */
void SoundElement_FadeOutMusic(void) {
    Audio_FadeOutContextMusic((intptr_t) &g_soundElementContext);
}

/**
 * Stops the music.
 *
 * @behavior Stops the music of the global context.
 */
void SoundElement_StopMusic(void) {
    Audio_StopContextMusic((intptr_t) &g_soundElementContext);
}

/**
 * Turns on the music gain override.
 *
 * @behavior Enables the override on the global context.
 */
void SoundElement_EnableMusicGainOverride(void) {
    Audio_EnableContextMusicGainOverride((intptr_t) &g_soundElementContext);
}

/**
 * Turns off the music gain override.
 *
 * @behavior Disables the override on the global context.
 */
void SoundElement_DisableMusicGainOverride(void) {
    Audio_DisableContextMusicGainOverride((intptr_t) &g_soundElementContext);
}

/**
 * Disables the periodic sound.
 *
 * @behavior Sets the periodic sound flag of the global context to 0.
 */
void SoundElement_DisablePeriodicSound(void) {
    Audio_SetPeriodicSoundEnabled(&g_soundElementContext, 0);
}

/**
 * Enables the periodic sound.
 *
 * @behavior Sets the periodic sound flag of the global context to 1.
 */
void SoundElement_EnablePeriodicSound(void) {
    Audio_SetPeriodicSoundEnabled(&g_soundElementContext, 1);
}

/**
 * Sets the listener camera.
 *
 * @behavior Stores the camera in the global context.
 * @param listenerCameraAddress Camera address.
 */
void SoundElement_SetListenerCamera(s32 listenerCameraAddress) {
    Audio_SetListenerCamera(&g_soundElementContext, listenerCameraAddress);
}

/**
 * Enables or disables music gain scaling.
 *
 * @behavior Stores the flag in the global context.
 * @param enabled Nonzero to enable.
 */
void SoundElement_SetMusicGainScalingEnabled(s32 enabled) {
    Audio_SetMusicGainScalingEnabled(&g_soundElementContext, enabled);
}

/**
 * Sets the clamped audio level.
 *
 * @behavior Stores the level in the global context after clamping it to the maximum.
 * @param level Level value.
 */
void SoundElement_SetClampedAudioLevel(f32 level) {
    Audio_SetClampedAudioLevel(&g_soundElementContext, level);
}

/**
 * Clears the voice flags.
 *
 * @behavior Clears the flag word of every voice of the global context.
 */
void SoundElement_ClearVoiceFlags(void) {
    Audio_ClearContextVoiceFlags((intptr_t) &g_soundElementContext);
}

/**
 * Takes the audio context lock.
 *
 * @behavior Takes the lock of the global context.
 */
void SoundElement_AcquireContextLock(void) {
    Sound_AcquireContextLock(&g_soundElementContext);
}

/**
 * Releases the audio context lock.
 *
 * @behavior Releases the lock of the global context.
 */
void SoundElement_ReleaseContextLock(void) {
    Sound_ReleaseContextLock(&g_soundElementContext);
}

struct GameAudioContext;

/**
 * Tests whether a sound with a key is playing or pending.
 *
 * @behavior Asks the global context whether a voice or pending sound has the key.
 * @param wantedKey Key to find.
 * @return Nonzero when found.
 */
s32 SoundElement_HasActiveOrPendingSound(s32 wantedKey) {
    return Sound_HasActiveOrPendingSound(&g_soundElementContext, wantedKey);
}
