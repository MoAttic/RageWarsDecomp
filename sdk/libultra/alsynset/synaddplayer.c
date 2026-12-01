#include "Common/audio_voice_allocation.h"
#include "../../include/libultra/audio/synthesizer.h"
#include "../../include/libultra/audio/synallocvoice.h"


/* alSynAllocVoice, drafted from ultralib src/audio/synallocvoice.c: initialises a virtual voice from
   its config and binds it to a physical voice; a stolen physical voice is ramped to silence and
   stopped through two parameter updates on its channel filter. Returns whether one was bound. */

















 /* _allocatePVoice */

void alSynAddPlayer(ALSynth *synth, ALPlayer *audioPlayer) {
    s32 savedInterruptMask;
    savedInterruptMask = osSetIntMask(1);
    (((ALPlayer_s14 *)audioPlayer)->samplesLeft) = (s32) (((ALSynth4C *)synth)->curSamples);
    (((ALPlayer_s14 *)audioPlayer)->next) = (((ALSynth4C *)synth)->head);
    (((ALSynth4C *)synth)->head) = (ALPlayer_s14 *)audioPlayer;
    osSetIntMask(savedInterruptMask);
}

                 /* __allocParam */

s32 alSynAllocVoice(ALSynth *synth, ALVoice *voice, ALVoiceConfig *vc)
{
    ALSynth4C *drvr = (ALSynth4C *)synth;
    AudioAllocatedPhysicalVoiceView *pvoice = 0;
    AudioVoiceChannelFilterView *f;
    AudioVoiceAllocationUpdate *update;
    s32 stolen;

    voice->priority = vc->priority;
    voice->unityPitch = vc->unityPitch;
    voice->table = 0;
    voice->fxBus = vc->fxBus;
    voice->state = 0;
    voice->pvoice = 0;

    stolen = _allocatePVoice(drvr, &pvoice, vc->priority);

    if (pvoice) {
        f = pvoice->channelKnob;

        if (stolen) {
            pvoice->offset = 512;
            pvoice->vvoice->pvoice = 0;

            update = __allocParam();
            update->delta = drvr->paramSamples;
            update->type = AL_FILTER_SET_VOLUME; /* AL_FILTER_SET_VOLUME */
            update->data.i = 0;
            update->moredata.i = pvoice->offset - 64;
            (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update); /* AL_FILTER_ADD_UPDATE */

            update = __allocParam();
            if (update) {
                update->delta = drvr->paramSamples + pvoice->offset;
                update->type = AL_FILTER_STOP_VOICE; /* AL_FILTER_STOP_VOICE */
                update->next = 0;
                (*f->setParam)(f, AL_FILTER_ADD_UPDATE, update);
            } else {
            }
        } else {
            pvoice->offset = 0;
        }

        pvoice->vvoice = voice;
        voice->pvoice = pvoice;
    }

    return (pvoice != 0);
}
