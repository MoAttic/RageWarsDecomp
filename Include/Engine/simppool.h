#ifndef ENGINE_SIMPPOOL_H
#define ENGINE_SIMPPOOL_H
#include "types.h"
struct SequencePromptRequestView;
extern s32 Simppool_CheckSequencePromptRequest(struct SequencePromptRequestView *request);
extern void Simppool_ResetEffectsAndControllers(void);
#endif
