
#if defined(VERSION_US_REV1)
/* ROM-grounded us-rev1 data; explicit withholding in other holders. */
unsigned int g_timerintrDataAddressWords[1] = {
    0x8014FE38,
};

/* The 44 zero bytes up to the next object. The exception vector calls the pointer at 0x800D92C4 when it is set. */
unsigned int g_timerintrDataTailWords[11] = {
    0,
};
#endif
