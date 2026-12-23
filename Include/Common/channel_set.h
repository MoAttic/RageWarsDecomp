#ifndef COMMON_CHANNEL_SET_H
#define COMMON_CHANNEL_SET_H
#include "types.h"
#include "Common/small_records.h"

struct Header;
/**
 * An opaque 204 byte header block.
 * @behavior Reserves the bytes of a header that frontend and audio code copy or pass around as one unit.
 */
struct Header {
    u8 data[204];
};
typedef struct Header Header;

struct AudioChannelVoiceNode;
/**
 * @behavior Voice node of a channel set, pairing a list link with the voice header.
 */
struct AudioChannelVoiceNode {
    ListLink link;
    Header header;
};
typedef struct AudioChannelVoiceNode AudioChannelVoiceNode;

struct ChannelSet;
/**
 * @behavior Set of 32 channel voice nodes with an owner, split between a free list and an active list, each with its own header.
 */
struct ChannelSet {
    s32 owner;
    ListLink free;
    Header freeHeader;
    ListLink active;
    Header activeHeader;
    AudioChannelVoiceNode voices[32];
};
typedef struct ChannelSet ChannelSet;

#endif
