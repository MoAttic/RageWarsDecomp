/**
 * @file portal_sn_records.c
 * @brief Psy-Q SN64 link, intelligence type and runtime type record streams of the Portal overlay.
 *
 * The link records are built for US and the type records for US Rev 1.
 * Retail code never reads these tables. They are kept as ROM data under Leftover.
 *
 * @note The N64 CPU is big endian, but the SN tools wrote multi byte fields
 *       little endian. SnLe16 and SnLe32 are byte arrays that hold the low byte
 *       first, and SN_LE16 writes a value in that order.
 * @note The size check typedef under each table fixes its total size in bytes.
 */
#include "data_overlay_sn_records.h"
#include "Common/runtime_declarations.h"

/* G_OVERLAYNINESNRECORDS_US_FEA2C.CPP */
#if defined(VERSION_US)
struct {
    u8 precedingRecordFragment[2];
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record1;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record2;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record3;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record4;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record5;
    struct { u8 opcode; SnLe16 offset; } record6;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record7;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record8;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record9;
    struct { u8 opcode; SnLe16 offset; } record10;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record11;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record12;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record13;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record14;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record15;
    struct { u8 opcode; SnLe16 offset; } record16;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record17;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record18;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record19;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; SnLe16 symbol; } expression; } record20;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; SnLe16 symbol; } expression; } record21;
    struct { u8 opcode; SnLe16 offset; } record22;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record23;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record24;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record25;
    struct { u8 opcode; SnLe16 offset; } record26;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record27;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; SnLe16 symbol; } expression; } record28;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record29;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record30;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record31;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record32;
    struct { u8 opcode; SnLe16 offset; SnLe32 line; } record33;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record34;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record35;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record36;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record37;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record38;
    struct { u8 opcode; SnLe16 offset; } record39;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record40;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record41;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record42;
    struct { u8 opcode; SnLe16 offset; } record43;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record44;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; struct { u8 opcode; SnLe16 section; } left;
        struct { u8 opcode; SnLe32 constant; } right; } expression; } record45;
    struct { u8 opcode; SnLe16 offset; u8 lineDelta; } record46;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; SnLe16 symbol; } expression; } record47;
    struct { u8 opcode; u8 patchKind; SnLe16 offset; struct { u8 opcode; SnLe16 symbol; } expression; } record48;
    struct { u8 opcode; SnLe16 offset; } record49;
    struct { u8 opcode; SnLe16 codeSize; } record50;
} g_portalSnLinkRecords __attribute__((aligned(4))) = {
    { 0xA5, 0x01 },
    { 52, SN_LE16(6112), 3 },
    { 10, 96, SN_LE16(6114), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6118), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 96, SN_LE16(6162), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6166), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 50, SN_LE16(6176) },
    { 52, SN_LE16(6200), 0 },
    { 52, SN_LE16(6200), 3 },
    { 52, SN_LE16(6200), 0 },
    { 50, SN_LE16(6216) },
    { 52, SN_LE16(6216), 7 },
    { 10, 92, SN_LE16(6240), { 44, { 4, SN_LE16(2) }, { 0, SN_LE32(61040) } } },
    { 52, SN_LE16(6248), 2 },
    { 10, 96, SN_LE16(6250), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6254), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 50, SN_LE16(6288) },
    { 10, 96, SN_LE16(6290), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6294), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 52, SN_LE16(6328), 2 },
    { 10, 96, SN_LE16(6358), { 2, SN_LE16(384) } },
    { 10, 98, SN_LE16(6362), { 2, SN_LE16(384) } },
    { 50, SN_LE16(6372) },
    { 52, SN_LE16(6388), 2 },
    { 10, 96, SN_LE16(6430), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6434), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 50, SN_LE16(6480) },
    { 52, SN_LE16(6488), 2 },
    { 10, 92, SN_LE16(6500), { 2, SN_LE16(421) } },
    { 52, SN_LE16(6508), 2 },
    { 52, SN_LE16(6520), 3 },
    { 10, 92, SN_LE16(6520), { 44, { 4, SN_LE16(2) }, { 0, SN_LE32(61020) } } },
    { 52, SN_LE16(6528), 2 },
    { 56, SN_LE16(6540), SN_LE32(5263) },
    { 10, 92, SN_LE16(6552), { 44, { 4, SN_LE16(2) }, { 0, SN_LE32(60704) } } },
    { 52, SN_LE16(6560), 20 },
    { 52, SN_LE16(6584), 0 },
    { 52, SN_LE16(6584), 3 },
    { 52, SN_LE16(6584), 0 },
    { 50, SN_LE16(6604) },
    { 52, SN_LE16(6604), 6 },
    { 10, 96, SN_LE16(6606), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6610), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 50, SN_LE16(6644) },
    { 10, 96, SN_LE16(6646), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 10, 98, SN_LE16(6650), { 44, { 4, SN_LE16(3) }, { 0, SN_LE32(4) } } },
    { 52, SN_LE16(6684), 2 },
    { 10, 96, SN_LE16(6714), { 2, SN_LE16(384) } },
    { 10, 98, SN_LE16(6718), { 2, SN_LE16(384) } },
    { 50, SN_LE16(6728) },
    { 2, SN_LE16(3584) }
};
typedef char g_portalSnLinkRecordsSizeCheck[(sizeof(g_portalSnLinkRecords) == 364) ? 1 : -1];
#endif

