#include "Engine/lists.h"
#include "Engine/Audio/audqueue.h"

/* AUDQUEUE.CPP */

/**
 * Links an audio channel at the front of a doubly linked list.
 *
 * @behavior The channel's first word points to the old head, its second word points back to the list head slot, the old head's back pointer points to the channel, and the head slot now holds the channel.
 * @param listHead Slot holding the first node of the list.
 * @param channelLink Channel node to insert.
 */
void Audio_InsertChannelLink(void **listHead, ListNodeNextView *channelLink) {
    *(void **)channelLink = *listHead;
    channelLink->value = listHead;
    ((ListNodeNextView *)((*listHead)))->value = channelLink;
    *listHead = channelLink;
}
