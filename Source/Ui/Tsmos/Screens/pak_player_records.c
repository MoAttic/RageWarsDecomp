#include "Data/sn_link_records.h"

#if defined(VERSION_US)
/* The first two bytes complete the preceding symbol index. */

struct {
    SnLe16 reference;
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[4];
    SnLinkMark mark1;
    SnLinkDelta delta2[3];
    SnLinkMark mark2;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset3[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkDelta delta5;
    SnLinkPatch patch1[2];
    SnLinkMark mark4;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark5;
    SnLinkDelta delta7;
    SnLinkPatch patch2;
    SnLinkDelta delta8[2];
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta9;
    SnLinkLine line1;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta10[4];
    SnLinkMark mark6;
    SnLinkDelta delta11;
    SnLinkSectionOffset sectionOffset8[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkDelta delta12;
    SnLinkPatch patch3[2];
    SnLinkMark mark8;
    SnLinkCode code1;
} g_portalSnLinkRecords __attribute__((aligned(4))) = {
    SN_LE16(421),
    SN_LINK_DELTA(6112, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6114, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6118, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 6162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6166, 3, 4),
    },
    SN_LINK_MARK(6176),
    {
        SN_LINK_DELTA(6200, 0),
        SN_LINK_DELTA(6200, 3),
        SN_LINK_DELTA(6200, 0),
    },
    SN_LINK_MARK(6216),
    SN_LINK_DELTA(6216, 7),
    SN_LINK_SECTION_OFFSET(92, 6240, 2, 61040),
    SN_LINK_DELTA(6248, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 6250, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6254, 3, 4),
    },
    SN_LINK_MARK(6288),
    {
        SN_LINK_SECTION_OFFSET(96, 6290, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6294, 3, 4),
    },
    SN_LINK_DELTA(6328, 2),
    {
        SN_LINK_PATCH(96, 6358, 384),
        SN_LINK_PATCH(98, 6362, 384),
    },
    SN_LINK_MARK(6372),
    SN_LINK_DELTA(6388, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 6430, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6434, 3, 4),
    },
    SN_LINK_MARK(6480),
    SN_LINK_DELTA(6488, 2),
    SN_LINK_PATCH(92, 6500, 421),
    {
        SN_LINK_DELTA(6508, 2),
        SN_LINK_DELTA(6520, 3),
    },
    SN_LINK_SECTION_OFFSET(92, 6520, 2, 61020),
    SN_LINK_DELTA(6528, 2),
    SN_LINK_LINE(6540, 5263),
    SN_LINK_SECTION_OFFSET(92, 6552, 2, 60704),
    {
        SN_LINK_DELTA(6560, 20),
        SN_LINK_DELTA(6584, 0),
        SN_LINK_DELTA(6584, 3),
        SN_LINK_DELTA(6584, 0),
    },
    SN_LINK_MARK(6604),
    SN_LINK_DELTA(6604, 6),
    {
        SN_LINK_SECTION_OFFSET(96, 6606, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6610, 3, 4),
    },
    SN_LINK_MARK(6644),
    {
        SN_LINK_SECTION_OFFSET(96, 6646, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6650, 3, 4),
    },
    SN_LINK_DELTA(6684, 2),
    {
        SN_LINK_PATCH(96, 6714, 384),
        SN_LINK_PATCH(98, 6718, 384),
    },
    SN_LINK_MARK(6728),
    SN_LINK_CODE(3584),
};
typedef char portalSnLinkRecordsSize[(sizeof(g_portalSnLinkRecords) == 364) ? 1 : -1];
#endif
