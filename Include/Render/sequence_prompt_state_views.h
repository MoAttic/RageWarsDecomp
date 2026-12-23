#ifndef RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#define RENDER_SEQUENCE_PROMPT_STATE_VIEWS_H
#include "types.h"
/**
 * Field that suppresses the sequence prompt.
 * @behavior The sequence code reads the suppress flag through this layout.
 */
struct SequencePromptRequestView {
    char pad0[0x26DD4];
    s32 suppressPrompt;
};
/**
 * Prompt with its opened flag.
 * @behavior The sequence code reads whether the prompt opened through this layout.
 */
struct Prompt {
    char pad[0x88];
    s32 opened;
};
/**
 * Sequence fields that hold the prompt.
 * @behavior The sequence code reaches the prompt through this layout.
 */
struct SequencePromptStateView {
    char pad0[0x1284];
    struct Prompt prompt;
};
#endif
