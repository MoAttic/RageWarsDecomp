#include "Data/sn_link_records.h"

#if defined(VERSION_US)
/* Each stream occupies the gap between two compiled pieces of the Pak
 * interface. A closing code header describes the next payload. */

struct {
    SnLinkFileLine fileLine1;
    SnLinkDelta delta1;
    SnLinkMark mark1;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset1[6];
    SnLinkPatch patch1;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset2[2];
    SnLinkPatch patch2;
    SnLinkSectionOffset sectionOffset3[2];
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset4[6];
    SnLinkPatch patch3;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkPatch patch4;
    SnLinkDelta delta6;
    SnLinkPatch patch5;
    SnLinkSectionOffset sectionOffset7[2];
    SnLinkDelta delta7;
    SnLinkPatch patch6;
    SnLinkMark mark3;
    SnLinkPatch patch7;
    SnLinkMark mark4;
    SnLinkPatch patch8;
    SnLinkMark mark5;
    SnLinkPatch patch9;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset8;
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkLine line1;
    SnLinkSectionOffset sectionOffset10;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset11[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset12[2];
    SnLinkMark mark8;
    SnLinkPatch patch10;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset14[6];
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset15[4];
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset16[4];
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset17[4];
    SnLinkDelta delta11;
    SnLinkPatch patch11;
    SnLinkSectionOffset sectionOffset18[2];
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset19[6];
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset20[4];
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset21[4];
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset22[4];
    SnLinkDelta delta12;
    SnLinkPatch patch12;
    SnLinkMark mark16;
    SnLinkDelta delta13;
    SnLinkPatch patch13;
    SnLinkSectionOffset sectionOffset23[2];
    SnLinkDelta delta14;
    SnLinkPatch patch14;
    SnLinkSectionOffset sectionOffset24[2];
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset25[2];
    SnLinkPatch patch15;
    SnLinkDelta delta15;
    SnLinkPatch patch16;
    SnLinkSectionOffset sectionOffset26[2];
    SnLinkMark mark18;
    SnLinkPatch patch17;
    SnLinkSectionOffset sectionOffset27[2];
    SnLinkMark mark19;
    SnLinkPatch patch18;
    SnLinkSectionOffset sectionOffset28[2];
    SnLinkMark mark20;
    SnLinkPatch patch19;
    SnLinkSectionOffset sectionOffset29[2];
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset30[4];
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset31;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset32[2];
    SnLinkMark mark21;
    SnLinkSectionOffset sectionOffset33[2];
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset34[2];
    SnLinkLine line2;
    SnLinkSectionOffset sectionOffset35;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset36[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[38];
    SnLinkSectionOffset sectionOffset37[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakCreateRecords __attribute__((aligned(1))) = {
    SN_LINK_FILE_LINE(0, 318, 317),
    SN_LINK_DELTA(0, 0),
    SN_LINK_MARK(32),
    SN_LINK_DELTA(32, 8),
    {
        SN_LINK_SECTION_OFFSET(96, 34, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 38, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 50, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 54, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 62, 1, 68),
        SN_LINK_SECTION_OFFSET(98, 66, 1, 68),
    },
    SN_LINK_PATCH(92, 68, 376),
    SN_LINK_DELTA(88, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 94, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 98, 1, 0),
    },
    SN_LINK_PATCH(92, 104, 377),
    {
        SN_LINK_SECTION_OFFSET(96, 114, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 118, 3, 4),
    },
    SN_LINK_MARK(120),
    {
        SN_LINK_SECTION_OFFSET(96, 122, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 126, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 138, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 142, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 150, 1, 96),
        SN_LINK_SECTION_OFFSET(98, 154, 1, 96),
    },
    SN_LINK_PATCH(92, 156, 376),
    SN_LINK_DELTA(176, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 178, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 182, 3, 4),
    },
    SN_LINK_DELTA(192, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 194, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 198, 3, 4),
    },
    SN_LINK_PATCH(92, 224, 378),
    SN_LINK_DELTA(232, 4),
    SN_LINK_PATCH(92, 240, 379),
    {
        SN_LINK_SECTION_OFFSET(96, 250, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 254, 3, 4),
    },
    SN_LINK_DELTA(260, 2),
    SN_LINK_PATCH(92, 272, 380),
    SN_LINK_MARK(280),
    SN_LINK_PATCH(92, 292, 380),
    SN_LINK_MARK(300),
    SN_LINK_PATCH(92, 312, 380),
    SN_LINK_MARK(320),
    SN_LINK_PATCH(92, 332, 380),
    SN_LINK_DELTA(340, 3),
    SN_LINK_SECTION_OFFSET(92, 360, 2, 416),
    SN_LINK_MARK(368),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 374, 3, 4),
    },
    SN_LINK_LINE(396, 346),
    SN_LINK_SECTION_OFFSET(92, 408, 2, 344),
    SN_LINK_DELTA(416, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 418, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 422, 3, 4),
    },
    SN_LINK_MARK(432),
    {
        SN_LINK_SECTION_OFFSET(96, 434, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 438, 3, 4),
    },
    SN_LINK_MARK(448),
    SN_LINK_PATCH(92, 456, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 466, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 470, 3, 4),
    },
    SN_LINK_DELTA(476, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 478, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 482, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 490, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 494, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 502, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 506, 3, 4),
    },
    SN_LINK_MARK(528),
    {
        SN_LINK_SECTION_OFFSET(96, 530, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 534, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 538, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 542, 3, 4),
    },
    SN_LINK_MARK(584),
    {
        SN_LINK_SECTION_OFFSET(96, 586, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 590, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 602, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 606, 3, 4),
    },
    SN_LINK_MARK(628),
    {
        SN_LINK_SECTION_OFFSET(96, 630, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 634, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 642, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 646, 3, 4),
    },
    SN_LINK_DELTA(668, 2),
    SN_LINK_PATCH(92, 676, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 686, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 690, 3, 4),
    },
    SN_LINK_MARK(696),
    {
        SN_LINK_SECTION_OFFSET(96, 698, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 702, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 710, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 714, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 722, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 726, 3, 4),
    },
    SN_LINK_MARK(748),
    {
        SN_LINK_SECTION_OFFSET(96, 750, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 754, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 758, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 762, 3, 4),
    },
    SN_LINK_MARK(804),
    {
        SN_LINK_SECTION_OFFSET(96, 806, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 810, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 822, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 826, 3, 4),
    },
    SN_LINK_MARK(848),
    {
        SN_LINK_SECTION_OFFSET(96, 850, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 854, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 862, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 866, 3, 4),
    },
    SN_LINK_DELTA(888, 4),
    SN_LINK_PATCH(92, 896, 381),
    SN_LINK_MARK(908),
    SN_LINK_DELTA(920, 2),
    SN_LINK_PATCH(92, 928, 382),
    {
        SN_LINK_SECTION_OFFSET(96, 938, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 942, 3, 4),
    },
    SN_LINK_DELTA(948, 2),
    SN_LINK_PATCH(92, 956, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 966, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 970, 3, 4),
    },
    SN_LINK_MARK(976),
    {
        SN_LINK_SECTION_OFFSET(96, 978, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 982, 3, 4),
    },
    SN_LINK_PATCH(92, 992, 383),
    SN_LINK_DELTA(1000, 3),
    SN_LINK_PATCH(92, 1008, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 1018, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1022, 3, 4),
    },
    SN_LINK_MARK(1028),
    SN_LINK_PATCH(92, 1036, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 1046, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1050, 3, 4),
    },
    SN_LINK_MARK(1056),
    SN_LINK_PATCH(92, 1064, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 1074, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1078, 3, 4),
    },
    SN_LINK_MARK(1084),
    SN_LINK_PATCH(92, 1092, 381),
    {
        SN_LINK_SECTION_OFFSET(96, 1102, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1106, 3, 4),
    },
    SN_LINK_DELTA(1112, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1114, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1118, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1122, 3, 0),
        SN_LINK_SECTION_OFFSET(98, 1126, 3, 0),
    },
    SN_LINK_DELTA(1132, 2),
    SN_LINK_SECTION_OFFSET(92, 1152, 2, 1296),
    SN_LINK_DELTA(1160, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1166, 3, 4),
    },
    SN_LINK_MARK(1200),
    {
        SN_LINK_SECTION_OFFSET(96, 1202, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1206, 3, 4),
    },
    SN_LINK_MARK(1236),
    {
        SN_LINK_SECTION_OFFSET(96, 1238, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1242, 3, 4),
    },
    SN_LINK_LINE(1276, 383),
    SN_LINK_SECTION_OFFSET(92, 1288, 2, 1136),
    SN_LINK_DELTA(1296, 9),
    {
        SN_LINK_SECTION_OFFSET(96, 1298, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1302, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1334, 1, 136),
        SN_LINK_SECTION_OFFSET(98, 1338, 1, 136),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(38),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 6, 2, 1524),
        SN_LINK_SECTION_OFFSET(8, 10, 2, 1644),
        SN_LINK_SECTION_OFFSET(8, 14, 2, 2108),
        SN_LINK_SECTION_OFFSET(8, 18, 2, 1580),
        SN_LINK_SECTION_OFFSET(8, 22, 2, 1468),
        SN_LINK_SECTION_OFFSET(8, 26, 2, 1356),
        SN_LINK_SECTION_OFFSET(8, 30, 2, 1412),
        SN_LINK_SECTION_OFFSET(8, 34, 2, 1636),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(4760),
};
typedef char pakCreateRecordsSize[(sizeof(g_pakCreateRecords) == 1752) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkPatch patch1;
    SnLinkMark mark1;
    SnLinkPatch patch2;
    SnLinkMark mark2[2];
    SnLinkSectionOffset sectionOffset1;
    SnLinkDelta delta2;
    SnLinkPatch patch3;
    SnLinkMark mark3;
    SnLinkPatch patch4;
    SnLinkMark mark4[2];
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta3;
    SnLinkPatch patch5;
    SnLinkMark mark5;
    SnLinkPatch patch6;
    SnLinkMark mark6[2];
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta4;
    SnLinkPatch patch7;
    SnLinkMark mark7;
    SnLinkPatch patch8;
    SnLinkMark mark8[2];
    SnLinkSectionOffset sectionOffset4;
    SnLinkDelta delta5;
    SnLinkPatch patch9;
    SnLinkMark mark9;
    SnLinkPatch patch10;
    SnLinkMark mark10[2];
    SnLinkSectionOffset sectionOffset5;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta7;
    SnLinkPatch patch11;
    SnLinkMark mark11;
    SnLinkPatch patch12;
    SnLinkMark mark12;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta9;
    SnLinkSymbolOffset symbolOffset1[4];
    SnLinkDelta delta10;
    SnLinkSymbolOffset symbolOffset2[2];
    SnLinkMark mark13;
    SnLinkSymbolOffset symbolOffset3[2];
    SnLinkDelta delta11;
    SnLinkSymbolOffset symbolOffset4[2];
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset8[2];
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkLine line1;
    SnLinkSectionOffset sectionOffset11;
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset12;
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset13;
    SnLinkDelta delta14;
    SnLinkPatch patch13;
    SnLinkMark mark17;
    SnLinkPatch patch14;
    SnLinkMark mark18;
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset14;
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset15[4];
    SnLinkPatch patch15;
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset16;
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset17;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset18[2];
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset19[2];
    SnLinkDelta delta20;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkDelta delta21;
    SnLinkSectionOffset sectionOffset21;
    SnLinkDelta delta22;
    SnLinkPatch patch16;
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset22;
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset23[2];
    SnLinkPatch patch17;
    SnLinkLine line2;
    SnLinkSectionOffset sectionOffset24;
    SnLinkDelta delta24;
    SnLinkSectionOffset sectionOffset25;
    SnLinkDelta delta25;
    SnLinkSectionOffset sectionOffset26[2];
    SnLinkPatch patch18;
    SnLinkMark mark21;
    SnLinkSectionOffset sectionOffset27[2];
    SnLinkPatch patch19;
    SnLinkLine line3;
    SnLinkSectionOffset sectionOffset28;
    SnLinkDelta delta26;
    SnLinkSectionOffset sectionOffset29[2];
    SnLinkPatch patch20;
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset30[2];
    SnLinkPatch patch21;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset31[2];
    SnLinkPatch patch22;
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset32[2];
    SnLinkDelta delta27;
    SnLinkSectionOffset sectionOffset33[2];
    SnLinkMark mark25;
    SnLinkSectionOffset sectionOffset34;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset35[2];
    SnLinkMark mark26;
    SnLinkSectionOffset sectionOffset36[2];
    SnLinkLine line4;
    SnLinkSectionOffset sectionOffset37;
    SnLinkDelta delta29;
    SnLinkSectionOffset sectionOffset38[2];
    SnLinkDelta delta30;
    SnLinkSectionOffset sectionOffset39[2];
    SnLinkDelta delta31;
    SnLinkSectionOffset sectionOffset40[2];
    SnLinkDelta delta32;
    SnLinkSectionOffset sectionOffset41[2];
    SnLinkDelta delta33;
    SnLinkSectionOffset sectionOffset42[2];
    SnLinkDelta delta34;
    SnLinkSectionOffset sectionOffset43[2];
    SnLinkLine line5;
    SnLinkSectionOffset sectionOffset44;
    SnLinkDelta delta35;
    SnLinkSectionOffset sectionOffset45[2];
    SnLinkDelta delta36;
    SnLinkSectionOffset sectionOffset46[4];
    SnLinkDelta delta37;
    SnLinkSectionOffset sectionOffset47;
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset48[2];
    SnLinkLine line6;
    SnLinkSectionOffset sectionOffset49;
    SnLinkDelta delta38;
    SnLinkSectionOffset sectionOffset50;
    SnLinkDelta delta39;
    SnLinkSymbolOffset symbolOffset5[8];
    SnLinkDelta delta40;
    SnLinkSectionOffset sectionOffset51[2];
    SnLinkSymbolOffset symbolOffset6[2];
    SnLinkMark mark28;
    SnLinkSectionOffset sectionOffset52[2];
    SnLinkSymbolOffset symbolOffset7[2];
    SnLinkMark mark29;
    SnLinkSectionOffset sectionOffset53[2];
    SnLinkSymbolOffset symbolOffset8[2];
    SnLinkLine line7;
    SnLinkSectionOffset sectionOffset54;
    SnLinkDelta delta41;
    SnLinkSectionOffset sectionOffset55;
    SnLinkMark mark30;
    SnLinkSectionOffset sectionOffset56;
    SnLinkLine line8;
    SnLinkSectionOffset sectionOffset57;
    SnLinkDelta delta42;
    SnLinkSectionOffset sectionOffset58;
    SnLinkDelta delta43;
    SnLinkPatch patch23[2];
    SnLinkDelta delta44;
    SnLinkSectionOffset sectionOffset59;
    SnLinkDelta delta45;
    SnLinkPatch patch24;
    SnLinkMark mark31;
    SnLinkPatch patch25;
    SnLinkDelta delta46;
    SnLinkSectionOffset sectionOffset60;
    SnLinkDelta delta47;
    SnLinkSectionOffset sectionOffset61[2];
    SnLinkMark mark32;
    SnLinkSectionOffset sectionOffset62[2];
    SnLinkMark mark33;
    SnLinkSectionOffset sectionOffset63[2];
    SnLinkMark mark34;
    SnLinkSectionOffset sectionOffset64;
    SnLinkMark mark35;
    SnLinkSectionOffset sectionOffset65;
    SnLinkLine line9;
    SnLinkSectionOffset sectionOffset66;
    SnLinkDelta delta48;
    SnLinkSectionOffset sectionOffset67;
    SnLinkDelta delta49;
    SnLinkPatch patch26[3];
    SnLinkMark mark36;
    SnLinkPatch patch27[3];
    SnLinkDelta delta50;
    SnLinkSectionOffset sectionOffset68;
    SnLinkDelta delta51;
    SnLinkSectionOffset sectionOffset69[2];
    SnLinkPatch patch28[2];
    SnLinkMark mark37;
    SnLinkSectionOffset sectionOffset70[2];
    SnLinkPatch patch29[2];
    SnLinkMark mark38;
    SnLinkSectionOffset sectionOffset71[2];
    SnLinkPatch patch30[2];
    SnLinkMark mark39;
    SnLinkPatch patch31[2];
    SnLinkSectionOffset sectionOffset72;
    SnLinkMark mark40;
    SnLinkSectionOffset sectionOffset73;
    SnLinkDelta delta52;
    SnLinkSectionOffset sectionOffset74;
    SnLinkDelta delta53;
    SnLinkSectionOffset sectionOffset75[2];
    SnLinkMark mark41;
    SnLinkSectionOffset sectionOffset76[2];
    SnLinkMark mark42;
    SnLinkSectionOffset sectionOffset77[2];
    SnLinkMark mark43;
    SnLinkSectionOffset sectionOffset78[2];
    SnLinkMark mark44;
    SnLinkSectionOffset sectionOffset79;
    SnLinkMark mark45;
    SnLinkSectionOffset sectionOffset80;
    SnLinkDelta delta54;
    SnLinkPatch patch32;
    SnLinkDelta delta55;
    SnLinkPatch patch33;
    SnLinkDelta delta56;
    SnLinkPatch patch34;
    SnLinkDelta delta57;
    SnLinkPatch patch35;
    SnLinkDelta delta58;
    SnLinkSectionOffset sectionOffset81;
    SnLinkMark mark46;
    SnLinkDelta delta59[3];
    SnLinkMark mark47;
    SnLinkSectionOffset sectionOffset82;
    SnLinkMark mark48;
    SnLinkDelta delta60[3];
    SnLinkMark mark49;
    SnLinkSectionOffset sectionOffset83[2];
    SnLinkPatch patch36;
    SnLinkMark mark50;
    SnLinkSectionOffset sectionOffset84[2];
    SnLinkMark mark51;
    SnLinkPatch patch37;
    SnLinkMark mark52;
    SnLinkPatch patch38;
    SnLinkDelta delta61;
    SnLinkSectionOffset sectionOffset85;
    SnLinkMark mark53;
    SnLinkDelta delta62[3];
    SnLinkMark mark54;
    SnLinkDelta delta63[2];
    SnLinkSectionOffset sectionOffset86[2];
    SnLinkDelta delta64;
    SnLinkSectionOffset sectionOffset87;
    SnLinkDelta delta65;
    SnLinkSectionOffset sectionOffset88[2];
    SnLinkDelta delta66;
    SnLinkSectionOffset sectionOffset89[4];
    SnLinkDelta delta67;
    SnLinkSectionOffset sectionOffset90[2];
    SnLinkDelta delta68;
    SnLinkSectionOffset sectionOffset91[2];
    SnLinkMark mark55;
    SnLinkPatch patch39;
    SnLinkDelta delta69;
    SnLinkPatch patch40;
    SnLinkDelta delta70;
    SnLinkSectionOffset sectionOffset92;
    SnLinkDelta delta71;
    SnLinkPatch patch41;
    SnLinkLine line10;
    SnLinkSectionOffset sectionOffset93;
    SnLinkDelta delta72;
    SnLinkSectionOffset sectionOffset94[2];
    SnLinkPatch patch42;
    SnLinkDelta delta73;
    SnLinkSectionOffset sectionOffset95[2];
    SnLinkPatch patch43;
    SnLinkMark mark56;
    SnLinkSectionOffset sectionOffset96[2];
    SnLinkPatch patch44;
    SnLinkMark mark57;
    SnLinkSectionOffset sectionOffset97[2];
    SnLinkPatch patch45;
    SnLinkDelta delta74;
    SnLinkSectionOffset sectionOffset98[2];
    SnLinkDelta delta75;
    SnLinkPatch patch46;
    SnLinkDelta delta76;
    SnLinkSymbolOffset symbolOffset9[2];
    SnLinkSectionOffset sectionOffset99[2];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[20];
    SnLinkSectionOffset sectionOffset100[5];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakRenderRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 74),
    SN_LINK_PATCH(92, 8, 381),
    SN_LINK_MARK(20),
    SN_LINK_PATCH(92, 28, 383),
    {
        SN_LINK_MARK(36),
        SN_LINK_MARK(48),
    },
    SN_LINK_SECTION_OFFSET(92, 48, 2, 2212),
    SN_LINK_DELTA(56, 4),
    SN_LINK_PATCH(92, 64, 381),
    SN_LINK_MARK(76),
    SN_LINK_PATCH(92, 84, 383),
    {
        SN_LINK_MARK(92),
        SN_LINK_MARK(104),
    },
    SN_LINK_SECTION_OFFSET(92, 104, 2, 2212),
    SN_LINK_DELTA(112, 4),
    SN_LINK_PATCH(92, 120, 381),
    SN_LINK_MARK(132),
    SN_LINK_PATCH(92, 140, 383),
    {
        SN_LINK_MARK(148),
        SN_LINK_MARK(160),
    },
    SN_LINK_SECTION_OFFSET(92, 160, 2, 2212),
    SN_LINK_DELTA(168, 4),
    SN_LINK_PATCH(92, 176, 381),
    SN_LINK_MARK(188),
    SN_LINK_PATCH(92, 196, 383),
    {
        SN_LINK_MARK(204),
        SN_LINK_MARK(216),
    },
    SN_LINK_SECTION_OFFSET(92, 216, 2, 2212),
    SN_LINK_DELTA(224, 4),
    SN_LINK_PATCH(92, 232, 381),
    SN_LINK_MARK(244),
    SN_LINK_PATCH(92, 252, 383),
    {
        SN_LINK_MARK(260),
        SN_LINK_MARK(272),
    },
    SN_LINK_SECTION_OFFSET(92, 272, 2, 2212),
    SN_LINK_DELTA(280, 7),
    SN_LINK_SECTION_OFFSET(92, 280, 2, 2212),
    SN_LINK_DELTA(288, 4),
    SN_LINK_PATCH(92, 296, 381),
    SN_LINK_MARK(308),
    SN_LINK_PATCH(92, 316, 383),
    SN_LINK_MARK(324),
    SN_LINK_DELTA(336, 8),
    SN_LINK_SECTION_OFFSET(92, 356, 2, 2088),
    SN_LINK_DELTA(364, 3),
    {
        SN_LINK_SYMBOL_OFFSET(96, 394, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 402, 13, 384),
        SN_LINK_SYMBOL_OFFSET(96, 442, 14, 384),
        SN_LINK_SYMBOL_OFFSET(98, 450, 14, 384),
    },
    SN_LINK_DELTA(464, 3),
    {
        SN_LINK_SYMBOL_OFFSET(96, 498, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 506, 13, 384),
    },
    SN_LINK_MARK(508),
    {
        SN_LINK_SYMBOL_OFFSET(96, 538, 14, 384),
        SN_LINK_SYMBOL_OFFSET(98, 546, 14, 384),
    },
    SN_LINK_DELTA(548, 4),
    {
        SN_LINK_SYMBOL_OFFSET(96, 578, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 586, 13, 384),
    },
    SN_LINK_DELTA(596, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 598, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 602, 3, 4),
    },
    SN_LINK_MARK(632),
    {
        SN_LINK_SECTION_OFFSET(96, 634, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 638, 3, 4),
    },
    SN_LINK_MARK(672),
    {
        SN_LINK_SECTION_OFFSET(96, 674, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 678, 3, 4),
    },
    SN_LINK_LINE(712, 518),
    SN_LINK_SECTION_OFFSET(92, 724, 2, 1696),
    SN_LINK_DELTA(732, 18),
    SN_LINK_SECTION_OFFSET(92, 736, 2, 52984),
    SN_LINK_MARK(744),
    SN_LINK_SECTION_OFFSET(92, 744, 2, 2212),
    SN_LINK_DELTA(752, 4),
    SN_LINK_PATCH(92, 760, 381),
    SN_LINK_MARK(772),
    SN_LINK_PATCH(92, 780, 383),
    SN_LINK_MARK(788),
    SN_LINK_DELTA(800, 10),
    SN_LINK_SECTION_OFFSET(92, 800, 2, 2212),
    SN_LINK_DELTA(808, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 810, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 814, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 822, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 826, 1, 124),
    },
    SN_LINK_PATCH(92, 828, 376),
    SN_LINK_MARK(848),
    SN_LINK_SECTION_OFFSET(92, 848, 2, 2212),
    SN_LINK_DELTA(856, 5),
    SN_LINK_SECTION_OFFSET(92, 876, 2, 3704),
    SN_LINK_DELTA(884, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 886, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 890, 3, 4),
    },
    SN_LINK_DELTA(936, 29),
    {
        SN_LINK_SECTION_OFFSET(96, 938, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 942, 3, 4),
    },
    SN_LINK_DELTA(988, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 990, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 994, 3, 4),
    },
    SN_LINK_DELTA(1044, 2),
    SN_LINK_SECTION_OFFSET(92, 1048, 2, 32704),
    SN_LINK_DELTA(1056, 3),
    SN_LINK_PATCH(92, 1060, 385),
    SN_LINK_DELTA(1068, 3),
    SN_LINK_SECTION_OFFSET(92, 1088, 2, 2572),
    SN_LINK_MARK(1096),
    {
        SN_LINK_SECTION_OFFSET(96, 1138, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1142, 3, 4),
    },
    SN_LINK_PATCH(92, 1188, 386),
    SN_LINK_LINE(1196, 602),
    SN_LINK_SECTION_OFFSET(92, 1208, 2, 2428),
    SN_LINK_DELTA(1216, 4),
    SN_LINK_SECTION_OFFSET(92, 1236, 2, 2844),
    SN_LINK_DELTA(1244, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1286, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1290, 3, 4),
    },
    SN_LINK_PATCH(92, 1348, 387),
    SN_LINK_MARK(1356),
    {
        SN_LINK_SECTION_OFFSET(96, 1398, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1402, 3, 4),
    },
    SN_LINK_PATCH(92, 1460, 387),
    SN_LINK_LINE(1468, 606),
    SN_LINK_SECTION_OFFSET(92, 1480, 2, 2576),
    SN_LINK_DELTA(1488, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 1530, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1534, 3, 4),
    },
    SN_LINK_PATCH(92, 1556, 387),
    SN_LINK_MARK(1564),
    {
        SN_LINK_SECTION_OFFSET(96, 1606, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1610, 3, 4),
    },
    SN_LINK_PATCH(92, 1632, 387),
    SN_LINK_MARK(1640),
    {
        SN_LINK_SECTION_OFFSET(96, 1682, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1686, 3, 4),
    },
    SN_LINK_PATCH(92, 1708, 387),
    SN_LINK_MARK(1716),
    {
        SN_LINK_SECTION_OFFSET(96, 1718, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1722, 3, 4),
    },
    SN_LINK_DELTA(1768, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1770, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1774, 3, 4),
    },
    SN_LINK_MARK(1820),
    SN_LINK_SECTION_OFFSET(92, 1840, 2, 3364),
    SN_LINK_DELTA(1848, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1850, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1854, 3, 4),
    },
    SN_LINK_MARK(1920),
    {
        SN_LINK_SECTION_OFFSET(96, 1922, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1926, 3, 4),
    },
    SN_LINK_LINE(1988, 619),
    SN_LINK_SECTION_OFFSET(92, 2000, 2, 3180),
    SN_LINK_DELTA(2008, 7),
    {
        SN_LINK_SECTION_OFFSET(96, 2010, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2014, 3, 4),
    },
    SN_LINK_DELTA(2060, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2062, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2066, 3, 4),
    },
    SN_LINK_DELTA(2112, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2114, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2118, 3, 4),
    },
    SN_LINK_DELTA(2164, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2166, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2170, 3, 4),
    },
    SN_LINK_DELTA(2216, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2218, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2222, 3, 4),
    },
    SN_LINK_DELTA(2272, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2274, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2278, 3, 4),
    },
    SN_LINK_LINE(2328, 561),
    SN_LINK_SECTION_OFFSET(92, 2340, 2, 2216),
    SN_LINK_DELTA(2348, 87),
    {
        SN_LINK_SECTION_OFFSET(96, 2350, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2354, 3, 4),
    },
    SN_LINK_DELTA(2364, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2366, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2370, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2412, 2, 5220),
        SN_LINK_SECTION_OFFSET(92, 2432, 2, 5220),
    },
    SN_LINK_DELTA(2440, 4),
    SN_LINK_SECTION_OFFSET(92, 2460, 2, 3900),
    SN_LINK_MARK(2468),
    {
        SN_LINK_SECTION_OFFSET(96, 2470, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2474, 3, 4),
    },
    SN_LINK_LINE(2524, 656),
    SN_LINK_SECTION_OFFSET(92, 2536, 2, 3800),
    SN_LINK_DELTA(2544, 3),
    SN_LINK_SECTION_OFFSET(92, 2564, 2, 4420),
    SN_LINK_DELTA(2572, 2),
    {
        SN_LINK_SYMBOL_OFFSET(96, 2602, 14, 384),
        SN_LINK_SYMBOL_OFFSET(98, 2610, 14, 384),
        SN_LINK_SYMBOL_OFFSET(96, 2650, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 2658, 13, 384),
        SN_LINK_SYMBOL_OFFSET(96, 2698, 158040, 388),
        SN_LINK_SYMBOL_OFFSET(98, 2706, 158040, 388),
        SN_LINK_SYMBOL_OFFSET(96, 2750, 158065, 388),
        SN_LINK_SYMBOL_OFFSET(98, 2758, 158065, 388),
    },
    SN_LINK_DELTA(2768, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 2770, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2774, 3, 4),
    },
    {
        SN_LINK_SYMBOL_OFFSET(96, 2806, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 2814, 13, 384),
    },
    SN_LINK_MARK(2860),
    {
        SN_LINK_SECTION_OFFSET(96, 2862, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2866, 3, 4),
    },
    {
        SN_LINK_SYMBOL_OFFSET(96, 2898, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 2906, 13, 384),
    },
    SN_LINK_MARK(2952),
    {
        SN_LINK_SECTION_OFFSET(96, 2954, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2958, 3, 4),
    },
    {
        SN_LINK_SYMBOL_OFFSET(96, 2990, 13, 384),
        SN_LINK_SYMBOL_OFFSET(98, 2998, 13, 384),
    },
    SN_LINK_LINE(3044, 659),
    SN_LINK_SECTION_OFFSET(92, 3056, 2, 3904),
    SN_LINK_DELTA(3064, 12),
    SN_LINK_SECTION_OFFSET(92, 3084, 2, 4480),
    SN_LINK_MARK(3092),
    SN_LINK_SECTION_OFFSET(92, 3096, 2, 32704),
    SN_LINK_LINE(3104, 671),
    SN_LINK_SECTION_OFFSET(92, 3116, 2, 4424),
    SN_LINK_DELTA(3124, 2),
    SN_LINK_SECTION_OFFSET(92, 3124, 2, 5220),
    SN_LINK_DELTA(3132, 4),
    {
        SN_LINK_PATCH(96, 3134, 389),
        SN_LINK_PATCH(98, 3138, 389),
    },
    SN_LINK_DELTA(3148, 2),
    SN_LINK_SECTION_OFFSET(92, 3168, 2, 4824),
    SN_LINK_DELTA(3176, 3),
    SN_LINK_PATCH(92, 3180, 390),
    SN_LINK_MARK(3188),
    SN_LINK_PATCH(92, 3192, 391),
    SN_LINK_DELTA(3204, 2),
    SN_LINK_SECTION_OFFSET(92, 3252, 2, 4616),
    SN_LINK_DELTA(3260, 6),
    {
        SN_LINK_SECTION_OFFSET(96, 3262, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3266, 3, 4),
    },
    SN_LINK_MARK(3316),
    {
        SN_LINK_SECTION_OFFSET(96, 3318, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3322, 3, 4),
    },
    SN_LINK_MARK(3372),
    {
        SN_LINK_SECTION_OFFSET(96, 3374, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3378, 3, 4),
    },
    SN_LINK_MARK(3428),
    SN_LINK_SECTION_OFFSET(92, 3432, 2, 32704),
    SN_LINK_MARK(3440),
    SN_LINK_SECTION_OFFSET(92, 3440, 2, 4804),
    SN_LINK_LINE(3448, 679),
    SN_LINK_SECTION_OFFSET(92, 3460, 2, 4508),
    SN_LINK_DELTA(3468, 19),
    SN_LINK_SECTION_OFFSET(92, 3468, 2, 5128),
    SN_LINK_DELTA(3476, 4),
    {
        SN_LINK_PATCH(96, 3478, 392),
        SN_LINK_PATCH(98, 3482, 392),
        SN_LINK_PATCH(92, 3484, 390),
    },
    SN_LINK_MARK(3492),
    {
        SN_LINK_PATCH(96, 3494, 392),
        SN_LINK_PATCH(98, 3498, 392),
        SN_LINK_PATCH(92, 3500, 391),
    },
    SN_LINK_DELTA(3512, 2),
    SN_LINK_SECTION_OFFSET(92, 3560, 2, 4924),
    SN_LINK_DELTA(3568, 6),
    {
        SN_LINK_SECTION_OFFSET(96, 3570, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3574, 3, 4),
    },
    {
        SN_LINK_PATCH(96, 3578, 392),
        SN_LINK_PATCH(98, 3582, 392),
    },
    SN_LINK_MARK(3628),
    {
        SN_LINK_SECTION_OFFSET(96, 3630, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3634, 3, 4),
    },
    {
        SN_LINK_PATCH(96, 3638, 392),
        SN_LINK_PATCH(98, 3642, 392),
    },
    SN_LINK_MARK(3688),
    {
        SN_LINK_SECTION_OFFSET(96, 3690, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3694, 3, 4),
    },
    {
        SN_LINK_PATCH(96, 3698, 392),
        SN_LINK_PATCH(98, 3702, 392),
    },
    SN_LINK_MARK(3748),
    {
        SN_LINK_PATCH(96, 3750, 392),
        SN_LINK_PATCH(98, 3754, 392),
    },
    SN_LINK_SECTION_OFFSET(92, 3756, 2, 32704),
    SN_LINK_MARK(3764),
    SN_LINK_SECTION_OFFSET(92, 3764, 2, 5128),
    SN_LINK_DELTA(3772, 5),
    SN_LINK_SECTION_OFFSET(92, 3772, 2, 5220),
    SN_LINK_DELTA(3780, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 3782, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3786, 3, 4),
    },
    SN_LINK_MARK(3796),
    {
        SN_LINK_SECTION_OFFSET(96, 3798, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3802, 3, 4),
    },
    SN_LINK_MARK(3812),
    {
        SN_LINK_SECTION_OFFSET(96, 3814, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3818, 3, 4),
    },
    SN_LINK_MARK(3828),
    {
        SN_LINK_SECTION_OFFSET(96, 3830, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3834, 3, 4),
    },
    SN_LINK_MARK(3844),
    SN_LINK_SECTION_OFFSET(92, 3848, 2, 32704),
    SN_LINK_MARK(3856),
    SN_LINK_SECTION_OFFSET(92, 3856, 2, 5220),
    SN_LINK_DELTA(3864, 10),
    SN_LINK_PATCH(92, 3868, 393),
    SN_LINK_DELTA(3876, 3),
    SN_LINK_PATCH(92, 3876, 394),
    SN_LINK_DELTA(3884, 3),
    SN_LINK_PATCH(92, 3888, 395),
    SN_LINK_DELTA(3896, 2),
    SN_LINK_PATCH(92, 3900, 396),
    SN_LINK_DELTA(3908, 2),
    SN_LINK_SECTION_OFFSET(92, 3912, 2, 5276),
    SN_LINK_MARK(3920),
    {
        SN_LINK_DELTA(3944, 0),
        SN_LINK_DELTA(3944, 3),
        SN_LINK_DELTA(3944, 0),
    },
    SN_LINK_MARK(3972),
    SN_LINK_SECTION_OFFSET(92, 3976, 2, 5340),
    SN_LINK_MARK(3984),
    {
        SN_LINK_DELTA(4004, 0),
        SN_LINK_DELTA(4004, 5),
        SN_LINK_DELTA(4004, 0),
    },
    SN_LINK_MARK(4036),
    {
        SN_LINK_SECTION_OFFSET(96, 4038, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4042, 3, 4),
    },
    SN_LINK_PATCH(92, 4044, 397),
    SN_LINK_MARK(4052),
    {
        SN_LINK_SECTION_OFFSET(96, 4054, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4058, 3, 4),
    },
    SN_LINK_MARK(4060),
    SN_LINK_PATCH(92, 4060, 398),
    SN_LINK_MARK(4068),
    SN_LINK_PATCH(92, 4072, 395),
    SN_LINK_DELTA(4080, 2),
    SN_LINK_SECTION_OFFSET(92, 4084, 2, 5448),
    SN_LINK_MARK(4092),
    {
        SN_LINK_DELTA(4116, 0),
        SN_LINK_DELTA(4116, 3),
        SN_LINK_DELTA(4116, 0),
    },
    SN_LINK_MARK(4148),
    {
        SN_LINK_DELTA(4148, 2),
        SN_LINK_DELTA(4164, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 4166, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4170, 3, 4),
    },
    SN_LINK_DELTA(4188, 2),
    SN_LINK_SECTION_OFFSET(92, 4208, 2, 5916),
    SN_LINK_DELTA(4216, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4218, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4222, 3, 4),
    },
    SN_LINK_DELTA(4276, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4278, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4282, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 4326, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4330, 3, 4),
    },
    SN_LINK_DELTA(4384, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4386, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4390, 3, 4),
    },
    SN_LINK_DELTA(4444, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4446, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4450, 3, 4),
    },
    SN_LINK_MARK(4500),
    SN_LINK_PATCH(92, 4500, 394),
    SN_LINK_DELTA(4508, 2),
    SN_LINK_PATCH(92, 4512, 390),
    SN_LINK_DELTA(4520, 2),
    SN_LINK_SECTION_OFFSET(92, 4524, 2, 45460),
    SN_LINK_DELTA(4532, 2),
    SN_LINK_PATCH(92, 4532, 398),
    SN_LINK_LINE(4540, 778),
    SN_LINK_SECTION_OFFSET(92, 4552, 2, 5548),
    SN_LINK_DELTA(4560, 21),
    {
        SN_LINK_SECTION_OFFSET(96, 4562, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4566, 3, 4),
    },
    SN_LINK_PATCH(92, 4576, 399),
    SN_LINK_DELTA(4596, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4598, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4602, 3, 4),
    },
    SN_LINK_PATCH(92, 4612, 400),
    SN_LINK_MARK(4620),
    {
        SN_LINK_SECTION_OFFSET(96, 4622, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4626, 3, 4),
    },
    SN_LINK_PATCH(92, 4636, 401),
    SN_LINK_MARK(4644),
    {
        SN_LINK_SECTION_OFFSET(96, 4646, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4650, 3, 4),
    },
    SN_LINK_PATCH(92, 4660, 399),
    SN_LINK_DELTA(4680, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4682, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4686, 3, 4),
    },
    SN_LINK_DELTA(4704, 2),
    SN_LINK_PATCH(92, 4704, 402),
    SN_LINK_DELTA(4712, 2),
    {
        SN_LINK_SYMBOL_OFFSET(96, 4714, 157725, 388),
        SN_LINK_SYMBOL_OFFSET(98, 4718, 157725, 388),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 4738, 1, 168),
        SN_LINK_SECTION_OFFSET(98, 4742, 1, 168),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(20),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 6116),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 6148),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 6132),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 6148),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 6148),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(264),
};
typedef char pakRenderRecordsSize[(sizeof(g_pakRenderRecords) == 3449) ? 1 : -1];

