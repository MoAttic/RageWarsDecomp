#ifndef AUDIO_VI_H
#define AUDIO_VI_H
#include <Pr/abi.h>
#include "types.h"
/**
 * Initialises the video interface state.
 * @behavior MUST run before the VI manager swaps contexts.
 */
extern void __osViInit(void);
/**
 * Makes the pending VI context current on a retrace.
 * @behavior MUST write the pending mode and frame buffer to the VI registers.
 */
extern void __osViSwapContext(void);
#endif
