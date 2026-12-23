#ifndef AUDIO_LIST_AND_CHANNEL_VIEWS_H
#define AUDIO_LIST_AND_CHANNEL_VIEWS_H
#include "types.h"
#include "Common/listnode.h"
#include "Common/runtime_declarations.h"
/**
 * Two pending flag lists.
 * @behavior Audio code walks the first and second pending flag lists through this layout.
 */
struct Lists {
    char pad0[4];
    AudioPendingFlagsNode first;
    char padB4[0x24];
    AudioPendingFlagsNode second;
};
/**
 * Spatial voice manager fields.
 * @behavior The manager keeps its scene and its active and free voice link lists in this layout.
 */
struct AudioSpatialVoiceManagerView {
    struct AudioScene *scene;
    AudioPendingSoundLinks active;
    char padC[0xCC];
    AudioPendingSoundLinks free;
};
/**
 * Previous and next links of a voice list.
 * @behavior Voice lists chain their nodes through these two pointers.
 */
struct AudioVoiceListLinks {
    void *prev;
    void *next;
};
/**
 * One sound cell of the audio scene.
 * @behavior Audio code reads the cell's index, texture, sequence and frame from this record.
 */
struct AudioSoundCell {
    s32 index;
    s32 pad4;
    s32 texture;
    s32 sequence;
    s32 frame;
    char pad14[0x44 - 0x14];
    char data[0xCC - 0x44];
};
/**
 * Priority queue manager fields.
 * @behavior The manager keeps its scene and its active and free queues of prioritized sounds in this layout.
 */
struct AudioPriorityQueueManagerView {
    s32 *scene;
    LinkAudioWorldQueuePrioritizedSound active;
    char padC[0xCC];
    LinkAudioWorldQueuePrioritizedSound free;
};
/**
 * A pair of link pointers.
 * @behavior Code that passes two linked resources at once uses this pair.
 */
struct LinkPair {
    void **first;
    void **second;
};
/**
 * A block of twelve raw bytes.
 * @behavior Code that copies twelve bytes at a time treats the span as one value.
 */
struct Bytes12 {
    char bytes[12];
};
/**
 * Channel fields that drive pitch motion.
 * @behavior Channel code reads the motion, angles, pitch and pitch step and the preset word through this layout.
 */
struct ChannelPitchMotionView {
    char pad0[0x10];
    Motion motion;
    Angles angles;
    char pad68[4];
    f32 pitch;
    f32 pitchStep;
    char pad74[0xB0 - 0x74];
    s32 presets;
};
#endif
