#if defined(VERSION_EU)





















#include "data_overlay_sn_records.h"

#if defined(VERSION_EU_X)
#endif


struct {
    u8 retainedRecordWords[12];
} g_portalLinkRetainedRecordBytes __attribute__((aligned(4))) = {
    { 0x00, 0x41, 0x00, 0x42, 0x08, 0x00, 0xFF, 0xEF, 0x00, 0x43, 0x00, 0x44 }
};
#endif