/* SN_64_INTELLIGENCE_TYPE_RECORDS_DATA.CPP */
#if defined(VERSION_US_REV1)
struct {
    struct {
        u8 valueTail[3];
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } CGeneratorIntelligence_t_0;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_Type_2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_FiniteTotal_3;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_MaxActive_4;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CGeneratorIntelligence_m_IntervalTime1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CGeneratorIntelligence_m_IntervalTime2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_ObjectIndex_7;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_VariationIndex_8;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleX_9;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleY_10;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleZ_11;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_ParticleType_12;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Unused_13;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[4]; } eos_14;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[22]; } CGeneratorIntelligence_15;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CTurretIntelligence_t_16;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[26]; u8 nameLength; char name[8]; } m_Common_17;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_18;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_GunNode_19;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_RotNode_20;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_RotSpeed_21;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_RotLimit_22;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_SightRadius_23;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_SightAngle_24;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_FireRadius_25;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_FireAngle_26;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_VertDist_27;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_HorizDist_28;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_HorizDir_29;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_MoveSpeed_30;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_StartOffset_31;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[25];
    } m_TargetVisibleMotionType_32;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[28];
    } m_TargetNotVisibleMotionType_33;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } pad1_34;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } pad2_35;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_36;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CTurretIntelligence_37;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } CThrowableIntelligence_t_38;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_39;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_40;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_41;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[4]; } eos_42;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[22]; } CThrowableIntelligence_43;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } CDoorIntelligence_t_44;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_45;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_OpenDuration_46;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_OpenDoorEvent_47;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_CloseDoorEvent_48;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } pad1_49;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } pad2_50;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_AutoOpenRadius_51;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_AutoCloseRadius_52;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } eos_53;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[17]; } CDoorIntelligence_54;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } CDestructibleIntelligence_t_55;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_56;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Health_57;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[3];
    } pad_58;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_59;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_60;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_IdleAnim_61;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_AutoGoRadius_62;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_GoAnim_63;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_GoParticleEffect_64;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_GoSoundEffect_65;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } CDestructibleIntelligence_m_dwGoPickupsFlag1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } CDestructibleIntelligence_m_dwGoPickupsFlag2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_GoDeathAnim_68;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[23];
    } m_GoDeathParticleEffect_69;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_GoDeathSoundEffect_70;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[23];
    } CDestructibleIntelligence_m_dwGoDeathPickupsFlag1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[23];
    } CDestructibleIntelligence_m_dwGoDeathPickupsFlag2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } m_TotemMissionDuration_73;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[23];
    } m_EnemiesAttackingTurok_74;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[26];
    } m_EnemiesToKillToSaveTotem_75;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_ModelIndex_76;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_ModelFrame_77;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[28]; } m_ModelIndexHealthPercentage_78;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[4]; } eos_79;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[25]; } CDestructibleIntelligence_80;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CPickupIntelligence_t_81;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_82;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_83;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_84;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_Time_85;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_86;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CPickupIntelligence_87;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } CInteractiveAnimIntelligence_t_88;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_89;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_StartAnim_90;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[4]; } eos_91;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[28]; } CInteractiveAnimIntelligence_92;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CActionIntelligence_t_93;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_94;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_95;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_96;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_IdleAnim_97;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_IdleModel_98;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_IdleTexture_99;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_AutoGoRadius_100;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_GoAnim_101;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_GoPickupNeeded_102;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_GoPickupNeededText_103;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_GoModel_104;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_GoTexture_105;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_106;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CActionIntelligence_107;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CPlayerIntelligence_t_108;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_109;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_StartHealth_110;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_SpeedScaler_111;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_JumpScaler_112;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_HealHealth_113;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_Aggressiveness_114;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_Accuracy_115;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_Awareness_116;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_Evasiveness_117;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_SeekKillZone_118;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_AvoidDeathZone_119;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_CloseAttackComfort_120;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_MediumAttackComfort_121;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_FarAttackComfort_122;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_WeaponList_123;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[16]; } m_WeaponAccuracy_124;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[17]; } m_WeaponCloseList_125;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[18]; } m_WeaponMediumList_126;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[15]; } m_WeaponFarList_127;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_128;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_CollisionWallRadius_129;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_130;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_CollisionDeadHeight_131;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleX_132;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleY_133;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_ScaleZ_134;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[9]; } m_AmmoMax_135;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_136;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CPlayerIntelligence_137;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } CMorpherIntelligence_t_138;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_139;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_140;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_141;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_AnimSpeed_142;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[4]; } eos_143;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[20]; } CMorpherIntelligence_144;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } CWarpEntranceIntelligence_t_145;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_146;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionRadius_147;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CollisionHeight_148;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_DestinationID_149;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[4]; } eos_150;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[25]; } CWarpEntranceIntelligence_151;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[31];
    } CWeatherGeneratorIntelligence_t_152;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_wFlags_153;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_NumParticles_154;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Radius_155;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_StartHeight_156;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_MinFallVelocity_157;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_MaxFallVelocity_158;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_SlopeX_159;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_SlopeZ_160;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_MinLength_161;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_MaxLength_162;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[13]; } m_UpperColour_163;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[13]; } m_LowerColour_164;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nTexture_165;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_MinWidth_166;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_MaxWidth_167;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_Timeout_168;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[31]; u8 nameLength; char name[4]; } eos_169;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[31]; u8 nameLength; char name[29]; } CWeatherGeneratorIntelligence_170;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } record_134fake_171;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[6]; } Static_172;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[5]; } Enemy_173;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[23]; u8 nameLength; char name[8]; } Platform_174;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[9]; } Generator_175;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[6]; } Turret_176;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[9]; } Throwable_177;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } Door_178;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[12]; } Destructible_179;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[6]; } Pickup_180;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[15]; } InteractiveAnim_181;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[6]; } Action_182;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[6]; } Player_183;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[7]; } Morpher_184;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[12]; } WarpEntrance_185;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[31]; u8 nameLength; char name[16]; } WeatherGenerator_186;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[4]; } eos_187;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CIntelligence_t_188;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_nType_189;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_190;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } CIntelligence_m_LODDist2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } m_Id_192;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nModel_193;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } CIntelligence_m_nModel2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_nShadowModel_195;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CIntelligence_m_nShadowModel2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nTexture_197;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[3];
    } pad_198;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[1]; } u_199;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_200;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CIntelligence_201;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } Behaviors_202;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } GROUND_BEHAVIOR_203;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } AIR_BEHAVIOR_204;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } UNDERWATER_BEHAVIOR_205;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } BEHAVIOR_COUNT_206;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[9]; u8 nameLength; char name[4]; } eos_207;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CBehavior_t_208;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[6]; } m_Type_209;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CurrentBehavior_210;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[4]; } eos_211;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[9]; } CBehavior_212;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } record_135fake_213;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_float_214;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } m_int_215;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[11]; } m_pAnimInst_216;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_DWORD_217;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } m_Bytes_218;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } m_Words_219;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[10]; } m_Behavior_220;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_BOOL_221;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[4]; } eos_222;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } CMiscVar_t_223;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[1]; } u_224;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } eos_225;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } CMiscVar_226;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } CAI_t_227;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_228;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Health_229;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_StartHealth_230;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_dwModelFlags_231;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_TranqHealth_232;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } padding_233;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_FlinchCountdown_234;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_FlinchTime_235;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_FlinchNode_236;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[13]; } m_vFlinchAxis_237;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_HeadTurn_238;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_HeadTilt_239;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[12]; } m_pModeTable_240;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } m_pModeInfo_241;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_Mode_242;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_ModeLastFrame_243;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_ModeBefore_244;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Action_245;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_ModeLastFrameFlags_246;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_ModeFlags_247;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_ModeTime_248;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_ActionTime_249;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[15]; } m_vPosLastFrame_250;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[13]; } m_vDesiredPos_251;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_RotYLastFrame_252;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_MoveTime_253;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[9]; } m_pLeader_254;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[15]; } m_vTargetOffset_255;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[17]; } m_pTargetOverride_256;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_TargetOverrideTime_257;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[14]; } m_pSightTarget_258;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[18]; } m_pPathAvoidRegion_259;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[13]; } m_pPathTarget_260;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_PathRotY_261;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_PathHeight_262;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[11]; } m_PathTrack_263;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_StartRotY_264;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[11]; } m_vStartPos_265;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[14]; } m_pStartRegion_266;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[11]; } m_vLeashPos_267;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[14]; } m_pLeashRegion_268;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_AnimSpeed_269;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_ModeAnimSpeed_270;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_AnimType_271;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_AnimIndex_272;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_AnimPlayed_273;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_Aggression_274;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_FreezeTime_275;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_PathFindCount_276;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } m_FramesSinceLastPainSFX_277;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_DeathRegionTimer_278;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_OnFireTimer_279;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[13]; } m_vBoreTarget_280;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[17]; } m_vBoreCollNormal_281;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[19]; } m_vLaserSightSource_282;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[23]; } m_pAttachedLoopingSound_283;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } m_UseAlternateModel_284;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_wLimbStatus_285;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[3];
    } pad_286;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_pfAdvance_287;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_pfDraw_288;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_pfDecreaseHealth_289;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_pfCollision_290;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_pfHitByParticle_291;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } m_pfCalculateOrientationMatrix_292;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_pfSpecialEffects_293;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M0_294;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M1_295;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M2_296;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M3_297;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M4_298;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M5_299;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M6_300;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M7_301;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M8_302;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } m_M9_303;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M10_304;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M11_305;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M12_306;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M13_307;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M14_308;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M15_309;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M16_310;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M17_311;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[5]; } m_M18_312;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[5]; u8 nameLength; char name[4]; } eos_313;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[5]; u8 nameLength; char name[3]; } CAI_314;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CAnimCompInfo_t_315;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } SmoothSize_316;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } nFrames_317;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } DecompMode_318;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } Tolerance_319;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } nRot_320;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } nTrans_321;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } nNewFrames_322;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } FrameScale_323;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_324;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CAnimCompInfo_325;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } CROMInitialOrientation_t_326;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vPos_327;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotX_328;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotY_329;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotZ_330;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotT_331;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[4]; } eos_332;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[22]; } CROMInitialOrientation_333;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CROMNodeIndex_t_334;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_nTranslationSet_335;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_nRotationSet_336;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_337;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CROMNodeIndex_338;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } CTranslationOffset_t_339;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_vOffset_340;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } m_vScale_341;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[4]; } eos_342;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[18]; } CTranslationOffset_343;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CROMTransition_t_344;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_BlendFromLength_345;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_nExitToFrame_346;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_BlendStart_347;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_BlendFinish_348;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } m_FPS_349;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_350;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CROMTransition_351;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CROMTransitionEntry_t_352;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_nRequestedAnim_353;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_nWaitForFrame_354;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_nDeliveredAnim_355;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_356;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CROMTransitionEntry_357;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } EventValueFormats_358;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT1A_359;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT2A_360;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT2B_361;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT3A_362;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT4A_363;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT6A_364;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } EVENT_FORMAT7A_365;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } EVENT_FORMATS_366;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[4]; } eos_367;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat1a_368;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat1a_m_s32_Value1;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_370;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat1a_371;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat2a_372;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat2a_m_s32_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat2a_m_s32_Value2;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_375;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat2a_376;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat2b_377;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat2b_m_s32_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat2b_m_f32_Value2;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_380;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat2b_381;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat3a_382;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat3a_m_s32_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat3a_m_s16_Value2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat3a_m_s8_Value3;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_386;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat3a_387;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat4a_388;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat4a_m_s16_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat4a_m_s16_Value2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat4a_m_s16_Value3;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat4a_m_s16_Value4;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_393;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat4a_394;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat6a_395;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat6a_m_s16_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CEventValueFormat6a_m_s16_Value2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat6a_m_s8_Value3;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat6a_m_s8_Value4;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat6a_m_s8_Value5;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat6a_m_s8_Value6;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_402;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat6a_403;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } s_CEventValueFormat7a_404;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value1;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value3;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value4;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value5;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value6;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CEventValueFormat7a_m_u8_Value7;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_412;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CEventValueFormat7a_413;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } record_136fake_414;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format1a_415;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format2a_416;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format2b_417;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format3a_418;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format4a_419;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format6a_420;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_Format7a_421;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[4]; } eos_422;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } s_CEventValue_423;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[8]; u8 nameLength; char name[1]; } u_424;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[4]; } eos_425;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } CEventValue_426;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CROMEventEntry_t_427;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nFrame_428;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nEvent_429;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_nNode_430;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[3];
    } pad_431;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_vOffset_432;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[7]; } m_Value_433;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_434;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CROMEventEntry_435;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } CVisBits_t_436;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[4]; } Bits_437;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } eos_438;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } CVisBits_439;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CROMCornerEnc_t_440;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } x_441;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } y_442;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } z_443;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } c_444;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_445;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CROMCornerEnc_446;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CROMCorner_t_447;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_vCorner_448;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_Ceiling_449;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_450;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CROMCorner_451;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CROMRegionSet_t_452;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[10]; } m_FogColor_453;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_WaterColor_454;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_FogStart_455;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_WaterStart_456;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_FarClip_457;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_FieldOfView_458;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_WaterFarClip_459;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_WaterFieldOfView_460;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_WaterElevation_461;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_BlendLength_462;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_DeathTimeDelay_463;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_CameraVertEyeOffset_464;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } m_CameraMovementScaler_465;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_JumpPadEndX_466;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_JumpPadEndY_467;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_JumpPadEndZ_468;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_JumpPadHeight_469;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_470;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_WarpID_471;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[26];
    } m_PressurePlateSoundNumber_472;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_SaveCheckpointID_473;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_PressureID_474;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_DeathHitPoints_475;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } CROMRegionSet_m_wFlags2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } CROMRegionSet_m_wFlags3;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_wSkyLayers_478;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_GroundMat_479;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_WallMat_480;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_MusicID_481;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_AmbientSounds_482;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_MapColor_483;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_CurrentStrength_484;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_JumpPadTime_485;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } m_CurrentDirectionX_486;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } m_CurrentDirectionY_487;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } m_CurrentDirectionZ_488;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_WeatherID_489;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_490;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CROMRegionSet_491;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CROMRegion_t_492;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nRegionSet_493;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_wFlags_494;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[9]; } m_Corners_495;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[11]; } m_Neighbors_496;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_VisBits_497;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_498;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CROMRegion_499;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } CGameRegion_t_500;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nRegionSet_501;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_wFlags_502;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } m_pCorners_503;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[13]; u8 nameLength; char name[12]; } m_pNeighbors_504;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_VisBits_505;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[4]; } eos_506;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } CGameRegion_507;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CROMBounds_t_508;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vMin_509;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vMax_510;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_511;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CROMBounds_512;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } CBoundsRect_t_513;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_MinX_514;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_MinZ_515;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_MaxX_516;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_MaxZ_517;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[4]; } eos_518;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } CBoundsRect_519;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } CROMRegionBlock_t_520;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[12]; } m_BoundsRect_521;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nRegions_522;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[4]; } eos_523;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[15]; } CROMRegionBlock_524;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CROMGridBounds_t_525;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[12]; } m_BoundsRect_526;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_bEmpty_527;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_528;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CROMGridBounds_529;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CInstanceHdr_t_530;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_Type_531;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nModel_532;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_nShadowModel_533;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nTexture_534;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nObjType_535;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } PADDING_536;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vPos_537;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[16]; } m_pCurrentRegion_538;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } m_pI_539;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[4]; } eos_540;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[12]; } CInstanceHdr_541;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } CAnimInstanceHdr_t_542;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[2]; } ih_543;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[11]; } m_vVelocity_544;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[10]; } m_vCurrent_545;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[16]; } m_pInstanceBelow_546;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_CollFlags_547;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_GroundMaterial_548;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_GroundHeight_549;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[15]; } m_vGroundNormal_550;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[18]; u8 nameLength; char name[4]; } eos_551;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[18]; u8 nameLength; char name[16]; } CAnimInstanceHdr_552;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } s_ISet_553;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_BlockCount_554;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[9]; } m_Offsets_555;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[4]; } eos_556;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[5]; } CISet_557;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } s_USet_558;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_BlockSize_559;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_BlockCount_560;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } m_Array_561;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[4]; } eos_562;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[5]; } CUSet_563;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CHeapBlock_t_564;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pFreeLast_565;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pFreeNext_566;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pUsedLast_567;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pUsedNext_568;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } Used_569;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } Free_570;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_571;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CHeapBlock_572;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } CHeap_t_573;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } MemStart_574;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } MemEnd_575;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pFreeHead_576;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pFreeTail_577;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[9]; } pUsedHead_578;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[4]; } eos_579;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[5]; } CHeap_580;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } pfnTHREADMAIN_581;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CLoaderEntry_t_582;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } pAddress_583;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } pDest_584;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } Length_585;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } pReplyQueue_586;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } pReplyMessage_587;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } dwFlags_588;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[5]; } pLast_589;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[5]; } pNext_590;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[4]; } eos_591;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[12]; } CLoaderEntry_592;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } CLoader_t_593;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } Thread_594;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[5]; } Queue_595;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[4]; } Msgs_596;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[12]; } PiReplyQueue_597;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } PiReplyMsg_598;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[5]; } Stack_599;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[14]; u8 nameLength; char name[7]; } Entries_600;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[8]; } FreeList_601;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[8]; } UsedList_602;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[9]; u8 nameLength; char name[4]; } eos_603;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[9]; u8 nameLength; char name[7]; } CLoader_604;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } pfnDECOMPRESSCALLBACK_605;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CMemEntry_t_606;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } pData_607;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } Size_608;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } nLocks_609;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } dwFlags_610;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[3];
    } Age_611;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } pCacheEntry_612;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[5]; } pLast_613;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[5]; } pNext_614;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[8]; } pPosLast_615;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[8]; } pPosNext_616;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[4]; } eos_617;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[9]; } CMemEntry_618;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } CCacheNtry2_t_619;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[9]; } pMemEntry_620;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[19]; } pReferencedMemEntry_621;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } pRequestID_622;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } RequestLength_623;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } dwFlags_624;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } DecompressCallback_625;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } pNotifyID_626;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } dwMemFlags_627;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[21]; } pDecompressReplyQueue_628;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[5]; } pNext_629;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[5]; } pLast_630;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[4]; } eos_631;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } CCacheNtry2_632;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CDecompressor_t_633;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } Thread_634;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[5]; } Queue_635;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[4]; } Msgs_636;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[5]; } Stack_637;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } LastDecompress_638;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_639;
    u8 incompleteRecord[22];
} g_intelligenceTypeRecords __attribute__((aligned(1))) = {
    { { 0, 0, 0 }, 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(40), 24, "CGeneratorIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 6, "m_Type" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 13, "m_FiniteTotal" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 11, "m_MaxActive" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 15, "m_IntervalTime1" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 15, "m_IntervalTime2" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 13, "m_ObjectIndex" },
    { SN_LE32(22), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 16, "m_VariationIndex" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleX" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleY" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleZ" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 14, "m_ParticleType" },
    { SN_LE32(38), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_Unused" },
    { SN_LE32(40), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(40), SN_LE16(0), 24, "CGeneratorIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(40), SN_LE16(0), 24, "CGeneratorIntelligence_t", 22,
    "CGeneratorIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(116), 21, "CTurretIntelligence_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(56), SN_LE16(0), 26, "CCommonEnemyIntelligence_t", 8,
    "m_Common" },
    { SN_LE32(56), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(60), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 9, "m_GunNode" },
    { SN_LE32(64), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 9, "m_RotNode" },
    { SN_LE32(68), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_RotSpeed" },
    { SN_LE32(72), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_RotLimit" },
    { SN_LE32(76), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_SightRadius" },
    { SN_LE32(80), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_SightAngle" },
    { SN_LE32(84), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_FireRadius" },
    { SN_LE32(88), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_FireAngle" },
    { SN_LE32(92), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_VertDist" },
    { SN_LE32(96), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_HorizDist" },
    { SN_LE32(100), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_HorizDir" },
    { SN_LE32(104), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_MoveSpeed" },
    { SN_LE32(108), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_StartOffset" },
    { SN_LE32(112), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 25, "m_TargetVisibleMotionType" },
    { SN_LE32(113), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 28, "m_TargetNotVisibleMotionType" },
    { SN_LE32(114), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 4, "pad1" },
    { SN_LE32(115), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 4, "pad2" },
    { SN_LE32(116), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(116), SN_LE16(0), 21, "CTurretIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(116), SN_LE16(0), 21, "CTurretIntelligence_t", 19,
    "CTurretIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 24, "CThrowableIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 24, "CThrowableIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 24, "CThrowableIntelligence_t", 22,
    "CThrowableIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 19, "CDoorIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_OpenDuration" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_OpenDoorEvent" },
    { SN_LE32(9), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 16, "m_CloseDoorEvent" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 4, "pad1" },
    { SN_LE32(11), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 4, "pad2" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 16, "m_AutoOpenRadius" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_AutoCloseRadius" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 19, "CDoorIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CDoorIntelligence_t", 17,
    "CDoorIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(84), 27, "CDestructibleIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_Health" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 3, "pad" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 10, "m_IdleAnim" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_AutoGoRadius" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 8, "m_GoAnim" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 18, "m_GoParticleEffect" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 15, "m_GoSoundEffect" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 18, "m_dwGoPickupsFlag1" },
    { SN_LE32(40), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 18, "m_dwGoPickupsFlag2" },
    { SN_LE32(44), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 13, "m_GoDeathAnim" },
    { SN_LE32(48), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 23, "m_GoDeathParticleEffect" },
    { SN_LE32(52), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 20, "m_GoDeathSoundEffect" },
    { SN_LE32(56), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 23, "m_dwGoDeathPickupsFlag1" },
    { SN_LE32(60), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 23, "m_dwGoDeathPickupsFlag2" },
    { SN_LE32(64), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 22, "m_TotemMissionDuration" },
    { SN_LE32(68), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 23, "m_EnemiesAttackingTurok" },
    { SN_LE32(70), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 26, "m_EnemiesToKillToSaveTotem" },
    { SN_LE32(72), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_ModelIndex" },
    { SN_LE32(76), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_ModelFrame" },
    { SN_LE32(80), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 28,
    "m_ModelIndexHealthPercentage" },
    { SN_LE32(84), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(84), SN_LE16(0), 27, "CDestructibleIntelligence_t", 4,
    ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(84), SN_LE16(0), 27, "CDestructibleIntelligence_t", 25,
    "CDestructibleIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 21, "CPickupIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_Time" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 21, "CPickupIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 21, "CPickupIntelligence_t", 19,
    "CPickupIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 30, "CInteractiveAnimIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 11, "m_StartAnim" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 30, "CInteractiveAnimIntelligence_t", 4,
    ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 30, "CInteractiveAnimIntelligence_t", 28,
    "CInteractiveAnimIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(28), 21, "CActionIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 10, "m_IdleAnim" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_IdleModel" },
    { SN_LE32(15), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 13, "m_IdleTexture" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_AutoGoRadius" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_GoAnim" },
    { SN_LE32(22), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 16, "m_GoPickupNeeded" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 20, "m_GoPickupNeededText" },
    { SN_LE32(26), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 9, "m_GoModel" },
    { SN_LE32(27), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_GoTexture" },
    { SN_LE32(28), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(28), SN_LE16(0), 21, "CActionIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(28), SN_LE16(0), 21, "CActionIntelligence_t", 19,
    "CActionIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(372), 21, "CPlayerIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 13, "m_StartHealth" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_SpeedScaler" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_JumpScaler" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_HealHealth" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 16, "m_Aggressiveness" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_Accuracy" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_Awareness" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_Evasiveness" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_SeekKillZone" },
    { SN_LE32(40), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 16, "m_AvoidDeathZone" },
    { SN_LE32(44), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 20, "m_CloseAttackComfort" },
    { SN_LE32(48), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 21, "m_MediumAttackComfort" },
    { SN_LE32(52), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 18, "m_FarAttackComfort" },
    { SN_LE32(56), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(32), SN_LE16(1), SN_LE32(8), 0, 12, "m_WeaponList" },
    { SN_LE32(88), 0x96, SN_LE16(8), SN_LE16(54), SN_LE32(32), SN_LE16(1), SN_LE32(8), 0, 16, "m_WeaponAccuracy" },
    { SN_LE32(120), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(32), SN_LE16(1), SN_LE32(8), 0, 17, "m_WeaponCloseList" },
    { SN_LE32(152), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(32), SN_LE16(1), SN_LE32(8), 0, 18, "m_WeaponMediumList" },
    { SN_LE32(184), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(32), SN_LE16(1), SN_LE32(8), 0, 15, "m_WeaponFarList" },
    { SN_LE32(216), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(220), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 21, "m_CollisionWallRadius" },
    { SN_LE32(224), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(228), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 21, "m_CollisionDeadHeight" },
    { SN_LE32(232), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleX" },
    { SN_LE32(236), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleY" },
    { SN_LE32(240), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_ScaleZ" },
    { SN_LE32(244), 0x96, SN_LE16(8), SN_LE16(52), SN_LE32(128), SN_LE16(1), SN_LE32(32), 0, 9, "m_AmmoMax" },
    { SN_LE32(372), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(372), SN_LE16(0), 21, "CPlayerIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(372), SN_LE16(0), 21, "CPlayerIntelligence_t", 19,
    "CPlayerIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 22, "CMorpherIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_AnimSpeed" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 22, "CMorpherIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 22, "CMorpherIntelligence_t", 20,
    "CMorpherIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 27, "CWarpEntranceIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionRadius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 17, "m_CollisionHeight" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 15, "m_DestinationID" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 27, "CWarpEntranceIntelligence_t", 4,
    ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 27, "CWarpEntranceIntelligence_t", 25,
    "CWarpEntranceIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(44), 31, "CWeatherGeneratorIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_wFlags" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 14, "m_NumParticles" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 8, "m_Radius" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_StartHeight" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 17, "m_MinFallVelocity" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 17, "m_MaxFallVelocity" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_SlopeX" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_SlopeZ" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_MinLength" },
    { SN_LE32(22), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_MaxLength" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 13, "m_UpperColour" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 13, "m_LowerColour" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 10, "m_nTexture" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 10, "m_MinWidth" },
    { SN_LE32(38), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 10, "m_MaxWidth" },
    { SN_LE32(40), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 9, "m_Timeout" },
    { SN_LE32(44), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(44), SN_LE16(0), 31, "CWeatherGeneratorIntelligence_t", 4,
    ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(44), SN_LE16(0), 31, "CWeatherGeneratorIntelligence_t", 29,
    "CWeatherGeneratorIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(12), SN_LE16(9), SN_LE32(372), 8, ".134fake" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(20), SN_LE16(0), 21, "CStaticIntelligence_t", 6, "Static" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(140), SN_LE16(0), 20, "CEnemyIntelligence_t", 5, "Enemy" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(96), SN_LE16(0), 23, "CPlatformIntelligence_t", 8,
    "Platform" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(40), SN_LE16(0), 24, "CGeneratorIntelligence_t", 9,
    "Generator" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(116), SN_LE16(0), 21, "CTurretIntelligence_t", 6, "Turret" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(12), SN_LE16(0), 24, "CThrowableIntelligence_t", 9,
    "Throwable" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CDoorIntelligence_t", 4, "Door" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(84), SN_LE16(0), 27, "CDestructibleIntelligence_t", 12,
    "Destructible" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(16), SN_LE16(0), 21, "CPickupIntelligence_t", 6, "Pickup" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 30, "CInteractiveAnimIntelligence_t", 15,
    "InteractiveAnim" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(28), SN_LE16(0), 21, "CActionIntelligence_t", 6, "Action" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(372), SN_LE16(0), 21, "CPlayerIntelligence_t", 6, "Player" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(16), SN_LE16(0), 22, "CMorpherIntelligence_t", 7, "Morpher" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(16), SN_LE16(0), 27, "CWarpEntranceIntelligence_t", 12,
    "WarpEntrance" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(44), SN_LE16(0), 31, "CWeatherGeneratorIntelligence_t", 16,
    "WeatherGenerator" },
    { SN_LE32(372), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(372), SN_LE16(0), 8, ".134fake", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(392), 15, "CIntelligence_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 7, "m_nType" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_LODDist2" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 4, "m_Id" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 8, "m_nModel" },
    { SN_LE32(15), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 9, "m_nModel2" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 14, "m_nShadowModel" },
    { SN_LE32(17), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_nShadowModel2" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 10, "m_nTexture" },
    { SN_LE32(19), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 3, "pad" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(9), SN_LE32(372), SN_LE16(0), 8, ".134fake", 1, "u" },
    { SN_LE32(392), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(392), SN_LE16(0), 15, "CIntelligence_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(392), SN_LE16(0), 15, "CIntelligence_t", 13, "CIntelligence" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 9, "Behaviors" },
    { SN_LE32(0), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 15, "GROUND_BEHAVIOR" },
    { SN_LE32(1), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 12, "AIR_BEHAVIOR" },
    { SN_LE32(2), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "UNDERWATER_BEHAVIOR" },
    { SN_LE32(3), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "BEHAVIOR_COUNT" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 9, "Behaviors", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 11, "CBehavior_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(50), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 6, "m_Type" },
    { SN_LE32(3), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 17, "m_CurrentBehavior" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 11, "CBehavior_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 11, "CBehavior_t", 9, "CBehavior" },
    { SN_LE32(0), 0x94, SN_LE16(12), SN_LE16(9), SN_LE32(4), 8, ".135fake" },
    { SN_LE32(0), 0x94, SN_LE16(11), SN_LE16(6), SN_LE32(0), 7, "m_float" },
    { SN_LE32(0), 0x94, SN_LE16(11), SN_LE16(4), SN_LE32(0), 5, "m_int" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(24), SN_LE32(0), SN_LE16(0), 21, "CGameObjectInstance_t", 11,
    "m_pAnimInst" },
    { SN_LE32(0), 0x94, SN_LE16(11), SN_LE16(15), SN_LE32(0), 7, "m_DWORD" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 7, "m_Bytes" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(61), SN_LE32(4), SN_LE16(1), SN_LE32(2), 0, 7, "m_Words" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(4), SN_LE16(0), 11, "CBehavior_t", 10, "m_Behavior" },
    { SN_LE32(0), 0x94, SN_LE16(11), SN_LE16(4), SN_LE32(0), 6, "m_BOOL" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 8, ".135fake", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 10, "CMiscVar_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(9), SN_LE32(4), SN_LE16(0), 8, ".135fake", 1, "u" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 8, "CMiscVar" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(368), 5, "CAI_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 8, "m_Health" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 13, "m_StartHealth" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 14, "m_dwModelFlags" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 13, "m_TranqHealth" },
    { SN_LE32(17), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 7, "padding" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 17, "m_FlinchCountdown" },
    { SN_LE32(19), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 12, "m_FlinchTime" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(50), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_FlinchNode" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 13, "m_vFlinchAxis" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_HeadTurn" },
    { SN_LE32(40), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_HeadTilt" },
    { SN_LE32(44), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CAIModeInfo_t", 12, "m_pModeTable" },
    { SN_LE32(48), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CAIModeInfo_t", 11, "m_pModeInfo" },
    { SN_LE32(52), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 6, "m_Mode" },
    { SN_LE32(53), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_ModeLastFrame" },
    { SN_LE32(54), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 12, "m_ModeBefore" },
    { SN_LE32(55), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 8, "m_Action" },
    { SN_LE32(56), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 20, "m_ModeLastFrameFlags" },
    { SN_LE32(60), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 11, "m_ModeFlags" },
    { SN_LE32(64), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_ModeTime" },
    { SN_LE32(68), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_ActionTime" },
    { SN_LE32(72), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 15, "m_vPosLastFrame" },
    { SN_LE32(84), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 13, "m_vDesiredPos" },
    { SN_LE32(96), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 15, "m_RotYLastFrame" },
    { SN_LE32(100), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_MoveTime" },
    { SN_LE32(104), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 21, "CGameObjectInstance_t", 9,
    "m_pLeader" },
    { SN_LE32(108), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 15, "m_vTargetOffset" },
    { SN_LE32(120), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 21, "CGameObjectInstance_t", 17,
    "m_pTargetOverride" },
    { SN_LE32(124), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 20, "m_TargetOverrideTime" },
    { SN_LE32(128), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 21, "CGameObjectInstance_t", 14,
    "m_pSightTarget" },
    { SN_LE32(132), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CGameRegion_t", 18,
    "m_pPathAvoidRegion" },
    { SN_LE32(136), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 21, "CGameObjectInstance_t", 13,
    "m_pPathTarget" },
    { SN_LE32(140), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_PathRotY" },
    { SN_LE32(144), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_PathHeight" },
    { SN_LE32(148), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(8), SN_LE16(0), 10, "CPathTrack", 11, "m_PathTrack" },
    { SN_LE32(156), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_StartRotY" },
    { SN_LE32(160), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 11, "m_vStartPos" },
    { SN_LE32(172), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CGameRegion_t", 14, "m_pStartRegion" },
    { SN_LE32(176), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 11, "m_vLeashPos" },
    { SN_LE32(188), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CGameRegion_t", 14, "m_pLeashRegion" },
    { SN_LE32(192), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_AnimSpeed" },
    { SN_LE32(196), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 15, "m_ModeAnimSpeed" },
    { SN_LE32(200), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 10, "m_AnimType" },
    { SN_LE32(202), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_AnimIndex" },
    { SN_LE32(203), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 12, "m_AnimPlayed" },
    { SN_LE32(204), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 12, "m_Aggression" },
    { SN_LE32(205), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 12, "m_FreezeTime" },
    { SN_LE32(206), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_PathFindCount" },
    { SN_LE32(207), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 24, "m_FramesSinceLastPainSFX" },
    { SN_LE32(208), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 18, "m_DeathRegionTimer" },
    { SN_LE32(212), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_OnFireTimer" },
    { SN_LE32(216), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 13, "m_vBoreTarget" },
    { SN_LE32(228), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 17, "m_vBoreCollNormal" },
    { SN_LE32(240), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 19,
    "m_vLaserSightSource" },
    { SN_LE32(252), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(32), SN_LE16(0), 19, "CLoopingSoundData_t", 23,
    "m_pAttachedLoopingSound" },
    { SN_LE32(256), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 19, "m_UseAlternateModel" },
    { SN_LE32(258), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 13, "m_wLimbStatus" },
    { SN_LE32(260), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 3, "pad" },
    { SN_LE32(264), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 11, "m_pfAdvance" },
    { SN_LE32(268), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 8, "m_pfDraw" },
    { SN_LE32(272), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 18, "m_pfDecreaseHealth" },
    { SN_LE32(276), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 13, "m_pfCollision" },
    { SN_LE32(280), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 17, "m_pfHitByParticle" },
    { SN_LE32(284), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 30, "m_pfCalculateOrientationMatrix" },
    { SN_LE32(288), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 18, "m_pfSpecialEffects" },
    { SN_LE32(292), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M0" },
    { SN_LE32(296), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M1" },
    { SN_LE32(300), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M2" },
    { SN_LE32(304), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M3" },
    { SN_LE32(308), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M4" },
    { SN_LE32(312), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M5" },
    { SN_LE32(316), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M6" },
    { SN_LE32(320), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M7" },
    { SN_LE32(324), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M8" },
    { SN_LE32(328), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 4, "m_M9" },
    { SN_LE32(332), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M10" },
    { SN_LE32(336), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M11" },
    { SN_LE32(340), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M12" },
    { SN_LE32(344), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M13" },
    { SN_LE32(348), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M14" },
    { SN_LE32(352), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M15" },
    { SN_LE32(356), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M16" },
    { SN_LE32(360), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M17" },
    { SN_LE32(364), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CMiscVar_t", 5, "m_M18" },
    { SN_LE32(368), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(368), SN_LE16(0), 5, "CAI_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(368), SN_LE16(0), 5, "CAI_t", 3, "CAI" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(32), 15, "CAnimCompInfo_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 10, "SmoothSize" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 7, "nFrames" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 10, "DecompMode" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 9, "Tolerance" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 4, "nRot" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 6, "nTrans" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "nNewFrames" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "FrameScale" },
    { SN_LE32(32), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(32), SN_LE16(0), 15, "CAnimCompInfo_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(32), SN_LE16(0), 15, "CAnimCompInfo_t", 13, "CAnimCompInfo" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 24, "CROMInitialOrientation_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vPos" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 6, "m_RotX" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 6, "m_RotY" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 6, "m_RotZ" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 6, "m_RotT" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 24, "CROMInitialOrientation_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 24, "CROMInitialOrientation_t", 22,
    "CROMInitialOrientation" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 15, "CROMNodeIndex_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 17, "m_nTranslationSet" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 14, "m_nRotationSet" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 15, "CROMNodeIndex_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CROMNodeIndex_t", 13, "CROMNodeIndex" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 20, "CTranslationOffset_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 9, "m_vOffset" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 8, "m_vScale" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 20, "CTranslationOffset_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 20, "CTranslationOffset_t", 18,
    "CTranslationOffset" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 16, "CROMTransition_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 17, "m_BlendFromLength" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 14, "m_nExitToFrame" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_BlendStart" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 13, "m_BlendFinish" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 5, "m_FPS" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 16, "CROMTransition_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 16, "CROMTransition_t", 14,
    "CROMTransition" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 21, "CROMTransitionEntry_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 16, "m_nRequestedAnim" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 15, "m_nWaitForFrame" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 16, "m_nDeliveredAnim" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 21, "CROMTransitionEntry_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 21, "CROMTransitionEntry_t", 19,
    "CROMTransitionEntry" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 17, "EventValueFormats" },
    { SN_LE32(0), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT1A" },
    { SN_LE32(1), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT2A" },
    { SN_LE32(2), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT2B" },
    { SN_LE32(3), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT3A" },
    { SN_LE32(4), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT4A" },
    { SN_LE32(5), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT6A" },
    { SN_LE32(6), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 14, "EVENT_FORMAT7A" },
    { SN_LE32(7), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 13, "EVENT_FORMATS" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 17, "EventValueFormats", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 21, "s_CEventValueFormat1a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_s32_Value1" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 21, "s_CEventValueFormat1a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 21, "s_CEventValueFormat1a", 19,
    "CEventValueFormat1a" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 21, "s_CEventValueFormat2a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_s32_Value1" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_s32_Value2" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2a", 19,
    "CEventValueFormat2a" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 21, "s_CEventValueFormat2b" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_s32_Value1" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 12, "m_f32_Value2" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2b", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2b", 19,
    "CEventValueFormat2b" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 21, "s_CEventValueFormat3a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_s32_Value1" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value2" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_s8_Value3" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat3a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat3a", 19,
    "CEventValueFormat3a" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 21, "s_CEventValueFormat4a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value1" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value2" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value3" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value4" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat4a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat4a", 19,
    "CEventValueFormat4a" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 21, "s_CEventValueFormat6a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value1" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_s16_Value2" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_s8_Value3" },
    { SN_LE32(5), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_s8_Value4" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_s8_Value5" },
    { SN_LE32(7), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_s8_Value6" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat6a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat6a", 19,
    "CEventValueFormat6a" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(7), 21, "s_CEventValueFormat7a" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value1" },
    { SN_LE32(1), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value2" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value3" },
    { SN_LE32(3), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value4" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value5" },
    { SN_LE32(5), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value6" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_u8_Value7" },
    { SN_LE32(7), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(7), SN_LE16(0), 21, "s_CEventValueFormat7a", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(7), SN_LE16(0), 21, "s_CEventValueFormat7a", 19,
    "CEventValueFormat7a" },
    { SN_LE32(0), 0x94, SN_LE16(12), SN_LE16(9), SN_LE32(8), 8, ".136fake" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(4), SN_LE16(0), 21, "s_CEventValueFormat1a", 10,
    "m_Format1a" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2a", 10,
    "m_Format2a" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat2b", 10,
    "m_Format2b" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat3a", 10,
    "m_Format3a" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat4a", 10,
    "m_Format4a" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(8), SN_LE16(0), 21, "s_CEventValueFormat6a", 10,
    "m_Format6a" },
    { SN_LE32(0), 0x96, SN_LE16(11), SN_LE16(8), SN_LE32(7), SN_LE16(0), 21, "s_CEventValueFormat7a", 10,
    "m_Format7a" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 8, ".136fake", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 13, "s_CEventValue" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(9), SN_LE32(8), SN_LE16(0), 8, ".136fake", 1, "u" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 13, "s_CEventValue", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 13, "s_CEventValue", 11, "CEventValue" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(28), 16, "CROMEventEntry_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_nFrame" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_nEvent" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 7, "m_nNode" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 3, "pad" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 9, "m_vOffset" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(8), SN_LE16(0), 13, "s_CEventValue", 7, "m_Value" },
    { SN_LE32(28), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(28), SN_LE16(0), 16, "CROMEventEntry_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(28), SN_LE16(0), 16, "CROMEventEntry_t", 14,
    "CROMEventEntry" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 10, "CVisBits_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(4), SN_LE16(1), SN_LE32(1), 0, 4, "Bits" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 10, "CVisBits_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CVisBits_t", 8, "CVisBits" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 15, "CROMCornerEnc_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 1, "x" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 1, "y" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 1, "z" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 1, "c" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 15, "CROMCornerEnc_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 15, "CROMCornerEnc_t", 13, "CROMCornerEnc" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 12, "CROMCorner_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 9, "m_vCorner" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 9, "m_Ceiling" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 12, "CROMCorner_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 12, "CROMCorner_t", 10, "CROMCorner" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(100), 15, "CROMRegionSet_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 10, "m_FogColor" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_WaterColor" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 10, "m_FogStart" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 12, "m_WaterStart" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 9, "m_FarClip" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_FieldOfView" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_WaterFarClip" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 18, "m_WaterFieldOfView" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 16, "m_WaterElevation" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_BlendLength" },
    { SN_LE32(40), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 16, "m_DeathTimeDelay" },
    { SN_LE32(44), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 21, "m_CameraVertEyeOffset" },
    { SN_LE32(48), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 22, "m_CameraMovementScaler" },
    { SN_LE32(52), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_JumpPadEndX" },
    { SN_LE32(56), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_JumpPadEndY" },
    { SN_LE32(60), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_JumpPadEndZ" },
    { SN_LE32(64), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 15, "m_JumpPadHeight" },
    { SN_LE32(68), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(72), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_WarpID" },
    { SN_LE32(74), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 26, "m_PressurePlateSoundNumber" },
    { SN_LE32(76), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 18, "m_SaveCheckpointID" },
    { SN_LE32(78), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_PressureID" },
    { SN_LE32(80), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 16, "m_DeathHitPoints" },
    { SN_LE32(82), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 9, "m_wFlags2" },
    { SN_LE32(84), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 9, "m_wFlags3" },
    { SN_LE32(86), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_wSkyLayers" },
    { SN_LE32(88), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 11, "m_GroundMat" },
    { SN_LE32(89), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 9, "m_WallMat" },
    { SN_LE32(90), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 9, "m_MusicID" },
    { SN_LE32(91), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 15, "m_AmbientSounds" },
    { SN_LE32(92), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 10, "m_MapColor" },
    { SN_LE32(93), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 17, "m_CurrentStrength" },
    { SN_LE32(94), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 13, "m_JumpPadTime" },
    { SN_LE32(95), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 19, "m_CurrentDirectionX" },
    { SN_LE32(96), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 19, "m_CurrentDirectionY" },
    { SN_LE32(97), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 19, "m_CurrentDirectionZ" },
    { SN_LE32(98), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_WeatherID" },
    { SN_LE32(100), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(100), SN_LE16(0), 15, "CROMRegionSet_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(100), SN_LE16(0), 15, "CROMRegionSet_t", 13, "CROMRegionSet" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 12, "CROMRegion_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_nRegionSet" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_wFlags" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(61), SN_LE32(6), SN_LE16(1), SN_LE32(3), 0, 9, "m_Corners" },
    { SN_LE32(10), 0x96, SN_LE16(8), SN_LE16(61), SN_LE32(6), SN_LE16(1), SN_LE32(3), 0, 11, "m_Neighbors" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CVisBits_t", 9, "m_VisBits" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 12, "CROMRegion_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 12, "CROMRegion_t", 10, "CROMRegion" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(32), 13, "CGameRegion_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_nRegionSet" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 8, "m_wFlags" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(120), SN_LE32(12), SN_LE16(1), SN_LE32(3), 12, "CROMCorner_t", 10,
    "m_pCorners" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(120), SN_LE32(12), SN_LE16(1), SN_LE32(3), 13, "CGameRegion_t", 12,
    "m_pNeighbors" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CVisBits_t", 9, "m_VisBits" },
    { SN_LE32(32), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(32), SN_LE16(0), 13, "CGameRegion_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(32), SN_LE16(0), 13, "CGameRegion_t", 11, "CGameRegion" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 12, "CROMBounds_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vMin" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vMax" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 12, "CROMBounds_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 12, "CROMBounds_t", 10, "CROMBounds" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 13, "CBoundsRect_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_MinX" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_MinZ" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_MaxX" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_MaxZ" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 13, "CBoundsRect_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 13, "CBoundsRect_t", 11, "CBoundsRect" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 17, "CROMRegionBlock_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(16), SN_LE16(0), 13, "CBoundsRect_t", 12, "m_BoundsRect" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 10, "m_nRegions" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 17, "CROMRegionBlock_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 17, "CROMRegionBlock_t", 15,
    "CROMRegionBlock" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 16, "CROMGridBounds_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(16), SN_LE16(0), 13, "CBoundsRect_t", 12, "m_BoundsRect" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 8, "m_bEmpty" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 16, "CROMGridBounds_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 16, "CROMGridBounds_t", 14,
    "CROMGridBounds" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(28), 14, "CInstanceHdr_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 6, "m_Type" },
    { SN_LE32(1), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 8, "m_nModel" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 14, "m_nShadowModel" },
    { SN_LE32(3), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 10, "m_nTexture" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 10, "m_nObjType" },
    { SN_LE32(6), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(2), SN_LE16(1), SN_LE32(2), 0, 7, "PADDING" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vPos" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(32), SN_LE16(0), 13, "CGameRegion_t", 16,
    "m_pCurrentRegion" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(392), SN_LE16(0), 15, "CIntelligence_t", 4, "m_pI" },
    { SN_LE32(28), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(28), SN_LE16(0), 14, "CInstanceHdr_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(28), SN_LE16(0), 14, "CInstanceHdr_t", 12, "CInstanceHdr" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(80), 18, "CAnimInstanceHdr_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(28), SN_LE16(0), 14, "CInstanceHdr_t", 2, "ih" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 11, "m_vVelocity" },
    { SN_LE32(40), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 10, "m_vCurrent" },
    { SN_LE32(52), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(28), SN_LE16(0), 14, "CInstanceHdr_t", 16,
    "m_pInstanceBelow" },
    { SN_LE32(56), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 11, "m_CollFlags" },
    { SN_LE32(60), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 16, "m_GroundMaterial" },
    { SN_LE32(64), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_GroundHeight" },
    { SN_LE32(68), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 15, "m_vGroundNormal" },
    { SN_LE32(80), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(80), SN_LE16(0), 18, "CAnimInstanceHdr_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(80), SN_LE16(0), 18, "CAnimInstanceHdr_t", 16,
    "CAnimInstanceHdr" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 6, "s_ISet" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_BlockCount" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(53), SN_LE32(4), SN_LE16(1), SN_LE32(1), 0, 9, "m_Offsets" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 6, "s_ISet", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 6, "s_ISet", 5, "CISet" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 6, "s_USet" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 11, "m_BlockSize" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 12, "m_BlockCount" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(53), SN_LE32(4), SN_LE16(1), SN_LE32(1), 0, 7, "m_Array" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 6, "s_USet", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 6, "s_USet", 5, "CUSet" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 12, "CHeapBlock_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pFreeLast" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pFreeNext" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pUsedLast" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pUsedNext" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 4, "Used" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 4, "Free" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 10, "CHeapBlock" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 7, "CHeap_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 8, "MemStart" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 6, "MemEnd" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pFreeHead" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pFreeTail" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 12, "CHeapBlock_t", 9, "pUsedHead" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 7, "CHeap_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 7, "CHeap_t", 5, "CHeap" },
    { SN_LE32(0), 0x94, SN_LE16(13), SN_LE16(145), SN_LE32(0), 13, "pfnTHREADMAIN" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(32), 14, "CLoaderEntry_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 8, "pAddress" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 5, "pDest" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 6, "Length" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 13, "OSMesgQueue_s", 11, "pReplyQueue" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 13, "pReplyMessage" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 7, "dwFlags" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(32), SN_LE16(0), 14, "CLoaderEntry_t", 5, "pLast" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(32), SN_LE16(0), 14, "CLoaderEntry_t", 5, "pNext" },
    { SN_LE32(32), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(32), SN_LE16(0), 14, "CLoaderEntry_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(32), SN_LE16(0), 14, "CLoaderEntry_t", 12, "CLoaderEntry" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20624), 9, "CLoader_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(560), SN_LE16(0), 10, "OSThread_s", 6, "Thread" },
    { SN_LE32(560), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(24), SN_LE16(0), 13, "OSMesgQueue_s", 5, "Queue" },
    { SN_LE32(584), 0x96, SN_LE16(8), SN_LE16(113), SN_LE32(2048), SN_LE16(1), SN_LE32(512), 0, 4, "Msgs" },
    { SN_LE32(2632), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(24), SN_LE16(0), 13, "OSMesgQueue_s", 12, "PiReplyQueue" },
    { SN_LE32(2656), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 10, "PiReplyMsg" },
    { SN_LE32(2664), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(1024), SN_LE16(1), SN_LE32(128), 0, 5, "Stack" },
    { SN_LE32(3688), 0x96, SN_LE16(8), SN_LE16(56), SN_LE32(16896), SN_LE16(1), SN_LE32(528), 14, "CLoaderEntry_t", 7,
    "Entries" },
    { SN_LE32(20584), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(20), SN_LE16(0), 7, "CList_t", 8, "FreeList" },
    { SN_LE32(20604), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(20), SN_LE16(0), 7, "CList_t", 8, "UsedList" },
    { SN_LE32(20624), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20624), SN_LE16(0), 9, "CLoader_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20624), SN_LE16(0), 9, "CLoader_t", 7, "CLoader" },
    { SN_LE32(0), 0x94, SN_LE16(13), SN_LE16(145), SN_LE32(0), 21, "pfnDECOMPRESSCALLBACK" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(40), 11, "CMemEntry_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 5, "pData" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 4, "Size" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 6, "nLocks" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 7, "dwFlags" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 3, "Age" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 13, "CCacheNtry2_t", 11, "pCacheEntry" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 5, "pLast" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 5, "pNext" },
    { SN_LE32(32), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 8, "pPosLast" },
    { SN_LE32(36), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 8, "pPosNext" },
    { SN_LE32(40), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 9, "CMemEntry" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(44), 13, "CCacheNtry2_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 9, "pMemEntry" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 19,
    "pReferencedMemEntry" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 10, "pRequestID" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 13, "RequestLength" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 7, "dwFlags" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(145), SN_LE32(0), 18, "DecompressCallback" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 9, "pNotifyID" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 10, "dwMemFlags" },
    { SN_LE32(32), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 13, "OSMesgQueue_s", 21,
    "pDecompressReplyQueue" },
    { SN_LE32(36), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(44), SN_LE16(0), 13, "CCacheNtry2_t", 5, "pNext" },
    { SN_LE32(40), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(44), SN_LE16(0), 13, "CCacheNtry2_t", 5, "pLast" },
    { SN_LE32(44), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(44), SN_LE16(0), 13, "CCacheNtry2_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(44), SN_LE16(0), 13, "CCacheNtry2_t", 11, "CCacheNtry2" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(5200), 15, "CDecompressor_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(560), SN_LE16(0), 10, "OSThread_s", 6, "Thread" },
    { SN_LE32(560), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(24), SN_LE16(0), 13, "OSMesgQueue_s", 5, "Queue" },
    { SN_LE32(584), 0x96, SN_LE16(8), SN_LE16(113), SN_LE32(512), SN_LE16(1), SN_LE32(128), 0, 4, "Msgs" },
    { SN_LE32(1096), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(4096), SN_LE16(1), SN_LE32(512), 0, 5, "Stack" },
    { SN_LE32(5192), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 14, "LastDecompress" },
    { SN_LE32(5200), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(5200), SN_LE16(0), 15, "CDecompressor_t", 4, ".eos" },
    { 0x00, 0x00, 0x00, 0x00, 0x96, 0x0D, 0x00, 0x08, 0x00, 0x50, 0x14, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x43, 0x44, 0x65,
    0x63, 0x6F, 0x6D },
};
typedef char g_intelligenceTypeRecordsSizeCheck[(sizeof(g_intelligenceTypeRecords) == 20461) ? 1 : -1];
#endif

/* SN_64_RUNTIME_TYPE_RECORDS_DATA.CPP */
#if defined(VERSION_US_REV1)
struct {
    struct {
        u8 valueTail[3];
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CDefragger_t_0;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } Thread_1;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[5]; } Stack_2;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_3;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CDefragger_4;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CTextureInfo_t_5;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nBitmaps_6;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nPalettes_7;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[9]; } m_pFormat_8;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[4]; } eos_9;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[12]; } CTextureInfo_10;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CTextureLoader_t_11;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } rpTextureSet_12;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } TextureSetSize_13;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_14;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CTextureLoader_15;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[33];
    } PARTICLE_IMPACTS_GRASS_OR_WOODequ_16;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } PARTICLE_IMPACTS_GRASS_OR_WOOD_17;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[33]; u8 nameLength; char name[4]; } eos_18;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[32];
    } PARTICLE_IMPACTS_WATERSURFACEequ_19;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[29];
    } PARTICLE_IMPACTS_WATERSURFACE_20;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[32]; u8 nameLength; char name[4]; } eos_21;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[25];
    } PARTICLE_IMPACTS_STEELequ_22;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } PARTICLE_IMPACTS_STEEL_23;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[25]; u8 nameLength; char name[4]; } eos_24;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[25];
    } PARTICLE_IMPACTS_STONEequ_25;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } PARTICLE_IMPACTS_STONE_26;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[25]; u8 nameLength; char name[4]; } eos_27;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[25];
    } PARTICLE_IMPACTS_FLESHequ_28;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } PARTICLE_IMPACTS_FLESH_29;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[25]; u8 nameLength; char name[4]; } eos_30;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } PARTICLE_IMPACTS_ALIENFLESHequ_31;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } PARTICLE_IMPACTS_ALIENFLESH_32;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[4]; } eos_33;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } PARTICLE_IMPACTS_FLESHWATERequ_34;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } PARTICLE_IMPACTS_FLESHWATER_35;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[4]; } eos_36;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } PARTICLE_IMPACTS_LAVAequ_37;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } PARTICLE_IMPACTS_LAVA_38;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[4]; } eos_39;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[25];
    } PARTICLE_IMPACTS_SWAMPequ_40;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } PARTICLE_IMPACTS_SWAMP_41;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[25]; u8 nameLength; char name[4]; } eos_42;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } PARTICLE_IMPACTS_FORCEFIELDequ_43;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } PARTICLE_IMPACTS_FORCEFIELD_44;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[4]; } eos_45;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } PARTICLE_IMPACTS_ENDLIFEequ_46;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } PARTICLE_IMPACTS_ENDLIFE_47;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[27]; u8 nameLength; char name[4]; } eos_48;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[30];
    } PARTICLE_IMPACTS_EVERYFRAMEequ_49;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[27];
    } PARTICLE_IMPACTS_EVERYFRAME_50;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[30]; u8 nameLength; char name[4]; } eos_51;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[32];
    } PARTICLE_IMPACTS_ENDLIFEWATERequ_52;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[29];
    } PARTICLE_IMPACTS_ENDLIFEWATER_53;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[32]; u8 nameLength; char name[4]; } eos_54;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[35];
    } PARTICLE_IMPACTS_EVERYFRAMEWATERequ_55;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[32];
    } PARTICLE_IMPACTS_EVERYFRAMEWATER_56;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[35]; u8 nameLength; char name[4]; } eos_57;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[23];
    } PARTICLE_IMPACTS_AMTequ_58;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } PARTICLE_IMPACTS_AMT_59;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[23]; u8 nameLength; char name[4]; } eos_60;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[2];
    } SF_61;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } CROMSection_t_62;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_nTextureSet_63;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_dwMatFlags_64;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nMaterial_65;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_NodeType_66;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[3]; } pad_67;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } m_Color_68;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_BlackColor_69;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_MultU_70;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_MultV_71;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[4]; } eos_72;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[13]; u8 nameLength; char name[11]; } CROMSection_73;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CGameSection_t_74;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_dwMatFlags_75;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nMaterial_76;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_NodeType_77;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_LastTextureFrame_78;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[15]; } m_TextureLoader_79;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } m_Color_80;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_BlackColor_81;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_MultU_82;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_MultV_83;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[4]; } eos_84;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[12]; } CGameSection_85;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } CROMTextureFormat_t_86;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Format_87;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_PlaybackSpeed_88;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_WidthShift_89;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_HeightShift_90;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Effect_91;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_EffectMode_92;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } eos_93;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[17]; } CROMTextureFormat_94;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CROMLevel_t_95;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_GridDistance_96;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_BlackColor_97;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_WhiteColor_98;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[18]; } m_DirectionalLight_99;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[14]; } m_AmbientLight_100;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_bFlags_101;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[11]; } m_Direction_102;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[4]; } eos_103;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[9]; } CROMLevel_104;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CRandomSFPair_t_105;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } v_106;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } r_107;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_108;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CRandomSFPair_109;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CRandomS8Pair_t_110;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } v_111;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[1];
    } r_112;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_113;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CRandomS8Pair_114;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } CROMParticleImpact_t_115;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[13]; u8 nameLength; char name[18]; } m_ImpactEventValue_116;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[20]; } m_ImpactParticleType_117;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[17]; } m_ImpactEventType_118;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[17]; } m_ImpactSoundType_119;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[4]; } eos_120;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[18]; } CROMParticleImpact_121;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } CROMParticleOffset_t_122;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_XPosOffset_123;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_YPosOffset_124;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_ZPosOffset_125;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[4]; } eos_126;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[18]; } CROMParticleOffset_127;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } CROMParticleRot_t_128;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[6]; } m_XRot_129;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[9]; } m_XRotInc_130;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[6]; } m_YRot_131;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[9]; } m_YRotInc_132;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[6]; } m_ZRot_133;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[9]; } m_ZRotInc_134;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[4]; } eos_135;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[15]; } CROMParticleRot_136;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } CROMParticleScale_t_137;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } m_XScale_138;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[11]; } m_XScaleInc_139;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } m_YScale_140;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[11]; } m_YScaleInc_141;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } m_ZScale_142;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[11]; } m_ZScaleInc_143;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_ShadowScale_144;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_NearScale_145;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_FarScale_146;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } eos_147;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[17]; } CROMParticleScale_148;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } CROMParticleDir_t_149;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_XDirection_150;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_YDirection_151;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_ZDirection_152;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[4]; } eos_153;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[15]; } CROMParticleDir_154;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[22];
    } CROMParticleSineWave_t_155;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_XAmplitude_156;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_XFrequency_157;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } m_XPhase_158;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_YAmplitude_159;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[12]; } m_YFrequency_160;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } m_YPhase_161;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_nSineWaveFadeIn_162;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[4]; } eos_163;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[20]; } CROMParticleSineWave_164;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CROMParticlePhysics_t_165;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[9]; } m_Gravity_166;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[10]; } m_Velocity_167;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_BounceEnergy_168;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_GroundFriction_169;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_AirFriction_170;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_WaterFriction_171;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_Acceleration_172;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_MinMaxVelocity_173;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_CollRadius_174;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_175;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CROMParticlePhysics_176;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } CROMParticleColor_t_177;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_WhiteColor_178;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[12]; } m_BlackColor_179;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[13]; } CROMParticleColor_m_WhiteColor2;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[13]; } CROMParticleColor_m_BlackColor2;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_RandomizeHue_182;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_RandomizeSaturation_183;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } m_RandomizeBrightness_184;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } eos_185;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[17]; } CROMParticleColor_186;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CROMParticleGeneral_t_187;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_nFrames_188;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nFramesRnd_189;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_Probability_190;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_Visibility_191;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nParticles_192;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_nParticlesRnd_193;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nPriority_194;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_nFadeIn_195;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nFadeOut_196;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } m_FPS_197;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_nInBetweens_198;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nMaxDelay_199;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_Alignment_200;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_Alert_201;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[4]; } eos_202;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[19]; } CROMParticleGeneral_203;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } CROMParticleEffect_t_204;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_205;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_nTextureSet_206;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_nSwoosh_207;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_nDynamicLight_208;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_Playback_209;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_InstanceBehavior_210;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_WallBehavior_211;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_GroundBehavior_212;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_SoundType_213;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } m_MaxAngleChangePerFrame_214;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[26];
    } m_ProximityDetectionRadius_215;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } CROMParticleEffect_m_bFlags2;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[7]; } padding_217;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_rpObject_218;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[9]; } m_pImpact_219;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[9]; } m_pOffset_220;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[6]; } m_pRot_221;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[8]; } m_pScale_222;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[17]; u8 nameLength; char name[6]; } m_pDir_223;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[22]; u8 nameLength; char name[11]; } m_pSineWave_224;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_pPhysics_225;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[8]; } m_pColor_226;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[21]; u8 nameLength; char name[10]; } m_pGeneral_227;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[4]; } eos_228;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[18]; } CROMParticleEffect_229;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } CROMWarpPoint_t_230;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vPos_231;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotY_232;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nLevel_233;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_nRegion_234;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[4]; } eos_235;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[13]; } CROMWarpPoint_236;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } CROMNode_t_237;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[10]; u8 nameLength; char name[14]; } vBoundsCorners_238;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_MaxBounds_239;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_ParentIndex_240;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Symbol_241;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_MaterialType_242;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; u8 nameLength; char name[3]; } pad_243;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_DamageScaler_244;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_dwModelFlags_245;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } eos_246;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } CROMNode_247;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CROMObjectInfo_t_248;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[8]; } m_Bounds_249;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } m_HeadTrackStartNode_250;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_HeadTrackEndNode_251;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_HeadTrackFactor_252;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[4];
    } pad0_253;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nVariation_254;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_UnitScale_255;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_256;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CROMObjectInfo_257;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } CNode_t_258;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[7]; } m_pPrev_259;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[7]; } m_pNext_260;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[4]; } eos_261;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[5]; } CNode_262;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } CNodeList_t_263;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[7]; } m_pHead_264;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[7]; } m_pTail_265;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Length_266;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[4]; } eos_267;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[9]; } CNodeList_268;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CDynamicList_t_269;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[10]; } m_FreeList_270;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[12]; } m_ActiveList_271;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[4]; } eos_272;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[14]; u8 nameLength; char name[12]; } CDynamicList_273;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } CSelection_t_274;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Number_275;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_Weight_276;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[4]; } eos_277;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[10]; } CSelection_278;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } CSelectionList_t_279;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_Entries_280;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[12]; u8 nameLength; char name[6]; } m_List_281;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[4]; } eos_282;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[16]; u8 nameLength; char name[14]; } CSelectionList_283;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } CGameAnimateState_t_284;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } cFrame_285;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } nAnim_286;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } nDesiredAnim_287;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } nFrames_288;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } CycleCompleted_289;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } Active_290;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } LoopTo_291;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[11]; u8 nameLength; char name[11]; } pmeAnimData_292;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } eos_293;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[17]; } CGameAnimateState_294;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[4]; } CGAS_295;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[9]; } CRIOrient_296;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[8]; } CRNIndex_297;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } AnimInfo_t_298;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[15]; u8 nameLength; char name[15]; } NodeAnimIndices_299;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[14]; } InitialOrients_300;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[11]; } isTransSets_301;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[6]; u8 nameLength; char name[9]; } isRotSets_302;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } RotIndex1_303;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } RotIndex2_304;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } TransIndex1_305;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } TransIndex2_306;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[5];
    } Blend_307;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } eos_308;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } AnimInfo_309;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[24];
    } CGameObjectInstanceModes_310;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } IDLE_MODE_311;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } TRANS_FADE_OUT_MODE_312;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } END_OF_MODES_313;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[24]; u8 nameLength; char name[4]; } eos_314;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } ModelTypes_315;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } NORMAL_MODEL_TYPE_316;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME1_MODEL_TYPE_317;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME2_MODEL_TYPE_318;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME3_MODEL_TYPE_319;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME4_MODEL_TYPE_320;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME5_MODEL_TYPE_321;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME6_MODEL_TYPE_322;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME7_MODEL_TYPE_323;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[19];
    } EXTREME8_MODEL_TYPE_324;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } MODEL_TYPES_325;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[4]; } eos_326;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[20];
    } CROMObjectInstance_t_327;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_VisBits_328;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[6]; } m_vPos_329;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } m_vScale_330;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_nObjType_331;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nTypeFlag_332;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_nCurrentRegion_333;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_nVariation_334;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotY_335;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_bFlags_336;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[7];
    } m_nPath_337;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[4]; } eos_338;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[20]; u8 nameLength; char name[18]; } CROMObjectInstance_339;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[21];
    } CGameObjectInstance_t_340;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[18]; u8 nameLength; char name[2]; } ah_341;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[8]; } m_vScale_342;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[10]; u8 nameLength; char name[9]; } m_qGround_343;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[6];
    } m_RotY_344;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[18];
    } m_CollisionYOffset_345;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; SnLe32 dimension1; u8 tagNameLength; u8 nameLength; char name[10]; } m_mfOrient_346;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[13]; } m_pmtDrawMtxs_347;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[22]; } m_pmtLastFrameDrawMtxs_348;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; SnLe32 dimension1; u8 tagNameLength; u8 nameLength; char name[11]; } m_pmfShadow_349;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[7]; u8 nameLength; char name[8]; } m_pDList_350;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[14];
    } m_rpObjectInfo_351;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_rpAnims_352;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_rpModelsIndex_353;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_ObjectInfoSize_354;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[17];
    } m_ModelsIndexSize_355;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[15];
    } m_nCurrentModel_356;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_rpModel_357;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_ModelSize_358;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[11];
    } m_nTypeFlag_359;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[8];
    } m_nAnims_360;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_nModels_361;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[12]; u8 nameLength; char name[8]; } m_Bounds_362;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[9];
    } m_dwFlags_363;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[11]; } m_asCurrent_364;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        u8 tagNameLength; char tagName[19]; u8 nameLength; char name[9]; } m_asBlend_365;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_BlendLength_366;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_uBlender_367;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[10];
    } m_BlendPos_368;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[12];
    } m_BlendStart_369;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_BlendFinish_370;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[13];
    } m_ShadowAlpha_371;
    struct {
        SnLe32 value;
        u8 kind;
        SnLe16 storageClass;
        SnLe16 type;
        SnLe32 size;
        u8 nameLength;
        char name[16];
    } m_ActiveSwooshes_372;
    struct { SnLe32 value; u8 kind; SnLe16 storageClass; SnLe16 type; SnLe32 size; SnLe16 dimensionCount;
        SnLe32 dimension0; u8 tagNameLength; char tagName[7]; u8 nameLength; char name[8]; } m_Lights_373;
    u8 incompleteRecord[22];
} g_runtimeTypeRecords __attribute__((aligned(4))) = {
    { { 0, 0, 0 }, 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(1584), 12, "CDefragger_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(560), SN_LE16(0), 10, "OSThread_s", 6, "Thread" },
    { SN_LE32(560), 0x96, SN_LE16(8), SN_LE16(63), SN_LE32(1024), SN_LE16(1), SN_LE32(128), 0, 5, "Stack" },
    { SN_LE32(1584), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(1584), SN_LE16(0), 12, "CDefragger_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(1584), SN_LE16(0), 12, "CDefragger_t", 10, "CDefragger" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 14, "CTextureInfo_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 10, "m_nBitmaps" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 11, "m_nPalettes" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(0), SN_LE16(0), 19, "CROMTextureFormat_t", 9, "m_pFormat" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 14, "CTextureInfo_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 14, "CTextureInfo_t", 12, "CTextureInfo" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 16, "CTextureLoader_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 12, "rpTextureSet" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 14, "TextureSetSize" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 16, "CTextureLoader_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 16, "CTextureLoader_t", 14, "CTextureLoader" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 33, "PARTICLE_IMPACTS_GRASS_OR_WOODequ" },
    { SN_LE32(0), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 30, "PARTICLE_IMPACTS_GRASS_OR_WOOD" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 33, "PARTICLE_IMPACTS_GRASS_OR_WOODequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 32, "PARTICLE_IMPACTS_WATERSURFACEequ" },
    { SN_LE32(1), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 29, "PARTICLE_IMPACTS_WATERSURFACE" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 32, "PARTICLE_IMPACTS_WATERSURFACEequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 25, "PARTICLE_IMPACTS_STEELequ" },
    { SN_LE32(2), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 22, "PARTICLE_IMPACTS_STEEL" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 25, "PARTICLE_IMPACTS_STEELequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 25, "PARTICLE_IMPACTS_STONEequ" },
    { SN_LE32(3), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 22, "PARTICLE_IMPACTS_STONE" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 25, "PARTICLE_IMPACTS_STONEequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 25, "PARTICLE_IMPACTS_FLESHequ" },
    { SN_LE32(4), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 22, "PARTICLE_IMPACTS_FLESH" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 25, "PARTICLE_IMPACTS_FLESHequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 30, "PARTICLE_IMPACTS_ALIENFLESHequ" },
    { SN_LE32(5), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 27, "PARTICLE_IMPACTS_ALIENFLESH" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 30, "PARTICLE_IMPACTS_ALIENFLESHequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 30, "PARTICLE_IMPACTS_FLESHWATERequ" },
    { SN_LE32(6), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 27, "PARTICLE_IMPACTS_FLESHWATER" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 30, "PARTICLE_IMPACTS_FLESHWATERequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 24, "PARTICLE_IMPACTS_LAVAequ" },
    { SN_LE32(7), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 21, "PARTICLE_IMPACTS_LAVA" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 24, "PARTICLE_IMPACTS_LAVAequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 25, "PARTICLE_IMPACTS_SWAMPequ" },
    { SN_LE32(8), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 22, "PARTICLE_IMPACTS_SWAMP" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 25, "PARTICLE_IMPACTS_SWAMPequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 30, "PARTICLE_IMPACTS_FORCEFIELDequ" },
    { SN_LE32(9), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 27, "PARTICLE_IMPACTS_FORCEFIELD" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 30, "PARTICLE_IMPACTS_FORCEFIELDequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 27, "PARTICLE_IMPACTS_ENDLIFEequ" },
    { SN_LE32(10), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 24, "PARTICLE_IMPACTS_ENDLIFE" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 27, "PARTICLE_IMPACTS_ENDLIFEequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 30, "PARTICLE_IMPACTS_EVERYFRAMEequ" },
    { SN_LE32(11), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 27, "PARTICLE_IMPACTS_EVERYFRAME" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 30, "PARTICLE_IMPACTS_EVERYFRAMEequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 32, "PARTICLE_IMPACTS_ENDLIFEWATERequ" },
    { SN_LE32(12), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 29, "PARTICLE_IMPACTS_ENDLIFEWATER" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 32, "PARTICLE_IMPACTS_ENDLIFEWATERequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 35, "PARTICLE_IMPACTS_EVERYFRAMEWATERequ" },
    { SN_LE32(13), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 32, "PARTICLE_IMPACTS_EVERYFRAMEWATER" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 35, "PARTICLE_IMPACTS_EVERYFRAMEWATERequ", 4,
    ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 23, "PARTICLE_IMPACTS_AMTequ" },
    { SN_LE32(14), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 20, "PARTICLE_IMPACTS_AMT" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 23, "PARTICLE_IMPACTS_AMTequ", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(13), SN_LE16(13), SN_LE32(0), 2, "SF" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 13, "CROMSection_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 13, "m_nTextureSet" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 12, "m_dwMatFlags" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_nMaterial" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 10, "m_NodeType" },
    { SN_LE32(11), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(1), SN_LE16(1), SN_LE32(1), 0, 3, "pad" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 7, "m_Color" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_BlackColor" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 7, "m_MultU" },
    { SN_LE32(22), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 7, "m_MultV" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 13, "CROMSection_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 13, "CROMSection_t", 11, "CROMSection" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(28), 14, "CGameSection_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 12, "m_dwMatFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_nMaterial" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 10, "m_NodeType" },
    { SN_LE32(7), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 18, "m_LastTextureFrame" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(8), SN_LE16(0), 16, "CTextureLoader_t", 15, "m_TextureLoader" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 7, "m_Color" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(4), SN_LE16(1), SN_LE32(4), 0, 12, "m_BlackColor" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 7, "m_MultU" },
    { SN_LE32(26), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 7, "m_MultV" },
    { SN_LE32(28), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(28), SN_LE16(0), 14, "CGameSection_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(28), SN_LE16(0), 14, "CGameSection_t", 12, "CGameSection" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(6), 19, "CROMTextureFormat_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 8, "m_Format" },
    { SN_LE32(1), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 15, "m_PlaybackSpeed" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 12, "m_WidthShift" },
    { SN_LE32(3), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 13, "m_HeightShift" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 8, "m_Effect" },
    { SN_LE32(5), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 12, "m_EffectMode" },
    { SN_LE32(6), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(6), SN_LE16(0), 19, "CROMTextureFormat_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(6), SN_LE16(0), 19, "CROMTextureFormat_t", 17,
    "CROMTextureFormat" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 11, "CROMLevel_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_GridDistance" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 12, "m_BlackColor" },
    { SN_LE32(7), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 12, "m_WhiteColor" },
    { SN_LE32(10), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 18, "m_DirectionalLight" },
    { SN_LE32(13), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 14, "m_AmbientLight" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 8, "m_bFlags" },
    { SN_LE32(17), 0x96, SN_LE16(8), SN_LE16(50), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 11, "m_Direction" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 11, "CROMLevel_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 11, "CROMLevel_t", 9, "CROMLevel" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 15, "CRandomSFPair_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 1, "v" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 1, "r" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 13, "CRandomSFPair" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(2), 15, "CRandomS8Pair_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 1, "v" },
    { SN_LE32(1), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 1, "r" },
    { SN_LE32(2), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(2), SN_LE16(0), 15, "CRandomS8Pair_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(2), SN_LE16(0), 15, "CRandomS8Pair_t", 13, "CRandomS8Pair" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(196), 20, "CROMParticleImpact_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(56), SN_LE32(112), SN_LE16(1), SN_LE32(14), 13, "s_CEventValue", 18,
    "m_ImpactEventValue" },
    { SN_LE32(112), 0x96, SN_LE16(8), SN_LE16(61), SN_LE32(28), SN_LE16(1), SN_LE32(14), 0, 20,
    "m_ImpactParticleType" },
    { SN_LE32(140), 0x96, SN_LE16(8), SN_LE16(61), SN_LE32(28), SN_LE16(1), SN_LE32(14), 0, 17, "m_ImpactEventType" },
    { SN_LE32(168), 0x96, SN_LE16(8), SN_LE16(61), SN_LE32(28), SN_LE16(1), SN_LE32(14), 0, 17, "m_ImpactSoundType" },
    { SN_LE32(196), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(196), SN_LE16(0), 20, "CROMParticleImpact_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(196), SN_LE16(0), 20, "CROMParticleImpact_t", 18,
    "CROMParticleImpact" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 20, "CROMParticleOffset_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_XPosOffset" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_YPosOffset" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_ZPosOffset" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 20, "CROMParticleOffset_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 20, "CROMParticleOffset_t", 18,
    "CROMParticleOffset" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 17, "CROMParticleRot_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 6, "m_XRot" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 9, "m_XRotInc" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 6, "m_YRot" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 9, "m_YRotInc" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 6, "m_ZRot" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 9, "m_ZRotInc" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 17, "CROMParticleRot_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 17, "CROMParticleRot_t", 15,
    "CROMParticleRot" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(36), 19, "CROMParticleScale_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 8, "m_XScale" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 11, "m_XScaleInc" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 8, "m_YScale" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 11, "m_YScaleInc" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 8, "m_ZScale" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 11, "m_ZScaleInc" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 13, "m_ShadowScale" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_NearScale" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_FarScale" },
    { SN_LE32(36), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(36), SN_LE16(0), 19, "CROMParticleScale_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(36), SN_LE16(0), 19, "CROMParticleScale_t", 17,
    "CROMParticleScale" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 17, "CROMParticleDir_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_XDirection" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_YDirection" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_ZDirection" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 17, "CROMParticleDir_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 17, "CROMParticleDir_t", 15,
    "CROMParticleDir" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(26), 22, "CROMParticleSineWave_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_XAmplitude" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_XFrequency" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 8, "m_XPhase" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_YAmplitude" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 12, "m_YFrequency" },
    { SN_LE32(20), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 8, "m_YPhase" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 17, "m_nSineWaveFadeIn" },
    { SN_LE32(26), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(26), SN_LE16(0), 22, "CROMParticleSineWave_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(26), SN_LE16(0), 22, "CROMParticleSineWave_t", 20,
    "CROMParticleSineWave" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(22), 21, "CROMParticlePhysics_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 9, "m_Gravity" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CRandomSFPair_t", 10, "m_Velocity" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 14, "m_BounceEnergy" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 16, "m_GroundFriction" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 13, "m_AirFriction" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 15, "m_WaterFriction" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 14, "m_Acceleration" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 16, "m_MinMaxVelocity" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_CollRadius" },
    { SN_LE32(22), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(22), SN_LE16(0), 21, "CROMParticlePhysics_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(22), SN_LE16(0), 21, "CROMParticlePhysics_t", 19,
    "CROMParticlePhysics" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(15), 19, "CROMParticleColor_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 12, "m_WhiteColor" },
    { SN_LE32(3), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 12, "m_BlackColor" },
    { SN_LE32(6), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 13, "m_WhiteColor2" },
    { SN_LE32(9), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(3), SN_LE16(1), SN_LE32(3), 0, 13, "m_BlackColor2" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 14, "m_RandomizeHue" },
    { SN_LE32(13), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 21, "m_RandomizeSaturation" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 21, "m_RandomizeBrightness" },
    { SN_LE32(15), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(15), SN_LE16(0), 19, "CROMParticleColor_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(15), SN_LE16(0), 19, "CROMParticleColor_t", 17,
    "CROMParticleColor" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(16), 21, "CROMParticleGeneral_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 9, "m_nFrames" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "m_nFramesRnd" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 13, "m_Probability" },
    { SN_LE32(5), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 12, "m_Visibility" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 12, "m_nParticles" },
    { SN_LE32(7), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_nParticlesRnd" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_nPriority" },
    { SN_LE32(9), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 9, "m_nFadeIn" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 10, "m_nFadeOut" },
    { SN_LE32(11), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 5, "m_FPS" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 13, "m_nInBetweens" },
    { SN_LE32(13), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_nMaxDelay" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 11, "m_Alignment" },
    { SN_LE32(15), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 7, "m_Alert" },
    { SN_LE32(16), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(16), SN_LE16(0), 21, "CROMParticleGeneral_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(16), SN_LE16(0), 21, "CROMParticleGeneral_t", 19,
    "CROMParticleGeneral" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(60), 20, "CROMParticleEffect_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 13, "m_nTextureSet" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 9, "m_nSwoosh" },
    { SN_LE32(7), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 15, "m_nDynamicLight" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 10, "m_Playback" },
    { SN_LE32(9), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 18, "m_InstanceBehavior" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 14, "m_WallBehavior" },
    { SN_LE32(11), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 16, "m_GroundBehavior" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 11, "m_SoundType" },
    { SN_LE32(14), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 24, "m_MaxAngleChangePerFrame" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 26, "m_ProximityDetectionRadius" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 9, "m_bFlags2" },
    { SN_LE32(19), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(1), SN_LE16(1), SN_LE32(1), 0, 7, "padding" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 10, "m_rpObject" },
    { SN_LE32(24), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(196), SN_LE16(0), 20, "CROMParticleImpact_t", 9,
    "m_pImpact" },
    { SN_LE32(28), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(12), SN_LE16(0), 20, "CROMParticleOffset_t", 9, "m_pOffset" },
    { SN_LE32(32), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(24), SN_LE16(0), 17, "CROMParticleRot_t", 6, "m_pRot" },
    { SN_LE32(36), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(36), SN_LE16(0), 19, "CROMParticleScale_t", 8, "m_pScale" },
    { SN_LE32(40), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(12), SN_LE16(0), 17, "CROMParticleDir_t", 6, "m_pDir" },
    { SN_LE32(44), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(26), SN_LE16(0), 22, "CROMParticleSineWave_t", 11,
    "m_pSineWave" },
    { SN_LE32(48), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(22), SN_LE16(0), 21, "CROMParticlePhysics_t", 10,
    "m_pPhysics" },
    { SN_LE32(52), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(15), SN_LE16(0), 19, "CROMParticleColor_t", 8, "m_pColor" },
    { SN_LE32(56), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(16), SN_LE16(0), 21, "CROMParticleGeneral_t", 10,
    "m_pGeneral" },
    { SN_LE32(60), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(60), SN_LE16(0), 20, "CROMParticleEffect_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(60), SN_LE16(0), 20, "CROMParticleEffect_t", 18,
    "CROMParticleEffect" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 15, "CROMWarpPoint_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vPos" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_RotY" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_nLevel" },
    { SN_LE32(18), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 9, "m_nRegion" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 15, "CROMWarpPoint_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 15, "CROMWarpPoint_t", 13, "CROMWarpPoint" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(112), 10, "CROMNode_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(56), SN_LE32(96), SN_LE16(1), SN_LE32(8), 10, "CVector3_t", 14,
    "vBoundsCorners" },
    { SN_LE32(96), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 11, "m_MaxBounds" },
    { SN_LE32(100), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 13, "m_ParentIndex" },
    { SN_LE32(101), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 8, "m_Symbol" },
    { SN_LE32(102), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 14, "m_MaterialType" },
    { SN_LE32(103), 0x96, SN_LE16(8), SN_LE16(60), SN_LE32(1), SN_LE16(1), SN_LE32(1), 0, 3, "pad" },
    { SN_LE32(104), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 14, "m_DamageScaler" },
    { SN_LE32(108), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 14, "m_dwModelFlags" },
    { SN_LE32(112), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(112), SN_LE16(0), 10, "CROMNode_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(112), SN_LE16(0), 10, "CROMNode_t", 8, "CROMNode" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(32), 16, "CROMObjectInfo_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(24), SN_LE16(0), 12, "CROMBounds_t", 8, "m_Bounds" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 20, "m_HeadTrackStartNode" },
    { SN_LE32(25), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 18, "m_HeadTrackEndNode" },
    { SN_LE32(26), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 17, "m_HeadTrackFactor" },
    { SN_LE32(27), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 4, "pad0" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_nVariation" },
    { SN_LE32(30), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_UnitScale" },
    { SN_LE32(32), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(32), SN_LE16(0), 16, "CROMObjectInfo_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(32), SN_LE16(0), 16, "CROMObjectInfo_t", 14,
    "CROMObjectInfo" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(8), 7, "CNode_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 7, "m_pPrev" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 7, "m_pNext" },
    { SN_LE32(8), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 5, "CNode" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(12), 11, "CNodeList_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 7, "m_pHead" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 7, "CNode_t", 7, "m_pTail" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 8, "m_Length" },
    { SN_LE32(12), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(12), SN_LE16(0), 11, "CNodeList_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(12), SN_LE16(0), 11, "CNodeList_t", 9, "CNodeList" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(24), 14, "CDynamicList_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 11, "CNodeList_t", 10, "m_FreeList" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 11, "CNodeList_t", 12, "m_ActiveList" },
    { SN_LE32(24), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(24), SN_LE16(0), 14, "CDynamicList_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(24), SN_LE16(0), 14, "CDynamicList_t", 12, "CDynamicList" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(4), 12, "CSelection_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_Number" },
    { SN_LE32(2), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 8, "m_Weight" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 12, "CSelection_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 12, "CSelection_t", 10, "CSelection" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(102), 16, "CSelectionList_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 9, "m_Entries" },
    { SN_LE32(2), 0x96, SN_LE16(8), SN_LE16(56), SN_LE32(100), SN_LE16(1), SN_LE32(25), 12, "CSelection_t", 6,
    "m_List" },
    { SN_LE32(102), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(102), SN_LE16(0), 16, "CSelectionList_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(102), SN_LE16(0), 16, "CSelectionList_t", 14,
    "CSelectionList" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(20), 19, "CGameAnimateState_t" },
    { SN_LE32(0), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "cFrame" },
    { SN_LE32(4), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 5, "nAnim" },
    { SN_LE32(6), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 12, "nDesiredAnim" },
    { SN_LE32(8), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 7, "nFrames" },
    { SN_LE32(10), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 14, "CycleCompleted" },
    { SN_LE32(11), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 6, "Active" },
    { SN_LE32(12), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 6, "LoopTo" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(40), SN_LE16(0), 11, "CMemEntry_t", 11, "pmeAnimData" },
    { SN_LE32(20), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(20), SN_LE16(0), 19, "CGameAnimateState_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CGameAnimateState_t", 17,
    "CGameAnimateState" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CGameAnimateState_t", 4, "CGAS" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(20), SN_LE16(0), 24, "CROMInitialOrientation_t", 9,
    "CRIOrient" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(4), SN_LE16(0), 15, "CROMNodeIndex_t", 8, "CRNIndex" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(36), 10, "AnimInfo_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(4), SN_LE16(0), 15, "CROMNodeIndex_t", 15, "NodeAnimIndices" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(20), SN_LE16(0), 24, "CROMInitialOrientation_t", 14,
    "InitialOrients" },
    { SN_LE32(8), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 6, "s_ISet", 11, "isTransSets" },
    { SN_LE32(12), 0x96, SN_LE16(8), SN_LE16(24), SN_LE32(8), SN_LE16(0), 6, "s_ISet", 9, "isRotSets" },
    { SN_LE32(16), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 9, "RotIndex1" },
    { SN_LE32(20), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 9, "RotIndex2" },
    { SN_LE32(24), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 11, "TransIndex1" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(4), SN_LE32(0), 11, "TransIndex2" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 5, "Blend" },
    { SN_LE32(36), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(36), SN_LE16(0), 10, "AnimInfo_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(36), SN_LE16(0), 10, "AnimInfo_t", 8, "AnimInfo" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 24, "CGameObjectInstanceModes" },
    { SN_LE32(0), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 9, "IDLE_MODE" },
    { SN_LE32(1), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "TRANS_FADE_OUT_MODE" },
    { SN_LE32(2), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 12, "END_OF_MODES" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 24, "CGameObjectInstanceModes", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(15), SN_LE16(10), SN_LE32(4), 10, "ModelTypes" },
    { SN_LE32(0), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 17, "NORMAL_MODEL_TYPE" },
    { SN_LE32(1), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME1_MODEL_TYPE" },
    { SN_LE32(2), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME2_MODEL_TYPE" },
    { SN_LE32(3), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME3_MODEL_TYPE" },
    { SN_LE32(4), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME4_MODEL_TYPE" },
    { SN_LE32(5), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME5_MODEL_TYPE" },
    { SN_LE32(6), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME6_MODEL_TYPE" },
    { SN_LE32(7), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME7_MODEL_TYPE" },
    { SN_LE32(8), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 19, "EXTREME8_MODEL_TYPE" },
    { SN_LE32(9), 0x94, SN_LE16(16), SN_LE16(11), SN_LE32(0), 11, "MODEL_TYPES" },
    { SN_LE32(4), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(4), SN_LE16(0), 10, "ModelTypes", 4, ".eos" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(40), 20, "CROMObjectInstance_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(4), SN_LE16(0), 10, "CVisBits_t", 9, "m_VisBits" },
    { SN_LE32(4), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 6, "m_vPos" },
    { SN_LE32(16), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 8, "m_vScale" },
    { SN_LE32(28), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 10, "m_nObjType" },
    { SN_LE32(30), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_nTypeFlag" },
    { SN_LE32(32), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 16, "m_nCurrentRegion" },
    { SN_LE32(34), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 12, "m_nVariation" },
    { SN_LE32(36), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 6, "m_RotY" },
    { SN_LE32(38), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 8, "m_bFlags" },
    { SN_LE32(39), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 7, "m_nPath" },
    { SN_LE32(40), 0x96, SN_LE16(102), SN_LE16(0), SN_LE32(40), SN_LE16(0), 20, "CROMObjectInstance_t", 4, ".eos" },
    { SN_LE32(0), 0x96, SN_LE16(13), SN_LE16(8), SN_LE32(40), SN_LE16(0), 20, "CROMObjectInstance_t", 18,
    "CROMObjectInstance" },
    { SN_LE32(0), 0x94, SN_LE16(10), SN_LE16(8), SN_LE32(744), 21, "CGameObjectInstance_t" },
    { SN_LE32(0), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(80), SN_LE16(0), 18, "CAnimInstanceHdr_t", 2, "ah" },
    { SN_LE32(80), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(12), SN_LE16(0), 10, "CVector3_t", 8, "m_vScale" },
    { SN_LE32(92), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(16), SN_LE16(0), 10, "CQuatern_t", 9, "m_qGround" },
    { SN_LE32(108), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 6, "m_RotY" },
    { SN_LE32(112), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 18, "m_CollisionYOffset" },
    { SN_LE32(116), 0x96, SN_LE16(8), SN_LE16(246), SN_LE32(64), SN_LE16(2), SN_LE32(4), SN_LE32(4), 0, 10,
    "m_mfOrient" },
    { SN_LE32(180), 0x96, SN_LE16(8), SN_LE16(25), SN_LE32(64), SN_LE16(0), 7, ".26fake", 13, "m_pmtDrawMtxs" },
    { SN_LE32(184), 0x96, SN_LE16(8), SN_LE16(25), SN_LE32(64), SN_LE16(0), 7, ".26fake", 22,
    "m_pmtLastFrameDrawMtxs" },
    { SN_LE32(188), 0x96, SN_LE16(8), SN_LE16(982), SN_LE32(4), SN_LE16(2), SN_LE32(4), SN_LE32(4), 0, 11,
    "m_pmfShadow" },
    { SN_LE32(192), 0x96, SN_LE16(8), SN_LE16(25), SN_LE32(8), SN_LE16(0), 7, ".63fake", 8, "m_pDList" },
    { SN_LE32(196), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 14, "m_rpObjectInfo" },
    { SN_LE32(200), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 9, "m_rpAnims" },
    { SN_LE32(204), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 15, "m_rpModelsIndex" },
    { SN_LE32(208), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 16, "m_ObjectInfoSize" },
    { SN_LE32(212), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 17, "m_ModelsIndexSize" },
    { SN_LE32(216), 0x94, SN_LE16(8), SN_LE16(5), SN_LE32(0), 15, "m_nCurrentModel" },
    { SN_LE32(220), 0x94, SN_LE16(8), SN_LE16(17), SN_LE32(0), 9, "m_rpModel" },
    { SN_LE32(224), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 11, "m_ModelSize" },
    { SN_LE32(228), 0x94, SN_LE16(8), SN_LE16(13), SN_LE32(0), 11, "m_nTypeFlag" },
    { SN_LE32(230), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 8, "m_nAnims" },
    { SN_LE32(231), 0x94, SN_LE16(8), SN_LE16(2), SN_LE32(0), 9, "m_nModels" },
    { SN_LE32(232), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(24), SN_LE16(0), 12, "CROMBounds_t", 8, "m_Bounds" },
    { SN_LE32(256), 0x94, SN_LE16(8), SN_LE16(15), SN_LE32(0), 9, "m_dwFlags" },
    { SN_LE32(260), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CGameAnimateState_t", 11,
    "m_asCurrent" },
    { SN_LE32(280), 0x96, SN_LE16(8), SN_LE16(8), SN_LE32(20), SN_LE16(0), 19, "CGameAnimateState_t", 9, "m_asBlend" },
    { SN_LE32(300), 0x94, SN_LE16(8), SN_LE16(3), SN_LE32(0), 13, "m_BlendLength" },
    { SN_LE32(304), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_uBlender" },
    { SN_LE32(308), 0x94, SN_LE16(8), SN_LE16(6), SN_LE32(0), 10, "m_BlendPos" },
    { SN_LE32(312), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 12, "m_BlendStart" },
    { SN_LE32(313), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 13, "m_BlendFinish" },
    { SN_LE32(314), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 13, "m_ShadowAlpha" },
    { SN_LE32(315), 0x94, SN_LE16(8), SN_LE16(12), SN_LE32(0), 16, "m_ActiveSwooshes" },
    { SN_LE32(320), 0x96, SN_LE16(8), SN_LE16(56), SN_LE32(48), SN_LE16(1), SN_LE32(2), 7, ".36fake", 8, "m_Lights" },
    { 0x70, 0x01, 0x00, 0x00, 0x96, 0x08, 0x00, 0x08, 0x00, 0x70, 0x01, 0x00, 0x00, 0x00, 0x00, 0x05, 0x43, 0x41, 0x49,
    0x5F, 0x74, 0x04 },
};
typedef char g_runtimeTypeRecordsSizeCheck[(sizeof(g_runtimeTypeRecords) == 12792) ? 1 : -1];
#endif
