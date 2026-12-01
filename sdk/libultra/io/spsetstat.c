
/** Write a word to the SP status register. */
void __osSpSetStatus(unsigned int statusCommand) {
    *(volatile unsigned int *)0xA4040010 = statusCommand;
}

