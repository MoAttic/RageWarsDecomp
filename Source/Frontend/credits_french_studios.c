#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Earlier French credits. Some lines continue from surrounding asset sections. */

const struct {
    char titleEnd[12];
    char studio[36];
} g_frenchIguanaCredits = {
    "sident du",
    "                    iguana texas",
};

const char g_frenchPresidentTitleEnd[12] = "sident et";

const char g_frenchExecutiveTitleEnd[8] = "utif et";

const struct {
    char titleEnd[8];
    char studio[16];
    char justinWithers[16];
    char tomGerber[12];
    char russBrewer[12];
    char jasonBehr[12];
    char qualityLead[36];
    char testers[12];
    char gromitStubbington[20];
    char scottBrocker[16];
    char devinPrickrylMartin[24];
    char billJohnson[16];
    char tomByrne[12];
    char kathrynFeller[16];
    char toddLowe[12];
    char davidDienstbier[20];
    char joseBrown[12];
    char mauriceRipke[24];
    char ryanWickerham[16];
} g_frenchStudioCredits = {
    "sident",
    "studios acclaim",
    "justin withers",
    "tom gerber",
    "russ brewer",
    "jason behr",
    "todd dowd           responsable AQ",
    "testeurs",
    "gromit stubbington",
    "scott brocker",
    "devin prickryl-martin",
    "bill johnson",
    "tom byrne",
    "kathryn feller",
    "todd lowe",
    "david dienstbier",
    "jose brown",
    "maurice \"nando\" ripke",
    "ryan wickerham",
};

const char g_frenchWritingTitleEnd[8] = "ture de";

const struct {
    char titleEnd[12];
    char jasonCarpenter[16];
} g_frenchCarpenterCredits = {
    "mentaire",
    "jason carpenter",
};

const struct {
    char titleEnd[16];
    char joolsWatsham[16];
    char ryanTracy[12];
    char cyrusLum[12];
    char jimJung[12];
    char thomasColes[16];
    char stephenBroumley[20];
} g_frenchTurokTeamCredits = {
    "pe de turok 2!",
    "jools watsham",
    "ryan tracy",
    "cyrus lum",
    "jim jung",
    "thomas coles",
    "stephen broumley",
};

const struct {
    char titleEnd[12];
    char brianWatson[16];
    char mattParrish[16];
    char robCohen[12];
    char robBrannon[12];
} g_frenchAdditionalCredits = {
    "taire de",
    "brian watson",
    "matt parrish",
    "rob cohen",
    "rob brannon",
};

const struct {
    char titleEnd[12];
    char treZieman[32];
    char ryanTracy[32];
    char shaneTarrant[32];
    char andySchwalenberg[32];
    char marcSchaefgen[40];
    char derekRobinette[40];
    char gregOmelchuck[40];
    char darrenMitchel[28];
    char robbieMiller[32];
    char joeLee[32];
    char michaelJanke[40];
    char michaelHuey[32];
    char ianDunlop[36];
    char bruceCooner[36];
    char nigelCook[32];
    char austinAppleby[36];
    char visuals[28];
    char effectsLead[40];
    char leadArtist[40];
    char leadProgrammer[44];
    char leadDesigner[40];
    char projectLead[44];
} g_frenchDevelopmentCredits = {
    "mentaire de",
    "tre' zieman        graphismes",
    "ryan tracy         graphismes",
    "shane tarrant      animation",
    "andy schwalenberg  conception",
    "marc schaefgen     conception sonore",
    "derek robinette    graphismes/animation",
    "greg omelchuck     graphismes/animation",
    "darren mitchel     musique",
    "robbie miller      graphismes",
    "joe lee            graphismes",
    "michael janke      graphismes/animation",
    "michael huey       conception",
    "ian dunlop         programmation",
    "bruce cooner       programmation",
    "nigel cook         conception",
    "austin appleby     programmation",
    "                   visuels",
    "thomas coles       responsable effets",
    "alan johnson       graphiste principal",
    "stephen broumley   programmeur principal",
    "                   concepteur en chef",
    "david dienstbier   responsable de projet",
};
#endif
