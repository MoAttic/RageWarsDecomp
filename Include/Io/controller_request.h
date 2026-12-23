#ifndef IO_CONTROLLER_REQUEST_H
#define IO_CONTROLLER_REQUEST_H
#include "Common/packed_callback_symbols.h"
#include "Common/runtime_declarations.h"
#include "types.h"
#include "Common/resident_event_handler.h"
/**
 * Queue protocol used by the controller filesystem wrappers.
 * @behavior A controller file request carries its command, arguments and the queue that receives the reply.
 */
typedef struct ControllerRequest {
    u32 header;
    u32 status;
    u32 reserved;
    u32 command;
    s32 argument0;
    u32 argument1;
    s32 argument2;
    OSMesgQueue *reply;
} ControllerRequest;

/**
 * Reply of a controller request.
 * @behavior A controller reply is read as a message pointer or as a status code.
 */
typedef union ControllerResponse {
    void *message;
    s32 status;
} ControllerResponse;

extern void Libsn_WriteMemoryByte(s32 address, s32 value);
#endif
