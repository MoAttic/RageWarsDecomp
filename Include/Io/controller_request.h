#ifndef IO_CONTROLLER_REQUEST_H
#define IO_CONTROLLER_REQUEST_H
#include "Common/packed_callback_symbols.h"
#include "Common/runtime_declarations.h"
#include "types.h"
#include "Common/resident_event_handler.h"
/**
 * Reply of a controller request.
 * @behavior A controller reply is read as a message pointer or as a status code.
 */
typedef union ControllerResponse {
    /** Reply as a message pointer. @behavior osRecvMesg MUST fill it from the reply queue. */
    void *message;
    /** Reply as a status code. @behavior Callers MUST read it after the reply arrives. */
    s32 status;
} ControllerResponse;

extern void Libsn_WriteMemoryByte(s32 address, s32 value);
#endif
