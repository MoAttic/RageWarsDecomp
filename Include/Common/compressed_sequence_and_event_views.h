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
 * Setup values of a sequence player, in the libaudio sequence player configuration layout.
 * @behavior A sequence player constructor MUST size its voice, event and channel pools from these values.
 */
struct InitParams {
    /** Number of voice state records. @behavior The constructor MUST allocate this many voice states. */
    s32 maxVoices;
    /** Number of event queue items. @behavior The constructor MUST allocate this many event items. */
    s32 maxEvents;
    /** Number of MIDI channels. @behavior The constructor MUST allocate this many channel states. */
    u8 maxChannels;
    /** Error report selection bits. @behavior The sequence player copies them; the compact player ignores them. */
    u8 debugFlags;
    /** Audio heap for the pools. @behavior The constructor MUST allocate every pool from this heap. */
    void *heap;
    /** Oscillator start callback. @behavior The player MAY call it when a modulated note starts. */
    Lane_ALOscInit initOsc;
    /** Oscillator step callback. @behavior The player MAY call it to advance a running oscillator. */
    Lane_ALOscUpdate updateOsc;
    /** Oscillator release callback. @behavior The player MUST call it to release an oscillator it started. */
    Lane_ALOscStop stopOsc;
};

extern double g_compressedTicksToSecondsTempoUnsignedBias;

struct CompressedSequenceEventQueueHead;
typedef struct CompressedSequenceEventQueueHead CompressedSequenceEventQueueHead;

struct CompressedSequenceEventLink;
typedef struct CompressedSequenceEventLink CompressedSequenceEventLink;

extern double g_compressedSequenceDivisionUnsignedBias;

struct CompressedSequenceEventNode;
/**
 * Head of one item of the sequence event queue: its list links, delay and event type.
 * @behavior Queue walkers MUST treat the delay as relative to the item before it.
 */
struct CompressedSequenceEventNode {
    /** Following item in the list. @behavior MUST be null on the last item. */
    struct CompressedSequenceEventNode *next;
    /** Preceding item in the list. @behavior MUST point at the previous link holder. */
    struct CompressedSequenceEventNode *prev;
    /** Delay after the preceding item, in microseconds. @behavior Removing an item MUST add its delay to the next one. */
    s32 value;
    /** Event type of the item. @behavior A tempo change MUST rescale only the items of the matching type. */
    short type;
};

struct CompressedSequenceEventNode;
struct CompressedSequenceEventQueueHead;
/**
 * Start of an audio event queue: the free list followed by the allocated list.
 * @behavior Reposting an event MUST walk the allocated list in delay order.
 */
struct CompressedSequenceEventQueueHead {
    /** List of unused event items. @behavior New events MUST be taken from this list. */
    ListLink freeList;
    /** First pending event. @behavior MUST be null when no event is pending. */
    struct CompressedSequenceEventNode *allocatedEvents;
};

struct CompressedSequenceEventNode;
typedef struct CompressedSequenceEventNode CompressedSequenceEventNode;

struct InitParams;
typedef struct InitParams InitParams;

extern float g_compressedSecondsToTicksMicrosecondScale;

struct DecodeResult;
/**
 * One decoded compressed sequence event.
 * @behavior The track decoder MUST fill the members that match the event type it reports.
 */
struct DecodeResult {
    /** Sequence event type. @behavior MUST be set for every decoded event. */
    s16 type;
    /** Delta time of the event in MIDI ticks. @behavior The caller SHOULD set it after decoding. */
    s32 ticks;
    /** MIDI status byte. @behavior MUST hold the running status when the track omits it. */
    u8 status;
    /** First MIDI data byte, or the meta event type. @behavior MUST be set for MIDI and tempo events. */
    u8 first_data;
    /** Second MIDI data byte. @behavior MUST be zero for one byte messages; tempo events leave it unset. */
    u8 second_data;
    /** High byte of the tempo. @behavior MUST be set for tempo events only. */
    u8 extra1;
    /** Note duration, or the middle and low tempo bytes in its first two bytes. @behavior MUST match the event type. */
    u32 extra2;
};

extern float g_compressedTicksToSecondsMicrosecondScale;

struct CompressedSequenceEventLink;
/**
 * The forward link at the start of a sequence event item.
 * @behavior A queue walker MAY read it to step before unlinking the item.
 */
struct CompressedSequenceEventLink {
    /** Following item. @behavior MUST be null on the last item. */
    struct CompressedSequenceEventNode *link;
};

extern float g_compressedSequenceQuarterNoteUnit;

struct CompressedSequenceMetaEvent;
/**
 * A sequence meta event carrying a tempo split into three bytes.
 * @behavior The player MUST change tempo only for a meta status with the tempo meta type.
 */
struct CompressedSequenceMetaEvent {
    /** Sequence event type. @behavior MUST identify the event as a sequence event. */
    s16 type;
    /** Delta time of the event in MIDI ticks. @behavior MAY be ignored when the tempo is applied. */
    s32 ticks;
    /** MIDI status byte. @behavior MUST be 0xFF for a meta event. */
    u8 status;
    /** Meta event type. @behavior MUST be 0x51 for a tempo change. */
    u8 metaType;
    /** Length of the meta data. @behavior MAY be ignored by the tempo handler. */
    u8 len;
    /** High byte of the microseconds per quarter note. @behavior MUST be combined with the other tempo bytes. */
    u8 tempoHigh;
    /** Middle byte of the tempo. @behavior MUST be combined with the other tempo bytes. */
    u8 tempoMid;
    /** Low byte of the tempo. @behavior MUST be combined with the other tempo bytes. */
    u8 tempoLow;
};

extern double g_compressedSecondsToTicksTempoUnsignedBias;

struct DecodeResult;
typedef struct DecodeResult DecodeResult;

extern double g_compressedSecondsToTicksDivisionUnsignedBias;

#endif
