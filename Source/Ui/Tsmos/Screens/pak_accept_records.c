#include "Data/sn_link_records.h"

#if defined(VERSION_US)
/* Each stream occupies the gap between two compiled pieces of the Pak
 * interface. A closing code header describes the next payload. */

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
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset5;
    SnLinkMark mark3;
    SnLinkPatch patch3;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta7;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset7;
    SnLinkMark mark6;
    SnLinkPatch patch4;
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark8;
    SnLinkPatch patch5;
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset10;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset11[3];
    SnLinkDelta delta10;
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset12;
    SnLinkDelta delta11;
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
    SnLinkDelta delta17[3];
    SnLinkPatch patch14;
    SnLinkSectionOffset sectionOffset22;
    SnLinkDelta delta18[2];
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset23;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset24[2];
    SnLinkPatch patch15;
    SnLinkDelta delta20;
    SnLinkSectionOffset sectionOffset25;
    SnLinkDelta delta21;
    SnLinkPatch patch16;
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset26;
    SnLinkDelta delta22;
    SnLinkPatch patch17;
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset27;
    SnLinkDelta delta24[2];
    SnLinkSectionOffset sectionOffset28[2];
    SnLinkPatch patch18;
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset29[4];
    SnLinkPatch patch19;
    SnLinkDelta delta25[2];
    SnLinkMark mark21;
    SnLinkPatch patch20;
    SnLinkSectionOffset sectionOffset30;
    SnLinkDelta delta26[2];
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset31;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset32[2];
    SnLinkPatch patch21;
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset33;
    SnLinkMark mark25;
    SnLinkPatch patch22;
    SnLinkMark mark26;
    SnLinkSectionOffset sectionOffset34;
    SnLinkDelta delta27;
    SnLinkPatch patch23;
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset35;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset36;
    SnLinkDelta delta29;
    SnLinkSectionOffset sectionOffset37;
    SnLinkMark mark28;
    SnLinkDelta delta30;
    SnLinkSection section1;
    SnLinkCode code1;
    char text1[36];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakPlayerNameRecords __attribute__((aligned(1))) = {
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
    SN_LINK_SECTION_OFFSET(92, 164, 2, 15072),
    SN_LINK_DELTA(172, 3),
    SN_LINK_PATCH(92, 172, 402),
    SN_LINK_DELTA(180, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 182, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 186, 3, 4),
    },
    SN_LINK_DELTA(236, 3),
    SN_LINK_SECTION_OFFSET(92, 240, 2, 68176),
    SN_LINK_MARK(248),
    SN_LINK_PATCH(92, 252, 396),
    SN_LINK_MARK(260),
    SN_LINK_SECTION_OFFSET(92, 260, 2, 15060),
    SN_LINK_DELTA(268, 4),
    SN_LINK_MARK(284),
    SN_LINK_SECTION_OFFSET(92, 288, 2, 15072),
    SN_LINK_MARK(296),
    SN_LINK_PATCH(92, 296, 402),
    SN_LINK_MARK(304),
    SN_LINK_SECTION_OFFSET(92, 312, 2, 57944),
    SN_LINK_DELTA(320, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 322, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 326, 3, 4),
    },
    SN_LINK_MARK(348),
    SN_LINK_PATCH(92, 352, 396),
    SN_LINK_MARK(360),
    SN_LINK_SECTION_OFFSET(92, 360, 2, 15060),
    SN_LINK_DELTA(368, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 374, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 432, 2, 14556),
    },
    SN_LINK_DELTA(440, 5),
    SN_LINK_MARK(456),
    SN_LINK_SECTION_OFFSET(92, 460, 2, 15072),
    SN_LINK_DELTA(468, 2),
    SN_LINK_PATCH(92, 468, 402),
    SN_LINK_DELTA(476, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 478, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 482, 3, 4),
    },
    SN_LINK_PATCH(92, 492, 411),
    SN_LINK_MARK(504),
    {
        SN_LINK_SECTION_OFFSET(96, 518, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 522, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 530, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 534, 1, 296),
    },
    SN_LINK_PATCH(92, 536, 376),
    {
        SN_LINK_DELTA(556, 4),
        SN_LINK_DELTA(564, 2),
    },
    SN_LINK_MARK(576),
    SN_LINK_PATCH(92, 580, 414),
    SN_LINK_SECTION_OFFSET(92, 596, 2, 14508),
    {
        SN_LINK_DELTA(604, 2),
        SN_LINK_DELTA(612, 2),
    },
    SN_LINK_MARK(624),
    SN_LINK_SECTION_OFFSET(92, 624, 2, 14452),
    SN_LINK_MARK(632),
    {
        SN_LINK_SECTION_OFFSET(96, 634, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 638, 3, 4),
    },
    SN_LINK_PATCH(92, 652, 415),
    SN_LINK_MARK(660),
    SN_LINK_PATCH(92, 664, 396),
    SN_LINK_MARK(672),
    SN_LINK_SECTION_OFFSET(92, 672, 2, 14556),
    SN_LINK_DELTA(680, 2),
    SN_LINK_SECTION_OFFSET(92, 680, 2, 15060),
    {
        SN_LINK_DELTA(688, 93),
        SN_LINK_DELTA(704, 4),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 706, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 710, 3, 4),
    },
    SN_LINK_PATCH(92, 720, 411),
    SN_LINK_MARK(732),
    {
        SN_LINK_SECTION_OFFSET(96, 746, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 750, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 758, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 762, 1, 296),
    },
    SN_LINK_PATCH(92, 764, 376),
    {
        SN_LINK_DELTA(784, 3),
        SN_LINK_DELTA(792, 2),
        SN_LINK_DELTA(804, 2),
    },
    SN_LINK_PATCH(92, 808, 414),
    SN_LINK_SECTION_OFFSET(92, 824, 2, 14736),
    {
        SN_LINK_DELTA(832, 2),
        SN_LINK_DELTA(840, 2),
    },
    SN_LINK_MARK(852),
    SN_LINK_SECTION_OFFSET(92, 852, 2, 14680),
    SN_LINK_DELTA(860, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 862, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 866, 3, 4),
    },
    SN_LINK_PATCH(92, 880, 415),
    SN_LINK_DELTA(888, 2),
    SN_LINK_SECTION_OFFSET(92, 892, 2, 52984),
    SN_LINK_DELTA(900, 2),
    SN_LINK_PATCH(92, 900, 402),
    SN_LINK_MARK(908),
    SN_LINK_SECTION_OFFSET(92, 908, 2, 14800),
    SN_LINK_DELTA(916, 2),
    SN_LINK_PATCH(92, 916, 402),
    SN_LINK_DELTA(924, 2),
    SN_LINK_SECTION_OFFSET(92, 924, 2, 15060),
    {
        SN_LINK_DELTA(932, 3),
        SN_LINK_DELTA(948, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 950, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 954, 3, 4),
    },
    SN_LINK_PATCH(92, 964, 411),
    SN_LINK_MARK(976),
    {
        SN_LINK_SECTION_OFFSET(96, 990, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 994, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 1002, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 1006, 1, 296),
    },
    SN_LINK_PATCH(92, 1008, 376),
    {
        SN_LINK_DELTA(1028, 4),
        SN_LINK_DELTA(1036, 2),
    },
    SN_LINK_MARK(1048),
    SN_LINK_PATCH(92, 1052, 414),
    SN_LINK_SECTION_OFFSET(92, 1068, 2, 14980),
    {
        SN_LINK_DELTA(1076, 2),
        SN_LINK_DELTA(1084, 2),
    },
    SN_LINK_MARK(1096),
    SN_LINK_SECTION_OFFSET(92, 1096, 2, 14924),
    SN_LINK_MARK(1104),
    {
        SN_LINK_SECTION_OFFSET(96, 1106, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1110, 3, 4),
    },
    SN_LINK_PATCH(92, 1124, 415),
    SN_LINK_MARK(1132),
    SN_LINK_SECTION_OFFSET(92, 1136, 2, 53760),
    SN_LINK_MARK(1144),
    SN_LINK_PATCH(92, 1144, 402),
    SN_LINK_MARK(1152),
    SN_LINK_SECTION_OFFSET(92, 1152, 2, 15044),
    SN_LINK_DELTA(1160, 2),
    SN_LINK_PATCH(92, 1160, 402),
    SN_LINK_MARK(1168),
    SN_LINK_SECTION_OFFSET(92, 1168, 2, 15060),
    SN_LINK_DELTA(1176, 9),
    SN_LINK_SECTION_OFFSET(92, 1176, 2, 15060),
    SN_LINK_DELTA(1184, 4),
    SN_LINK_SECTION_OFFSET(92, 1188, 2, 15072),
    SN_LINK_MARK(1196),
    SN_LINK_DELTA(1224, 0),
    SN_LINK_SECTION(1),
    SN_LINK_CODE(36),
    "i < PAKINTERFACE_PLAYERNAMEMAXCHARS",
    SN_LINK_SECTION(2),
    SN_LINK_CODE(256),
};
typedef char pakPlayerNameRecordsSize[(sizeof(g_pakPlayerNameRecords) == 1210) ? 1 : -1];

