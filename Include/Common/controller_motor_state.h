#ifndef COMMON_CONTROLLER_MOTOR_STATE_H
#define COMMON_CONTROLLER_MOTOR_STATE_H
#include "types.h"
#include "Common/packed_callback_symbols.h"
u8 __osContDataCrc(u8 *data);



/**
 * @behavior Views the controller pak handle fields that motor control reads, namely the status, the message queue address and the channel.
 */
typedef struct {
    s32 status;
    s32 messageQueueAddress;
    s32 channel;
} ControllerMotorIndexView;

extern s32 g_controllerMotorInitialized[];

extern u8 g_controllerMotorStartCommands[];

extern void __osSiGetAccess(void);

extern void __osSiRelAccess(void);

extern u8 g_controllerMotorStartData[32];
#endif
