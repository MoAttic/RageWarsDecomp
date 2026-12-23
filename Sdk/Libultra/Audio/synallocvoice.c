#include "Common/alauxbus_s.h"
#include "Common/audio_voice_allocation.h"
#include "../../Include/Libultra/Audio/synthesizer.h"





s32 _allocatePVoice(void *synth, void **selectedVoice, s16 requestedPriority) {
    s16 lowestPriority;
    s32 voiceStolen;
    s32 stolenResultCopy;
    void *candidateVoice;

    lowestPriority = requestedPriority;
    candidateVoice = ((ALSynth4C *)synth)->pLameList.next;
    voiceStolen = 0;
    if ((candidateVoice != 0) || (candidateVoice = ((ALSynth4C *)synth)->pFreeList.next, (candidateVoice != 0))) {
        *selectedVoice = candidateVoice;
        alUnlink(candidateVoice);
        alLink(candidateVoice, &((ALSynth4C *)synth)->pAllocList.next);
    } else {
        candidateVoice = ((ALSynth4C *)synth)->pAllocList.next;
        stolenResultCopy = voiceStolen;
        if (candidateVoice != 0) {
            do {
                if ((lowestPriority >= ((ALVoice *)((struct PVoice_s *)candidateVoice)->vvoice)->priority) &&
                    (((struct PVoice_s *)candidateVoice)->offset == 0)) {
                    *selectedVoice = candidateVoice;
                    voiceStolen = 1;
                    lowestPriority = (s16)(u16)((ALVoice *)((struct PVoice_s *)candidateVoice)->vvoice)->priority;
                }
                candidateVoice = ((struct PVoice_s *)candidateVoice)->node.next;
                stolenResultCopy = voiceStolen;
            } while (candidateVoice != 0);
        }
    }
    return voiceStolen;
}

