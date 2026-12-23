#ifndef COMMON_RESPONSE_H
#define COMMON_RESPONSE_H
extern int g_debugLinkRetryLimit;
#include "types.h"


struct Response;
/**
 * @behavior Reply block of the debug link transfer that holds the handshake byte, a 32-bit output word and a data byte.
 */
struct Response {
    u8 handshake;
    u8 pad11[3];
    u32 output;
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
 * @behavior Scratch result of one debug link transfer step that stores the response byte, the status byte and an output word.
 */
struct TransferScratch {
    u8 response;
    u8 status;
    u16 pad;
    s32 output;
};

struct WriteWord;
/**
 * @behavior Pending debug link write that holds a 32-bit word together with a byte and a value byte.
 */
struct WriteWord {
    u32 word;
    u8 byte;
    u8 value;
};

struct WordAndByteResult;
/**
 * @behavior Result pair of the debug link that returns a 32-bit word and the byte that followed it.
 */
struct WordAndByteResult {
    u32 word;
    u8 byte;
};

struct CommandState;
/**
 * @behavior State of the debug link command parser that holds the command byte, the address and callback results and the pending output write.
 */
struct CommandState {
    u8 command;
    u8 pad01[3];
    WordAndByteResult address;
    WordAndByteResult callback;
    WriteWord output;
};

struct CommandState;
typedef struct CommandState CommandState;

struct ReadHalfword;
typedef struct ReadHalfword ReadHalfword;

struct ReadHalfword;
/**
 * @behavior Result of a debug link halfword read that stores the word, the byte, the 16-bit value and the next byte.
 */
struct ReadHalfword {
    s32 word;
    u8 byte;
    u16 value;
    u8 next_byte;
};




extern unsigned char g_debugLinkReceivedDataByte;


extern int g_debugLinkImageByteCount;


extern int g_debugLinkImagePending;




struct Response;
typedef struct Response Response;


extern int g_debugLinkImageLoadAddress;
#endif
