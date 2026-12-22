#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* Credit lines are stored in reverse scroll order, including the column padding. */
const struct {
    struct {
        char controllerPak[16];
        u32 reserved;
        char accessingThe[16];
        char expansionPakFound[20];
        char pressAnyButton[20];
    } pak;
    struct {
        char website[40];
        char theirPatience[16];
        char pamTrumanAndTuckerFor[28];
        char thanksAndLilly[12];
        char jimDelbridgeHaileySebastian[36];
        char annaLangstonSimonSkedd[28];
        char ramiForTeachingMeAboutMonkeys[36];
        char angelaForWaitingUpForMeAt[40];
        char lorraineBrittanyAndKatie[32];
        char greyThanksKasTsBehrAndBen[36];
        char danHillAndFamily[20];
        char mikeMarques[16];
        char sheaMackinCadeKylanAndFamily[40];
        char halfOfHisTeam[20];
        char jeffEverettForLettingUsBorrow[36];
        char davidAndMattAtSatelliteStudio[36];
        char brotherBeFreeIMissYou[32];
        char drDonTHueyJrDC[36];
        char forLettingMeDoWhatILove[32];
        char marleneAndRaymondPaciniThanks[36];
        char damarisCocoAndSnikersToo[32];
        char jennyCowlishaw[16];
        char headingAdditionalSpecialThanksTo[40];
    } thanks;
    struct {
        char ofWhyWeWereNeverHome[28];
        char supportAndUnderstanding[28];
        char rageWarsTeamForTheir[28];
        char friendsAndFamilyOfThe[28];
        char thankYouToAllOfThe[24];
        char weWouldLikeToExtendASpecial[36];
        char specialThanks[40];
        char edFortune[12];
        char onlineEditor[16];
        char bobbySaha[12];
        char internetArchitect[20];
        char benFischbach[16];
        char srManagerAcclaimOnline[28];
        char michelleSeebach[20];
        char prManager[12];
        char jackScalici[16];
        char jpCarnovale[16];
        char marketingGameAnalyst[24];
        char donJackson[12];
        char marketingProductManager[28];
        char ulisesBatalla[16];
        char chrisFrisone[16];
        char mikeSterzel[16];
        char chrisZino[12];
        char technicians[12];
        char anthonyGentile[16];
        char turnoverTechnician[20];
        char chrisMaher[12];
        char turnoverCoordinator[24];
        char maxImas[12];
        char lloydThompson[16];
        char markBerkowitz[16];
        char jayCapozello[16];
        char djPeluso[12];
        char paulJohnson[16];
        char joeCarbone[12];
        char mauricePhilips[16];
        char scottSnopowski[16];
        char lucAngrandIi[16];
        char brhettHohwald[16];
        char danBadilla[12];
        char joshuaRogers[16];
        char paulDicarlo[16];
        char jonNicolai[12];
        char chrisRappo[12];
        char projectLeads[16];
        char mattCanonico[16];
        char markGarone[12];
        char leadAnalysts[16];
        char mikePatterson[16];
        char brianRegan[12];
        char seniorLeadAnalyst[20];
        char jeffRosa[12];
        char daleTaylor[12];
        char qaSupervisor[16];
        char carolCaracciolo[20];
        char billDickson[16];
        char manualSupportManager[24];
        char nicoleRuisi[16];
        char kathleenByrne[16];
        char projectTracking[20];
        char jamesDaly[12];
        char producer[12];
        char nyProductDevelopment[44];
        char headingAcclaimEntertainmentInc[44];
    } publishing;
    struct {
        char publisherCredits[48];
        char darrenStubbington[20];
        char executiveVpOfAcclaimStudios[32];
        char craigGalley[16];
        char vpOfTechnology[20];
        char cyrusLum[12];
        char vpOfDigitalProductions[28];
        char nigelCook[12];
        char vpOfProductDevelopmentAndDesign[40];
        char headingGlobalDirectors[40];
    } globalDirectors;
    struct {
        char alanJohnson[16];
        char directorOfDigitalProductions[32];
        char audioManager[16];
        char creativeDirector[20];
        char malcolmCrummack[20];
        char directorOfProductDevelopment[32];
        char stevenBroumley[16];
        char technicalDirector[20];
        char russellByrd[16];
        char gmOfAcclaimStudiosAustin[32];
        char headingAcclaimStudiosAustinDirectors[44];
    } austinDirectors;
    struct {
        char marcSchaefgenLordOfTheDead[36];
        char titosMenchacaTalSet[28];
        char dougForrestBastille[24];
        char joseBrownOblivionGuardian[36];
        char davidDienstbierCampaigner[32];
        char davidKrauseFirebornDinosoids[36];
        char jessicaRobertsonSyra[28];
        char toddLowePurlin[20];
        char bernadetteNasonAdon[24];
        char travisDavisTurok[24];
        char headingCharacterVoices[40];
    } voices;
    struct {
        char justinWithers[16];
        char shaneTate[12];
        char jimStrong[12];
        char brandonRowlett[16];
        char markRichards[16];
        char chrisKendall[16];
        char jerremyArnston[16];
        char testers[44];
        char russBrewer[12];
        char projectLead[16];
        char toddDowd[12];
        char qaManager[12];
        char headingAustinQa[40];
    } austinQA;
    struct {
        char johnHenke[12];
        char marcSchaefgen[16];
        char darrenMitchell[16];
        char soundDesign[40];
        char beyBickerton[16];
        char davidDienstbier[20];
        char headingAdditionalDesign[44];
    } additionalDesign;
    struct {
        char brianWatson[16];
        char davidSmith[12];
        char andyOneil[12];
        char stevanHird[12];
        char steveBroumley[16];
        char headingAdditionalProgramming[44];
    } additionalProgramming;
    struct {
        char digitalImagingGroup[24];
        char ryanTracy[12];
        char alexOmlansky[16];
        char peterFranco[16];
        char scottBrocker[16];
        char headingAdditionalArt[40];
    } additionalArt;
    struct {
        char robWhitakerDigitalProductions[36];
        char robertWilsherDigitalProductions[40];
        char jeffSheltonDesign[24];
        char robbieMillerDigitalProductions[36];
        char paulMastersProgramming[28];
        char bradMarquesDigitalProductions[36];
        char marcMackinDigitalProductions[36];
        char trevorLemoineDigitalProductions[40];
        char mattKyleProgramming[24];
        char michaelHueyDesign[24];
        char neillGlancyDesign[24];
        char michaelFongDigitalProductions[36];
        char jimCowlishawProgramming[28];
        char bruceCoonerProgramming[28];
        char jasonBehrDesign[20];
        char michaelDaubert[16];
        char leadArtist[12];
        char franciscoJavierLafuente[28];
        char leadProgrammer[16];
        char markPacini[12];
        char projectManager[16];
        char rageWarsTeam[44];
    } team;
} g_englishPakAndCredits = {
    {
        "controller pak",
        0,
        "accessing the",
        "EXPANSION PAK FOUND",
        "PRESS ANY BUTTON",
    },
    {
        "VISIT OUR WEBSITE AT WWW.ACCLAIM.NET",
        "THEIR PATIENCE",
        "PAM, TRUMAN AND TUCKER FOR",
        "AND LILLY",
        "JIM DELBRIDGE, HAILEY, SEBASTIAN",
        "ANNA LANGSTON, SIMON SKEDD,",
        "RAMI FOR TEACHING ME ABOUT MONKEYS",
        "ANGELA FOR WAITING UP FOR ME AT NIGHT",
        "LORRAINE, BRITTANY AND KATIE",
        "GREY THANKS KAS, TS BEHR, AND BEN",
        "DAN HILL AND FAMILY",
        "MIKE MARQUES",
        "SHEA MACKIN, CADE, KYLAN, AND FAMILY",
        "HALF OF HIS TEAM",
        "JEFF EVERETT FOR LETTING US BORROW",
        "DAVID AND MATT AT SATELLITE STUDIO",
        "BROTHER. BE FREE. I MISS YOU.",
        "DR. DON T. HUEY, JR., D.C. - MY BIG",
        "FOR LETTING ME DO WHAT I LOVE!",
        "MARLENE AND RAYMOND PACINI - THANKS",
        "DAMARIS (COCO AND SNIKERS TOO!)",
        "JENNY COWLISHAW",
        "           ADDITIONAL SPECIAL THANKS TO",
    },
    {
        "OF WHY WE WERE NEVER HOME.",
        "SUPPORT AND UNDERSTANDING",
        "RAGE WARS TEAM FOR THEIR",
        "FRIENDS AND FAMILY OF THE",
        "THANK YOU TO ALL OF THE",
        "WE WOULD LIKE TO EXTEND A SPECIAL",
        "                      SPECIAL THANKS",
        "ED FORTUNE",
        "ONLINE EDITOR",
        "BOBBY SAHA",
        "INTERNET ARCHITECT",
        "BEN FISCHBACH",
        "SR. MANAGER ACCLAIM ONLINE",
        "MICHELLE SEEBACH",
        "PR MANAGER",
        "JACK SCALICI",
        "JP CARNOVALE",
        "MARKETING GAME ANALYST",
        "DON JACKSON",
        "MARKETING PRODUCT MANAGER",
        "ULISES BATALLA",
        "CHRIS FRISONE",
        "MIKE STERZEL",
        "CHRIS ZINO",
        "TECHNICIANS",
        "ANTHONY GENTILE",
        "TURNOVER TECHNICIAN",
        "CHRIS MAHER",
        "TURNOVER COORDINATOR",
        "MAX IMAS",
        "LLOYD THOMPSON",
        "MARK BERKOWITZ",
        "JAY CAPOZELLO",
        "DJ PELUSO",
        "PAUL JOHNSON",
        "JOE CARBONE",
        "MAURICE PHILIPS",
        "SCOTT SNOPOWSKI",
        "LUC ANGRAND II",
        "BRHETT HOHWALD",
        "DAN BADILLA",
        "JOSHUA ROGERS",
        "PAUL DICARLO",
        "JON NICOLAI",
        "CHRIS RAPPO",
        "PROJECT LEADS",
        "MATT CANONICO",
        "MARK GARONE",
        "LEAD ANALYSTS",
        "MIKE PATTERSON",
        "BRIAN REGAN",
        "SENIOR LEAD ANALYST",
        "JEFF ROSA",
        "DALE TAYLOR",
        "QA SUPERVISOR",
        "CAROL CARACCIOLO",
        "BILL DICKSON",
        "MANUAL SUPPORT MANAGER",
        "NICOLE RUISI",
        "KATHLEEN BYRNE",
        "PROJECT TRACKING",
        "JAMES DALY",
        "PRODUCER",
        "                  NY PRODUCT DEVELOPMENT",
        "                ACCLAIM ENTERTAINMENT INC.",
    },
    {
        "                           PUBLISHER CREDITS",
        "DARREN STUBBINGTON",
        "EXECUTIVE VP OF ACCLAIM STUDIOS",
        "CRAIG GALLEY",
        "VP OF TECHNOLOGY",
        "CYRUS LUM",
        "VP OF DIGITAL PRODUCTIONS",
        "NIGEL COOK",
        "VP OF PRODUCT DEVELOPMENT AND DESIGN",
        "                       GLOBAL DIRECTORS",
    },
    {
        "ALAN JOHNSON",
        "DIRECTOR OF DIGITAL PRODUCTIONS",
        "AUDIO MANAGER",
        "CREATIVE DIRECTOR",
        "MALCOLM CRUMMACK",
        "DIRECTOR OF PRODUCT DEVELOPMENT",
        "STEVEN BROUMLEY",
        "TECHNICAL DIRECTOR",
        "RUSSELL BYRD",
        "GM OF ACCLAIM STUDIOS AUSTIN",
        "        ACCLAIM STUDIOS AUSTIN DIRECTORS",
    },
    {
        "MARC SCHAEFGEN - LORD OF THE DEAD",
        "TITOS MENCHACA - TAL SET",
        "DOUG FORREST - BASTILLE",
        "JOSE BROWN - OBLIVION / GUARDIAN",
        "DAVID DIENSTBIER - CAMPAIGNER",
        "DAVID KRAUSE - FIREBORN / DINOSOIDS",
        "JESSICA ROBERTSON - SYRA",
        "TODD LOWE - PURLIN",
        "BERNADETTE NASON - ADON",
        "TRAVIS DAVIS - TUROK",
        "                       CHARACTER VOICES",
    },
    {
        "JUSTIN WITHERS",
        "SHANE TATE",
        "JIM STRONG",
        "BRANDON ROWLETT",
        "MARK RICHARDS",
        "CHRIS KENDALL",
        "JERREMY ARNSTON",
        "                                   TESTERS",
        "RUSS BREWER",
        "PROJECT LEAD",
        "TODD DOWD",
        "QA MANAGER",
        "                           AUSTIN QA",
    },
    {
        "JOHN HENKE",
        "MARC SCHAEFGEN",
        "DARREN MITCHELL",
        "                           SOUND DESIGN",
        "BEY BICKERTON",
        "DAVID DIENSTBIER",
        "                       ADDITIONAL DESIGN",
    },
    {
        "BRIAN WATSON",
        "DAVID SMITH",
        "ANDY ONEIL",
        "STEVAN HIRD",
        "STEVE BROUMLEY",
        "                   ADDITIONAL PROGRAMMING",
    },
    {
        "DIGITAL IMAGING GROUP",
        "RYAN TRACY",
        "ALEX OMLANSKY",
        "PETER FRANCO",
        "SCOTT BROCKER",
        "                         ADDITIONAL ART",
    },
    {
        "ROB WHITAKER - DIGITAL PRODUCTIONS",
        "ROBERT WILSHER - DIGITAL PRODUCTIONS",
        "JEFF SHELTON - DESIGN",
        "ROBBIE MILLER - DIGITAL PRODUCTIONS",
        "PAUL MASTERS - PROGRAMMING",
        "BRAD MARQUES - DIGITAL PRODUCTIONS",
        "MARC MACKIN - DIGITAL PRODUCTIONS",
        "TREVOR LEMOINE - DIGITAL PRODUCTIONS",
        "MATT KYLE - PROGRAMMING",
        "MICHAEL HUEY - DESIGN",
        "NEILL GLANCY - DESIGN",
        "MICHAEL FONG - DIGITAL PRODUCTIONS",
        "JIM COWLISHAW - PROGRAMMING",
        "BRUCE COONER - PROGRAMMING",
        "JASON BEHR - DESIGN",
        "MICHAEL DAUBERT",
        "LEAD ARTIST",
        "FRANCISCO JAVIER LAFUENTE",
        "LEAD PROGRAMMER",
        "MARK PACINI",
        "PROJECT MANAGER",
        "                           RAGE WARS TEAM",
    },
};

const struct {
    char frenchTeamEnd[12];
    char italianAccess[12];
    char italianExpansion[24];
    char italianPrompt[20];
    char spanishAccess[16];
    char spanishExpansion[28];
    char spanishPromptStart[8];
} g_localizedPakMessages = {
    "ipe turok 2",
    "accesso al",
    "EXPANSION PAK TROVATO",
    "PREMI UN BOTTONE",
    "accediendo al",
    "EXPANSION PAK ENCONTRADO",
    "PULSA UN",
};
#endif

#if defined(VERSION_EU)
const char g_frenchDeletedGameText[28] = "DE CE JEU ONT \311T\311 SUPPRIM\311S";
#endif
