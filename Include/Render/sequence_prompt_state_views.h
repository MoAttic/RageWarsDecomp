#ifndef RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#define RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#include "types.h"
typedef struct Prompt Prompt;
/**
 * Prompt with its opened flag.
 * @behavior The sequence code reads whether the prompt opened through this layout.
 */
struct Prompt {
    char pad[0x88];
    s32 opened;
};
#endif
