#include "Common/multiplayeroptions.h"
#include "Onscrn/mover_opcodes.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier image references. The text and values themselves are absent.
 * Each count advances the next value pointer by that many words. */
extern const char g_earlyLabelText[];
extern const u32 g_earlyLabelValues[];

#if defined(VERSION_EU)
const struct {
    const char *labels[65];
    const char *firstName;
    const u32 *firstValues;
} g_earlyLabelDirectory = {
    {
        &g_earlyLabelText[0], &g_earlyLabelText[0], &g_earlyLabelText[164],
        &g_earlyLabelText[148], &g_earlyLabelText[120], &g_earlyLabelText[92],
        &g_earlyLabelText[80], &g_earlyLabelText[68], &g_earlyLabelText[44],
        &g_earlyLabelText[24], &g_earlyLabelText[8], &g_earlyLabelText[0],
        &g_earlyLabelText[384], &g_earlyLabelText[344], &g_earlyLabelText[324],
        &g_earlyLabelText[304], &g_earlyLabelText[288], &g_earlyLabelText[260],
        &g_earlyLabelText[228], &g_earlyLabelText[212], &g_earlyLabelText[200],
        &g_earlyLabelText[8], &g_earlyLabelText[0], &g_earlyLabelText[436],
        &g_earlyLabelText[420], &g_earlyLabelText[0], &g_earlyLabelText[452],
        &g_earlyLabelText[288], &g_earlyLabelText[0], &g_earlyLabelText[0],
        &g_earlyLabelText[476], &g_earlyLabelText[464], &g_earlyLabelText[0],
        &g_earlyLabelText[544], &g_earlyLabelText[516], &g_earlyLabelText[488],
        &g_earlyLabelText[212], &g_earlyLabelText[288], &g_earlyLabelText[200],
        &g_earlyLabelText[8], &g_earlyLabelText[0], &g_earlyLabelText[0],
        &g_earlyLabelText[576], &g_earlyLabelText[212], &g_earlyLabelText[288],
        &g_earlyLabelText[80], &g_earlyLabelText[68], &g_earlyLabelText[44],
        &g_earlyLabelText[24], &g_earlyLabelText[560], &g_earlyLabelText[0],
        &g_earlyLabelText[544], &g_earlyLabelText[588], &g_earlyLabelText[80],
        &g_earlyLabelText[212], &g_earlyLabelText[68], &g_earlyLabelText[44],
        &g_earlyLabelText[24], &g_earlyLabelText[516], &g_earlyLabelText[488],
        &g_earlyLabelText[288], &g_earlyLabelText[0], &g_earlyLabelText[0],
        &g_earlyLabelText[0], &g_earlyLabelText[0],
    },
    &g_earlyLabelText[824], &g_earlyLabelValues[0],
};
#endif

