#if defined(VERSION_US_REV1)
























































#if defined(VERSION_DE)
enum { UNLOCK_MARK = 129 };
#endif

#if defined(VERSION_DE)
#elif defined(VERSION_EU_X)
enum { UNLOCK_MARK = 135 };
#endif

#if defined(VERSION_DE)
#elif defined(VERSION_EU_X)
#else
enum { UNLOCK_MARK = 131 };
#endif

unsigned int g_characterUnlocksRetainedWord[1] = {
    0x00442454,
};
#endif
