#ifndef COMMON_RESPONSE_H
#define COMMON_RESPONSE_H
extern int g_debugLinkRetryLimit;
#include "types.h"

struct Response;
/**
 * Reply block of a debug link transfer.
 * @behavior A transfer MUST check the handshake before using the payload.
 */
struct Response {
    /** Handshake byte of the reply. @behavior MUST be checked before the other members are used. */
    u8 handshake;
    /** Word returned by the host. @behavior MUST stay zero when the transfer fails before the word arrives. */
    u32 output;
    /** Receive buffer for the reply bytes. @behavior Each byte MUST be merged into the word before the next read. */
    u8 byte;
};

struct TransferScratch;
typedef struct TransferScratch TransferScratch;

struct WriteWord;
typedef struct WriteWord WriteWord;

struct WordAndByteResult;
typedef struct WordAndByteResult WordAndByteResult;

struct TransferScratch;
/**
 * Scratch result of one debug link transfer step.
 * @behavior Each step MUST refill the members it reads.
 */
struct TransferScratch {
    /** Handshake reply byte. @behavior MUST be 0x11 before a command is sent. */
    u8 response;
    /** Status byte sent by the host before block data. @behavior Its value is not examined. */
    u8 status;
    /** Checksum written by a block read. @behavior The request routine does not examine it. */
    s32 output;
};

struct WriteWord;
/**
 * Operands of a host request to write one byte into memory.
 * @behavior The parser MUST receive the address and the value before it writes.
 */
struct WriteWord {
    /** Target address of the write. @behavior MUST be assembled from four received bytes. */
    u32 word;
    /** Receive buffer for the address bytes. @behavior Each byte MUST be merged before the next read. */
    u8 byte;
    /** Byte stored at the target address. @behavior MUST NOT be stored when its transfer failed. */
    u8 value;
};

struct WordAndByteResult;
/**
 * A word assembled from the debug link, with the byte buffer that receives it.
 * @behavior A reader MUST assemble the word from four bytes, high byte first.
 */
struct WordAndByteResult {
    /** Assembled word. @behavior MUST NOT be used when a transfer failed. */
    u32 word;
    /** Receive buffer for the word bytes. @behavior Each byte MUST be merged before the next read. */
    u8 byte;
};

struct CommandState;
/**
 * State of the debug link command parser.
 * @behavior The parser MUST collect every operand before it runs a command.
 */
struct CommandState {
    /** Command byte being served. @behavior MUST select which operands are read. */
    u8 command;
    /** Address whose byte the host asks for. @behavior MUST be read before the address is used. */
    WordAndByteResult address;
    /** Address of a routine the host asks to run. @behavior MUST NOT be called when it is zero. */
    WordAndByteResult callback;
    /** Byte write requested by the host. @behavior MUST be fully received before the write. */
    WriteWord output;
};

struct CommandState;
typedef struct CommandState CommandState;

struct ReadHalfword;
typedef struct ReadHalfword ReadHalfword;

struct ReadHalfword;
/**
 * Operands of a host request to write one halfword into memory.
 * @behavior A reader MUST fill the members in the order they arrive.
 */
struct ReadHalfword {
    /** Target address of the write. @behavior MUST precede the halfword on the link. */
    s32 word;
    /** Receive buffer for the address bytes. @behavior MUST be merged before the halfword is read. */
    u8 byte;
    /** Halfword stored at the address. @behavior MUST be assembled from two bytes, high byte first. */
    u16 value;
    /** Receive buffer for the halfword bytes. @behavior Each byte MUST be merged before the next read. */
    u8 next_byte;
};

extern unsigned char g_debugLinkReceivedDataByte;

extern int g_debugLinkImageByteCount;

extern int g_debugLinkImagePending;

struct Response;
typedef struct Response Response;

extern int g_debugLinkImageLoadAddress;
#endif
