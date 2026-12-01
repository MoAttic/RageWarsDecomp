#if defined(VERSION_US)


















































































#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif

#if defined(VERSION_US_REV1) || defined(VERSION_US) || defined(VERSION_EU) || defined(VERSION_DE) || defined(VERSION_EU_X)
#endif









































#if defined(VERSION_EU_X) || defined(VERSION_US_REV1) || defined(VERSION_DE) || defined(VERSION_EU)
#endif

#if defined(VERSION_EU_X) || defined(VERSION_US_REV1) || defined(VERSION_DE) || defined(VERSION_EU)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#include "Libsn/nav_isballisticarcobstructed_data.h"
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif

#if defined(VERSION_US)
#endif


typedef union VideoInterval {
    u32 packed;
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        u16 last, first;
#else
        u16 first, last;
#endif
    } half;
} VideoInterval;


typedef union VideoHorizontal {
    u32 packed;
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        u32 last : 16; s32 first : 16;
#else
        s32 first : 16; u32 last : 16;
#endif
    } edge;
} VideoHorizontal;


struct VideoViewList {
    FrontendScreenViewport *head;
    char reserved[0x1C];
    FrontendScreenViewport defaultView;
};

unsigned int k_FrontendEncodedWords[3] = {
    0x66000000, 0x04000000, 0x00001352,
};
#endif
