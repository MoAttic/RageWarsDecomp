#include <Pr/os_internal_rsp.h>

void osSpTaskYield(void) { __osSpSetStatus(0x400U); }



