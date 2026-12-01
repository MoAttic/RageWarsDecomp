#include "Engine/lists.h"

/* AUDQUEUE.CPP */

void Audio_InsertChannelLink(void **listHead, ListNodeNextView *channelLink) {
    *(void **)channelLink = *listHead;
    channelLink->value = listHead;
    ((ListNodeNextView *)((*listHead)))->value = channelLink;
    *listHead = channelLink;
}