/* EU X keeps the two pointers of the first row in the preceding asset. */
const struct {
    u32 firstCount;
    u32 firstFlags;
    struct {
        const char *name;
        const u32 *values;
        u32 count;
        u32 flags;
    } groups[14];
    u32 record;
    char symbol[8];
    f32 scales[2];
    u32 settings[10];
    DynLightPattern lights[4];
    s32 characterModels[17];
    s32 specialModels[2];
    s32 fragTagModel;
    s32 slideIn[5];
    s32 setPosition[4];
    s32 rise[6];
    s32 left[4];
    s32 ammoA[12];
    s32 ammoAAlt[12];
    s32 center[4];
    s32 ammoB[12];
    s32 ammoBAlt[12];
    s32 right[4];
    s32 ammoC[12];
    s32 ammoCAlt[12];
    s32 livesStart[4];
    s32 lives[5];
    s32 livesExitStart[4];
    s32 livesExit[12];
    s32 scoreStart[4];
    s32 score[7];
    s32 countStart[4];
    s32 count[11];
    s32 squadStart[4];
    s32 squad[11];
    CVector3 rideOffset;
    CVector3 rideBase;
    f32 spriteScale;
    SharedMovement jump;
    SharedMovement ride[4];
    f32 turnLimits[3][6];
    SharedMovement alternate[2];
    f32 alternateTurnLimits[2][6];
    SharedMovement flight;
} g_earlyPlayerSetup = {
    1, 0,
    {
        { &g_earlyLabelText[816], &g_earlyLabelValues[1], 10, 0x4001FF },
        { &g_earlyLabelText[800], &g_earlyLabelValues[11], 11, 0x4301FF },
        { &g_earlyLabelText[780], &g_earlyLabelValues[22], 3, 0x4001FF },
        { &g_earlyLabelText[764], &g_earlyLabelValues[25], 3, 0x4001FF },
        { &g_earlyLabelText[744], &g_earlyLabelValues[28], 1, 0x4001FF },
        { &g_earlyLabelText[732], &g_earlyLabelValues[29], 3, 0x40C1FF },
        { &g_earlyLabelText[704], &g_earlyLabelValues[32], 8, 0x5401FF },
        { &g_earlyLabelText[696], &g_earlyLabelValues[40], 1, 0x4001FF },
        { &g_earlyLabelText[672], &g_earlyLabelValues[41], 9, 0x4001FF },
        { &g_earlyLabelText[656], &g_earlyLabelValues[50], 11, 0x6801FF },
        { &g_earlyLabelText[648], &g_earlyLabelValues[61], 1, 0x6801FF },
        { &g_earlyLabelText[640], &g_earlyLabelValues[62], 1, 0x4001FF },
        { &g_earlyLabelText[624], &g_earlyLabelValues[63], 1, 0x4001FF },
        { &g_earlyLabelText[604], &g_earlyLabelValues[64], 1, 0x4001FF },
    },
    0x21, "AI_OBJEC",
    { 4.5f, 0.5f },
    { 50, 50, 5, 1, 3, 1, 1, 5415, 0, 0 },
    {
        { 1023, 64, { 255, 255, 128, 255 } },
        { 511, 128, { 255, 255, 128, 255 } },
        { 1023, 64, { 15, 250, 255, 255 } },
        { 1023, 64, { 0, 0, 0, 255 } },
    },
    {
        1120, 1120, 1120, 1120, 1120, 1120, 1120, 1120,
        1120, 1120, 1120, 1120, 1120, 1120, 1120, 1120, 1120,
    },
    { 1121, 1122 }, 1123,
    { MOVER_SLIDE, 28, -32, 2, MOVER_END },
    { MOVER_SET, 120, 96, MOVER_END },
    { MOVER_SLIDE, 120, 68, 2, MOVER_STOP, MOVER_END },
    { MOVER_SET, 120, 96, MOVER_END },
    { MOVER_SLIDE, 120, -32, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SLIDE, 120, -46, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SET, 190, 96, MOVER_END },
    { MOVER_SLIDE, 190, -32, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SLIDE, 190, -46, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SET, 260, 96, MOVER_END },
    { MOVER_SLIDE, 260, -32, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SLIDE, 260, -46, 2, MOVER_WAIT, 96, MOVER_FALL, 0x4CCCC, MOVER_WAIT, 96, MOVER_STOP, MOVER_END },
    { MOVER_SET, 16, 16, MOVER_END },
    { MOVER_SLIDE, 16, 16, 2, MOVER_END },
    { MOVER_SET, 40, 16, MOVER_END },
    { MOVER_SLIDE, -40, 16, 2, MOVER_WAIT, 96, MOVER_SLIDE, 40, 16, 4, MOVER_STOP, MOVER_END },
    { MOVER_SET, -82, 16, MOVER_END },
    { MOVER_SLIDE, -82, 16, 1, MOVER_WAIT, 96, MOVER_END },
    { MOVER_SET, -82, 68, MOVER_END },
    { MOVER_SLIDE, -82, 68, 1, MOVER_WAIT, 96, MOVER_SLIDE, -82, 68, 1, MOVER_END },
    { MOVER_SET, -82, 68, MOVER_END },
    { MOVER_SLIDE, -82, 68, 1, MOVER_WAIT, 96, MOVER_SLIDE, -82, 68, 1, MOVER_END },
    { 0.0f, 16.0f, 0.0f },
    { 0.16f, 0.16f, 0.16f },
    2.0f,
    { 10.24f, 30.72f, 13.44f, 10.24f, 35.84f, 13.44f, 0.0f, 0.0f, { 0, 0 }, 0 },
    {
        { 4.608f, 34.559998f, 1.7280002f, 2.7648f, 20.736f, 1.0368001f, 0.0f, 0.0f, { 0, 0 }, 0 },
        { 2.88f, 21.599998f, 1.08f, 1.7280002f, 12.960001f, 0.64800006f, 0.0f, 0.0f, { 0, 0 }, 0 },
        { 10.24f, 30.72f, 13.44f, 10.24f, 35.84f, 13.44f, 0.0f, 0.0f, { 0, 0 }, 0 },
        { 5.12f, 15.36f, 3.84f, 5.12f, 17.92f, 3.84f, 0.0f, 0.0f, { 0, 0 }, 0 },
    },
    {
        { 0.25f, 0.9f, 0.6f, 0.3f, -1.5707964f, 1.5707964f },
        { 0.25f, 0.9f, 0.6f, 0.3f, -0.7853982f, 1.5707964f },
        { 0.0f, 0.0f, 0.5f, 0.25f, -0.06981317f, 1.5707964f },
    },
    {
        { 7.68f, 23.039999f, 5.7599998f, 7.68f, 26.880001f, 5.7599998f, 10.24f, 0.768f, { 0, 0 }, 1 },
        { 2.048f, 15.36f, 1.024f, 20.48f, 1.536f, 20.48f, 153.59999f, 102.399994f, { 0, 0 }, 1 },
    },
    {
        { 0.4f, 0.5f, 1.0f, 0.25f, -1.5707964f, 1.5707964f },
        { 0.2f, 0.25f, 0.5f, 0.125f, -1.5707964f, 1.5707964f },
    },
    { 1.024f, 7.68f, 0.512f, 10.24f, 0.768f, 10.24f, 76.799995f, 51.199997f, { 0, 0 }, 0 },
};
#endif
