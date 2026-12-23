#ifndef COMMON_OSTHREAD_S_H
#define COMMON_OSTHREAD_S_H
#include "types.h"


struct OSThreadContext;
typedef struct OSThreadContext OSThreadContext;


struct OSThreadContext;
/**
 * @behavior Holds the saved CPU register context of a libultra thread, including general registers, hi and lo, status, program counter, cause and FPU control.
 */
struct OSThreadContext {
    u64 at;
    u64 returnValues[2]; /* v0, v1 */
    u64 arguments[4]; /* a0 through a3 */
    u64 temporaries[8]; /* t0 through t7 */
    u64 savedRegisters[8]; /* s0 through s7 */
    u64 extraTemporaries[2]; /* t8, t9 */
    u64 globalPointer;
    u64 stackPointer;
    u64 framePointer; /* s8 */
    u64 returnAddress;
    u64 lo;
    u64 hi;
    u32 sr;
    u32 pc;
    u32 cause;
    u32 badvaddr;
    u32 rcp;
    u32 fpcsr;
};



#endif