struct {
    SnLinkDelta delta1[2];
    SnLinkMark mark1;
    SnLinkDelta delta2;
    SnLinkPatch patch1;
    SnLinkDelta delta3;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset1[5];
    SnLinkPatch patch2;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset2[2];
    SnLinkPatch patch3;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset3[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[120];
    SnLinkSectionOffset sectionOffset4[29];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptStartRecords __attribute__((aligned(1))) = {
    {
        SN_LINK_DELTA(0, 4),
        SN_LINK_DELTA(0, 0),
    },
    SN_LINK_MARK(32),
    SN_LINK_DELTA(36, 11),
    SN_LINK_PATCH(92, 36, 402),
    SN_LINK_DELTA(44, 13),
    SN_LINK_MARK(56),
    {
        SN_LINK_SECTION_OFFSET(92, 84, 2, 15232),
        SN_LINK_SECTION_OFFSET(96, 94, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 98, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 106, 1, 212),
        SN_LINK_SECTION_OFFSET(98, 110, 1, 212),
    },
    SN_LINK_PATCH(92, 112, 376),
    SN_LINK_DELTA(132, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 134, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 138, 3, 4),
    },
    SN_LINK_PATCH(92, 148, 416),
    SN_LINK_DELTA(160, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 166, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 234, 1, 544),
        SN_LINK_SECTION_OFFSET(98, 238, 1, 544),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(120),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 4, 2, 15356),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 16016),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 20920),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 29240),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 22596),
        SN_LINK_SECTION_OFFSET(8, 32, 2, 21840),
        SN_LINK_SECTION_OFFSET(8, 36, 2, 23840),
        SN_LINK_SECTION_OFFSET(8, 40, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 44, 2, 20316),
        SN_LINK_SECTION_OFFSET(8, 48, 2, 19376),
        SN_LINK_SECTION_OFFSET(8, 52, 2, 25032),
        SN_LINK_SECTION_OFFSET(8, 56, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 60, 2, 16784),
        SN_LINK_SECTION_OFFSET(8, 64, 2, 17376),
        SN_LINK_SECTION_OFFSET(8, 68, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 72, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 76, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 80, 2, 31444),
        SN_LINK_SECTION_OFFSET(8, 84, 2, 29472),
        SN_LINK_SECTION_OFFSET(8, 88, 2, 27964),
        SN_LINK_SECTION_OFFSET(8, 92, 2, 29820),
        SN_LINK_SECTION_OFFSET(8, 96, 2, 30176),
        SN_LINK_SECTION_OFFSET(8, 100, 2, 30512),
        SN_LINK_SECTION_OFFSET(8, 104, 2, 30704),
        SN_LINK_SECTION_OFFSET(8, 108, 2, 28680),
        SN_LINK_SECTION_OFFSET(8, 112, 2, 30884),
        SN_LINK_SECTION_OFFSET(8, 116, 2, 31288),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(96),
};
typedef char pakAcceptStartRecordsSize[(sizeof(g_pakAcceptStartRecords) == 703) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset2[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[36];
    SnLinkSectionOffset sectionOffset3[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptSelectionRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 3),
    SN_LINK_SECTION_OFFSET(92, 28, 2, 16008),
    SN_LINK_DELTA(36, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 38, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 42, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 74, 1, 664),
        SN_LINK_SECTION_OFFSET(98, 78, 1, 664),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(36),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 4, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 15528),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 15452),
        SN_LINK_SECTION_OFFSET(8, 32, 2, 15688),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(692),
};
typedef char pakAcceptSelectionRecordsSize[(sizeof(g_pakAcceptSelectionRecords) == 225) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset7;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset11;
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset12;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset13[4];
    SnLinkPatch patch1;
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset14;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset16[2];
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset17[2];
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset18;
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset19;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset20;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset21[2];
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset22[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[32];
    SnLinkSectionOffset sectionOffset23[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptTransferRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 8),
    {
        SN_LINK_SECTION_OFFSET(96, 2, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6, 3, 4),
    },
    SN_LINK_MARK(56),
    SN_LINK_SECTION_OFFSET(92, 60, 2, 32704),
    SN_LINK_MARK(68),
    SN_LINK_SECTION_OFFSET(92, 68, 2, 15868),
    SN_LINK_DELTA(76, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 78, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 82, 3, 4),
    },
    SN_LINK_MARK(140),
    {
        SN_LINK_SECTION_OFFSET(92, 144, 2, 67732),
        SN_LINK_SECTION_OFFSET(92, 152, 2, 15668),
    },
    SN_LINK_DELTA(160, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 166, 3, 4),
    },
    SN_LINK_MARK(216),
    SN_LINK_SECTION_OFFSET(92, 220, 2, 32704),
    SN_LINK_MARK(228),
    SN_LINK_SECTION_OFFSET(92, 228, 2, 15868),
    SN_LINK_DELTA(236, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 238, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 242, 3, 4),
    },
    SN_LINK_MARK(292),
    {
        SN_LINK_SECTION_OFFSET(96, 294, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 298, 3, 4),
    },
    SN_LINK_MARK(348),
    SN_LINK_SECTION_OFFSET(92, 352, 2, 32704),
    SN_LINK_MARK(360),
    SN_LINK_SECTION_OFFSET(92, 360, 2, 15868),
    SN_LINK_DELTA(368, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 374, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 382, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 386, 1, 124),
    },
    SN_LINK_PATCH(92, 388, 376),
    SN_LINK_MARK(408),
    SN_LINK_SECTION_OFFSET(92, 408, 2, 15868),
    SN_LINK_DELTA(416, 2),
    SN_LINK_SECTION_OFFSET(92, 416, 2, 16008),
    SN_LINK_DELTA(424, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 426, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 430, 3, 4),
    },
    SN_LINK_MARK(480),
    {
        SN_LINK_SECTION_OFFSET(96, 482, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 486, 3, 4),
    },
    SN_LINK_MARK(536),
    SN_LINK_SECTION_OFFSET(92, 540, 2, 32704),
    SN_LINK_MARK(548),
    SN_LINK_SECTION_OFFSET(92, 548, 2, 16008),
    SN_LINK_DELTA(556, 2),
    SN_LINK_SECTION_OFFSET(92, 556, 2, 31452),
    SN_LINK_DELTA(564, 3),
    {
        SN_LINK_SECTION_OFFSET(92, 604, 2, 16776),
        SN_LINK_SECTION_OFFSET(92, 624, 2, 16776),
    },
    SN_LINK_DELTA(632, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 634, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 638, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 670, 1, 696),
        SN_LINK_SECTION_OFFSET(98, 674, 1, 696),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(32),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 16352),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 16144),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 16220),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(4344),
};
typedef char pakAcceptTransferRecordsSize[(sizeof(g_pakAcceptTransferRecords) == 712) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset6;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset8[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset11;
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset12;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset13[4];
    SnLinkPatch patch1;
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset14;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset16[2];
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset17;
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset18;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset19[2];
    SnLinkMark mark12;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset21;
    SnLinkMark mark14;
    SnLinkSectionOffset sectionOffset22;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset23;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset24;
    SnLinkDelta delta11;
    SnLinkSectionOffset sectionOffset25;
    SnLinkMark mark15;
    SnLinkDelta delta12;
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset26[3];
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset27[2];
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset28;
    SnLinkDelta delta14;
    SnLinkSectionOffset sectionOffset29[2];
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset30[2];
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset31;
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset32;
    SnLinkDelta delta16;
    SnLinkSectionOffset sectionOffset33[3];
    SnLinkDelta delta17;
    SnLinkSectionOffset sectionOffset34[2];
    SnLinkMark mark20;
    SnLinkSectionOffset sectionOffset35[2];
    SnLinkMark mark21;
    SnLinkSectionOffset sectionOffset36;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset37[2];
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset38;
    SnLinkDelta delta19;
    SnLinkSectionOffset sectionOffset39;
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset40;
    SnLinkDelta delta20;
    SnLinkSectionOffset sectionOffset41;
    SnLinkDelta delta21;
    SnLinkSectionOffset sectionOffset42;
    SnLinkDelta delta22;
    SnLinkSectionOffset sectionOffset43[6];
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset44[4];
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset45[6];
    SnLinkDelta delta24;
    SnLinkSectionOffset sectionOffset46[2];
    SnLinkDelta delta25[2];
    SnLinkSymbolOffset symbolOffset1[2];
    SnLinkDelta delta26;
    SnLinkSectionOffset sectionOffset47[4];
    SnLinkMark mark25;
    SnLinkSectionOffset sectionOffset48[4];
    SnLinkMark mark26;
    SnLinkSectionOffset sectionOffset49[4];
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset50[4];
    SnLinkMark mark28;
    SnLinkSectionOffset sectionOffset51[4];
    SnLinkMark mark29;
    SnLinkDelta delta27;
    SnLinkSectionOffset sectionOffset52;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset53[3];
    SnLinkDelta delta29;
    SnLinkSectionOffset sectionOffset54;
    SnLinkMark mark30;
    SnLinkSectionOffset sectionOffset55[3];
    SnLinkDelta delta30;
    SnLinkSectionOffset sectionOffset56[2];
    SnLinkMark mark31;
    SnLinkSectionOffset sectionOffset57;
    SnLinkDelta delta31;
    SnLinkSectionOffset sectionOffset58;
    SnLinkDelta delta32;
    SnLinkSectionOffset sectionOffset59;
    SnLinkDelta delta33;
    SnLinkPatch patch2;
    SnLinkMark mark32;
    SnLinkSectionOffset sectionOffset60;
    SnLinkMark mark33;
    SnLinkSectionOffset sectionOffset61;
    SnLinkMark mark34;
    SnLinkSectionOffset sectionOffset62;
    SnLinkDelta delta34;
    SnLinkSectionOffset sectionOffset63[2];
    SnLinkMark mark35;
    SnLinkSectionOffset sectionOffset64;
    SnLinkDelta delta35;
    SnLinkSectionOffset sectionOffset65;
    SnLinkDelta delta36;
    SnLinkSectionOffset sectionOffset66;
    SnLinkDelta delta37;
    SnLinkSectionOffset sectionOffset67[4];
    SnLinkDelta delta38;
    SnLinkSectionOffset sectionOffset68[2];
    SnLinkMark mark36;
    SnLinkSectionOffset sectionOffset69;
    SnLinkDelta delta39;
    SnLinkSectionOffset sectionOffset70[2];
    SnLinkMark mark37;
    SnLinkSectionOffset sectionOffset71;
    SnLinkDelta delta40;
    SnLinkSectionOffset sectionOffset72[2];
    SnLinkMark mark38;
    SnLinkSectionOffset sectionOffset73;
    SnLinkDelta delta41;
    SnLinkSectionOffset sectionOffset74[2];
    SnLinkMark mark39;
    SnLinkSectionOffset sectionOffset75;
    SnLinkDelta delta42;
    SnLinkSectionOffset sectionOffset76;
    SnLinkMark mark40;
    SnLinkSectionOffset sectionOffset77;
    SnLinkDelta delta43;
    SnLinkSectionOffset sectionOffset78;
    SnLinkDelta delta44;
    SnLinkSectionOffset sectionOffset79;
    SnLinkMark mark41;
    SnLinkDelta delta45;
    SnLinkSectionOffset sectionOffset80[2];
    SnLinkPatch patch3;
    SnLinkMark mark42[2];
    SnLinkSectionOffset sectionOffset81;
    SnLinkDelta delta46[3];
    SnLinkSectionOffset sectionOffset82[2];
    SnLinkDelta delta47[3];
    SnLinkMark mark43;
    SnLinkSectionOffset sectionOffset83;
    SnLinkDelta delta48;
    SnLinkSectionOffset sectionOffset84;
    SnLinkDelta delta49[2];
    SnLinkSectionOffset sectionOffset85[4];
    SnLinkPatch patch4;
    SnLinkMark mark44;
    SnLinkSectionOffset sectionOffset86;
    SnLinkDelta delta50;
    SnLinkSectionOffset sectionOffset87;
    SnLinkDelta delta51;
    SnLinkSectionOffset sectionOffset88[5];
    SnLinkDelta delta52;
    SnLinkSectionOffset sectionOffset89[3];
    SnLinkDelta delta53;
    SnLinkSectionOffset sectionOffset90;
    SnLinkLine line1;
    SnLinkSectionOffset sectionOffset91;
    SnLinkDelta delta54;
    SnLinkSectionOffset sectionOffset92[2];
    SnLinkMark mark45;
    SnLinkSectionOffset sectionOffset93[2];
    SnLinkMark mark46;
    SnLinkSectionOffset sectionOffset94;
    SnLinkDelta delta55;
    SnLinkSectionOffset sectionOffset95[2];
    SnLinkDelta delta56;
    SnLinkSectionOffset sectionOffset96;
    SnLinkMark mark47;
    SnLinkSectionOffset sectionOffset97;
    SnLinkDelta delta57;
    SnLinkSectionOffset sectionOffset98;
    SnLinkDelta delta58;
    SnLinkSectionOffset sectionOffset99[2];
    SnLinkMark mark48;
    SnLinkSectionOffset sectionOffset100;
    SnLinkMark mark49;
    SnLinkSectionOffset sectionOffset101;
    SnLinkDelta delta59;
    SnLinkSectionOffset sectionOffset102[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[32];
    SnLinkSectionOffset sectionOffset103[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptReadRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 8),
    {
        SN_LINK_SECTION_OFFSET(96, 2, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6, 3, 4),
    },
    SN_LINK_MARK(56),
    SN_LINK_SECTION_OFFSET(92, 60, 2, 32704),
    SN_LINK_MARK(68),
    SN_LINK_SECTION_OFFSET(92, 68, 2, 16560),
    SN_LINK_DELTA(76, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 78, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 82, 3, 4),
    },
    SN_LINK_MARK(132),
    {
        SN_LINK_SECTION_OFFSET(96, 134, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 138, 3, 4),
    },
    SN_LINK_MARK(188),
    SN_LINK_SECTION_OFFSET(92, 192, 2, 32704),
    SN_LINK_MARK(200),
    SN_LINK_SECTION_OFFSET(92, 200, 2, 16560),
    SN_LINK_DELTA(208, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 210, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 214, 3, 4),
    },
    SN_LINK_MARK(272),
    {
        SN_LINK_SECTION_OFFSET(92, 276, 2, 67732),
        SN_LINK_SECTION_OFFSET(92, 284, 2, 16492),
    },
    SN_LINK_DELTA(292, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 294, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 298, 3, 4),
    },
    SN_LINK_MARK(348),
    SN_LINK_SECTION_OFFSET(92, 352, 2, 32704),
    SN_LINK_MARK(360),
    SN_LINK_SECTION_OFFSET(92, 360, 2, 16560),
    SN_LINK_DELTA(368, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 374, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 382, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 386, 1, 124),
    },
    SN_LINK_PATCH(92, 388, 376),
    SN_LINK_MARK(408),
    SN_LINK_SECTION_OFFSET(92, 408, 2, 16560),
    SN_LINK_DELTA(416, 2),
    SN_LINK_SECTION_OFFSET(92, 416, 2, 16776),
    SN_LINK_DELTA(424, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 426, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 430, 3, 4),
    },
    SN_LINK_MARK(480),
    SN_LINK_SECTION_OFFSET(92, 484, 2, 32704),
    SN_LINK_MARK(492),
    SN_LINK_SECTION_OFFSET(92, 492, 2, 16776),
    SN_LINK_DELTA(500, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 502, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 506, 3, 4),
    },
    SN_LINK_MARK(556),
    {
        SN_LINK_SECTION_OFFSET(96, 558, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 562, 3, 4),
    },
    SN_LINK_MARK(612),
    SN_LINK_SECTION_OFFSET(92, 616, 2, 32704),
    SN_LINK_MARK(624),
    SN_LINK_SECTION_OFFSET(92, 624, 2, 16776),
    SN_LINK_DELTA(632, 2),
    SN_LINK_SECTION_OFFSET(92, 632, 2, 31452),
    SN_LINK_DELTA(640, 3),
    SN_LINK_SECTION_OFFSET(92, 668, 2, 17368),
    SN_LINK_DELTA(676, 5),
    SN_LINK_SECTION_OFFSET(92, 688, 2, 59700),
    SN_LINK_MARK(700),
    SN_LINK_DELTA(712, 2),
    SN_LINK_MARK(728),
    {
        SN_LINK_SECTION_OFFSET(96, 730, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 734, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 784, 2, 16992),
    },
    SN_LINK_DELTA(792, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 794, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 798, 3, 4),
    },
    SN_LINK_MARK(848),
    SN_LINK_SECTION_OFFSET(92, 848, 2, 17112),
    SN_LINK_DELTA(856, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 858, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 862, 3, 4),
    },
    SN_LINK_MARK(912),
    {
        SN_LINK_SECTION_OFFSET(96, 914, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 918, 3, 4),
    },
    SN_LINK_DELTA(968, 3),
    SN_LINK_SECTION_OFFSET(92, 972, 2, 32704),
    SN_LINK_MARK(980),
    SN_LINK_SECTION_OFFSET(92, 980, 2, 17368),
    SN_LINK_DELTA(988, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 990, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 994, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 1012, 2, 17284),
    },
    SN_LINK_DELTA(1020, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1022, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1026, 3, 4),
    },
    SN_LINK_MARK(1076),
    {
        SN_LINK_SECTION_OFFSET(96, 1078, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1082, 3, 4),
    },
    SN_LINK_MARK(1132),
    SN_LINK_SECTION_OFFSET(92, 1132, 2, 17348),
    SN_LINK_DELTA(1140, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1142, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1146, 3, 4),
    },
    SN_LINK_MARK(1196),
    SN_LINK_SECTION_OFFSET(92, 1196, 2, 17348),
    SN_LINK_DELTA(1204, 2),
    SN_LINK_SECTION_OFFSET(92, 1208, 2, 32704),
    SN_LINK_MARK(1216),
    SN_LINK_SECTION_OFFSET(92, 1216, 2, 17368),
    SN_LINK_DELTA(1224, 2),
    SN_LINK_SECTION_OFFSET(92, 1224, 2, 31452),
    SN_LINK_DELTA(1232, 3),
    SN_LINK_SECTION_OFFSET(92, 1260, 2, 19368),
    SN_LINK_DELTA(1268, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1270, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1274, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1278, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1282, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1398, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1402, 3, 4),
    },
    SN_LINK_MARK(1452),
    {
        SN_LINK_SECTION_OFFSET(96, 1454, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1458, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1462, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1466, 3, 4),
    },
    SN_LINK_DELTA(1588, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1590, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1594, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1598, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1602, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1718, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1722, 3, 4),
    },
    SN_LINK_DELTA(1772, 6),
    {
        SN_LINK_SECTION_OFFSET(96, 1774, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1778, 3, 4),
    },
    {
        SN_LINK_DELTA(1796, 2),
        SN_LINK_DELTA(1796, 2),
    },
    {
        SN_LINK_SYMBOL_OFFSET(96, 1798, 157920, 388),
        SN_LINK_SYMBOL_OFFSET(98, 1802, 157920, 388),
    },
    SN_LINK_DELTA(1808, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1810, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1814, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1818, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1822, 3, 4),
    },
    SN_LINK_MARK(1948),
    {
        SN_LINK_SECTION_OFFSET(96, 1950, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1954, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1958, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1962, 3, 4),
    },
    SN_LINK_MARK(2088),
    {
        SN_LINK_SECTION_OFFSET(96, 2090, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2094, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 2098, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2102, 3, 4),
    },
    SN_LINK_MARK(2228),
    {
        SN_LINK_SECTION_OFFSET(96, 2230, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2234, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 2238, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2242, 3, 4),
    },
    SN_LINK_MARK(2368),
    {
        SN_LINK_SECTION_OFFSET(96, 2370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2374, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 2378, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2382, 3, 4),
    },
    SN_LINK_MARK(2508),
    SN_LINK_DELTA(2508, 5),
    SN_LINK_SECTION_OFFSET(92, 2512, 2, 61412),
    SN_LINK_DELTA(2532, 7),
    {
        SN_LINK_SECTION_OFFSET(96, 2534, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2538, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2564, 2, 18936),
    },
    SN_LINK_DELTA(2572, 4),
    SN_LINK_SECTION_OFFSET(92, 2576, 2, 47900),
    SN_LINK_MARK(2592),
    {
        SN_LINK_SECTION_OFFSET(96, 2594, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2598, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2648, 2, 18856),
    },
    SN_LINK_DELTA(2656, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 2658, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2662, 3, 4),
    },
    SN_LINK_MARK(2712),
    SN_LINK_SECTION_OFFSET(92, 2712, 2, 19000),
    SN_LINK_DELTA(2720, 6),
    SN_LINK_SECTION_OFFSET(92, 2732, 2, 51348),
    SN_LINK_DELTA(2740, 3),
    SN_LINK_SECTION_OFFSET(92, 2744, 2, 61064),
    SN_LINK_DELTA(2752, 3),
    SN_LINK_PATCH(92, 2752, 402),
    SN_LINK_MARK(2760),
    SN_LINK_SECTION_OFFSET(92, 2764, 2, 64660),
    SN_LINK_MARK(2772),
    SN_LINK_SECTION_OFFSET(92, 2776, 2, 31464),
    SN_LINK_MARK(2784),
    SN_LINK_SECTION_OFFSET(92, 2784, 2, 19000),
    SN_LINK_DELTA(2792, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2794, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2798, 3, 4),
    },
    SN_LINK_MARK(2848),
    SN_LINK_SECTION_OFFSET(92, 2848, 2, 19000),
    SN_LINK_DELTA(2856, 2),
    SN_LINK_SECTION_OFFSET(92, 2860, 2, 32704),
    SN_LINK_DELTA(2868, 4),
    SN_LINK_SECTION_OFFSET(92, 2868, 2, 19368),
    SN_LINK_DELTA(2876, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2878, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2882, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2920, 2, 19284),
        SN_LINK_SECTION_OFFSET(92, 2940, 2, 19284),
    },
    SN_LINK_DELTA(2948, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2950, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2954, 3, 4),
    },
    SN_LINK_MARK(3004),
    SN_LINK_SECTION_OFFSET(92, 3004, 2, 19348),
    SN_LINK_DELTA(3012, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3014, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3018, 3, 4),
    },
    SN_LINK_MARK(3068),
    SN_LINK_SECTION_OFFSET(92, 3068, 2, 19348),
    SN_LINK_DELTA(3076, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3078, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3082, 3, 4),
    },
    SN_LINK_MARK(3132),
    SN_LINK_SECTION_OFFSET(92, 3132, 2, 19348),
    SN_LINK_DELTA(3140, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3142, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3146, 3, 4),
    },
    SN_LINK_MARK(3196),
    SN_LINK_SECTION_OFFSET(92, 3196, 2, 19348),
    SN_LINK_DELTA(3204, 2),
    SN_LINK_SECTION_OFFSET(92, 3208, 2, 32704),
    SN_LINK_MARK(3216),
    SN_LINK_SECTION_OFFSET(92, 3216, 2, 19368),
    SN_LINK_DELTA(3224, 2),
    SN_LINK_SECTION_OFFSET(92, 3224, 2, 31452),
    SN_LINK_DELTA(3232, 3),
    SN_LINK_SECTION_OFFSET(92, 3236, 2, 47900),
    SN_LINK_MARK(3248),
    SN_LINK_DELTA(3260, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3262, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3266, 3, 4),
    },
    SN_LINK_PATCH(92, 3316, 381),
    {
        SN_LINK_MARK(3328),
        SN_LINK_MARK(3332),
    },
    SN_LINK_SECTION_OFFSET(92, 3356, 2, 19752),
    {
        SN_LINK_DELTA(3364, 2),
        SN_LINK_DELTA(3364, 2),
        SN_LINK_DELTA(3376, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 3378, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3382, 3, 4),
    },
    {
        SN_LINK_DELTA(3480, 2),
        SN_LINK_DELTA(3488, 2),
        SN_LINK_DELTA(3504, 2),
    },
    SN_LINK_MARK(3516),
    SN_LINK_SECTION_OFFSET(92, 3516, 2, 19676),
    SN_LINK_DELTA(3524, 2),
    SN_LINK_SECTION_OFFSET(92, 3524, 2, 19752),
    {
        SN_LINK_DELTA(3532, 2),
        SN_LINK_DELTA(3544, 2),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 3562, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 3566, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 3574, 1, 504),
        SN_LINK_SECTION_OFFSET(98, 3578, 1, 504),
    },
    SN_LINK_PATCH(92, 3580, 376),
    SN_LINK_MARK(3600),
    SN_LINK_SECTION_OFFSET(92, 3600, 2, 19476),
    SN_LINK_DELTA(3608, 4),
    SN_LINK_SECTION_OFFSET(92, 3628, 2, 20120),
    SN_LINK_DELTA(3636, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3638, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3642, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 3738, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3742, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 3840, 2, 20092),
    },
    SN_LINK_DELTA(3848, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3850, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3854, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 3940, 2, 20100),
    },
    SN_LINK_DELTA(3948, 2),
    SN_LINK_SECTION_OFFSET(92, 3948, 2, 20120),
    SN_LINK_LINE(3956, 2194),
    SN_LINK_SECTION_OFFSET(92, 3968, 2, 19760),
    SN_LINK_DELTA(3976, 10),
    {
        SN_LINK_SECTION_OFFSET(96, 3978, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3982, 3, 4),
    },
    SN_LINK_MARK(4032),
    {
        SN_LINK_SECTION_OFFSET(96, 4034, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4038, 3, 4),
    },
    SN_LINK_MARK(4088),
    SN_LINK_SECTION_OFFSET(92, 4088, 2, 20296),
    SN_LINK_DELTA(4096, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 4098, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4102, 3, 4),
    },
    SN_LINK_DELTA(4152, 3),
    SN_LINK_SECTION_OFFSET(92, 4156, 2, 32704),
    SN_LINK_MARK(4164),
    SN_LINK_SECTION_OFFSET(92, 4164, 2, 31452),
    SN_LINK_DELTA(4172, 3),
    SN_LINK_SECTION_OFFSET(92, 4200, 2, 20912),
    SN_LINK_DELTA(4208, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4210, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4214, 3, 4),
    },
    SN_LINK_MARK(4264),
    SN_LINK_SECTION_OFFSET(92, 4268, 2, 32704),
    SN_LINK_MARK(4276),
    SN_LINK_SECTION_OFFSET(92, 4276, 2, 20912),
    SN_LINK_DELTA(4284, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4286, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4290, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 4322, 1, 728),
        SN_LINK_SECTION_OFFSET(98, 4326, 1, 728),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(32),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 20488),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 20488),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 20564),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 20488),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 20488),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 20488),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 20856),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 20724),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(528),
};
typedef char pakAcceptReadRecordsSize[(sizeof(g_pakAcceptReadRecords) == 3011) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset4[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset6[2];
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset7;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset8;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset9[2];
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset11;
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset12;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset13[4];
    SnLinkPatch patch1;
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset14;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset16;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset17;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset18[4];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[32];
    SnLinkSectionOffset sectionOffset19[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptWriteRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 7),
    {
        SN_LINK_SECTION_OFFSET(96, 2, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6, 3, 4),
    },
    SN_LINK_MARK(56),
    SN_LINK_SECTION_OFFSET(92, 60, 2, 32704),
    SN_LINK_MARK(68),
    SN_LINK_SECTION_OFFSET(92, 68, 2, 20904),
    SN_LINK_DELTA(76, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 78, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 82, 3, 4),
    },
    SN_LINK_MARK(140),
    {
        SN_LINK_SECTION_OFFSET(92, 144, 2, 67732),
        SN_LINK_SECTION_OFFSET(92, 152, 2, 20704),
    },
    SN_LINK_DELTA(160, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 162, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 166, 3, 4),
    },
    SN_LINK_DELTA(216, 2),
    SN_LINK_SECTION_OFFSET(92, 220, 2, 32704),
    SN_LINK_MARK(228),
    SN_LINK_SECTION_OFFSET(92, 228, 2, 20904),
    SN_LINK_DELTA(236, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 238, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 242, 3, 4),
    },
    SN_LINK_MARK(292),
    {
        SN_LINK_SECTION_OFFSET(96, 294, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 298, 3, 4),
    },
    SN_LINK_MARK(348),
    SN_LINK_SECTION_OFFSET(92, 352, 2, 32704),
    SN_LINK_MARK(360),
    SN_LINK_SECTION_OFFSET(92, 360, 2, 20904),
    SN_LINK_DELTA(368, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 374, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 382, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 386, 1, 124),
    },
    SN_LINK_PATCH(92, 388, 376),
    SN_LINK_MARK(408),
    SN_LINK_SECTION_OFFSET(92, 408, 2, 20904),
    SN_LINK_DELTA(416, 2),
    SN_LINK_SECTION_OFFSET(92, 416, 2, 20912),
    SN_LINK_DELTA(424, 2),
    SN_LINK_SECTION_OFFSET(92, 424, 2, 31452),
    SN_LINK_DELTA(432, 3),
    SN_LINK_SECTION_OFFSET(92, 460, 2, 21832),
    SN_LINK_DELTA(468, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 470, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 474, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 506, 1, 760),
        SN_LINK_SECTION_OFFSET(98, 510, 1, 760),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(32),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 21080),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 21448),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 21208),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 21512),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 21144),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 21512),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 21016),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 21328),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(6996),
};
typedef char pakAcceptWriteRecordsSize[(sizeof(g_pakAcceptWriteRecords) == 609) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkSectionOffset sectionOffset1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset3[2];
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset4;
    SnLinkDelta delta3;
    SnLinkSectionOffset sectionOffset5[2];
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset6;
    SnLinkDelta delta4;
    SnLinkSectionOffset sectionOffset7[2];
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset8[2];
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset9;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset10[2];
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset11[2];
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset12;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkMark mark8;
    SnLinkSectionOffset sectionOffset14;
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset15[4];
    SnLinkPatch patch1;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset16;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset17;
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset18;
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset19[2];
    SnLinkMark mark10;
    SnLinkSectionOffset sectionOffset20[2];
    SnLinkPatch patch2;
    SnLinkDelta delta11[2];
    SnLinkSectionOffset sectionOffset21[2];
    SnLinkMark mark11;
    SnLinkSectionOffset sectionOffset22;
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset23;
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset24;
    SnLinkDelta delta14;
    SnLinkSectionOffset sectionOffset25;
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset26[2];
    SnLinkMark mark12;
    SnLinkPatch patch3;
    SnLinkDelta delta16;
    SnLinkSymbolOffset symbolOffset1[2];
    SnLinkSectionOffset sectionOffset27[4];
    SnLinkPatch patch4[3];
    SnLinkDelta delta17;
    SnLinkMark mark13;
    SnLinkSectionOffset sectionOffset28;
    SnLinkDelta delta18;
    SnLinkSectionOffset sectionOffset29[5];
    SnLinkMark mark14[2];
    SnLinkPatch patch5[3];
    SnLinkLine line1;
    SnLinkSectionOffset sectionOffset30;
    SnLinkDelta delta19[2];
    SnLinkSectionOffset sectionOffset31[2];
    SnLinkMark mark15;
    SnLinkSectionOffset sectionOffset32;
    SnLinkMark mark16;
    SnLinkSectionOffset sectionOffset33;
    SnLinkDelta delta20;
    SnLinkPatch patch6;
    SnLinkMark mark17;
    SnLinkSectionOffset sectionOffset34;
    SnLinkDelta delta21;
    SnLinkSectionOffset sectionOffset35;
    SnLinkDelta delta22;
    SnLinkSectionOffset sectionOffset36[2];
    SnLinkMark mark18;
    SnLinkSectionOffset sectionOffset37;
    SnLinkMark mark19;
    SnLinkSectionOffset sectionOffset38;
    SnLinkDelta delta23;
    SnLinkSectionOffset sectionOffset39;
    SnLinkDelta delta24;
    SnLinkSectionOffset sectionOffset40;
    SnLinkDelta delta25;
    SnLinkSectionOffset sectionOffset41[2];
    SnLinkDelta delta26[2];
    SnLinkSectionOffset sectionOffset42[5];
    SnLinkMark mark20[2];
    SnLinkPatch patch7[3];
    SnLinkMark mark21;
    SnLinkDelta delta27;
    SnLinkSectionOffset sectionOffset43[2];
    SnLinkPatch patch8;
    SnLinkDelta delta28;
    SnLinkSectionOffset sectionOffset44;
    SnLinkDelta delta29;
    SnLinkSectionOffset sectionOffset45[3];
    SnLinkDelta delta30;
    SnLinkSectionOffset sectionOffset46[3];
    SnLinkDelta delta31;
    SnLinkSectionOffset sectionOffset47[2];
    SnLinkMark mark22;
    SnLinkSectionOffset sectionOffset48[2];
    SnLinkMark mark23;
    SnLinkSectionOffset sectionOffset49[2];
    SnLinkMark mark24;
    SnLinkSectionOffset sectionOffset50[2];
    SnLinkMark mark25;
    SnLinkSectionOffset sectionOffset51;
    SnLinkDelta delta32;
    SnLinkSectionOffset sectionOffset52[2];
    SnLinkMark mark26;
    SnLinkSectionOffset sectionOffset53[2];
    SnLinkMark mark27;
    SnLinkSectionOffset sectionOffset54[2];
    SnLinkMark mark28;
    SnLinkSectionOffset sectionOffset55[2];
    SnLinkMark mark29;
    SnLinkSectionOffset sectionOffset56;
    SnLinkDelta delta33;
    SnLinkSectionOffset sectionOffset57[2];
    SnLinkMark mark30;
    SnLinkSectionOffset sectionOffset58;
    SnLinkDelta delta34;
    SnLinkSectionOffset sectionOffset59;
    SnLinkDelta delta35;
    SnLinkSectionOffset sectionOffset60[2];
    SnLinkMark mark31;
    SnLinkSectionOffset sectionOffset61;
    SnLinkDelta delta36;
    SnLinkSectionOffset sectionOffset62;
    SnLinkDelta delta37;
    SnLinkSectionOffset sectionOffset63;
    SnLinkDelta delta38;
    SnLinkSectionOffset sectionOffset64[2];
    SnLinkMark mark32;
    SnLinkSectionOffset sectionOffset65;
    SnLinkMark mark33;
    SnLinkSectionOffset sectionOffset66;
    SnLinkDelta delta39;
    SnLinkSectionOffset sectionOffset67;
    SnLinkDelta delta40;
    SnLinkSectionOffset sectionOffset68;
    SnLinkDelta delta41;
    SnLinkSectionOffset sectionOffset69;
    SnLinkDelta delta42[3];
    SnLinkMark mark34;
    SnLinkSectionOffset sectionOffset70[2];
    SnLinkMark mark35;
    SnLinkSectionOffset sectionOffset71[2];
    SnLinkDelta delta43;
    SnLinkSectionOffset sectionOffset72[2];
    SnLinkMark mark36;
    SnLinkSectionOffset sectionOffset73[2];
    SnLinkDelta delta44;
    SnLinkPatch patch9;
    SnLinkDelta delta45;
    SnLinkSectionOffset sectionOffset74[2];
    SnLinkDelta delta46;
    SnLinkSectionOffset sectionOffset75[2];
    SnLinkDelta delta47;
    SnLinkSectionOffset sectionOffset76[4];
    SnLinkMark mark37;
    SnLinkDelta delta48;
    SnLinkSectionOffset sectionOffset77;
    SnLinkDelta delta49;
    SnLinkSectionOffset sectionOffset78[3];
    SnLinkDelta delta50;
    SnLinkSectionOffset sectionOffset79[2];
    SnLinkMark mark38;
    SnLinkSectionOffset sectionOffset80[2];
    SnLinkDelta delta51;
    SnLinkSectionOffset sectionOffset81[2];
    SnLinkMark mark39;
    SnLinkSectionOffset sectionOffset82;
    SnLinkDelta delta52;
    SnLinkSectionOffset sectionOffset83[2];
    SnLinkMark mark40;
    SnLinkSectionOffset sectionOffset84;
    SnLinkDelta delta53;
    SnLinkSectionOffset sectionOffset85;
    SnLinkDelta delta54;
    SnLinkSectionOffset sectionOffset86;
    SnLinkDelta delta55;
    SnLinkSectionOffset sectionOffset87[3];
    SnLinkDelta delta56;
    SnLinkSectionOffset sectionOffset88[2];
    SnLinkMark mark41;
    SnLinkSectionOffset sectionOffset89[2];
    SnLinkDelta delta57;
    SnLinkSectionOffset sectionOffset90[2];
    SnLinkMark mark42;
    SnLinkSectionOffset sectionOffset91;
    SnLinkDelta delta58;
    SnLinkSectionOffset sectionOffset92[2];
    SnLinkMark mark43;
    SnLinkSectionOffset sectionOffset93;
    SnLinkDelta delta59;
    SnLinkSectionOffset sectionOffset94;
    SnLinkMark mark44;
    SnLinkSectionOffset sectionOffset95;
    SnLinkDelta delta60;
    SnLinkSectionOffset sectionOffset96;
    SnLinkDelta delta61;
    SnLinkSectionOffset sectionOffset97;
    SnLinkDelta delta62;
    SnLinkSectionOffset sectionOffset98[4];
    SnLinkDelta delta63;
    SnLinkSectionOffset sectionOffset99[2];
    SnLinkMark mark45;
    SnLinkSectionOffset sectionOffset100;
    SnLinkDelta delta64;
    SnLinkSectionOffset sectionOffset101[2];
    SnLinkMark mark46;
    SnLinkSectionOffset sectionOffset102;
    SnLinkMark mark47;
    SnLinkDelta delta65;
    SnLinkSectionOffset sectionOffset103[2];
    SnLinkMark mark48;
    SnLinkSectionOffset sectionOffset104[2];
    SnLinkMark mark49;
    SnLinkSectionOffset sectionOffset105[2];
    SnLinkMark mark50;
    SnLinkSectionOffset sectionOffset106[2];
    SnLinkMark mark51;
    SnLinkSectionOffset sectionOffset107;
    SnLinkDelta delta66;
    SnLinkSectionOffset sectionOffset108;
    SnLinkDelta delta67;
    SnLinkSectionOffset sectionOffset109[3];
    SnLinkDelta delta68;
    SnLinkSectionOffset sectionOffset110[2];
    SnLinkMark mark52;
    SnLinkSectionOffset sectionOffset111;
    SnLinkMark mark53;
    SnLinkDelta delta69;
    SnLinkSectionOffset sectionOffset112[2];
    SnLinkMark mark54;
    SnLinkSectionOffset sectionOffset113[2];
    SnLinkMark mark55;
    SnLinkSectionOffset sectionOffset114[2];
    SnLinkMark mark56;
    SnLinkSectionOffset sectionOffset115[2];
    SnLinkMark mark57;
    SnLinkSectionOffset sectionOffset116;
    SnLinkDelta delta70;
    SnLinkSectionOffset sectionOffset117;
    SnLinkDelta delta71;
    SnLinkSectionOffset sectionOffset118[2];
    SnLinkMark mark58;
    SnLinkSectionOffset sectionOffset119[2];
    SnLinkMark mark59;
    SnLinkSectionOffset sectionOffset120;
    SnLinkDelta delta72;
    SnLinkSectionOffset sectionOffset121;
    SnLinkDelta delta73;
    SnLinkSectionOffset sectionOffset122[4];
    SnLinkDelta delta74;
    SnLinkSectionOffset sectionOffset123[2];
    SnLinkMark mark60;
    SnLinkSectionOffset sectionOffset124;
    SnLinkDelta delta75;
    SnLinkSectionOffset sectionOffset125[2];
    SnLinkMark mark61;
    SnLinkSectionOffset sectionOffset126[2];
    SnLinkMark mark62;
    SnLinkSectionOffset sectionOffset127[2];
    SnLinkMark mark63;
    SnLinkSectionOffset sectionOffset128[2];
    SnLinkMark mark64;
    SnLinkSectionOffset sectionOffset129;
    SnLinkDelta delta76;
    SnLinkSectionOffset sectionOffset130[2];
    SnLinkMark mark65;
    SnLinkSectionOffset sectionOffset131[2];
    SnLinkMark mark66;
    SnLinkSectionOffset sectionOffset132[2];
    SnLinkMark mark67;
    SnLinkSectionOffset sectionOffset133[2];
    SnLinkMark mark68;
    SnLinkSectionOffset sectionOffset134;
    SnLinkDelta delta77;
    SnLinkSectionOffset sectionOffset135;
    SnLinkDelta delta78;
    SnLinkSectionOffset sectionOffset136;
    SnLinkMark mark69;
    SnLinkSectionOffset sectionOffset137;
    SnLinkDelta delta79[2];
    SnLinkSectionOffset sectionOffset138[2];
    SnLinkDelta delta80;
    SnLinkMark mark70;
    SnLinkSectionOffset sectionOffset139;
    SnLinkDelta delta81;
    SnLinkMark mark71;
    SnLinkSectionOffset sectionOffset140;
    SnLinkDelta delta82;
    SnLinkMark mark72;
    SnLinkSectionOffset sectionOffset141;
    SnLinkDelta delta83;
    SnLinkMark mark73;
    SnLinkSectionOffset sectionOffset142;
    SnLinkDelta delta84;
    SnLinkSectionOffset sectionOffset143[4];
    SnLinkPatch patch10;
    SnLinkMark mark74;
    SnLinkSectionOffset sectionOffset144;
    SnLinkDelta delta85;
    SnLinkSectionOffset sectionOffset145[4];
    SnLinkDelta delta86;
    SnLinkSectionOffset sectionOffset146;
    SnLinkDelta delta87;
    SnLinkSectionOffset sectionOffset147[2];
    SnLinkDelta delta88;
    SnLinkSectionOffset sectionOffset148;
    SnLinkDelta delta89;
    SnLinkSectionOffset sectionOffset149[2];
    SnLinkMark mark75;
    SnLinkSectionOffset sectionOffset150[2];
    SnLinkMark mark76;
    SnLinkSectionOffset sectionOffset151;
    SnLinkDelta delta90;
    SnLinkSectionOffset sectionOffset152;
    SnLinkDelta delta91;
    SnLinkSectionOffset sectionOffset153[3];
    SnLinkDelta delta92;
    SnLinkSectionOffset sectionOffset154[2];
    SnLinkDelta delta93;
    SnLinkSectionOffset sectionOffset155[2];
    SnLinkMark mark77;
    SnLinkSectionOffset sectionOffset156[2];
    SnLinkMark mark78;
    SnLinkSectionOffset sectionOffset157;
    SnLinkDelta delta94;
    SnLinkSectionOffset sectionOffset158;
    SnLinkDelta delta95;
    SnLinkSectionOffset sectionOffset159[2];
    SnLinkDelta delta96;
    SnLinkSectionOffset sectionOffset160;
    SnLinkDelta delta97;
    SnLinkSectionOffset sectionOffset161;
    SnLinkDelta delta98;
    SnLinkPatch patch11;
    SnLinkMark mark79;
    SnLinkSectionOffset sectionOffset162;
    SnLinkMark mark80;
    SnLinkSectionOffset sectionOffset163;
    SnLinkDelta delta99;
    SnLinkSectionOffset sectionOffset164;
    SnLinkDelta delta100;
    SnLinkSectionOffset sectionOffset165;
    SnLinkDelta delta101;
    SnLinkSectionOffset sectionOffset166[3];
    SnLinkDelta delta102;
    SnLinkSectionOffset sectionOffset167[2];
    SnLinkDelta delta103;
    SnLinkSectionOffset sectionOffset168[2];
    SnLinkMark mark81;
    SnLinkSectionOffset sectionOffset169[2];
    SnLinkMark mark82;
    SnLinkSectionOffset sectionOffset170;
    SnLinkDelta delta104;
    SnLinkSectionOffset sectionOffset171;
    SnLinkDelta delta105;
    SnLinkSectionOffset sectionOffset172;
    SnLinkDelta delta106;
    SnLinkSectionOffset sectionOffset173;
    SnLinkDelta delta107;
    SnLinkSectionOffset sectionOffset174;
    SnLinkDelta delta108;
    SnLinkSectionOffset sectionOffset175;
    SnLinkDelta delta109;
    SnLinkSectionOffset sectionOffset176[2];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[32];
    SnLinkSectionOffset sectionOffset177[8];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakAcceptFinishRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6, 3, 4),
    },
    SN_LINK_MARK(56),
    SN_LINK_SECTION_OFFSET(92, 56, 2, 21560),
    SN_LINK_DELTA(64, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 66, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 70, 3, 4),
    },
    SN_LINK_MARK(120),
    SN_LINK_SECTION_OFFSET(92, 120, 2, 21560),
    SN_LINK_DELTA(128, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 130, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 134, 3, 4),
    },
    SN_LINK_MARK(184),
    SN_LINK_SECTION_OFFSET(92, 184, 2, 21560),
    SN_LINK_DELTA(192, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 194, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 198, 3, 4),
    },
    SN_LINK_MARK(248),
    {
        SN_LINK_SECTION_OFFSET(96, 250, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 254, 3, 4),
    },
    SN_LINK_MARK(304),
    SN_LINK_SECTION_OFFSET(92, 304, 2, 21560),
    SN_LINK_DELTA(312, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 314, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 318, 3, 4),
    },
    SN_LINK_MARK(368),
    {
        SN_LINK_SECTION_OFFSET(96, 370, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 374, 3, 4),
    },
    SN_LINK_MARK(424),
    SN_LINK_SECTION_OFFSET(92, 424, 2, 21560),
    SN_LINK_DELTA(432, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 434, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 438, 3, 4),
    },
    SN_LINK_MARK(488),
    SN_LINK_SECTION_OFFSET(92, 488, 2, 21560),
    SN_LINK_DELTA(496, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 498, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 502, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 510, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 514, 1, 124),
    },
    SN_LINK_PATCH(92, 516, 376),
    SN_LINK_DELTA(536, 2),
    SN_LINK_SECTION_OFFSET(92, 536, 2, 21560),
    SN_LINK_DELTA(544, 2),
    SN_LINK_SECTION_OFFSET(92, 548, 2, 32704),
    SN_LINK_MARK(556),
    SN_LINK_SECTION_OFFSET(92, 556, 2, 21832),
    SN_LINK_DELTA(564, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 566, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 570, 3, 4),
    },
    SN_LINK_MARK(620),
    {
        SN_LINK_SECTION_OFFSET(96, 662, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 666, 3, 4),
    },
    SN_LINK_PATCH(92, 716, 417),
    {
        SN_LINK_DELTA(728, 2),
        SN_LINK_DELTA(740, 2),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 742, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 746, 3, 4),
    },
    SN_LINK_MARK(796),
    SN_LINK_SECTION_OFFSET(92, 800, 2, 32704),
    SN_LINK_DELTA(808, 2),
    SN_LINK_SECTION_OFFSET(92, 808, 2, 21832),
    SN_LINK_DELTA(816, 2),
    SN_LINK_SECTION_OFFSET(92, 816, 2, 31452),
    SN_LINK_DELTA(824, 4),
    SN_LINK_SECTION_OFFSET(92, 852, 2, 22588),
    SN_LINK_DELTA(860, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 862, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 866, 3, 4),
    },
    SN_LINK_MARK(916),
    SN_LINK_PATCH(92, 924, 418),
    SN_LINK_DELTA(940, 3),
    {
        SN_LINK_SYMBOL_OFFSET(96, 942, 159121, 388),
        SN_LINK_SYMBOL_OFFSET(98, 946, 159121, 388),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 998, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1002, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1010, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1014, 3, 4),
    },
    {
        SN_LINK_PATCH(96, 1098, 419),
        SN_LINK_PATCH(98, 1106, 419),
        SN_LINK_PATCH(92, 1108, 420),
    },
    SN_LINK_DELTA(1124, 2),
    SN_LINK_MARK(1124),
    SN_LINK_SECTION_OFFSET(92, 1144, 2, 22404),
    SN_LINK_DELTA(1152, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 1154, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1158, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1202, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1206, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 1288, 2, 65820),
    },
    {
        SN_LINK_MARK(1300),
        SN_LINK_MARK(1316),
    },
    {
        SN_LINK_PATCH(96, 1346, 384),
        SN_LINK_PATCH(98, 1350, 384),
        SN_LINK_PATCH(92, 1360, 386),
    },
    SN_LINK_LINE(1368, 2334),
    SN_LINK_SECTION_OFFSET(92, 1380, 2, 22144),
    {
        SN_LINK_DELTA(1388, 7),
        SN_LINK_DELTA(1388, 3),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 1390, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1394, 3, 4),
    },
    SN_LINK_MARK(1444),
    SN_LINK_SECTION_OFFSET(92, 1448, 2, 32704),
    SN_LINK_MARK(1456),
    SN_LINK_SECTION_OFFSET(92, 1456, 2, 22504),
    SN_LINK_DELTA(1464, 3),
    SN_LINK_PATCH(92, 1468, 390),
    SN_LINK_MARK(1476),
    SN_LINK_SECTION_OFFSET(92, 1480, 2, 45460),
    SN_LINK_DELTA(1488, 2),
    SN_LINK_SECTION_OFFSET(92, 1488, 2, 22588),
    SN_LINK_DELTA(1496, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1498, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1502, 3, 4),
    },
    SN_LINK_MARK(1552),
    SN_LINK_SECTION_OFFSET(92, 1556, 2, 32704),
    SN_LINK_MARK(1564),
    SN_LINK_SECTION_OFFSET(92, 1564, 2, 22588),
    SN_LINK_DELTA(1572, 2),
    SN_LINK_SECTION_OFFSET(92, 1572, 2, 31452),
    SN_LINK_DELTA(1580, 4),
    SN_LINK_SECTION_OFFSET(92, 1608, 2, 23832),
    SN_LINK_DELTA(1616, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 1618, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1622, 3, 4),
    },
    {
        SN_LINK_DELTA(1672, 9),
        SN_LINK_DELTA(1672, 2),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 1674, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1678, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 1722, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1726, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 1808, 2, 65820),
    },
    {
        SN_LINK_MARK(1820),
        SN_LINK_MARK(1836),
    },
    {
        SN_LINK_PATCH(96, 1866, 384),
        SN_LINK_PATCH(98, 1870, 384),
        SN_LINK_PATCH(92, 1880, 386),
    },
    SN_LINK_MARK(1888),
    SN_LINK_DELTA(1888, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 1930, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 1934, 3, 4),
    },
    SN_LINK_PATCH(92, 1980, 386),
    SN_LINK_DELTA(1988, 2),
    SN_LINK_SECTION_OFFSET(92, 1992, 2, 61412),
    SN_LINK_DELTA(2012, 7),
    {
        SN_LINK_SECTION_OFFSET(96, 2014, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2018, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2076, 2, 23672),
    },
    SN_LINK_DELTA(2084, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2086, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2090, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 2116, 2, 23600),
    },
    SN_LINK_DELTA(2124, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2126, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2130, 3, 4),
    },
    SN_LINK_MARK(2180),
    {
        SN_LINK_SECTION_OFFSET(96, 2182, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2186, 3, 4),
    },
    SN_LINK_MARK(2236),
    {
        SN_LINK_SECTION_OFFSET(96, 2238, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2242, 3, 4),
    },
    SN_LINK_MARK(2292),
    {
        SN_LINK_SECTION_OFFSET(96, 2294, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2298, 3, 4),
    },
    SN_LINK_MARK(2344),
    SN_LINK_SECTION_OFFSET(92, 2344, 2, 23664),
    SN_LINK_DELTA(2352, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2354, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2358, 3, 4),
    },
    SN_LINK_MARK(2408),
    {
        SN_LINK_SECTION_OFFSET(96, 2410, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2414, 3, 4),
    },
    SN_LINK_MARK(2464),
    {
        SN_LINK_SECTION_OFFSET(96, 2466, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2470, 3, 4),
    },
    SN_LINK_MARK(2520),
    {
        SN_LINK_SECTION_OFFSET(96, 2522, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2526, 3, 4),
    },
    SN_LINK_MARK(2576),
    SN_LINK_SECTION_OFFSET(92, 2576, 2, 23664),
    SN_LINK_DELTA(2584, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2586, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2590, 3, 4),
    },
    SN_LINK_MARK(2640),
    SN_LINK_SECTION_OFFSET(92, 2640, 2, 23664),
    SN_LINK_DELTA(2648, 2),
    SN_LINK_SECTION_OFFSET(92, 2648, 2, 23736),
    SN_LINK_DELTA(2656, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 2658, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2662, 3, 4),
    },
    SN_LINK_MARK(2712),
    SN_LINK_SECTION_OFFSET(92, 2712, 2, 23736),
    SN_LINK_DELTA(2720, 3),
    SN_LINK_SECTION_OFFSET(92, 2724, 2, 32704),
    SN_LINK_DELTA(2732, 18),
    SN_LINK_SECTION_OFFSET(92, 2732, 2, 23832),
    SN_LINK_DELTA(2740, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 2742, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2746, 3, 4),
    },
    SN_LINK_MARK(2796),
    SN_LINK_SECTION_OFFSET(92, 2800, 2, 32704),
    SN_LINK_MARK(2808),
    SN_LINK_SECTION_OFFSET(92, 2808, 2, 23832),
    SN_LINK_DELTA(2816, 2),
    SN_LINK_SECTION_OFFSET(92, 2816, 2, 31452),
    SN_LINK_DELTA(2824, 3),
    SN_LINK_SECTION_OFFSET(92, 2852, 2, 25024),
    SN_LINK_DELTA(2860, 4),
    SN_LINK_SECTION_OFFSET(92, 2864, 2, 47900),
    {
        SN_LINK_DELTA(2876, 2),
        SN_LINK_DELTA(2888, 2),
        SN_LINK_DELTA(2888, 5),
    },
    SN_LINK_MARK(2892),
    {
        SN_LINK_SECTION_OFFSET(96, 2894, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2898, 3, 4),
    },
    SN_LINK_MARK(2932),
    {
        SN_LINK_SECTION_OFFSET(96, 2934, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 2938, 3, 4),
    },
    SN_LINK_DELTA(2972, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3014, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3018, 3, 4),
    },
    SN_LINK_MARK(3064),
    {
        SN_LINK_SECTION_OFFSET(96, 3106, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3110, 3, 4),
    },
    SN_LINK_DELTA(3156, 2),
    SN_LINK_PATCH(92, 3168, 421),
    SN_LINK_DELTA(3176, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3178, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3182, 3, 4),
    },
    SN_LINK_DELTA(3232, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3234, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3238, 3, 4),
    },
    SN_LINK_DELTA(3320, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3322, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3326, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 3402, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3406, 3, 4),
    },
    SN_LINK_MARK(3456),
    SN_LINK_DELTA(3456, 3),
    SN_LINK_SECTION_OFFSET(92, 3460, 2, 61412),
    SN_LINK_DELTA(3480, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3482, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3486, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 3504, 2, 24676),
    },
    SN_LINK_DELTA(3512, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3514, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3518, 3, 4),
    },
    SN_LINK_MARK(3576),
    {
        SN_LINK_SECTION_OFFSET(92, 3580, 2, 67732),
        SN_LINK_SECTION_OFFSET(92, 3588, 2, 24668),
    },
    SN_LINK_DELTA(3596, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3598, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3602, 3, 4),
    },
    SN_LINK_MARK(3652),
    SN_LINK_SECTION_OFFSET(92, 3652, 2, 24740),
    SN_LINK_DELTA(3660, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3662, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3666, 3, 4),
    },
    SN_LINK_MARK(3716),
    SN_LINK_SECTION_OFFSET(92, 3716, 2, 24740),
    SN_LINK_DELTA(3724, 2),
    SN_LINK_SECTION_OFFSET(92, 3728, 2, 32704),
    SN_LINK_DELTA(3736, 2),
    SN_LINK_SECTION_OFFSET(92, 3736, 2, 25024),
    SN_LINK_DELTA(3744, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 3746, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3750, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 3768, 2, 24940),
    },
    SN_LINK_DELTA(3776, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3778, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3782, 3, 4),
    },
    SN_LINK_MARK(3840),
    {
        SN_LINK_SECTION_OFFSET(92, 3844, 2, 67732),
        SN_LINK_SECTION_OFFSET(92, 3852, 2, 24932),
    },
    SN_LINK_DELTA(3860, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 3862, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3866, 3, 4),
    },
    SN_LINK_MARK(3916),
    SN_LINK_SECTION_OFFSET(92, 3916, 2, 25004),
    SN_LINK_DELTA(3924, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 3926, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 3930, 3, 4),
    },
    SN_LINK_MARK(3980),
    SN_LINK_SECTION_OFFSET(92, 3980, 2, 25004),
    SN_LINK_DELTA(3988, 3),
    SN_LINK_SECTION_OFFSET(92, 3992, 2, 32704),
    SN_LINK_MARK(4000),
    SN_LINK_SECTION_OFFSET(92, 4000, 2, 25024),
    SN_LINK_DELTA(4008, 2),
    SN_LINK_SECTION_OFFSET(92, 4008, 2, 31452),
    SN_LINK_DELTA(4016, 3),
    SN_LINK_SECTION_OFFSET(92, 4032, 2, 26688),
    SN_LINK_DELTA(4040, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4042, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4046, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 4124, 2, 26668),
        SN_LINK_SECTION_OFFSET(92, 4156, 2, 26668),
    },
    SN_LINK_DELTA(4164, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4166, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4170, 3, 4),
    },
    SN_LINK_MARK(4220),
    SN_LINK_SECTION_OFFSET(92, 4220, 2, 26668),
    SN_LINK_DELTA(4228, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 4230, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4234, 3, 4),
    },
    SN_LINK_MARK(4284),
    SN_LINK_SECTION_OFFSET(92, 4284, 2, 63320),
    SN_LINK_MARK(4296),
    SN_LINK_DELTA(4308, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4310, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4314, 3, 4),
    },
    SN_LINK_MARK(4364),
    {
        SN_LINK_SECTION_OFFSET(96, 4366, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4370, 3, 4),
    },
    SN_LINK_MARK(4420),
    {
        SN_LINK_SECTION_OFFSET(96, 4422, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4426, 3, 4),
    },
    SN_LINK_MARK(4476),
    {
        SN_LINK_SECTION_OFFSET(96, 4478, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4482, 3, 4),
    },
    SN_LINK_MARK(4532),
    SN_LINK_SECTION_OFFSET(92, 4536, 2, 32704),
    SN_LINK_DELTA(4544, 2),
    SN_LINK_SECTION_OFFSET(92, 4544, 2, 26668),
    SN_LINK_DELTA(4552, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4554, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4558, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 4588, 2, 26056),
    },
    SN_LINK_DELTA(4596, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 4598, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4602, 3, 4),
    },
    SN_LINK_MARK(4652),
    SN_LINK_SECTION_OFFSET(92, 4652, 2, 63320),
    SN_LINK_MARK(4664),
    SN_LINK_DELTA(4676, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 4678, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4682, 3, 4),
    },
    SN_LINK_MARK(4732),
    {
        SN_LINK_SECTION_OFFSET(96, 4734, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4738, 3, 4),
    },
    SN_LINK_MARK(4788),
    {
        SN_LINK_SECTION_OFFSET(96, 4790, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4794, 3, 4),
    },
    SN_LINK_MARK(4844),
    {
        SN_LINK_SECTION_OFFSET(96, 4846, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4850, 3, 4),
    },
    SN_LINK_MARK(4900),
    SN_LINK_SECTION_OFFSET(92, 4904, 2, 32704),
    SN_LINK_DELTA(4912, 2),
    SN_LINK_SECTION_OFFSET(92, 4912, 2, 26056),
    SN_LINK_DELTA(4920, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 4922, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4926, 3, 4),
    },
    SN_LINK_MARK(4976),
    {
        SN_LINK_SECTION_OFFSET(96, 4978, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 4982, 3, 4),
    },
    SN_LINK_MARK(5032),
    SN_LINK_SECTION_OFFSET(92, 5032, 2, 26056),
    SN_LINK_DELTA(5040, 2),
    SN_LINK_SECTION_OFFSET(92, 5040, 2, 26668),
    SN_LINK_DELTA(5048, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 5050, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5054, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 5092, 2, 26660),
        SN_LINK_SECTION_OFFSET(92, 5112, 2, 26660),
    },
    SN_LINK_DELTA(5120, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 5122, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5126, 3, 4),
    },
    SN_LINK_MARK(5176),
    SN_LINK_SECTION_OFFSET(92, 5176, 2, 26660),
    SN_LINK_DELTA(5184, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 5186, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5190, 3, 4),
    },
    SN_LINK_MARK(5240),
    {
        SN_LINK_SECTION_OFFSET(96, 5242, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5246, 3, 4),
    },
    SN_LINK_MARK(5296),
    {
        SN_LINK_SECTION_OFFSET(96, 5298, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5302, 3, 4),
    },
    SN_LINK_MARK(5352),
    {
        SN_LINK_SECTION_OFFSET(96, 5354, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5358, 3, 4),
    },
    SN_LINK_MARK(5404),
    SN_LINK_SECTION_OFFSET(92, 5404, 2, 26660),
    SN_LINK_DELTA(5412, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 5414, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5418, 3, 4),
    },
    SN_LINK_MARK(5468),
    {
        SN_LINK_SECTION_OFFSET(96, 5470, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5474, 3, 4),
    },
    SN_LINK_MARK(5524),
    {
        SN_LINK_SECTION_OFFSET(96, 5526, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5530, 3, 4),
    },
    SN_LINK_MARK(5580),
    {
        SN_LINK_SECTION_OFFSET(96, 5582, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5586, 3, 4),
    },
    SN_LINK_MARK(5636),
    SN_LINK_SECTION_OFFSET(92, 5636, 2, 26660),
    SN_LINK_DELTA(5644, 3),
    SN_LINK_SECTION_OFFSET(92, 5644, 2, 26668),
    SN_LINK_DELTA(5652, 3),
    SN_LINK_SECTION_OFFSET(92, 5656, 2, 32704),
    SN_LINK_MARK(5664),
    SN_LINK_SECTION_OFFSET(92, 5664, 2, 27948),
    {
        SN_LINK_DELTA(5672, 3),
        SN_LINK_DELTA(5676, 2),
    },
    {
        SN_LINK_SECTION_OFFSET(92, 5716, 2, 26832),
        SN_LINK_SECTION_OFFSET(92, 5748, 2, 26832),
    },
    SN_LINK_DELTA(5756, 3),
    SN_LINK_MARK(5760),
    SN_LINK_SECTION_OFFSET(92, 5760, 2, 26880),
    SN_LINK_DELTA(5768, 3),
    SN_LINK_MARK(5776),
    SN_LINK_SECTION_OFFSET(92, 5776, 2, 26880),
    SN_LINK_DELTA(5784, 3),
    SN_LINK_MARK(5792),
    SN_LINK_SECTION_OFFSET(92, 5792, 2, 26880),
    SN_LINK_DELTA(5800, 3),
    SN_LINK_MARK(5808),
    SN_LINK_SECTION_OFFSET(92, 5808, 2, 26880),
    SN_LINK_DELTA(5816, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 5818, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 5822, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 5830, 1, 124),
        SN_LINK_SECTION_OFFSET(98, 5834, 1, 124),
    },
    SN_LINK_PATCH(92, 5836, 376),
    SN_LINK_MARK(5856),
    SN_LINK_SECTION_OFFSET(92, 5856, 2, 26880),
    SN_LINK_DELTA(5864, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 5866, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 5870, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 5948, 2, 27940),
        SN_LINK_SECTION_OFFSET(92, 5980, 2, 27940),
    },
    SN_LINK_DELTA(5988, 3),
    SN_LINK_SECTION_OFFSET(92, 5988, 2, 27940),
    SN_LINK_DELTA(5996, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 5998, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6002, 3, 4),
    },
    SN_LINK_DELTA(6076, 4),
    SN_LINK_SECTION_OFFSET(92, 6088, 2, 51348),
    SN_LINK_DELTA(6096, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 6098, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6102, 3, 4),
    },
    SN_LINK_MARK(6152),
    {
        SN_LINK_SECTION_OFFSET(96, 6154, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6158, 3, 4),
    },
    SN_LINK_MARK(6208),
    SN_LINK_SECTION_OFFSET(92, 6212, 2, 32704),
    SN_LINK_DELTA(6220, 2),
    SN_LINK_SECTION_OFFSET(92, 6220, 2, 27940),
    SN_LINK_DELTA(6228, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6230, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6234, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 6264, 2, 27652),
    },
    SN_LINK_DELTA(6272, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6274, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6278, 3, 4),
    },
    SN_LINK_DELTA(6352, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 6354, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6358, 3, 4),
    },
    SN_LINK_MARK(6408),
    {
        SN_LINK_SECTION_OFFSET(96, 6410, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6414, 3, 4),
    },
    SN_LINK_MARK(6464),
    SN_LINK_SECTION_OFFSET(92, 6468, 2, 32704),
    SN_LINK_DELTA(6476, 2),
    SN_LINK_SECTION_OFFSET(92, 6476, 2, 27652),
    SN_LINK_DELTA(6484, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6486, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6490, 3, 4),
    },
    SN_LINK_DELTA(6564, 5),
    SN_LINK_SECTION_OFFSET(92, 6576, 2, 51348),
    SN_LINK_DELTA(6584, 3),
    SN_LINK_SECTION_OFFSET(92, 6588, 2, 61064),
    SN_LINK_DELTA(6596, 3),
    SN_LINK_PATCH(92, 6596, 402),
    SN_LINK_MARK(6604),
    SN_LINK_SECTION_OFFSET(92, 6608, 2, 64660),
    SN_LINK_MARK(6616),
    SN_LINK_SECTION_OFFSET(92, 6620, 2, 31464),
    SN_LINK_DELTA(6628, 2),
    SN_LINK_SECTION_OFFSET(92, 6628, 2, 27652),
    SN_LINK_DELTA(6636, 2),
    SN_LINK_SECTION_OFFSET(92, 6636, 2, 27940),
    SN_LINK_DELTA(6644, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6646, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6650, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 6696, 2, 27720),
    },
    SN_LINK_DELTA(6704, 5),
    {
        SN_LINK_SECTION_OFFSET(96, 6706, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6710, 3, 4),
    },
    SN_LINK_DELTA(6784, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 6786, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6790, 3, 4),
    },
    SN_LINK_MARK(6840),
    {
        SN_LINK_SECTION_OFFSET(96, 6842, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 6846, 3, 4),
    },
    SN_LINK_MARK(6896),
    SN_LINK_SECTION_OFFSET(92, 6900, 2, 32704),
    SN_LINK_DELTA(6908, 2),
    SN_LINK_SECTION_OFFSET(92, 6908, 2, 27932),
    SN_LINK_DELTA(6916, 2),
    SN_LINK_SECTION_OFFSET(92, 6916, 2, 27940),
    SN_LINK_DELTA(6924, 2),
    SN_LINK_SECTION_OFFSET(92, 6924, 2, 27948),
    SN_LINK_DELTA(6932, 2),
    SN_LINK_SECTION_OFFSET(92, 6932, 2, 31452),
    SN_LINK_DELTA(6940, 208),
    SN_LINK_SECTION_OFFSET(92, 6940, 2, 31452),
    SN_LINK_DELTA(6948, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 6974, 1, 792),
        SN_LINK_SECTION_OFFSET(98, 6978, 1, 792),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(32),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 28072),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 28012),
        SN_LINK_SECTION_OFFSET(8, 8, 2, 28104),
        SN_LINK_SECTION_OFFSET(8, 12, 2, 28024),
        SN_LINK_SECTION_OFFSET(8, 16, 2, 28104),
        SN_LINK_SECTION_OFFSET(8, 20, 2, 28040),
        SN_LINK_SECTION_OFFSET(8, 24, 2, 28104),
        SN_LINK_SECTION_OFFSET(8, 28, 2, 28056),
    },
    SN_LINK_SECTION(2),
    SN_LINK_CODE(716),
};
typedef char pakAcceptFinishRecordsSize[(sizeof(g_pakAcceptFinishRecords) == 4834) ? 1 : -1];

