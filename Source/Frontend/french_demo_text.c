#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* French promotion text. Adjacent asset sections contain the start
 * of SORTIE, the start of NOEL and the first letters of UN MODE. */
const char g_frenchReleaseLabelEnd[4] = "IE :";

const struct {
    char dateEnd[8];
    char title[28];
    char players[32];
} g_frenchReleaseDetails = {
    "\313L 1998",
    "TUROK 2 :  SEEDS OF EVIL",
    "POUR UN MAXIMUM DE 4 JOUEURS",
};

const struct {
    char deathmatchEnd[20];
    char bosses[24];
    char enemies[24];
    char worlds[20];
    char weapons[24];
    char fullVersion[32];
    char adults[28];
    char title[24];
    char noticeStart[8];
} g_frenchFeatures = {
    "ODE MATCH \300 MORT",
    "DES BOSS INCROYABLES",
    "30 ENNEMIS TERRIFIANTS",
    "6 MONDES MASSIFS",
    "24 ARMES DE DESTRUCTION",
    "LA VERSION COMPL\310TE COMPREND : ",
    "EST UN JEU POUR ADULTES.",
    "TUROK 2 - SEEDS OF EVIL",
    "DE CETTE",
};

const struct {
    char demonstration[16];
#if defined(VERSION_EU_X)
    char removalStart[8];
#endif
} g_frenchDemoNotice = {
    "D\311MONSTRATION.",
#if defined(VERSION_EU_X)
    "DE CE JE",
#endif
};

const struct {
#if defined(VERSION_EU_X)
    char removalEnd[12];
#endif
    char violence[32];
} g_frenchContentNotice = {
#if defined(VERSION_EU_X)
    "\311 SUPPRIM\311S",
#endif
    "LES ASPECTS LES PLUS VIOLENTS",
};
#endif

#if defined(VERSION_EU)
const char g_frenchCreditSpace[4] = " ";
#endif
