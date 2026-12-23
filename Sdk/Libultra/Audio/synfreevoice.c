#include "Common/audio_voice_allocation.h"
#include "../../Include/Libultra/Audio/synthesizer.h"












void alSynFreeVoice(ALSynth *synth, ALVoice *voice) {
    void *controlUpdate;
    void *voiceFilter;
    ALSetParam fn;
    s32 updateSampleTime;

    if ((((ALVoice *)(voice))->pvoice) != 0) {
        if ((((struct PVoice_s *) ((ALVoice *) voice)->pvoice)->offset) != 0) {
            controlUpdate = __allocParam();
            if (controlUpdate != 0) {
                updateSampleTime = (((struct ALSynth4C *)(synth))->paramSamples) + (((struct PVoice_s *) ((ALVoice *) voice)->pvoice)->offset);
                ((AudioVoiceAllocationUpdate *)(controlUpdate))->type = AL_FILTER_FREE_VOICE;
                ((AudioVoiceAllocationUpdate *)(controlUpdate))->delta = updateSampleTime;
                ((AudioVoiceAllocationUpdate *)(controlUpdate))->data.i = (s32)((ALVoice *)(voice))->pvoice;
                voiceFilter = ((ALVoice *) voice)->pvoice->channelKnob;
                fn = ((ALFilter_s14 *)(voiceFilter))->setParam;
                fn(voiceFilter, AL_FILTER_ADD_UPDATE, controlUpdate);
                ((ALVoice *)(voice))->pvoice = 0;
            }
        } else {
            _freePVoice((s32) synth, ((ALVoice *)(voice))->pvoice);
            ((ALVoice *)(voice))->pvoice = 0;
        }
    }
}
