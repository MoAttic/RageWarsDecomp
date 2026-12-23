#ifndef COMMON_COMPRESSED_SEQUENCE_AND_EVENT_VIEWS_H
#define COMMON_COMPRESSED_SEQUENCE_AND_EVENT_VIEWS_H
#include "types.h"
#include "Common/albank_s.h"
#include "Common/runtime_declarations.h"
struct CompressedSequenceMetaEvent;
typedef struct CompressedSequenceMetaEvent CompressedSequenceMetaEvent;

extern float g_compressedSecondsToTicksSignedLimit;















extern double g_compressedTicksToSecondsDivisionUnsignedBias;


struct InitParams;
/**
 * @behavior Holds the sequence player setup values, including two counts, a kind, debug flags, a context pointer and the oscillator init, update and stop callbacks.
 */
struct InitParams {
    s32 count38;
    s32 count1C;
    u8 kind;
    u8 debugFlags;
    u8 pad0A[2];
    void *context;
    Lane_ALOscInit initOsc;
    Lane_ALOscUpdate updateOsc;
    Lane_ALOscStop stopOsc;
};

extern double g_compressedTicksToSecondsTempoUnsignedBias;

struct CompressedSequenceTempoAndQueueView;
typedef struct CompressedSequenceTempoAndQueueView CompressedSequenceTempoAndQueueView;

struct CompressedSequenceEventQueueHead;
typedef struct CompressedSequenceEventQueueHead CompressedSequenceEventQueueHead;



struct CompressedSequenceEventLink;
typedef struct CompressedSequenceEventLink CompressedSequenceEventLink;

extern double g_compressedSequenceDivisionUnsignedBias;







struct CompressedSequenceEventNode;
/**
 * @behavior Forms one node of a doubly linked compressed sequence event list, with previous and next links, a value and an event type.
 */
struct CompressedSequenceEventNode {
    struct CompressedSequenceEventNode *prev;
    struct CompressedSequenceEventNode *next;
    s32 value;
    short type;
};

struct CompressedSequenceEventNode;
struct CompressedSequenceEventQueueHead;
/**
 * @behavior Views the head of a compressed sequence event queue, exposing the pointer to its list of allocated events.
 */
struct CompressedSequenceEventQueueHead {
    char pad0[0x8];
    struct CompressedSequenceEventNode * allocatedEvents;
};

struct CompressedSequenceEventNode;
typedef struct CompressedSequenceEventNode CompressedSequenceEventNode;

struct CompressedSequenceAllocatedEventsView;
/**
 * @behavior Views a sequence record at offset 80, exposing the link to its first allocated event node.
 */
struct CompressedSequenceAllocatedEventsView {
    unsigned char padding[80];
    struct CompressedSequenceEventNode * link;
};





struct InitParams;
typedef struct InitParams InitParams;

extern float g_compressedSecondsToTicksMicrosecondScale;

struct DecodeResult;
/**
 * @behavior Holds the result of decoding one compressed sequence event, with its type, status byte, two data bytes and extra values.
 */
struct DecodeResult {
    s16 type;
    u8 pad2[6];
    u8 status;
    u8 first_data;
    u8 second_data;
    u8 extra1;
    u32 extra2;
};



struct CompressedSequenceAllocatedEventsView;
typedef struct CompressedSequenceAllocatedEventsView CompressedSequenceAllocatedEventsView;

extern float g_compressedTicksToSecondsMicrosecondScale;







struct CompressedSequenceEventLink;
/**
 * @behavior Wraps a single pointer to a compressed sequence event node.
 */
struct CompressedSequenceEventLink {
    struct CompressedSequenceEventNode * link;
};






extern float g_compressedSequenceQuarterNoteUnit;

struct CompressedSequenceMetaEvent;
/**
 * @behavior Holds a decoded sequence meta event with its type, status, meta type and a tempo split into high, middle and low bytes.
 */
struct CompressedSequenceMetaEvent {
    s16 type;
    u8 pad2[6];
    u8 status;
    u8 metaType;
    u8 padA;
    u8 tempoHigh;
    u8 tempoMid;
    u8 tempoLow;
    u8 padE[2];
};

extern double g_compressedSecondsToTicksTempoUnsignedBias;



struct DecodeResult;
typedef struct DecodeResult DecodeResult;



extern double g_compressedSecondsToTicksDivisionUnsignedBias;

struct CompressedSequenceTempoAndQueueView;
/**
 * @behavior Views a sequence player, exposing its microseconds per tick tempo at offset 0x24 and its event queue at offset 0x48.
 */
struct CompressedSequenceTempoAndQueueView {
    char pad0[0x24];
    s32 uspt;
    char pad24[0x48 - 0x24 - sizeof(s32)];
    char evtq;
};

#endif
