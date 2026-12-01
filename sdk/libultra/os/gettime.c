#include "Common/os_timer_interrupt_internals.h"



u64 osGetTime(void) {
    u32 saved;
    u32 count;
    u32 elapsed;
    u64 time;

    saved = __osDisableInt();
    count = osGetCount();
    elapsed = count - __osBaseCounter;
    time = __osCurrentTime;
    __osRestoreInt(saved);
    return time + elapsed;
}
