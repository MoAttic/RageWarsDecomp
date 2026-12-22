#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* French demo credits shared by the European images. */

const struct {
    char companyEnd[20];
    char copyright[20];
    char divisionEnd[32];
    char divisionStart[28];
    char studio[20];
    char developer[24];
} g_frenchStudioNotices = {
    "entertainment, inc.",
    "$ ~ 1998 acclaim",
    "d'acclaim entertainment, inc.",
    "acclaim est une division",
    "un studio acclaim.",
    "iguana entertainment,",
};

const struct {
    char prompt[36];
    char website[40];
    char lauraAndFriends[44];
    char mikeAndFriends[44];
    char machelle[20];
    char viper[16];
    char michael[16];
    char brett[12];
    char tom[12];
    char don[12];
    char casper[28];
    char echoFarm[28];
    char gina[16];
    char zach[16];
    char maxxBass[24];
    char sweetwater[28];
    char eventide[16];
    char partners[40];
    char casting[36];
    char satellite[36];
    char maria[16];
    char steveAndColleen[28];
    char danAndBarbara[28];
    char jane[32];
} g_frenchDemoAcknowledgments = {
    "APPUYEZ SUR N'IMPORTE QUELLE TOUCHE",
    "visit our website at www.acclaim.net",
    "laura alex eric teresa chet cat et jodie",
    "kt mike squeak droopy bill rob dan moogie",
    "machelle et vincent",
    "mmmmmmm. viper",
    "michael simmons",
    "brett gow",
    "tom bass",
    "don jackson",
    "casper field - fer hangin",
    "echo farm - fer da tunes",
    "gina nomellini",
    "the zachster",
    "maxxbass par ks waves",
    "jeffery green de sweetwater",
    "cj de eventide",
    "denise adams de acclaim partners inc",
    "mike pruitt de actors clearinghouse",
    "dave et matt de satellite studio",
    "maria paradiso",
    "steve et colleen dienstbier",
    "dan et barbara dienstbier",
    "jane broumley pour sa patience",
};

const struct {
    char craddock[24];
    char producer[40];
    char publisher[28];
    char audio[28];
} g_frenchProducerLines = {
    "ifs    james craddock",
    "producteur             douglas yellin",
    "pour acclaim entertainment",
    "                    du son",
};

const char g_frenchGraphicsLine[36] = "                    des graphismes";

const char g_frenchProductionLine[40] = "                    digital productions";

const char g_frenchDevelopmentFragment[16] = "loppement et de";

const struct {
    char headingEnd[12];
    char oblivion[32];
    char primagen[28];
    char adon[28];
    char turok[24];
    char voices[8];
    char randyBuck[12];
} g_frenchVoiceCast = {
    "entaires",
    "david dienstbier est oblivion",
    "ryan wickerham est primagen",
    "bernadette nason est adon",
    "dean seltzer est turok",
    "voix",
    "randy buck",
};
#endif