struct {
    u8 codeBytes1[120];
    SnLinkDelta delta1;
    SnLinkPatch patch1;
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset1;
    SnLinkDelta delta2;
    SnLinkPatch patch2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta3;
    SnLinkPatch patch3;
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset4[4];
    SnLinkPatch patch4;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset5;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset7;
    SnLinkMark mark5;
    SnLinkDelta delta7[4];
    SnLinkPatch patch5[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset9[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes2[24];
    SnLinkSectionOffset sectionOffset10[5];
    SnLinkSection section2;
    SnLinkCode code2;
    u8 codeBytes3[868];
} g_pakRenderContinuationRecords __attribute__((aligned(1))) = {
    {
        0x27, 0xBD, 0xFF, 0xE8, 0xAF, 0xBF, 0x00, 0x14, 0xAF, 0xBE, 0x00, 0x10,
        0x03, 0xA0, 0xF0, 0x21, 0xAF, 0xC4, 0x00, 0x18, 0xAF, 0xC5, 0x00, 0x1C,
        0xAF, 0xC6, 0x00, 0x20, 0xAF, 0xC7, 0x00, 0x24, 0x3C, 0x02, 0x00, 0x00,
        0x8C, 0x42, 0x00, 0x00, 0x28, 0x43, 0x00, 0x02, 0x14, 0x60, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x21, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x43, 0x00, 0x4C, 0x24, 0x62, 0xFF, 0xFF, 0x2C, 0x43, 0x00, 0x05,
        0x10, 0x60, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x18, 0x80,
        0x3C, 0x04, 0x00, 0x00, 0x24, 0x84, 0x00, 0x00, 0x00, 0x64, 0x10, 0x21,
        0x8C, 0x43, 0x00, 0x00, 0x00, 0x60, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00,
    },
    SN_LINK_DELTA(0, 3),
    SN_LINK_PATCH(92, 0, 403),
    SN_LINK_MARK(8),
    SN_LINK_SECTION_OFFSET(92, 8, 2, 6212),
    SN_LINK_DELTA(16, 3),
    SN_LINK_PATCH(92, 16, 404),
    SN_LINK_MARK(24),
    SN_LINK_SECTION_OFFSET(92, 24, 2, 6212),
    SN_LINK_DELTA(32, 5),
    SN_LINK_PATCH(92, 32, 405),
    SN_LINK_MARK(40),
    SN_LINK_SECTION_OFFSET(92, 40, 2, 6212),
    SN_LINK_DELTA(48, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 50, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 54, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 62, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 66, 1, 124),
    },
    SN_LINK_PATCH(92, 68, 376),
    SN_LINK_MARK(88),
    SN_LINK_SECTION_OFFSET(92, 88, 2, 6212),
    SN_LINK_DELTA(96, 3),
    SN_LINK_SECTION_OFFSET(92, 100, 2, 6236),
    SN_LINK_DELTA(108, 5),
    SN_LINK_SECTION_OFFSET(92, 112, 2, 6236),
    SN_LINK_MARK(120),
    {
        SN_LINK_DELTA(144, 0),
        SN_LINK_DELTA(144, 3),
        SN_LINK_DELTA(144, 0),
        SN_LINK_DELTA(176, 4),
    },
    {
        SN_LINK_PATCH(96, 178, 406),
        SN_LINK_PATCH(98, 182, 406),
    },
    SN_LINK_MARK(196),
    SN_LINK_SECTION_OFFSET(92, 200, 2, 7224),
    SN_LINK_DELTA(208, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 210, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 214, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 242, 1, 192),
        SN_LINK_SECTION_OFFSET(98, 246, 1, 192),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(24),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 4, 2, 6380),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 6624),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 6832),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 6848),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 7040),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(868),
    {
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x8C, 0x62, 0x00, 0x3C,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x3C,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x94, 0x84, 0x00, 0x14,
        0x94, 0x63, 0x00, 0x42, 0x00, 0x83, 0x20, 0x21, 0xA4, 0x44, 0x00, 0x14,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x8C, 0x62, 0x00, 0x44,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x44,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x94, 0x84, 0x00, 0x14,
        0x94, 0x63, 0x00, 0x4A, 0x00, 0x83, 0x20, 0x23, 0xA4, 0x44, 0x00, 0x14,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x3C, 0x03, 0x00, 0x00,
        0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x50, 0x24, 0x83, 0xFF, 0xFF,
        0xAC, 0x43, 0x00, 0x50, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x43, 0x00, 0x50, 0x1C, 0x60, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00,
        0x24, 0x04, 0x0E, 0x79, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x8C, 0x44, 0x00, 0x28,
        0x24, 0x05, 0x00, 0x01, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x8C, 0x44, 0x00, 0x24,
        0x24, 0x05, 0x00, 0x04, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x24, 0x03, 0x00, 0x04,
        0xAC, 0x43, 0x00, 0x4C, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x24, 0x03, 0x00, 0x04, 0xAC, 0x43, 0x00, 0x50, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x8C, 0x62, 0x00, 0x3C, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x8C, 0x64, 0x00, 0x3C, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x94, 0x84, 0x00, 0x14, 0x94, 0x63, 0x00, 0x42, 0x00, 0x83, 0x20, 0x23,
        0xA4, 0x44, 0x00, 0x14, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x8C, 0x62, 0x00, 0x44, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x8C, 0x64, 0x00, 0x44, 0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00,
        0x94, 0x84, 0x00, 0x14, 0x94, 0x63, 0x00, 0x4A, 0x00, 0x83, 0x20, 0x21,
        0xA4, 0x44, 0x00, 0x14, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x3C, 0x03, 0x00, 0x00, 0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x50,
        0x24, 0x83, 0xFF, 0xFF, 0xAC, 0x43, 0x00, 0x50, 0x3C, 0x02, 0x00, 0x00,
        0x8C, 0x42, 0x00, 0x00, 0x8C, 0x43, 0x00, 0x50, 0x1C, 0x60, 0x00, 0x0F,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x24, 0x03, 0x00, 0x03, 0xAC, 0x43, 0x00, 0x4C, 0x0C, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x44, 0x34, 0x70, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x10, 0x21, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x3C, 0x03, 0x00, 0x00,
        0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x50, 0x24, 0x83, 0xFF, 0xFF,
        0x04, 0x60, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x03, 0x00, 0x00,
        0x8C, 0x63, 0x00, 0x00, 0x8C, 0x64, 0x00, 0x50, 0x24, 0x83, 0xFF, 0xFF,
        0x3C, 0x04, 0x00, 0x00, 0x8C, 0x84, 0x00, 0x00, 0x8C, 0x85, 0x00, 0x50,
        0x00, 0xA3, 0x20, 0x2A, 0x38, 0x83, 0x00, 0x01, 0x3C, 0x04, 0x00, 0x00,
        0x8C, 0x84, 0x00, 0x00, 0x8C, 0x85, 0x00, 0x50, 0x00, 0xA3, 0x18, 0x23,
        0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x21,
        0xAC, 0x43, 0x00, 0x50, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x43, 0x00, 0x50, 0x1C, 0x60, 0x00, 0x11, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x8C, 0x44, 0x00, 0x24,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0x00, 0x0A,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x44, 0x00, 0x24, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x24, 0x03, 0x00, 0x03,
        0xAC, 0x43, 0x00, 0x4C, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x24, 0x04, 0x0E, 0x78, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00, 0x24, 0x03, 0x00, 0x02,
        0xAC, 0x43, 0x00, 0x4C, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x24, 0x03, 0x00, 0x04, 0xAC, 0x43, 0x00, 0x50, 0x3C, 0x02, 0x00, 0x00,
        0x8C, 0x42, 0x00, 0x00, 0x8C, 0x44, 0x00, 0x28, 0x00, 0x00, 0x28, 0x21,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x04, 0x00, 0x00, 0x24, 0x84, 0x00, 0x00,
        0x24, 0x05, 0x03, 0x8C, 0x3C, 0x06, 0x00, 0x00, 0x24, 0xC6, 0x00, 0x00,
        0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0x00, 0x02,
        0x00, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3C, 0x02, 0x00, 0x00, 0x8C, 0x42, 0x00, 0x00,
        0x8C, 0x43, 0x00, 0x4C, 0x24, 0x02, 0x00, 0x03, 0x10, 0x62, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x21, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x8F, 0xC4, 0x00, 0x20, 0x0C, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x21, 0x08, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x03, 0xC0, 0xE8, 0x21, 0x8F, 0xBF, 0x00, 0x14,
        0x8F, 0xBE, 0x00, 0x10, 0x27, 0xBD, 0x00, 0x18, 0x03, 0xE0, 0x00, 0x08,
        0x00, 0x00, 0x00, 0x00,
    },
};
typedef char pakRenderContinuationRecordsSize[(sizeof(g_pakRenderContinuationRecords) == 1388) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[6];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2[6];
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset3[4];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkDelta delta2;
    SnLinkPatch patch1;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkPatch patch2;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkPatch patch3;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset7[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset8[2];
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset9;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset10[6];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset11[6];
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset12[4];
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset14[2];
    SnLinkMark mark10;
    SnLinkPatch patch4;
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset15[2];
    SnLinkPatch patch5;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset16;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset17;
    SnLinkDelta delta9;
    SnLinkPatch patch6;
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset18;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset19[11];
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkDelta delta11;
    SnLinkSectionOffset sectionOffset21[2];
    SnLinkPatch patch7;
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset22[2];
    SnLinkPatch patch8;
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset23[2];
    SnLinkDelta delta14;
    SnLinkSectionOffset sectionOffset24;
    SnLinkDelta delta15;
    SnLinkPatch patch9;
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset25[2];
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset26[2];
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset27[2];
    SnLinkPatch patch10;
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset28;
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset29[4];
    SnLinkPatch patch11;
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset30;
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset31[2];
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset32;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset33;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset34;
    SnLinkMark mark20;
    SnLinkDelta delta20;
    SnLinkSection section1;
    SnLinkCode code1;
    char text1[46];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakRenderChecksRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 14, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 18, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 26, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 30, 3, 4),
    },
    SN_LINK_MARK(48),
    {
        SN_LINK_SECTION_OFFSET(96, 50, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 54, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 62, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 66, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 74, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 78, 3, 4),
    },
    SN_LINK_MARK(96),
    {
        SN_LINK_SECTION_OFFSET(96, 98, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 102, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 106, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 110, 3, 4),
    },
    SN_LINK_MARK(124),
    {
        SN_LINK_SECTION_OFFSET(96, 126, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 130, 3, 4),
    },
    SN_LINK_DELTA(144, 2),
    SN_LINK_PATCH(92, 148, 396),
    SN_LINK_MARK(156),
    {
        SN_LINK_SECTION_OFFSET(96, 158, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 162, 3, 4),
    },
    SN_LINK_PATCH(92, 172, 383),
    SN_LINK_MARK(180),
    {
        SN_LINK_SECTION_OFFSET(96, 182, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 186, 3, 4),
    },
    SN_LINK_PATCH(92, 196, 407),
    SN_LINK_DELTA(204, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 206, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 210, 3, 4),
    },
    SN_LINK_MARK(220),
    {
        SN_LINK_SECTION_OFFSET(96, 222, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 226, 3, 4),
    },
    SN_LINK_DELTA(236, 2),
    SN_LINK_SECTION_OFFSET(92, 236, 2, 7164),
    SN_LINK_DELTA(244, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 246, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 250, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 258, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 262, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 270, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 274, 3, 4),
    },
    SN_LINK_MARK(292),
    {
        SN_LINK_SECTION_OFFSET(96, 294, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 298, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 306, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 310, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 318, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 322, 3, 4),
    },
    SN_LINK_MARK(340),
    {
        SN_LINK_SECTION_OFFSET(96, 342, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 346, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 350, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 354, 3, 4),
    },
    SN_LINK_MARK(368),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 374, 3, 4),
    },
    SN_LINK_DELTA(388, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 390, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 394, 3, 4),
    },
    SN_LINK_MARK(404),
    SN_LINK_PATCH(92, 404, 402),
    SN_LINK_MARK(412),
    {
        SN_LINK_SECTION_OFFSET(96, 414, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 418, 3, 4),
    },
    SN_LINK_PATCH(92, 424, 408),
    SN_LINK_DELTA(432, 2),
    SN_LINK_SECTION_OFFSET(92, 436, 2, 7224),
    SN_LINK_DELTA(444, 2),
    SN_LINK_SECTION_OFFSET(92, 444, 2, 7164),
    SN_LINK_DELTA(452, 4),
    SN_LINK_PATCH(92, 452, 398),
    SN_LINK_MARK(460),
    SN_LINK_SECTION_OFFSET(92, 460, 2, 7164),
    SN_LINK_DELTA(468, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 470, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 474, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 478, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 482, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 502, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 506, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 518, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 522, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 538, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 542, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 552, 2, 6944),
    },
    SN_LINK_MARK(568),
    {
        SN_LINK_SECTION_OFFSET(96, 570, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 574, 3, 4),
    },
    SN_LINK_DELTA(588, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 590, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 594, 3, 4),
    },
    SN_LINK_PATCH(92, 600, 409),
    SN_LINK_DELTA(616, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 618, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 622, 3, 4),
    },
    SN_LINK_PATCH(92, 628, 410),
    SN_LINK_DELTA(636, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 638, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 642, 3, 4),
    },
    SN_LINK_DELTA(652, 3),
    SN_LINK_SECTION_OFFSET(92, 652, 2, 7164),
    SN_LINK_DELTA(660, 3),
    SN_LINK_PATCH(92, 664, 396),
    SN_LINK_MARK(672),
    {
        SN_LINK_SECTION_OFFSET(96, 674, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 678, 3, 4),
    },
    SN_LINK_MARK(688),
    {
        SN_LINK_SECTION_OFFSET(96, 690, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 694, 3, 4),
    },
    SN_LINK_MARK(704),
    {
        SN_LINK_SECTION_OFFSET(96, 706, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 710, 3, 4),
    },
    SN_LINK_PATCH(92, 720, 383),
    SN_LINK_MARK(728),
    SN_LINK_SECTION_OFFSET(92, 728, 2, 7164),
    SN_LINK_DELTA(736, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 738, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 742, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 750, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 754, 1, 124),
    },
    SN_LINK_PATCH(92, 756, 376),
    SN_LINK_MARK(776),
    SN_LINK_SECTION_OFFSET(92, 776, 2, 7164),
    SN_LINK_DELTA(784, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 786, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 790, 3, 4),
    },
    SN_LINK_MARK(808),
    SN_LINK_SECTION_OFFSET(92, 812, 2, 7224),
    SN_LINK_DELTA(820, 8),
    SN_LINK_SECTION_OFFSET(92, 824, 2, 43152),
    SN_LINK_DELTA(832, 4),
    SN_LINK_SECTION_OFFSET(92, 836, 2, 7224),
    SN_LINK_MARK(844),
    SN_LINK_DELTA(868, 0),
    SN_LINK_SECTION(1),
    SN_LINK_CODE(46),
    "nUser >= 0 && nUser <= PAKINTERFACE_MAX_USERS",
    SN_LINK_SECTION(2),
    SN_LINK_CODE(204),
};
typedef char pakRenderChecksRecordsSize[(sizeof(g_pakRenderChecksRecords) == 1432) ? 1 : -1];

