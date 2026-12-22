#ifndef ENGINE_CACHE_READ_MESSAGES_H
#define ENGINE_CACHE_READ_MESSAGES_H

/* The read queue accepts these control words as well as request pointers. */
enum {
    CARTRIDGE_START_DEBUG_TIMER = 0xBEEFDEADu,
    CARTRIDGE_DEBUG_TICK = 0xDEADBEEFu
};

#endif
