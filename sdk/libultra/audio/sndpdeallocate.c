#include "Ui/Tsmos/Screens/pakinterfacescreen.h"

void alSndpDeallocate(ALSndPlayer *a, ALSndId b) {
    void *soundState;
    soundState = (void *)((u32)(b * 0x30) + (u32)a->sndState);
    if ((((ALSoundState *) ((s8 *) soundState))->state) == 0) {
        (((ALSoundState *) ((s8 *) soundState))->sound) = 0;
        if ((((ALSndPlayer *) ((s8 *) a))->target) == b) {
            (((ALSndPlayer *) ((s8 *) a))->target) = -1;
        }
    }
}

