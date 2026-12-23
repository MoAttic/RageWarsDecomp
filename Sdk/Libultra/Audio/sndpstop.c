#include "Common/audio_voice_allocation.h"





void alSndpStop(ALSndPlayer *soundPlayer) {
    s32 soundStateBase;
    ALSndpEvent stopEvent;

    soundStateBase = (s32)soundPlayer->sndState;
    stopEvent.common.type = 1;
    stopEvent.common.state = (void *)(soundStateBase + (soundPlayer->target * 0x30));
    alEvtqPostEvent(&soundPlayer->evtq, &stopEvent, 0);
}