struct {
    SnLinkDelta delta1;
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset1;
    SnLinkDelta delta2;
    SnLinkMark mark2;
    SnLinkSectionOffset sectionOffset2;
    SnLinkDelta delta3;
    SnLinkMark mark3;
    SnLinkSectionOffset sectionOffset3;
    SnLinkDelta delta4;
    SnLinkMark mark4;
    SnLinkSectionOffset sectionOffset4;
    SnLinkDelta delta5;
    SnLinkSectionOffset sectionOffset5;
    SnLinkMark mark5;
    SnLinkSectionOffset sectionOffset6;
    SnLinkMark mark6;
    SnLinkSectionOffset sectionOffset7;
    SnLinkDelta delta6;
    SnLinkSectionOffset sectionOffset8[3];
    SnLinkDelta delta7;
    SnLinkSectionOffset sectionOffset9;
    SnLinkDelta delta8;
    SnLinkSectionOffset sectionOffset10[4];
    SnLinkPatch patch1;
    SnLinkMark mark7;
    SnLinkSectionOffset sectionOffset11[4];
    SnLinkPatch patch2;
    SnLinkMark mark8;
    SnLinkPatch patch3;
    SnLinkDelta delta9;
    SnLinkSectionOffset sectionOffset12[4];
    SnLinkDelta delta10;
    SnLinkSectionOffset sectionOffset13[2];
    SnLinkDelta delta11;
    SnLinkSectionOffset sectionOffset14[2];
    SnLinkDelta delta12;
    SnLinkSectionOffset sectionOffset15;
    SnLinkDelta delta13;
    SnLinkSectionOffset sectionOffset16[2];
    SnLinkMark mark9;
    SnLinkSectionOffset sectionOffset17;
    SnLinkDelta delta14;
    SnLinkSectionOffset sectionOffset18;
    SnLinkDelta delta15;
    SnLinkSectionOffset sectionOffset19[2];
    SnLinkSection section1;
    SnLinkCode code1;
    u8 codeBytes1[32];
    SnLinkSectionOffset sectionOffset20[2];
    struct { SnLinkRelocation patch; u8 add; SnLinkReference section; u8 constant; SnLe16 low; u8 third; } partial;
} g_pakAcceptTailRecords __attribute__((aligned(1))) = {
    SN_LINK_DELTA(0, 3),
    SN_LINK_MARK(4),
    SN_LINK_SECTION_OFFSET(92, 4, 2, 28104),
    SN_LINK_DELTA(12, 3),
    SN_LINK_MARK(20),
    SN_LINK_SECTION_OFFSET(92, 20, 2, 28104),
    SN_LINK_DELTA(28, 3),
    SN_LINK_MARK(36),
    SN_LINK_SECTION_OFFSET(92, 36, 2, 28104),
    SN_LINK_DELTA(44, 3),
    SN_LINK_MARK(52),
    SN_LINK_SECTION_OFFSET(92, 52, 2, 28104),
    SN_LINK_DELTA(60, 3),
    SN_LINK_SECTION_OFFSET(92, 64, 2, 64660),
    SN_LINK_MARK(72),
    SN_LINK_SECTION_OFFSET(92, 76, 2, 31464),
    SN_LINK_MARK(84),
    SN_LINK_SECTION_OFFSET(92, 84, 2, 28104),
    SN_LINK_DELTA(92, 7),
    {
        SN_LINK_SECTION_OFFSET(96, 94, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 98, 3, 4),
        SN_LINK_SECTION_OFFSET(92, 152, 2, 51348),
    },
    SN_LINK_DELTA(160, 3),
    SN_LINK_SECTION_OFFSET(92, 164, 2, 61064),
    SN_LINK_DELTA(172, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 174, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 178, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 182, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 186, 3, 4),
    },
    SN_LINK_PATCH(92, 292, 381),
    SN_LINK_MARK(304),
    {
        SN_LINK_SECTION_OFFSET(96, 318, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 322, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 330, 1, 296),
        SN_LINK_SECTION_OFFSET(98, 334, 1, 296),
    },
    SN_LINK_PATCH(92, 336, 376),
    SN_LINK_MARK(356),
    SN_LINK_PATCH(92, 364, 383),
    SN_LINK_DELTA(372, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 374, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 378, 3, 4),
        SN_LINK_SECTION_OFFSET(96, 382, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 386, 3, 4),
    },
    SN_LINK_DELTA(488, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 490, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 494, 3, 4),
    },
    SN_LINK_DELTA(524, 4),
    {
        SN_LINK_SECTION_OFFSET(96, 526, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 530, 3, 4),
    },
    SN_LINK_DELTA(580, 2),
    SN_LINK_SECTION_OFFSET(92, 584, 2, 52984),
    SN_LINK_DELTA(592, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 594, 3, 4),
        SN_LINK_SECTION_OFFSET(98, 598, 3, 4),
    },
    SN_LINK_MARK(648),
    SN_LINK_SECTION_OFFSET(92, 652, 2, 32704),
    SN_LINK_DELTA(660, 8),
    SN_LINK_SECTION_OFFSET(92, 660, 2, 31452),
    SN_LINK_DELTA(668, 3),
    {
        SN_LINK_SECTION_OFFSET(96, 694, 1, 824),
        SN_LINK_SECTION_OFFSET(98, 698, 1, 824),
    },
    SN_LINK_SECTION(1),
    SN_LINK_CODE(32),
    { 0 },
    {
        SN_LINK_SECTION_OFFSET(8, 0, 2, 28788),
        SN_LINK_SECTION_OFFSET(8, 4, 2, 28728),
    },
    { SN_LINK_RELOCATION(8, 8), 44, { 4, SN_LE16(2) }, 0, SN_LE16(28820), 0 },
};
typedef char pakAcceptTailRecordsSize[(sizeof(g_pakAcceptTailRecords) == 626) ? 1 : -1];

