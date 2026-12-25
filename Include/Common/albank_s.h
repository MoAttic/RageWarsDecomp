#ifndef COMMON_ALBANK_S_H
#define COMMON_ALBANK_S_H
#include "types.h"
#include "Common/runtime_declarations.h"


typedef signed int ( *Lane_ALOscUpdate)(void *, float *);


extern float g_sequenceInitialPitchBend;


typedef signed int ( *Lane_ALOscInit)(void * *, float *, unsigned char, unsigned char, unsigned char, unsigned char);


typedef void ( *Lane_ALOscStop)(void *);


extern float g_sequenceChannelInitialOscillatorValue;


#endif
