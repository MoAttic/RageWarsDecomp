#ifndef LIBULTRA_IO_IO_H
#define LIBULTRA_IO_IO_H
void Libsn_WritePortByte(s32 address, unsigned char byteValue);
void Libsn_CopyPortToWordMemory(s32 source, s32 destination, u32 count);
#endif
