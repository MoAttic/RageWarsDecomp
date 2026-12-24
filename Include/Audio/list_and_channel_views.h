#ifndef AUDIO_LIST_AND_CHANNEL_VIEWS_H
#define AUDIO_LIST_AND_CHANNEL_VIEWS_H
#include "types.h"
#include "Common/listnode.h"
#include "Common/runtime_declarations.h"
typedef struct Bytes12 Bytes12;
typedef struct LinkPair LinkPair;
typedef struct AudioVoiceListLinks AudioVoiceListLinks;
/**
 * Previous and next links of a voice list.
 * @behavior Voice lists chain their nodes through these two pointers.
 */
struct AudioVoiceListLinks {
    void *prev; /* previous node */
    void *next; /* next node */
};
/**
 * A pair of link pointers.
 * @behavior Code that passes two linked resources at once uses this pair.
 */
struct LinkPair {
    void **first; /* links of the previous node */
    void **second; /* links of the next node */
};
/**
 * A block of twelve raw bytes.
 * @behavior Code that copies twelve bytes at a time treats the span as one value.
 */
struct Bytes12 {
    char bytes[12]; /* bytes copied as one value */
};
#endif
