#include "Common/audio_voice_allocation.h"





void alSndpStop(ALSndPlayer *soundPlayer) {
    s32 soundStateBase;
    ALSndpEvent stopEvent;

    soundStateBase = ((SoundPlayerEventStateView *)soundPlayer)->eventTime;
    stopEvent.common.type = 1;
    stopEvent.common.state = (void *)(soundStateBase + (((SoundPlayerEventStateView *)soundPlayer)->frameSampleCount * 0x30));
    alEvtqPostEvent(&((SoundPlayerEventStateView *)soundPlayer)->events, &stopEvent, 0);
}

