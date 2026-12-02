typedef struct CapturedTlbMapping {
    unsigned short pageMaskBits;
    unsigned short virtualPageBits;
    unsigned short relativeEvenFrame;
    unsigned short relativeOddFrame;
} CapturedTlbMapping;

typedef char CapturedTlbMappingSizeCheck[sizeof(CapturedTlbMapping) == 8 ? 1 : -1];

/* Libgultra_CaptureTlbMappingTable packs indices 0 through 30.
 * The backing reserves 32 rows. Each stored value is truncated to 16 bits. */
CapturedTlbMapping g_capturedTlbMappings[32] __attribute__((aligned(4))) = {
    { 0, 0, 0, 0 },
};
