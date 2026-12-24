#include "../../Include/VOICE_START_AND_PARAMETER_UPDATE_VIEWS.H"
#include "../../Include/Libultra/Audio/synthesizer.h"

/* alSynStartVoice_Alsynstartvoice.c */
/**
 * Queues the start of a wave table on the physical voice bound to a virtual voice.
 * @behavior Does nothing when the voice is unbound or no update record is free.
 * @param synth the synthesis driver
 * @param voice the virtual voice to start
 * @param waveTable the wave table to play
 */
void alSynStartVoice(ALSynth *synth, ALVoice *voice, ALWaveTable *waveTable) {
    s32 updateSampleTime;
    void *controlUpdate;
    void *voiceFilter;
    ALSetParam fn;

    if ((((ALVoice *)(voice))->pvoice) != 0) {
        controlUpdate = __allocParam();
        if (controlUpdate != 0) {
            updateSampleTime = (((struct ALSynth4C *)(synth))->paramSamples) + (((struct PVoice_s *) ((ALVoice *) voice)->pvoice)->offset);
            ((ALStartParam *)(controlUpdate))->type = AL_FILTER_START_VOICE;
            ((ALStartParam *)(controlUpdate))->wave = waveTable;
            ((ALStartParam *)(controlUpdate))->next = 0;
            ((ALStartParam *)(controlUpdate))->delta = updateSampleTime;
            ((ALStartParam *)(controlUpdate))->unity = ((ALVoice *)(voice))->unityPitch;
            voiceFilter = ((ALVoice *) voice)->pvoice->channelKnob;
            fn = ((ALFilter_s14 *)(voiceFilter))->setParam;
            fn(voiceFilter, AL_FILTER_ADD_UPDATE, controlUpdate);
        }
    }
}

/* 8025DE50_11.CPP */

/* 8025DE50_19.CPP */
/* 8025DE50_19.CPP */

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1)
/* Stale code jr ra; addiu sp,24; no instruction reads it. */
unsigned char g_alSynStartVoiceStaleCode[8] = { 0x03, 0xE0, 0x00, 0x08, 0x27, 0xBD, 0x00, 0x18 };
#endif

/* 8025DE50_9.CPP */