struct {
    SnLinkDelta delta1[3];
    SnLinkSectionOffset sectionOffset1[15];
    SnLinkDelta delta2;
    SnLinkSection section1;
    SnLinkCode code1;
    char text1[81];
    SnLinkSection section2;
    SnLinkCode code2;
} g_pakProcedureRecords __attribute__((aligned(1))) = {
    {
        SN_LINK_DELTA(0, 5),
        SN_LINK_DELTA(0, 0),
        SN_LINK_DELTA(32, 14),
    },
    {
        SN_LINK_SECTION_OFFSET(96, 58, 3, 16),
        SN_LINK_SECTION_OFFSET(98, 66, 3, 16),
        SN_LINK_SECTION_OFFSET(92, 76, 2, 32536),
        SN_LINK_SECTION_OFFSET(96, 106, 3, 8),
        SN_LINK_SECTION_OFFSET(98, 114, 3, 8),
        SN_LINK_SECTION_OFFSET(96, 158, 3, 12),
        SN_LINK_SECTION_OFFSET(98, 166, 3, 12),
        SN_LINK_SECTION_OFFSET(96, 198, 3, 12),
        SN_LINK_SECTION_OFFSET(98, 206, 3, 12),
        SN_LINK_SECTION_OFFSET(92, 220, 2, 32516),
        SN_LINK_SECTION_OFFSET(96, 258, 3, 16),
        SN_LINK_SECTION_OFFSET(98, 266, 3, 16),
        SN_LINK_SECTION_OFFSET(92, 300, 2, 32548),
        SN_LINK_SECTION_OFFSET(92, 320, 2, 32244),
        SN_LINK_SECTION_OFFSET(92, 332, 2, 32548),
    },
    SN_LINK_DELTA(364, 0),
    SN_LINK_SECTION(1),
    SN_LINK_CODE(81),
    "anMode >= PAKINTERFACE_SCREENMODE_CREATE && anMode < PAKINTERFACE_SCREENMODE_END",
    SN_LINK_SECTION(2),
    SN_LINK_CODE(132),
};
typedef char pakProcedureRecordsSize[(sizeof(g_pakProcedureRecords) == 304) ? 1 : -1];

