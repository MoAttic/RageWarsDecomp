#ifndef ENGINE_SIMPPOOL_H
#define ENGINE_SIMPPOOL_H
#include "types.h"
struct GameSession;
extern s32 Simppool_CheckSequencePromptRequest(struct GameSession *request);
extern void Simppool_ResetEffectsAndControllers(void);
#endif
