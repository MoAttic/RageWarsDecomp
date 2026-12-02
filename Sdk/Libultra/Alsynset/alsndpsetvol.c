#include "Common/contreadformat.h"

void alSndpSetSound(ALSndPlayer *soundPlayer, s16 soundId) {
    soundPlayer->target = (s32) soundId;
}


void alSndpSetVol(ALSndPlayer *soundPlayer, s16 eventVolume) {
    union ALSndpEventhandleEvent p;
    s32 acc;

    acc = (s32)soundPlayer->sndState;
    p.vol.type = 3;
    acc += soundPlayer->target * 0x30;
    p.vol.vol = eventVolume;
    p.vol.state = (struct ALSoundStatehandleEvent *)acc;
    alEvtqPostEvent(&soundPlayer->evtq, (s16 *)&p, 0);
}

