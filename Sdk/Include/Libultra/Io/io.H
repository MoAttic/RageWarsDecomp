#ifndef LIBULTRA_IO_IO_H
#define LIBULTRA_IO_IO_H
/**
 * One command for the host request thread, sent by address through its request queue.
 * @behavior The thread sends buffer to the host before the command if isWrite, else fills it with the reply data.
 * @note A command with bit 31 set moves buffer by PIO instead of DMA; its low 16 bits are the monitor command.
 */
typedef struct HostRequest {
    u32 buffer;         /* RDRAM address of the data to move */
    u32 length;         /* bytes to send; 0 when the command moves no data */
    u32 isWrite;        /* 1 to send buffer to the host, 0 to receive into it */
    u32 command;        /* monitor command and the PIO bit */
    s32 firstArgument;  /* monitor argument words */
    u32 secondArgument;
    s32 thirdArgument;
    OSMesgQueue *reply; /* receives the reply word of the host, or 0 */
} HostRequest;

void Libsn_WritePortByte(s32 address, unsigned char byteValue);
void Libsn_CopyPortToWordMemory(s32 source, s32 destination, u32 count);
#endif
