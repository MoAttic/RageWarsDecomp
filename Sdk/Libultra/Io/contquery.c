#include "Common/controller_motor_state.h"
#include "Common/runtime_declarations.h"
#include "../../Include/os_pif.h"
#include "../../Include/Libultra/Os/oscontreset_data.CPP.h"




s32 osContStartQuery(OSMesgQueue *completionQueue) {
    s32 result;
    u8 *p;

    __osSiGetAccess();
    p = &g_controllerLastCommand;
    if (*p != 0) {
        __osPackRequestData(0);
        __osSiRawStartDma(1, &g_controllerQueryPifBuffer);
        osRecvMesg(completionQueue, 0, 1);
    }
    result = __osSiRawStartDma(0, &g_controllerQueryPifBuffer);
    *p = 0;
    __osSiRelAccess();
    return result;
}


void osContGetQuery(OSContStatus *controllerStatus) {
    s32 validControllerMask;
    __osContGetInitData(&validControllerMask, controllerStatus);
}
