#include "Common/lldivresult.h"


void osScAddClient(OSSched *scheduler, OSScClient *client, OSMesgQueue *messageQueue) {
    s32 savedInterruptMask;
    savedInterruptMask = osSetIntMask(1);
    client->msgQ = messageQueue;
    client->next = scheduler->clientList;
    scheduler->clientList = client;
    osSetIntMask(savedInterruptMask);
}

void osScRemoveClient(OSSched *scheduler, OSScClient *client) {
    s32 saved;
    OSScClientWork *cur;
    OSScClientWork *prev;

    prev = 0;
    cur = scheduler->clientList;
    saved = osSetIntMask(1);
    while (cur != 0) {
        if (cur == client) {
            if (prev != 0) {
                prev->next = cur->next;
            } else {
                scheduler->clientList = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    osSetIntMask(saved);
}
