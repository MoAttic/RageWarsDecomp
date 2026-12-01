
/* aigetlen.CPP */
/** Read the hardware register at 0xA450000C. */
unsigned int osAiGetStatus(void) {
    return *(volatile unsigned int *)0xA450000C;
}
