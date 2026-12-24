#ifndef RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#define RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#include "types.h"
typedef struct Prompt Prompt;
/**
 * Prompt with its opened flag.
 *
 * @behavior The sequence code reads whether the prompt opened through this layout.
 */
struct Prompt {
    /** Game rules bytes before the prompt flag. @readers none through this view. @behavior Fields unnamed. */
    char pad[0x88];
    /** Set once the prompt opens. @behavior The prompt MUST open only once. */
    s32 opened;
};
#endif
