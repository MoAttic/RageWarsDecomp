#include "../../Include/VOICE_START_AND_PARAMETER_UPDATE_VIEWS.H"
#include "../../Include/Libultra/Audio/synthesizer.h"












/**
 * Queues a volume ramp on the physical voice bound to a virtual voice.
 * @behavior Does nothing when the voice is unbound or no update record is free.
 * @param synth the synthesis driver
 * @param voice the virtual voice to change
 * @param targetVolume volume to ramp to
 * @param rampTime ramp length in microseconds
 */
void alSynSetVol(ALSynth *synth, ALVoice *voice, s16 targetVolume, ALMicroTime rampTime) {
    s32 updateSampleTime;
    void *controlUpdate;
    void *voiceFilter;
    ALSetParam fn;

    if ((((ALVoice *)(voice))->pvoice) != 0) {
        controlUpdate = __allocParam();
        if (controlUpdate != 0) {
            updateSampleTime = (((struct ALSynth4C *)(synth))->paramSamples) + (((struct PVoice_s *) ((ALVoice *) voice)->pvoice)->offset);
            ((ALParam_s *)(controlUpdate))->type = AL_FILTER_SET_VOLUME;
            ((ALParam_s *)(controlUpdate))->data.i = (s32) targetVolume;
            ((ALParam_s *)(controlUpdate))->delta = updateSampleTime;
            ((ALParam_s *)(controlUpdate))->moredata.i = _timeToSamples(synth, rampTime);
            ((ALParam_s *)(controlUpdate))->next = 0;
            voiceFilter = ((ALVoice *) voice)->pvoice->channelKnob;
            fn = ((ALFilter_s14 *)(voiceFilter))->setParam;
            fn(voiceFilter, AL_FILTER_ADD_UPDATE, controlUpdate);
        }
    }
}

