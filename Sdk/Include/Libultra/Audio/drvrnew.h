#ifndef LIBULTRA_AUDIO_DRVRNEW_H
#define LIBULTRA_AUDIO_DRVRNEW_H
/**
 * Initialises the common filter header.
 * @behavior MUST clear the source and the buffer pointers.
 * @param filterStorage filter to initialise
 * @param handler pull handler
 * @param setParam parameter handler
 * @param filterType filter kind
 */
void alFilterNew(void *filterStorage, void *handler, void *setParam, int filterType);
struct ALEnvMixer;
void alEnvmixerNew(struct ALEnvMixer *envelopeMixer, ALHeap *heap);
struct ALFx;
void alFxNew(struct ALFx *r, ALSynConfig *c, ALHeap *hp);
struct ALResampler_s;
void alResampleNew(struct ALResampler_s *resampler, s32 heap);
#endif
