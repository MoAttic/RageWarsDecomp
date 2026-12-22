#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier French credits. Some lines continue from surrounding asset sections. */

const char g_frenchCreditsOpeningEnd[8] = "s au";

const char g_frenchCreditsLicenceText[32] = "publi\351 sous licence nintendo";

const struct {
    char rights[32];
    char trademark[32];
} g_frenchPublisherCredits = {
    "d'acclaim tous droits r\351serv\351s.",
    "acclaim est une marque d\351pos\351e",
};

const char g_frenchDevelopedBy[16] = "d\351velopp\351 par";

const char g_frenchRightsNotice[24] = "tous droits r\351serv\351s.";

const struct {
    char ulisesBatalla[40];
    char robertCoffey[40];
    char leighBusch[36];
    char chrisMaher[36];
    char chrisFrisone[40];
    char technicians[36];
    char coordinator[40];
    char johnZigmont[36];
} g_frenchTechnicianCredits = {
    "                       ulises batalla",
    "                       robert coffey",
    "                       leigh busch",
    "                       chris maher",
    "                       chris frisone",
    "techniciens            andy skalka",
    "coordinateur rotation  brian lauther",
    "                       john zigmont",
};

const struct {
    char davePollick[20];
    char andrewFullaytor[40];
    char supervisors[36];
    char director[36];
    char kristianTelschow[44];
    char daveWolowitz[40];
    char chrisPope[36];
    char dianaWu[32];
    char danBadilla[36];
    char seanSharpe[36];
    char chrisRappo[36];
    char jeremyPope[36];
    char paulDicarlo[36];
    char testers[40];
    char mikeSterzel[36];
    char gameAnalysts[36];
    char mattCanonico[40];
    char leadAnalysts[36];
    char michaelPatterson[44];
} g_frenchSupervisionCredits = {
    "utifs  dave pollick",
    "                       andrew fullaytor",
    "superviseurs           kevin denehy",
    "directeur tsg          harry reimer",
    "                       kristian telschow",
    "                       dave wolowitz",
    "                       w.chris pope",
    "                       diana wu",
    "                       dan badilla",
    "                       sean sharpe",
    "                       chris rappo",
    "                       jeremy pope",
    "                       paul dicarlo",
    "testeurs AQ            david campbell",
    "                       mike sterzel",
    "analystes de jeu       ray yeomans",
    "                       matt canonico",
    "analystes en chef      brian regan",
    "                       michael patterson",
};

const struct {
    char titleEnd[8];
    char technology[36];
} g_frenchTechnologyCredits = {
    "sident",
    "                    de la technique",
};

const struct {
    char titleEnd[8];
    char product[28];
    char design[40];
} g_frenchDesignCredits = {
    "sident",
    "                    produit",
    "                    la conception du",
};
#endif