struct {
    SnLinkDelta delta1[2];
    SnLinkMark mark1;
    SnLinkSectionOffset sectionOffset1[5];
    SnLinkPatch patch1;
    SnLinkDelta delta2;
    SnLinkSectionOffset sectionOffset2[2];
    SnLinkMark mark2;
    SnLinkDelta delta3;
    SnLinkSection section1;
    SnLinkCode code1;
    char text1[138];
    SnLinkSection section2;
} g_pakInitialModeRecords __attribute__((aligned(1))) = {
    {
        SN_LINK_DELTA(0, 6),
        SN_LINK_DELTA(0, 0),
    },
    SN_LINK_MARK(20),
    {
        SN_LINK_SECTION_OFFSET(92, 48, 2, 32668),
        SN_LINK_SECTION_OFFSET(96, 58, 1, 0),
        SN_LINK_SECTION_OFFSET(98, 62, 1, 0),
        SN_LINK_SECTION_OFFSET(96, 70, 1, 856),
        SN_LINK_SECTION_OFFSET(98, 74, 1, 856),
    },
    SN_LINK_PATCH(92, 76, 376),
    SN_LINK_DELTA(96, 2),
    {
        SN_LINK_SECTION_OFFSET(96, 102, 3, 0),
        SN_LINK_SECTION_OFFSET(98, 106, 3, 0),
    },
    SN_LINK_MARK(108),
    SN_LINK_DELTA(132, 0),
    SN_LINK_SECTION(1),
    SN_LINK_CODE(138),
    "\0\0\0anUser >=0 && anUser < PAKINTERFACE_MAX_USERS\0\0\0pObject\0pTextObject != NULL\0pTextString\0[MODE]\0\0pObject->pChildren->Type == SM_OT_TEXT",
    SN_LINK_SECTION(2),
};
typedef char pakInitialModeRecordsSize[(sizeof(g_pakInitialModeRecords) == 267) ? 1 : -1];

struct {
    SnLinkCode code1;
} g_pakPlayerModeRecords __attribute__((aligned(1))) = {
    SN_LINK_CODE(452),
};
typedef char pakPlayerModeRecordsSize[(sizeof(g_pakPlayerModeRecords) == 3) ? 1 : -1];
#endif
