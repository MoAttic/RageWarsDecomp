#include "Common/contreadformat.h"

extern OSMesgQueue g_serialInterfaceAccessQueue;
extern OSMesg g_serialInterfaceAccessMessage;

/* siaccess.CPP */
/* 802BECB0.CPP */
void __osSiCreateAccessQueue(void) {
    g_serialInterfaceAccessQueueInitialized = 1;
    osCreateMesgQueue(&g_serialInterfaceAccessQueue, &g_serialInterfaceAccessMessage, 1);
    osSendMesg(&g_serialInterfaceAccessQueue, 0, 0);
}

/* 802BECB0_2.CPP */
/* Takes the access token from the message queue g_serialInterfaceAccessQueue, first creating that one-message queue
   over g_serialInterfaceAccessMessage_Siaccess with osCreateMesgQueue and seeding it with a null message through osSendMesg_Mutex
   when g_serialInterfaceAccessQueueInitialized says it does not exist yet. Adapted from __osPiGetAccess with the queue, its buffer and its flag changed. */

static inline void create_access_queue(s32 *initialized) {
    *initialized = 1;
    osCreateMesgQueue(&g_serialInterfaceAccessQueue, &g_serialInterfaceAccessMessage, 1);
    osSendMesg(&g_serialInterfaceAccessQueue, 0, 0);
}

void __osSiGetAccess(void) {
    OSMesg token;

    s32 *initialized = &g_serialInterfaceAccessQueueInitialized;
    if (!*initialized) {
        create_access_queue(initialized);
    }
    osRecvMesg(&g_serialInterfaceAccessQueue, &token, 1);
}

/* siaccess.CPP */
void __osSiRelAccess(void) {
    osSendMesg(&g_serialInterfaceAccessQueue, 0, 0);
}

/* G_SERIALINTERFACEACCESSQUEUEINITIALIZED.CPP */
#if defined(VERSION_US_REV1)
s32 g_serialInterfaceAccessQueueInitialized = 0;
#endif
