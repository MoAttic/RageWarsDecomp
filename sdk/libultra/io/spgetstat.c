
/** Read the SP status register. */
unsigned int __osSpGetStatus(void) {
    return *(volatile unsigned int *)0xA4040010;
}

