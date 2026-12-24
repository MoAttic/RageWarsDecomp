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
    /** Word returned by the host. @behavior MUST be valid only after a good handshake. */
    u32 output;
    /** Data byte returned by the host. @behavior MUST be valid only after a good handshake. */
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
    /** Response byte of the step. @behavior MUST be read from the link before use. */
    u8 response;
    /** Status byte of the step. @behavior MUST be read from the link before use. */
    u8 status;
    /** Word produced by the step. @behavior MUST be valid only when the step succeeds. */
    s32 output;
};

struct WriteWord;
/**
 * A pending debug link write.
 * @behavior The writer MUST send the word before the command is acknowledged.
 */
struct WriteWord {
    /** Word to write. @behavior MUST be sent unchanged. */
    u32 word;
    /** Byte sent with the word. @behavior MUST accompany the word. */
    u8 byte;
    /** Value byte of the write. @behavior MUST be set before the write is sent. */
    u8 value;
};

struct WordAndByteResult;
/**
 * A word read from the debug link and the byte after it.
 * @behavior A reader MUST fill both members together.
 */
struct WordAndByteResult {
    /** Word read from the link. @behavior MUST be assembled from the received bytes. */
    u32 word;
    /** Byte that followed the word. @behavior MUST be the next byte received. */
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
    /** Address operand of the command. @behavior MUST be read before the address is used. */
    WordAndByteResult address;
    /** Callback operand of the command. @behavior MUST be read before the callback is used. */
    WordAndByteResult callback;
    /** Write waiting to be sent back. @behavior MUST be filled before it is sent. */
    WriteWord output;
};

struct CommandState;
typedef struct CommandState CommandState;

struct ReadHalfword;
typedef struct ReadHalfword ReadHalfword;

struct ReadHalfword;
/**
 * Result of a debug link halfword read.
 * @behavior A reader MUST fill the members in the order they arrive.
 */
struct ReadHalfword {
    /** Word read first. @behavior MUST precede the halfword on the link. */
    s32 word;
    /** Byte after the word. @behavior MUST be read before the halfword. */
    u8 byte;
    /** Halfword read. @behavior MUST be assembled from two received bytes. */
    u16 value;
    /** Byte after the halfword. @behavior MUST be the next byte received. */
    u8 next_byte;
};

extern unsigned char g_debugLinkReceivedDataByte;

extern int g_debugLinkImageByteCount;

extern int g_debugLinkImagePending;

struct Response;
typedef struct Response Response;

extern int g_debugLinkImageLoadAddress;
#endif
