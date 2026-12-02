#include "Common/os_timer_nodes.h"

void __osDequeueThread(void **listHead, void *node) {
    void **link;
    void *current;

    link = listHead;
    current = *link;
    while (current != 0) {
        if (current != node) {
            link = (void **)current;
            current = *link;
        } else {
            *link = *(void **)current;
            return;
        }
    }
}
