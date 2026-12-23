#ifndef COMMON_ALBANK_S_H
#define COMMON_ALBANK_S_H
#include "types.h"
#include "Common/runtime_declarations.h"
/* Relocated bank-file header read by the sound context initializer. */










































typedef signed int ( *Lane_ALOscUpdate)(void *, float *);





extern float g_sequenceInitialPitchBend;










struct SeqplayerVoiceEvent;
/**
 * @behavior Voice event queued by the sequence player. Holds the event type and the object it applies to.
 */
struct SeqplayerVoiceEvent {
    s16 type;
    s16 pad;
    void *object;
    s32 unused;
};






typedef signed int ( *Lane_ALOscInit)(void * *, float *, unsigned char, unsigned char, unsigned char, unsigned char);



struct SeqplayerVoiceEvent;
typedef struct SeqplayerVoiceEvent SeqplayerVoiceEvent;


typedef void ( *Lane_ALOscStop)(void *);





































extern float g_sequenceChannelInitialOscillatorValue;


#endif
