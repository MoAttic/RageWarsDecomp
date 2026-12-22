#ifndef ONSCRN_MOVER_OPCODES_H
#define ONSCRN_MOVER_OPCODES_H

/* Opcodes of the HUD mover scripts run by OnScreen_UpdateMoverScript. */
enum {
    MOVER_END = 0,   /* unknown opcode: the mover goes idle */
    MOVER_SET = 1,   /* x, y: jump to position */
    MOVER_WAIT = 2,  /* frames */
    MOVER_SLIDE = 3, /* x, y, frames: ease toward target */
    MOVER_FALL = 4,  /* 16.16 acceleration: accelerate down the screen until off it */
    MOVER_STOP = 6   /* mover off */
};

#endif