struct {
    SnLinkDelta delta1[2];
    SnLinkMark mark1;
    SnLinkDelta delta2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset1[5];
    SnLinkPatch patch1;
    SnLinkDelta delta3[2];
    SnLinkSectionOffset sectionOffset2[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[38];
    SnLinkSectionOffset sectionOffset3[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakDebounceRecords __attribute__((aligned(1))) = {
    {
        SN_LINK_DELTA(0, 4),
        SN_LINK_DELTA(0, 0),
    },
    SN_LINK_MARK(32),
    SN_LINK_DELTA(32, 9),
    SN_LINK_MARK(44),
    {
        SN_LINK_SECTION_OFFSET(92, 72, 2, 7368),
        SN_LINK_SECTION_OFFSET(96, 82, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 86, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 94, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 98, 1, 212),
    },
    SN_LINK_PATCH(92, 100, 376),
    {
        SN_LINK_DELTA(120, 4),
        SN_LINK_DELTA(144, 2),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 146, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 150, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 182, 1, 264),
        SN_LINK_SECTION_OFFSET(98, 186, 1, 264),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(38),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 6, 2, 8344),
        SN_LINK_SECTION_OFFSET(8, 10, 2, 9000),
        SN_LINK_SECTION_OFFSET(8, 14, 2, 9436),
        SN_LINK_SECTION_OFFSET(8, 18, 2, 8644),
        SN_LINK_SECTION_OFFSET(8, 22, 2, 7752),
        SN_LINK_SECTION_OFFSET(8, 26, 2, 7452),
        SN_LINK_SECTION_OFFSET(8, 30, 2, 7460),
        SN_LINK_SECTION_OFFSET(8, 34, 2, 9872),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(2908),
};
typedef char pakDebounceRecordsSize[(sizeof(g_pakDebounceRecords) == 304) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset3[2];
    SnLinkDelta delta4;
    SnLinkPatch patch1;
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset9;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset11[2];
    SnLinkDelta delta10;
    SnLinkPatch patch2;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset12[2];
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset14[2];
    SnLinkDelta delta11;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset16;
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset17[2];
    SnLinkDelta delta14;
    SnLinkPatch patch3;
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset18[2];
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset19[2];
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset21;
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset22;
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset23;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset24;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset25[2];
    SnLinkDelta delta20;
    SnLinkPatch patch4;
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset26[2];
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset27[2];
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset28[2];
    SnLinkDelta delta21;
    SnLinkSectionOffset sectionOffset29;
    SnLinkDelta delta22;
    SnLinkSectionOffset sectionOffset30;
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset31;
    SnLinkDelta delta24;
    SnLinkSectionOffset sectionOffset32;
    SnLinkDelta delta25;
    SnLinkSectionOffset sectionOffset33[2];
    SnLinkDelta delta26;
    SnLinkPatch patch5;
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset34[2];
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset35[2];
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset36[2];
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset37[2];
    SnLinkDelta delta27;
    SnLinkSectionOffset sectionOffset38;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset39;
    SnLinkDelta delta29;
    SnLinkSectionOffset sectionOffset40;
    SnLinkDelta delta30;
    SnLinkSectionOffset sectionOffset41;
    SnLinkDelta delta31;
    SnLinkSectionOffset sectionOffset42[2];
    SnLinkDelta delta32;
    SnLinkPatch patch6;
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset43[2];
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset44;
    SnLinkMark mark19;
    SnLinkDelta delta33;
    SnLinkSectionOffset sectionOffset45[2];
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset46[2];
    SnLinkMark mark21;
    SnLinkSectionOffset sectionOffset47[2];
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset48[2];
    SnLinkDelta delta34;
    SnLinkSectionOffset sectionOffset49;
    SnLinkDelta delta35;
    SnLinkSectionOffset sectionOffset50;
    SnLinkDelta delta36;
    SnLinkSectionOffset sectionOffset51;
    SnLinkDelta delta37;
    SnLinkSectionOffset sectionOffset52;
    SnLinkDelta delta38;
    SnLinkSectionOffset sectionOffset53[2];
    SnLinkDelta delta39;
    SnLinkPatch patch7;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset54[2];
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset55;
    SnLinkMark mark25;
    SnLinkDelta delta40;
    SnLinkSectionOffset sectionOffset56[2];
    SnLinkMark mark26;
    SnLinkSectionOffset sectionOffset57[2];
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset58[2];
    SnLinkMark mark28;
    SnLinkSectionOffset sectionOffset59[2];
    SnLinkDelta delta41;
    SnLinkSectionOffset sectionOffset60;
    SnLinkDelta delta42;
    SnLinkSectionOffset sectionOffset61;
    SnLinkDelta delta43;
    SnLinkSectionOffset sectionOffset62;
    SnLinkDelta delta44;
    SnLinkSectionOffset sectionOffset63;
    SnLinkDelta delta45;
    SnLinkSectionOffset sectionOffset64[4];
    SnLinkPatch patch8;
    SnLinkMark mark29;
    SnLinkSectionOffset sectionOffset65;
    SnLinkDelta delta46;
    SnLinkSectionOffset sectionOffset66;
    SnLinkMark mark30;
    SnLinkDelta delta47[3];
    SnLinkMark mark31;
    SnLinkDelta delta48;
    SnLinkMark mark32;
    SnLinkSectionOffset sectionOffset67[5];
    SnLinkPatch patch9;
    SnLinkDelta delta49;
    SnLinkSectionOffset sectionOffset68[2];
    SnLinkDelta delta50[2];
    SnLinkSectionOffset sectionOffset69;
    SnLinkDelta delta51;
    SnLinkSectionOffset sectionOffset70[2];
    SnLinkMark mark33;
    SnLinkSectionOffset sectionOffset71[2];
    SnLinkMark mark34;
    SnLinkSectionOffset sectionOffset72;
    SnLinkDelta delta52;
    SnLinkSectionOffset sectionOffset73;
    SnLinkMark mark35;
    SnLinkDelta delta53;
    SnLinkSection section1;
    SnLinkCode code1;
    char text1[16];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakButtonUpRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 130),
    SN_LINK_SECTION_OFFSET(92, 0, 2, 9928),
    SN_LINK_DELTA(8, 3),
    SN_LINK_SECTION_OFFSET(92, 24, 2, 7744),
    SN_LINK_DELTA(32, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 34, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 38, 3, 4),
    },
    SN_LINK_DELTA(96, 2),
    SN_LINK_PATCH(92, 96, 402),
    SN_LINK_MARK(104),
    {
        SN_LINK_SECTION_OFFSET(96, 106, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 110, 3, 4),
    },
    SN_LINK_MARK(160),
    {
        SN_LINK_SECTION_OFFSET(96, 162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 166, 3, 4),
    },
    SN_LINK_MARK(216),
    {
        SN_LINK_SECTION_OFFSET(96, 218, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 222, 3, 4),
    },
    SN_LINK_DELTA(272, 2),
    SN_LINK_SECTION_OFFSET(92, 276, 2, 32704),
    SN_LINK_DELTA(284, 2),
    SN_LINK_SECTION_OFFSET(92, 284, 2, 7744),
    SN_LINK_DELTA(292, 2),
    SN_LINK_SECTION_OFFSET(92, 292, 2, 9928),
    SN_LINK_DELTA(300, 3),
    {
        SN_LINK_SECTION_OFFSET(92, 340, 2, 8336),
        SN_LINK_SECTION_OFFSET(92, 360, 2, 8336),
    },
    SN_LINK_DELTA(368, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 374, 3, 4),
    },
    SN_LINK_DELTA(428, 2),
    SN_LINK_PATCH(92, 428, 402),
    SN_LINK_MARK(436),
    {
        SN_LINK_SECTION_OFFSET(96, 438, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 442, 3, 4),
    },
    SN_LINK_MARK(492),
    {
        SN_LINK_SECTION_OFFSET(96, 494, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 498, 3, 4),
    },
    SN_LINK_MARK(548),
    {
        SN_LINK_SECTION_OFFSET(96, 550, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 554, 3, 4),
    },
    SN_LINK_DELTA(604, 2),
    SN_LINK_SECTION_OFFSET(92, 608, 2, 32704),
    SN_LINK_DELTA(616, 2),
    SN_LINK_SECTION_OFFSET(92, 616, 2, 8336),
    SN_LINK_DELTA(624, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 626, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 630, 3, 4),
    },
    SN_LINK_DELTA(688, 2),
    SN_LINK_PATCH(92, 688, 402),
    SN_LINK_MARK(696),
    {
        SN_LINK_SECTION_OFFSET(96, 698, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 702, 3, 4),
    },
    SN_LINK_MARK(752),
    {
        SN_LINK_SECTION_OFFSET(96, 754, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 758, 3, 4),
    },
    SN_LINK_MARK(808),
    {
        SN_LINK_SECTION_OFFSET(96, 810, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 814, 3, 4),
    },
    SN_LINK_DELTA(864, 2),
    SN_LINK_SECTION_OFFSET(92, 868, 2, 32704),
    SN_LINK_DELTA(876, 2),
    SN_LINK_SECTION_OFFSET(92, 876, 2, 8336),
    SN_LINK_DELTA(884, 2),
    SN_LINK_SECTION_OFFSET(92, 884, 2, 9928),
    SN_LINK_DELTA(892, 3),
    SN_LINK_SECTION_OFFSET(92, 920, 2, 8636),
    SN_LINK_DELTA(928, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 930, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 934, 3, 4),
    },
    SN_LINK_DELTA(988, 2),
    SN_LINK_PATCH(92, 988, 402),
    SN_LINK_MARK(996),
    {
        SN_LINK_SECTION_OFFSET(96, 998, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1002, 3, 4),
    },
    SN_LINK_MARK(1052),
    {
        SN_LINK_SECTION_OFFSET(96, 1054, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1058, 3, 4),
    },
    SN_LINK_MARK(1108),
    {
        SN_LINK_SECTION_OFFSET(96, 1110, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1114, 3, 4),
    },
    SN_LINK_DELTA(1164, 2),
    SN_LINK_SECTION_OFFSET(92, 1168, 2, 32704),
    SN_LINK_DELTA(1176, 2),
    SN_LINK_SECTION_OFFSET(92, 1176, 2, 8636),
    SN_LINK_DELTA(1184, 2),
    SN_LINK_SECTION_OFFSET(92, 1184, 2, 9928),
    SN_LINK_DELTA(1192, 3),
    SN_LINK_SECTION_OFFSET(92, 1220, 2, 8992),
    SN_LINK_DELTA(1228, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1230, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1234, 3, 4),
    },
    SN_LINK_DELTA(1288, 2),
    SN_LINK_PATCH(92, 1288, 402),
    SN_LINK_MARK(1296),
    {
        SN_LINK_SECTION_OFFSET(96, 1298, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1302, 3, 4),
    },
    SN_LINK_MARK(1352),
    {
        SN_LINK_SECTION_OFFSET(96, 1354, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1358, 3, 4),
    },
    SN_LINK_MARK(1408),
    {
        SN_LINK_SECTION_OFFSET(96, 1410, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1414, 3, 4),
    },
    SN_LINK_MARK(1464),
    {
        SN_LINK_SECTION_OFFSET(96, 1466, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1470, 3, 4),
    },
    SN_LINK_DELTA(1520, 2),
    SN_LINK_SECTION_OFFSET(92, 1524, 2, 32704),
    SN_LINK_DELTA(1532, 2),
    SN_LINK_SECTION_OFFSET(92, 1532, 2, 8992),
    SN_LINK_DELTA(1540, 2),
    SN_LINK_SECTION_OFFSET(92, 1540, 2, 9928),
    SN_LINK_DELTA(1548, 3),
    SN_LINK_SECTION_OFFSET(92, 1576, 2, 9428),
    SN_LINK_DELTA(1584, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1586, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1590, 3, 4),
    },
    SN_LINK_DELTA(1644, 2),
    SN_LINK_PATCH(92, 1644, 402),
    SN_LINK_MARK(1652),
    {
        SN_LINK_SECTION_OFFSET(96, 1654, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1658, 3, 4),
    },
    SN_LINK_MARK(1708),
    SN_LINK_SECTION_OFFSET(92, 1708, 2, 63320),
    SN_LINK_MARK(1720),
    SN_LINK_DELTA(1732, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1734, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1738, 3, 4),
    },
    SN_LINK_MARK(1788),
    {
        SN_LINK_SECTION_OFFSET(96, 1790, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1794, 3, 4),
    },
    SN_LINK_MARK(1844),
    {
        SN_LINK_SECTION_OFFSET(96, 1846, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1850, 3, 4),
    },
    SN_LINK_MARK(1900),
    {
        SN_LINK_SECTION_OFFSET(96, 1902, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1906, 3, 4),
    },
    SN_LINK_DELTA(1956, 3),
    SN_LINK_SECTION_OFFSET(92, 1960, 2, 32704),
    SN_LINK_DELTA(1968, 2),
    SN_LINK_SECTION_OFFSET(92, 1968, 2, 9428),
    SN_LINK_DELTA(1976, 2),
    SN_LINK_SECTION_OFFSET(92, 1976, 2, 9928),
    SN_LINK_DELTA(1984, 3),
    SN_LINK_SECTION_OFFSET(92, 2012, 2, 9864),
    SN_LINK_DELTA(2020, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2022, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2026, 3, 4),
    },
    SN_LINK_DELTA(2080, 2),
    SN_LINK_PATCH(92, 2080, 402),
    SN_LINK_MARK(2088),
    {
        SN_LINK_SECTION_OFFSET(96, 2090, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2094, 3, 4),
    },
    SN_LINK_MARK(2144),
    SN_LINK_SECTION_OFFSET(92, 2144, 2, 63320),
    SN_LINK_MARK(2156),
    SN_LINK_DELTA(2168, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2170, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2174, 3, 4),
    },
    SN_LINK_MARK(2224),
    {
        SN_LINK_SECTION_OFFSET(96, 2226, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2230, 3, 4),
    },
    SN_LINK_MARK(2280),
    {
        SN_LINK_SECTION_OFFSET(96, 2282, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2286, 3, 4),
    },
    SN_LINK_MARK(2336),
    {
        SN_LINK_SECTION_OFFSET(96, 2338, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2342, 3, 4),
    },
    SN_LINK_DELTA(2392, 3),
    SN_LINK_SECTION_OFFSET(92, 2396, 2, 32704),
    SN_LINK_DELTA(2404, 2),
    SN_LINK_SECTION_OFFSET(92, 2404, 2, 9864),
    SN_LINK_DELTA(2412, 2),
    SN_LINK_SECTION_OFFSET(92, 2412, 2, 9928),
    SN_LINK_DELTA(2420, 3),
    SN_LINK_SECTION_OFFSET(92, 2420, 2, 9928),
    SN_LINK_DELTA(2428, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2430, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 2434, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 2442, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 2446, 1, 124),
    },
    SN_LINK_PATCH(92, 2448, 376),
    SN_LINK_MARK(2468),
    SN_LINK_SECTION_OFFSET(92, 2468, 2, 9928),
    SN_LINK_DELTA(2476, 4),
    SN_LINK_SECTION_OFFSET(92, 2480, 2, 9940),
    SN_LINK_MARK(2488),
    {
        SN_LINK_DELTA(2512, 0),
        SN_LINK_DELTA(2512, 3),
        SN_LINK_DELTA(2512, 0),
    },
    SN_LINK_MARK(2544),
    SN_LINK_DELTA(2544, 3),
    SN_LINK_MARK(2556),
    {
        SN_LINK_SECTION_OFFSET(92, 2584, 2, 10084),
        SN_LINK_SECTION_OFFSET(96, 2594, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 2598, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 2606, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 2610, 1, 212),
    },
    SN_LINK_PATCH(92, 2612, 376),
    SN_LINK_DELTA(2632, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2634, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2638, 3, 4),
    },
    {
        SN_LINK_DELTA(2696, 2),
        SN_LINK_DELTA(2720, 2),
    },
    SN_LINK_SECTION_OFFSET(92, 2748, 2, 10208),
    SN_LINK_DELTA(2756, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2758, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2762, 3, 4),
    },
    SN_LINK_MARK(2808),
    {
        SN_LINK_SECTION_OFFSET(96, 2810, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2814, 3, 4),
    },
    SN_LINK_MARK(2864),
    SN_LINK_SECTION_OFFSET(92, 2864, 2, 10324),
    SN_LINK_DELTA(2872, 5),
    SN_LINK_SECTION_OFFSET(92, 2876, 2, 10336),
    SN_LINK_MARK(2884),
    SN_LINK_DELTA(2908, 0),
    SN_LINK_SECTION(1),
    SN_LINK_CODE(16),
    "pObject != NULL",
    SN_LINK_SECTION(2),
    SN_LINK_CODE(2076),
};
typedef char pakButtonUpRecordsSize[(sizeof(g_pakButtonUpRecords) == 1941) ? 1 : -1];

struct {
    SnLinkDelta delta1[2];
    SnLinkMark mark1;
    SnLinkDelta delta2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset1[5];
    SnLinkPatch patch1;
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset2[3];
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset3[2];
    SnLinkPatch patch2;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset4[4];
    SnLinkPatch patch3;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkDelta delta5[2];
    SnLinkSectionOffset sectionOffset7;
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset10[4];
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset11[4];
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset12[4];
    SnLinkDelta delta8;
    SnLinkMark mark9;
    SnLinkPatch patch4;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset13;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset14;
    SnLinkMark mark10;
    SnLinkDelta delta11[3];
    SnLinkMark mark11;
    SnLinkDelta delta12;
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset15[5];
    SnLinkPatch patch5;
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset16[4];
    SnLinkDelta delta13;
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset17;
    SnLinkDelta delta14;
    SnLinkSectionOffset sectionOffset18[2];
    SnLinkPatch patch6;
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset19[4];
    SnLinkPatch patch7;
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset21[2];
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset22[2];
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset23[4];
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset24[4];
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset25[4];
    SnLinkDelta delta18;
    SnLinkMark mark19;
    SnLinkPatch patch8;
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset26;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset27;
    SnLinkDelta delta20;
    SnLinkSectionOffset sectionOffset28;
    SnLinkMark mark21;
    SnLinkDelta delta21[3];
    SnLinkMark mark22;
    SnLinkDelta delta22;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset29[5];
    SnLinkPatch patch9;
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset30[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[96];
    SnLinkSectionOffset sectionOffset31[24];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakDownRecords __attribute__((aligned(1))) = {
    {
        SN_LINK_DELTA(0, 3),
        SN_LINK_DELTA(0, 0),
    },
    SN_LINK_MARK(32),
    SN_LINK_DELTA(32, 6),
    SN_LINK_MARK(44),
    {
        SN_LINK_SECTION_OFFSET(92, 72, 2, 10480),
        SN_LINK_SECTION_OFFSET(96, 82, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 86, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 94, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 98, 1, 212),
    },
    SN_LINK_PATCH(92, 100, 376),
    SN_LINK_MARK(120),
    {
        SN_LINK_SECTION_OFFSET(96, 122, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 126, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 184, 2, 11228),
    },
    SN_LINK_DELTA(192, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 194, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 198, 3, 4),
    },
    SN_LINK_PATCH(92, 208, 411),
    SN_LINK_MARK(220),
    {
        SN_LINK_SECTION_OFFSET(96, 234, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 238, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 246, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 250, 1, 296),
    },
    SN_LINK_PATCH(92, 252, 376),
    SN_LINK_DELTA(272, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 274, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 278, 3, 4),
    },
    SN_LINK_MARK(324),
    {
        SN_LINK_SECTION_OFFSET(96, 326, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 330, 3, 4),
    },
    {
        SN_LINK_DELTA(380, 3),
        SN_LINK_DELTA(396, 5),
    },
    SN_LINK_SECTION_OFFSET(92, 400, 2, 11240),
    SN_LINK_MARK(408),
    SN_LINK_SECTION_OFFSET(92, 408, 2, 11220),
    SN_LINK_DELTA(416, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 418, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 422, 3, 4),
    },
    SN_LINK_MARK(484),
    {
        SN_LINK_SECTION_OFFSET(96, 486, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 490, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 534, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 538, 3, 4),
    },
    SN_LINK_DELTA(592, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 594, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 598, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 602, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 606, 3, 4),
    },
    SN_LINK_MARK(716),
    {
        SN_LINK_SECTION_OFFSET(96, 718, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 722, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 726, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 730, 3, 4),
    },
    SN_LINK_DELTA(836, 2),
    SN_LINK_MARK(848),
    SN_LINK_PATCH(92, 852, 396),
    SN_LINK_DELTA(860, 3),
    SN_LINK_SECTION_OFFSET(92, 860, 2, 11228),
    SN_LINK_DELTA(868, 43),
    SN_LINK_SECTION_OFFSET(92, 872, 2, 11240),
    SN_LINK_MARK(880),
    {
        SN_LINK_DELTA(904, 0),
        SN_LINK_DELTA(904, 3),
        SN_LINK_DELTA(904, 0),
    },
    SN_LINK_MARK(936),
    SN_LINK_DELTA(936, 6),
    SN_LINK_MARK(948),
    {
        SN_LINK_SECTION_OFFSET(92, 976, 2, 11384),
        SN_LINK_SECTION_OFFSET(96, 986, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 990, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 998, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 1002, 1, 212),
    },
    SN_LINK_PATCH(92, 1004, 376),
    SN_LINK_MARK(1024),
    {
        SN_LINK_SECTION_OFFSET(96, 1026, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1030, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 1112, 2, 12180),
        SN_LINK_SECTION_OFFSET(92, 1144, 2, 12172),
    },
    SN_LINK_DELTA(1152, 4),
    SN_LINK_MARK(1168),
    SN_LINK_SECTION_OFFSET(92, 1172, 2, 12192),
    SN_LINK_DELTA(1180, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1182, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1186, 3, 4),
    },
    SN_LINK_PATCH(92, 1196, 411),
    SN_LINK_MARK(1208),
    {
        SN_LINK_SECTION_OFFSET(96, 1222, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 1226, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 1234, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 1238, 1, 296),
    },
    SN_LINK_PATCH(92, 1240, 376),
    SN_LINK_DELTA(1260, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1262, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1266, 3, 4),
    },
    SN_LINK_MARK(1312),
    {
        SN_LINK_SECTION_OFFSET(96, 1314, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1318, 3, 4),
    },
    SN_LINK_DELTA(1368, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1374, 3, 4),
    },
    SN_LINK_MARK(1428),
    {
        SN_LINK_SECTION_OFFSET(96, 1430, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1434, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1478, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1482, 3, 4),
    },
    SN_LINK_DELTA(1536, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1538, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1542, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1546, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1550, 3, 4),
    },
    SN_LINK_MARK(1660),
    {
        SN_LINK_SECTION_OFFSET(96, 1662, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1666, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1670, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1674, 3, 4),
    },
    SN_LINK_DELTA(1780, 2),
    SN_LINK_MARK(1792),
    SN_LINK_PATCH(92, 1796, 396),
    SN_LINK_MARK(1804),
    SN_LINK_SECTION_OFFSET(92, 1804, 2, 12180),
    SN_LINK_DELTA(1812, 45),
    SN_LINK_SECTION_OFFSET(92, 1812, 2, 12180),
    SN_LINK_DELTA(1820, 3),
    SN_LINK_SECTION_OFFSET(92, 1824, 2, 12192),
    SN_LINK_MARK(1832),
    {
        SN_LINK_DELTA(1856, 0),
        SN_LINK_DELTA(1856, 2),
        SN_LINK_DELTA(1856, 0),
    },
    SN_LINK_MARK(1892),
    SN_LINK_DELTA(1892, 9),
    SN_LINK_MARK(1904),
    {
        SN_LINK_SECTION_OFFSET(92, 1932, 2, 12340),
        SN_LINK_SECTION_OFFSET(96, 1942, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 1946, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 1954, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 1958, 1, 212),
    },
    SN_LINK_PATCH(92, 1960, 376),
    SN_LINK_DELTA(1980, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1982, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1986, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 2054, 1, 312),
        SN_LINK_SECTION_OFFSET(98, 2058, 1, 312),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(96),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 12700),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 32, 2, 12436),
        SN_LINK_SECTION_OFFSET(8, 36, 2, 12800),
        SN_LINK_SECTION_OFFSET(8, 40, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 44, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 48, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 52, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 56, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 60, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 64, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 68, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 72, 2, 13120),
        SN_LINK_SECTION_OFFSET(8, 76, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 80, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 84, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 88, 2, 13608),
        SN_LINK_SECTION_OFFSET(8, 92, 2, 13364),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(1440),
};
typedef char pakDownRecordsSize[(sizeof(g_pakDownRecords) == 1734) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkPatch patch1[2];
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2[2];
    SnLinkDelta delta3;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta4;
    SnLinkPatch patch2;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset4;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark3;
    SnLinkPatch patch3;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta7;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta8;
    SnLinkPatch patch4;
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark7;
    SnLinkPatch patch5;
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset10;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset11[3];
    SnLinkDelta delta11;
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset12;
    SnLinkMark mark10;
    SnLinkPatch patch6;
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkPatch patch7;
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset14[4];
    SnLinkPatch patch8;
    SnLinkDelta delta13[2];
    SnLinkMark mark12;
    SnLinkPatch patch9;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta14[2];
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset16;
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset17[2];
    SnLinkPatch patch10;
    SnLinkMark mark15;
    SnLinkPatch patch11;
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset18;
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset19;
    SnLinkDelta delta16[2];
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkPatch patch12;
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset21[4];
    SnLinkPatch patch13;
    SnLinkDelta delta17[2];
    SnLinkMark mark18;
    SnLinkPatch patch14;
    SnLinkSectionOffset sectionOffset22;
    SnLinkDelta delta18[2];
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset23;
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset24[2];
    SnLinkPatch patch15;
    SnLinkMark mark21;
    SnLinkSectionOffset sectionOffset25;
    SnLinkMark mark22;
    SnLinkPatch patch16;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset26;
    SnLinkDelta delta19;
    SnLinkPatch patch17;
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset27;
    SnLinkDelta delta20[2];
    SnLinkSectionOffset sectionOffset28[2];
    SnLinkPatch patch18;
    SnLinkMark mark25;
    SnLinkSectionOffset sectionOffset29[4];
    SnLinkPatch patch19;
    SnLinkDelta delta21[2];
    SnLinkMark mark26;
    SnLinkPatch patch20;
    SnLinkSectionOffset sectionOffset30;
    SnLinkDelta delta22[2];
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset31;
    SnLinkMark mark28;
    SnLinkSectionOffset sectionOffset32[2];
    SnLinkPatch patch21;
    SnLinkMark mark29;
    SnLinkSectionOffset sectionOffset33;
    SnLinkMark mark30;
    SnLinkPatch patch22;
    SnLinkMark mark31;
    SnLinkSectionOffset sectionOffset34;
    SnLinkDelta delta23;
    SnLinkPatch patch23;
    SnLinkMark mark32;
    SnLinkSectionOffset sectionOffset35;
    SnLinkDelta delta24;
    SnLinkSectionOffset sectionOffset36;
    SnLinkDelta delta25;
    SnLinkSectionOffset sectionOffset37;
    SnLinkMark mark33;
    SnLinkDelta delta26[3];
    SnLinkMark mark34;
    SnLinkDelta delta27;
    SnLinkMark mark35;
    SnLinkSectionOffset sectionOffset38[5];
    SnLinkPatch patch24;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset39[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[96];
    SnLinkSectionOffset sectionOffset40[24];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakUpRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 3),
    {
        SN_LINK_PATCH(92, 4, 412),
        SN_LINK_PATCH(92, 16, 413),
    },
    SN_LINK_DELTA(36, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 38, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 42, 3, 4),
    },
    SN_LINK_MARK(88),
    {
        SN_LINK_SECTION_OFFSET(96, 90, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 94, 3, 4),
    },
    SN_LINK_DELTA(144, 4),
    SN_LINK_MARK(160),
    SN_LINK_SECTION_OFFSET(92, 164, 2, 13628),
    SN_LINK_DELTA(172, 3),
    SN_LINK_PATCH(92, 172, 402),
    SN_LINK_DELTA(180, 3),
    SN_LINK_SECTION_OFFSET(92, 184, 2, 68848),
    SN_LINK_DELTA(192, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 194, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 198, 3, 4),
    },
    SN_LINK_MARK(244),
    SN_LINK_PATCH(92, 248, 396),
    SN_LINK_MARK(256),
    SN_LINK_SECTION_OFFSET(92, 256, 2, 13616),
    SN_LINK_DELTA(264, 4),
    SN_LINK_MARK(280),
    SN_LINK_SECTION_OFFSET(92, 284, 2, 13628),
    SN_LINK_DELTA(292, 2),
    SN_LINK_PATCH(92, 292, 402),
    SN_LINK_MARK(300),
    SN_LINK_SECTION_OFFSET(92, 308, 2, 57944),
    SN_LINK_DELTA(316, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 318, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 322, 3, 4),
    },
    SN_LINK_MARK(344),
    SN_LINK_PATCH(92, 348, 396),
    SN_LINK_MARK(356),
    SN_LINK_SECTION_OFFSET(92, 356, 2, 13616),
    SN_LINK_DELTA(364, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 366, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 428, 2, 13112),
    },
    SN_LINK_DELTA(436, 5),
    SN_LINK_MARK(452),
    SN_LINK_SECTION_OFFSET(92, 456, 2, 13628),
    SN_LINK_MARK(464),
    SN_LINK_PATCH(92, 464, 402),
    SN_LINK_DELTA(472, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 474, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 478, 3, 4),
    },
    SN_LINK_PATCH(92, 488, 411),
    SN_LINK_MARK(500),
    {
        SN_LINK_SECTION_OFFSET(96, 514, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 518, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 526, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 530, 1, 296),
    },
    SN_LINK_PATCH(92, 532, 376),
    {
        SN_LINK_DELTA(552, 4),
        SN_LINK_DELTA(560, 2),
    },
    SN_LINK_MARK(572),
    SN_LINK_PATCH(92, 576, 414),
    SN_LINK_SECTION_OFFSET(92, 592, 2, 13064),
    {
        SN_LINK_DELTA(600, 2),
        SN_LINK_DELTA(608, 2),
    },
    SN_LINK_MARK(620),
    SN_LINK_SECTION_OFFSET(92, 620, 2, 13008),
    SN_LINK_MARK(628),
    {
        SN_LINK_SECTION_OFFSET(96, 630, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 634, 3, 4),
    },
    SN_LINK_PATCH(92, 648, 415),
    SN_LINK_MARK(656),
    SN_LINK_PATCH(92, 660, 396),
    SN_LINK_MARK(668),
    SN_LINK_SECTION_OFFSET(92, 668, 2, 13112),
    SN_LINK_DELTA(676, 2),
    SN_LINK_SECTION_OFFSET(92, 676, 2, 13616),
    {
        SN_LINK_DELTA(684, 87),
        SN_LINK_DELTA(700, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 702, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 706, 3, 4),
    },
    SN_LINK_PATCH(92, 716, 411),
    SN_LINK_MARK(728),
    {
        SN_LINK_SECTION_OFFSET(96, 742, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 746, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 754, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 758, 1, 296),
    },
    SN_LINK_PATCH(92, 760, 376),
    {
        SN_LINK_DELTA(780, 4),
        SN_LINK_DELTA(788, 2),
    },
    SN_LINK_MARK(800),
    SN_LINK_PATCH(92, 804, 414),
    SN_LINK_SECTION_OFFSET(92, 820, 2, 13292),
    {
        SN_LINK_DELTA(828, 2),
        SN_LINK_DELTA(836, 2),
    },
    SN_LINK_MARK(848),
    SN_LINK_SECTION_OFFSET(92, 848, 2, 13236),
    SN_LINK_MARK(856),
    {
        SN_LINK_SECTION_OFFSET(96, 858, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 862, 3, 4),
    },
    SN_LINK_PATCH(92, 876, 415),
    SN_LINK_MARK(884),
    SN_LINK_SECTION_OFFSET(92, 888, 2, 52984),
    SN_LINK_MARK(896),
    SN_LINK_PATCH(92, 896, 402),
    SN_LINK_MARK(904),
    SN_LINK_SECTION_OFFSET(92, 904, 2, 13356),
    SN_LINK_DELTA(912, 2),
    SN_LINK_PATCH(92, 912, 402),
    SN_LINK_MARK(920),
    SN_LINK_SECTION_OFFSET(92, 920, 2, 13616),
    {
        SN_LINK_DELTA(928, 3),
        SN_LINK_DELTA(944, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 946, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 950, 3, 4),
    },
    SN_LINK_PATCH(92, 960, 411),
    SN_LINK_MARK(972),
    {
        SN_LINK_SECTION_OFFSET(96, 986, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 990, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 998, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 1002, 1, 296),
    },
    SN_LINK_PATCH(92, 1004, 376),
    {
        SN_LINK_DELTA(1024, 4),
        SN_LINK_DELTA(1032, 2),
    },
    SN_LINK_MARK(1044),
    SN_LINK_PATCH(92, 1048, 414),
    SN_LINK_SECTION_OFFSET(92, 1064, 2, 13536),
    {
        SN_LINK_DELTA(1072, 2),
        SN_LINK_DELTA(1080, 2),
    },
    SN_LINK_MARK(1092),
    SN_LINK_SECTION_OFFSET(92, 1092, 2, 13480),
    SN_LINK_MARK(1100),
    {
        SN_LINK_SECTION_OFFSET(96, 1102, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1106, 3, 4),
    },
    SN_LINK_PATCH(92, 1120, 415),
    SN_LINK_MARK(1128),
    SN_LINK_SECTION_OFFSET(92, 1132, 2, 53760),
    SN_LINK_MARK(1140),
    SN_LINK_PATCH(92, 1140, 402),
    SN_LINK_MARK(1148),
    SN_LINK_SECTION_OFFSET(92, 1148, 2, 13600),
    SN_LINK_DELTA(1156, 2),
    SN_LINK_PATCH(92, 1156, 402),
    SN_LINK_MARK(1164),
    SN_LINK_SECTION_OFFSET(92, 1164, 2, 13616),
    SN_LINK_DELTA(1172, 10),
    SN_LINK_SECTION_OFFSET(92, 1172, 2, 13616),
    SN_LINK_DELTA(1180, 2),
    SN_LINK_SECTION_OFFSET(92, 1184, 2, 13628),
    SN_LINK_MARK(1192),
    {
        SN_LINK_DELTA(1220, 0),
        SN_LINK_DELTA(1220, 4),
        SN_LINK_DELTA(1220, 0),
    },
    SN_LINK_MARK(1256),
    SN_LINK_DELTA(1256, 10),
    SN_LINK_MARK(1268),
    {
        SN_LINK_SECTION_OFFSET(92, 1296, 2, 13780),
        SN_LINK_SECTION_OFFSET(96, 1306, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 1310, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 1318, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 1322, 1, 212),
    },
    SN_LINK_PATCH(92, 1324, 376),
    SN_LINK_DELTA(1344, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1346, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1350, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1418, 1, 408),
        SN_LINK_SECTION_OFFSET(98, 1422, 1, 408),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(96),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 14144),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 32, 2, 13876),
        SN_LINK_SECTION_OFFSET(8, 36, 2, 14244),
        SN_LINK_SECTION_OFFSET(8, 40, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 44, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 48, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 52, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 56, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 60, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 64, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 68, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 72, 2, 14564),
        SN_LINK_SECTION_OFFSET(8, 76, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 80, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 84, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 88, 2, 15052),
        SN_LINK_SECTION_OFFSET(8, 92, 2, 14808),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(1224),
};
typedef char pakUpRecordsSize[(sizeof(g_pakUpRecords) == 1723) ? 1 : -1];
#endif
