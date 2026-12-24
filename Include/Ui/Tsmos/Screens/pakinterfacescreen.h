#ifndef UI_TSMOS_SCREENS_PAKINTERFACESCREEN_H
#define UI_TSMOS_SCREENS_PAKINTERFACESCREEN_H
#include "Frontend/frontend.h"
#include "Common/sharedplayer.h"
#include "Ui/smsmngr_initializescreenmanager.h"
#include "types.h"
struct EngineApp;
struct PAKDialogHandler;
struct PAKGlobalPlayer;
struct PAKInterfaceScreen;
struct PAKLabel;
struct PAKListItem;
struct PAKUserWidget;
struct Pulse;
struct Screen;
struct Widget;
/* The PAK interface screen (frontend "PAKInterface"): a header, then four per-user records
   (m_PAKInterfacePlayer[anUser]), each holding four 400-byte player records and the name being typed.
   Only the fields the ROM code reads are named; the rest is padding of the measured size. */
/* Stops the game after a failed assertion by writing to address 0, the way the original asserts do. */
#define HaltAfterFailedAssert() (*(char *)0 = 0)
/* Views the panel of player index through a type whose field offsets are counted from the start of the controller block
   (so the view of panel 0 starts at the block itself and each further panel is one panel size on). */
#define PAK_PANEL_VIEW(type, index) ((type *)((u8 *)g_pakProfileScreenState + (index) * sizeof(PakProfilePanelState)))
#define PAK_USERS 4
#define PAK_PLAYER_RECORD_SIZE 400
#define PAK_NAME_LENGTH 8
/**
 * One character slot of a player name.
 * @behavior Holds a typed letter and its display attribute, which the name entry controls step through.
 */
typedef struct PAKNameChar {
    u8 ch; /* character code */
    u8 attr; /* display attribute, cleared when name entry starts */
} PAKNameChar;
/**
 * A global player record: a saved profile, with the fields the pak screen uses under its own names.
 * @behavior Stands for one joined player and is copied between the pak middle list and the live player slots by the pak screen.
 */
typedef struct PAKGlobalPlayer {
    union {
        Profile m_Profile; /* the whole 400-byte saved profile */
        struct {
            u8 m_Name[8]; /* player name, zero terminated when shorter */
            s32 m_Marker; /* random tag of the pak that owns the record */
            s8 m_Slot; /* middle list position on that pak */
            s8 m_User; /* controller that joined, -1 when empty */
            s8 m_Quick; /* 1 for a quick play player */
        };
    };
} PAKGlobalPlayer;
/* A widget of the screen's user list: the display-list node with the item it draws, its alpha, its x and width, and the previous and next widget. */
struct PAKListItem;
/**
 * A widget of one user's list.
 * @behavior Links a display node to the list item it draws, so panels can change its alpha and neighbours.
 */
typedef struct PAKUserWidget {
    struct PAKUserWidget *m_pParent; /* 0x00: enclosing widget */
    struct PAKUserWidget *m_pSibling; /* 0x04: next widget of the same parent */
    struct PAKListItem *m_pItem; /* 0x08: first child, the item drawn */
    s16 m_Id; /* 0x0C: resource id */
    u16 m_Type; /* 0x0E: widget class */
    u8 m_Alpha; /* 0x10: opacity, 0 to 255 */
    u16 m_Flags; /* 0x12: state bits */
    u16 m_X; /* 0x14: left edge */
    s16 m_Y; /* 0x16: top edge */
    s16 m_Width; /* 0x18: horizontal size */
    s16 m_Height; /* 0x1A: vertical size */
    s16 m_OffsetX; /* 0x1C: horizontal draw shift */
    s16 m_OffsetY; /* 0x1E: vertical draw shift */
    f32 m_ScaleX; /* 0x20: horizontal scale */
    f32 m_ScaleY; /* 0x24: vertical scale */
    s32 m_Scaled; /* 0x28: non-zero applies the scale */
    struct PAKUserWidget *m_pPrev; /* 0x2C: widget focused on the previous direction */
    struct PAKUserWidget *m_pNext; /* 0x30: widget focused on the next direction */
    void *m_pThirdLink; /* 0x34: third navigation link */
    char *m_pText; /* 0x38: fourth link, the text of a label */
} PAKUserWidget;
/* One row of the Controller Pak management list: the line shown, the note name and the pages it takes. */
#define PAK_NOTE_ROWS 16
#define PAK_PLAYER(user) (g_pakInterfaceScreen->m_PAKInterfacePlayer[user])
/**
 * One row of the Controller Pak note list.
 * @behavior Holds the text of a pak note line with its name and page count, which the management list shows.
 */
typedef struct PAKNoteRow {
    char m_Line[40]; /* formatted list line */
    char m_Name[20]; /* note name */
    char m_Size[10]; /* pages the note takes, as text */
} PAKNoteRow;
/* A name-entry character widget of the display list: the label holding the typed character, its flags and the next widget. */
/**
 * A name entry character widget.
 * @behavior Chains the labels that show a typed name, so name entry can change one letter at a time.
 */
typedef struct PAKNameWidget {
    struct PAKNameWidget *m_pParent; /* 0x00: enclosing widget */
    struct PAKNameWidget *m_pSibling; /* 0x04: next widget of the same parent */
    struct PAKLabel *m_pLabel; /* 0x08: first child, the label with the typed character */
    s16 m_Id; /* 0x0C: resource id */
    u16 m_Type; /* 0x0E: widget class */
    u8 m_Alpha; /* 0x10: opacity, 0 to 255 */
    u16 m_Flags; /* 0x12: state bits */
    s16 m_X; /* 0x14: left edge */
    s16 m_Y; /* 0x16: top edge */
    s16 m_Width; /* 0x18: horizontal size */
    s16 m_Height; /* 0x1A: vertical size */
    s16 m_OffsetX; /* 0x1C: horizontal draw shift */
    s16 m_OffsetY; /* 0x1E: vertical draw shift */
    f32 m_ScaleX; /* 0x20: horizontal scale */
    f32 m_ScaleY; /* 0x24: vertical scale */
    s32 m_Scaled; /* 0x28: non-zero applies the scale */
    void *m_pLinks[3]; /* 0x2C: navigation links */
    struct PAKNameWidget *m_pNext; /* 0x38: next character widget */
} PAKNameWidget;
/* A list row widget; only its alpha byte and its text pointer are used. */
/**
 * A list row label.
 * @behavior Exposes the alpha and text of a row so the pak screen can pulse it and set its words.
 */
typedef struct PAKLabel {
    u8 m_BeforeAlpha[16]; /* widget head: links, id and class */
    u8 m_Alpha; /* opacity, 0 to 255 */
    u8 m_BeforeText[56 - 17]; /* flags, geometry and navigation links */
    char *m_pText; /* text shown */
} PAKLabel;
/**
 * The pak screen state of one user.
 * @behavior Tracks which panel state a user is in, along with that user's widgets, selection and pak marker, and drives what the panel shows.
 */
typedef struct PAKInterfacePlayer {
    s32 m_State; /* panel state that drives what the panel shows */
    s32 m_Mode; /* sub screen whose controls are active */
    s32 m_Step; /* follow up step of the current state */
    struct PAKUserWidget *m_pWidget; /* widget group of the current state */
    struct PAKUserWidget *m_pObject; /* root widget of this user's panel */
    s32 m_Panel; /* ticks left after a panel change, -1 when idle */
    PAKGlobalPlayer m_MiddleRecords[PAK_USERS]; /* players stored on this user's pak */
    PAKNoteRow m_Notes[PAK_NOTE_ROWS]; /* note list of the pak management view */
    char m_SpareText[2754 - 1624 - PAK_NOTE_ROWS * 70]; /* text buffer that is only cleared */
    char m_BlocksText[10]; /* blocks needed, as text */
    char m_PagesFreeText[12]; /* free pages, as text */
    s32 m_ListCursor; /* selected note row, 0 to 15 */
    s32 m_ListTop; /* first note row shown, 0 to 13 */
    struct PAKLabel *m_ListRows[3]; /* the three visible note labels */
    s32 m_QuickRecord; /* middle record picked for joining */
    s32 m_RecordState[PAK_USERS]; /* 0 already joined, 1 selectable, 2 empty */
    struct PAKUserWidget *m_pSlotObject[PAK_USERS]; /* widget of each middle record */
    u8 pad0B10[0xB28 - 0xB10]; /* never read or written except when the record is cleared */
    s32 m_SelectedRecord; /* global slot chosen for this user, -1 for none */
    s32 m_EditRecord; /* middle record being created or renamed */
    s32 m_NameTarget; /* what name entry creates, 1 needs a free pak record */
    PAKNameChar m_Name[PAK_NAME_LENGTH]; /* name being typed */
    s32 m_NameCursor; /* character position being edited */
    s32 m_NameRepeatDirection; /* held character step: 0 down, 1 up, 2 idle */
    s32 m_NameRepeatTicks; /* ticks held; stepping repeats from 6 */
    char m_ModeText[2916 - 2896]; /* title text with the mode name filled in */
    s32 m_Marker; /* random tag that identifies this user's pak */
} PAKInterfacePlayer;
/* One of the four slots: which user list and which of its four middle records hold the slot's player (-1 for none). */
/**
 * One player slot of the pak screen.
 * @behavior Records which user list and middle record supply the slot's player, or none.
 */
typedef struct PAKSlotState {
    s32 m_User; /* user list that supplies the player */
    s32 m_Record; /* middle record in that list */
    s32 m_State; /* 0 when the slot is free */
} PAKSlotState;
/* What the Controller Pak holds for one user: the four middle-list player records, then the marker and a checksum. */
#define PAK_SAVE_DATA_SIZE 1600
#define PAK_CHECKSUM_SEED 7
/**
 * The save block written to a Controller Pak.
 * @behavior Packs the four player records of a user with a marker and checksum, which a load accepts only when the checksum holds.
 */
typedef struct PAKSaveBlock {
    PAKGlobalPlayer m_Records[PAK_USERS]; /* the middle list players */
    s32 m_Marker; /* tag of the owning pak */
    s32 m_Checksum; /* checksum that a load MUST verify */
} PAKSaveBlock;
/**
 * A word that is also readable as a halfword.
 * @behavior Lets a packed event value be read whole or by its low half, as the name entry handlers do.
 */
typedef union PAKStepWord {
    s32 m_Word; /* whole value */
    struct {
        u16 m_High; /* high half */
        u16 m_Half; /* low half */
    } m_Parts; /* the word as two halves */
} PAKStepWord;

/**
 * The whole pak interface screen.
 * @behavior Owns the per user states, slots, lists and exit target of the screen from its creation until it is destroyed.
 */
typedef struct PAKInterfaceScreen {
    void *m_pDisplayList; /* widget tree of the screen */
    void *m_pUserList; /* multi user focus context */
    u8 m_Wipe[28]; /* screen wipe transition record */
    void *m_pFlicker; /* flicker effect */
    struct PAKUserWidget *m_pFlickerWidget; /* widget the flicker drives */
    s32 m_UserBusy[PAK_USERS]; /* per user tick count that phases the pulsing text */
    struct PAKUserWidget *m_pBarA; /* first exit bar */
    PAKStepWord m_BarStepA; /* width step of the first bar */
    struct PAKUserWidget *m_pBarB; /* second exit bar */
    PAKStepWord m_BarStepB; /* width step of the second bar */
    s32 m_ExitPhase; /* phase of the exit animation */
    s32 m_ExitStep; /* ticks or steps left in the phase */
    s32 m_Mode; /* screen mode */
    PAKInterfacePlayer m_PAKInterfacePlayer[PAK_USERS]; /* state of each controller's panel */
    PAKSlotState m_Slot[PAK_USERS]; /* the four player slots */
    PAKSaveBlock m_SaveBlock; /* staging block for pak reads and writes */
    s32 m_ExitTarget; /* screen to open on exit */
} PAKInterfaceScreen;
#define PAKINTERFACE_MAX_USERS PAK_USERS
extern struct PAKInterfaceScreen *g_pakInterfaceScreen;
extern s32 PAKInterface_OnInitialUpdate(s32 a, s32 b, s32 c, s32 d);
extern s32 PAKInterface_OnDestroy(s32 a, s32 b, s32 c, s32 d);
extern s32 PAKInterface_OnButtonUp(s32 a, s32 b, s32 c, s32 d);
extern s32 PAKInterface_OnRight(s32 a, s32 b, s32 c, s32 d);
extern struct PAKGlobalPlayer g_pakGlobalPlayers[PAK_USERS];
/* Per-global-player update flags, 150 bytes apart: the active flag at +0, the pending flag at +25. */
#define PAK_UPDATE_INFO_SIZE 150
#define PAK_UPDATE_ACTIVE 0
#define PAK_UPDATE_PENDING 25
#define PAK_UPDATE_START_PRESSED 120
extern u8 g_pakUpdateInfo[PAK_USERS][PAK_UPDATE_INFO_SIZE];
/* The same record by field: the active and pending flags the update code tests, and the start-pressed flag at +120. */
/**
 * The update flags of a list entry.
 * @behavior Exposes the active, pending and start pressed flags that the pak update code tests for each entry.
 */
typedef struct PAKUpdateInfo {
    u8 m_Active; /* non-zero while the entry is in use */
    u8 m_BeforePending[PAK_UPDATE_PENDING - 1]; /* bytes the update code does not test */
    u8 m_Pending; /* non-zero while an update is waiting */
    u8 m_BeforeStartPressed[PAK_UPDATE_START_PRESSED - PAK_UPDATE_PENDING - 1]; /* bytes the update code does not test */
    u8 m_StartPressed; /* non-zero after Start was pressed */
    u8 m_AfterStartPressed[PAK_UPDATE_INFO_SIZE - PAK_UPDATE_START_PRESSED - 1]; /* bytes the update code does not test */
} PAKUpdateInfo;
extern char s_pakInterfaceSourceFile[];
extern s32 AssertFailed(char *file, s32 line, char *expr);
#define PAK_ASSERT(line, cond, expr) \
    if (!(cond)) { \
        if (AssertFailed(s_pakInterfaceSourceFile, line, expr)) { \
            *(char *)0 = 0; \
        } \
    }
extern char s_pakAssertSlotRange[];
extern char s_pakAssertUserRange[];
extern char s_pakAssertIndexRange[];
extern char s_pakAssertUserObject[];
extern char s_pakAssertNoEmptySlot[];
extern char s_pakAssertExitMode[];
extern void TSMOS_InputDisable(void);
extern char s_pakFmtDecimal[];
extern char s_pakFmtLineNamed[];
extern char s_pakFmtLine[];
extern char s_pakAssertNullObject[];
extern char s_pakAssertTopListRowPresent[];
extern char s_pakAssertMiddleListRowPresent[];
extern char s_pakAssertBottomListRowPresent[];
extern char *pText_PAK_Empty[];
extern char *pText_PAK_UnnamedNote[];
extern s32 PAK_GetNoteInfo(s32 anUser, s32 anNote, s32 *apState, char *apName, u8 *apExt, s32 *apPages, s32 *apInfoA, s32 *apInfoB);
extern s32 IsJapName(char *apName, s32 anLength);
extern char *x_sprintf(char *apDst, const char *apFormat, ...);
extern void *SM_DLFindObjectByID(void *apList, u16 anId);
extern s32 PAKInterface_CalcSaveGameSize(void);
extern void PAKInterface_ScrollManagementList(s32 anUser, s32 anDirection);
extern s32 PAKInterface_FindEmptyGlobalSlot(void);
extern void PAKInterface_InitGlobalSlot(s32 anFlag, s32 anSlot);
extern s32 PAKInterface_FindEmptyMiddleSlot(void);
extern s32 PAK_GetPagesFree(s32 anUser, s32 *apPages);
extern s32 PAK_GetNotesFree(s32 anUser, s32 *apNotes);
extern s32 PAK_PagesForBytes(s32 anBytes);
extern s32 Chksum(void *apData, s32 anSize, s32 anSeed);
extern void *memset(void *apDst, s32 anValue, u32 anSize);
extern void CPersistentPlayerData_Initialize(struct PAKGlobalPlayer *apPlayer);
extern void PAKInterface_RefreshMiddleList(s32 anUser);
extern void PAKInterface_InitPlayerMode(s32 anUser);
extern void PAKInterface_RefreshMiddleNamesForCopy(s32 anUser);
struct WidgetLayout;
/* The screen manager's widget of one user, from the screen's user list. */
extern struct WidgetLayout *PAKInterface_GetUserObject(void *apUserList, s32 anUser);
extern void PAKInterface_SetControlOwner(void *apUserList, s32 anUser, s32 anFlag);
/* A list widget row: the widget's own 14 words, then the global player the row stands for. */
/**
 * A list widget row that stands for a player.
 * @behavior Joins the row widget to the global player it shows, so selecting the row selects that player.
 */
typedef struct PAKListItem {
    u8 m_WidgetHead[14]; /* widget links and id */
    u16 m_WidgetType; /* widget class, asserted before the row is used */
    u8 m_WidgetTail[40]; /* flags, geometry and navigation links */
    struct PAKGlobalPlayer *m_pPlayer; /* player the row stands for */
} PAKListItem;
/* The engine application record; only the bytes the pak screens read are named: the frontend mode and the language the text tables are indexed with. */
#define ENGINE_APP_FRONTEND_MODE_OFFSET 157725
#define ENGINE_APP_LANGUAGE_OFFSET 159121
#define ENGINE_APP_PLAYER_SETUP_OFFSET 157920
/* The setup bytes of the player being created; a quick-play name entry copies five of the last ten (m_QuickSetupSource) into the profile settings of its record. */
/**
 * The setup bytes of a player being created.
 * @behavior Holds the settings a new player starts with, and a quick play name entry copies part of them into its record.
 */
typedef struct PAKPlayerSetup {
    u8 pad0[121]; /* not read by the pak screens */
    u8 m_QuickSetupSource[10]; /* setup bytes a quick play entry copies from */
} PAKPlayerSetup;
typedef char PAKPlayerSetupSizeCheck[(sizeof(PAKPlayerSetup) == 131) ? 1 : -1];
/**
 * Engine application globals the pak screen reads.
 * @behavior Gives access to the frontend mode, player setup and language fields that decide how the pak screen behaves.
 */
typedef struct EngineApp {
    u8 pad0[ENGINE_APP_FRONTEND_MODE_OFFSET]; /* not read by the pak screens */
    u8 m_FrontendMode; /* frontend flow that selects the exit screen */
    u8 pad1[ENGINE_APP_PLAYER_SETUP_OFFSET - ENGINE_APP_FRONTEND_MODE_OFFSET - 1]; /* not read by the pak screens */
    PAKPlayerSetup m_PlayerSetup; /* setup of the player being created */
    u8 pad2[ENGINE_APP_LANGUAGE_OFFSET - ENGINE_APP_PLAYER_SETUP_OFFSET - sizeof(PAKPlayerSetup)]; /* not read by the pak screens */
    u8 m_Language; /* index into the per language text tables */
} EngineApp;
extern struct EngineApp g_engineApp;
extern char *pText_MultiFileName[];
extern char *pText_GameCode[];
extern char *x_strcpy(char *apDst, const char *apSrc);
extern s32 PAK_AnySavesOnPak(char *apFileName, s32 anUser, s32 *apNote);
extern s32 PAK_DeleteNote(s32 anUser, s32 anNote);
extern s32 PAK_FindFirstAvailableExt(s32 anUser, s32 *apExt);
extern s32 PAK_WriteNote(s32 anUser, s32 anSize, void *apData, char *apName, s32 *apExt, char *apGameCode);
extern s32 PAK_ReadNote(s32 anUser, s32 anNote, void *apData, s32 anSize);
extern s32 PAKInterface_CheckForRoomOnPak(s32 anUser, s32 *apResult);
extern void PAKInterface_PrepareSaveBlockForSave(s32 anUser);
extern void PAKInterface_PrepareDataAfterLoad(s32 anUser);
extern struct PAKListItem *PAKInterface_AddListItem(void *apList, u16 anStringId);


extern char s_pakAssertNextMode[];
extern char s_pakAssertScreenMode[];
extern char s_pakAssertCheckStatus[];
extern s32 PAK_CheckStatus(s32 anUser);
extern s32 PAKInterface_LoadGame(s32 anUser, s32 anNote);
extern s32 PAKInterface_FindEmptyPlayerDataSlot(s32 anUser);
extern s32 PAKInterface_IsPlayerDataListEmpty(s32 anUser);
extern s32 PAKInterface_ValidatePAKAgainstGlobal(s32 anUser);
extern s32 RandomSwapWord(void);
/* The same row when it carries a text string instead of a player. */
/**
 * A list widget row that carries text.
 * @behavior Joins the row widget to a text string, which the management list shows in place of a player.
 */
typedef struct PAKListTextItem {
    u8 m_WidgetHead[52]; /* widget head and first navigation links */
    s32 m_StringId; /* string table id of the text */
    char *m_pText; /* text shown */
} PAKListTextItem;
extern void SM_DLSetDisabled(struct PAKUserWidget *apObject, s32 anDisabled);
extern void SM_DLSetVisible(struct PAKUserWidget *apObject, s32 anVisible);
extern s32 SM_DLIsDisabled(struct PAKUserWidget *apObject);
extern void SMMU_SwitchUserControlFocusByObject(void *apUserList, s32 anUser, struct PAKUserWidget *apObject);
extern struct PAKUserWidget *SMMU_GetActiveControl(void *apUserList, s32 anUser);
extern s32 PAKInterface_GetGlobalPlayerByMarker(s32 anMarker, s32 anSlot);
extern s32 ControllerConnected(s32 anController);
extern s32 PAKInterface_AddPlayerToMiddle(s32 anUser, s32 anSlot);
extern char s_pakAssertSlotObject[];
extern char s_pakAssertListObject[];
extern char s_pakAssertListObjectType[];
extern char s_pakAssertListItem[];

#if defined(VERSION_US_REV1)
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
extern const unsigned char g_noteInfoIntFormat[3];
#endif
/* Versioned setup strings and control identifiers from the native menu tables. */
#if defined(VERSION_US)
extern const char g_modeToken[];
#elif defined(VERSION_EU)
extern const char g_modeToken[];
#elif defined(VERSION_EU_X)
extern const char g_modeToken[];
#elif defined(VERSION_DE)
extern const char g_modeToken[];
#else
extern const char g_modeToken[];
#endif
#if defined(VERSION_DE)
extern s32 g_pakProfileOperationPhase;
#elif defined(VERSION_US)
extern s32 g_pakDialogProbeStateUs;
#elif defined(VERSION_EU)
extern s32 g_pakDialogProbeStateEu;
#elif defined(VERSION_EU_X)
extern s32 g_pakDialogProbeStateEuX;
#else
extern s32 g_pakDialogProbeState;
#endif
#if defined(VERSION_DE)
/**
 * Widget and string ids that the pak profile panels look up, numbered for this version's menu resources.
 * @behavior UI_CASE_<state>_<tag> names an id used while a panel is in that state; the tag only tells the ids of one state apart.
 */
enum {
    SETUP_LABEL_ID = 641, /* slot widget shown while a player is being set up */
    PANEL_ROOT_ID = 737, /* root widget of an idle panel */
    PANEL_TEXT_ID = 739, /* text widget of an idle panel */
    MODE_DEFAULT_ID = 862, /* idle panel string for every other frontend mode */
    MODE_PROFILE_SELECT_ID = 866, /* idle panel string of the profile select mode */
    MODE_PAK_EVENT_ID = 864, /* idle panel string of the pak event mode */
    MODE_TIMED_RESET_ID = 865, /* idle panel string of the timed reset mode */
    MODE_PAK_DIALOG_ID = 867, /* idle panel string of the pak dialog mode */
    MODE_POST_RESULTS_ID = 863, /* idle panel string of the post results mode */
    MODE_HIDE_ID = 738, /* widget hidden on the idle panel */
    SLOT_DEFAULT_ID = 652, /* label of player slot 0, see PAK_SLOT_LABEL_ID */
    CHECK_DEFAULT_ID = 668, /* last controller check label, see PAK_CHECK_LABEL_ID */
    UI_CASE_1_2EC = 719, /* widget of panel state 1 */
    UI_CASE_1_2EE = 721, /* widget of panel state 1 */
    UI_CASE_2_2D4 = 672, /* widget of panel state 2 */
    UI_CASE_3_2BB = 725, /* widget of panel state 3 */
    UI_CASE_3_2BC = 727, /* widget of panel state 3 */
    UI_CASE_4_2D5 = 742, /* widget of panel state 4 */
    UI_CASE_4_2DA = 744, /* widget of panel state 4 */
    UI_CASE_6_2E4 = 681, /* widget of panel state 6 */
    UI_CASE_6_2E8 = 687, /* widget of panel state 6 */
    UI_CASE_7_2CA = 751, /* widget of panel state 7 */
    UI_CASE_7_2CC = 753, /* widget of panel state 7 */
    UI_CASE_7_2CB = 754, /* widget of panel state 7 */
    UI_CASE_8_2CE = 755, /* widget of panel state 8 */
    UI_CASE_8_2CF = 757, /* widget of panel state 8 */
    UI_CASE_8_2CB = 754, /* widget of panel state 8 */
    UI_CASE_9_2C6 = 688, /* widget of panel state 9 */
    UI_CASE_9_2C8 = 690, /* widget of panel state 9 */
    UI_CASE_9_2C7 = 691, /* widget of panel state 9 */
    UI_CASE_10_2A4 = 710, /* widget of panel state 10 */
    UI_CASE_11_2D1 = 722, /* widget of panel state 11 */
    UI_CASE_11_2D2 = 723, /* widget of panel state 11 */
    UI_CASE_12_2F2 = 729, /* widget of panel state 12 */
    UI_CASE_12_2F3 = 730, /* widget of panel state 12 */
    UI_CASE_13_2AF = 711, /* widget of panel state 13 */
    UI_CASE_13_2B6 = 718, /* widget of panel state 13 */
    UI_CASE_17_2A5 = 706, /* widget of panel state 17 */
    UI_CASE_15_2EF = 707, /* widget of panel state 15 */
    UI_CASE_15_2F1 = 709, /* widget of panel state 15 */
    UI_CASE_16_2B7 = 692, /* widget of panel state 16 */
    UI_CASE_16_2B9 = 693, /* widget of panel state 16 */
    UI_CASE_16_2BA = 682, /* widget of panel state 16 */
    UI_CASE_21_2E1 = 678, /* widget of panel state 21 */
    UI_CASE_21_2E2 = 680, /* widget of panel state 21 */
    UI_CASE_23_2AC = 695, /* widget of panel state 23 */
    UI_CASE_23_2AE = 697, /* widget of panel state 23 */
    UI_CASE_24_2A9 = 700, /* widget of panel state 24 */
    UI_CASE_24_2AA = 701, /* widget of panel state 24 */
    UI_CASE_25_2EA = 698, /* widget of panel state 25 */
    UI_CASE_25_2EB = 699, /* widget of panel state 25 */
    UI_CASE_26_2A6 = 703, /* widget of panel state 26 */
    UI_CASE_26_2A7 = 704, /* widget of panel state 26 */
    UI_CASE_28_2DE = 673, /* widget of panel state 28 */
    UI_CASE_28_2DF = 674, /* widget of panel state 28 */
    UI_CASE_29_2BF = 676, /* widget of panel state 29 */
    UI_CASE_29_2C0 = 677, /* widget of panel state 29 */
};
#elif defined(VERSION_EU_X)
/**
 * Widget and string ids that the pak profile panels look up, numbered for this version's menu resources.
 * @behavior UI_CASE_<state>_<tag> names an id used while a panel is in that state; the tag only tells the ids of one state apart.
 */
enum {
    SETUP_LABEL_ID = 650, /* slot widget shown while a player is being set up */
    PANEL_ROOT_ID = 721, /* root widget of an idle panel */
    PANEL_TEXT_ID = 723, /* text widget of an idle panel */
    MODE_DEFAULT_ID = 877, /* idle panel string for every other frontend mode */
    MODE_PROFILE_SELECT_ID = 881, /* idle panel string of the profile select mode */
    MODE_PAK_EVENT_ID = 879, /* idle panel string of the pak event mode */
    MODE_TIMED_RESET_ID = 880, /* idle panel string of the timed reset mode */
    MODE_PAK_DIALOG_ID = 882, /* idle panel string of the pak dialog mode */
    MODE_POST_RESULTS_ID = 878, /* idle panel string of the post results mode */
    MODE_HIDE_ID = 722, /* widget hidden on the idle panel */
    SLOT_DEFAULT_ID = 660, /* label of player slot 0, see PAK_SLOT_LABEL_ID */
    CHECK_DEFAULT_ID = 677, /* last controller check label, see PAK_CHECK_LABEL_ID */
    UI_CASE_1_2EC = 744, /* widget of panel state 1 */
    UI_CASE_1_2EE = 746, /* widget of panel state 1 */
    UI_CASE_2_2D4 = 720, /* widget of panel state 2 */
    UI_CASE_3_2BB = 732, /* widget of panel state 3 */
    UI_CASE_3_2BC = 733, /* widget of panel state 3 */
    UI_CASE_4_2D5 = 750, /* widget of panel state 4 */
    UI_CASE_4_2DA = 757, /* widget of panel state 4 */
    UI_CASE_6_2E4 = 709, /* widget of panel state 6 */
    UI_CASE_6_2E8 = 713, /* widget of panel state 6 */
    UI_CASE_7_2CA = 740, /* widget of panel state 7 */
    UI_CASE_7_2CC = 741, /* widget of panel state 7 */
    UI_CASE_7_2CB = 739, /* widget of panel state 7 */
    UI_CASE_8_2CE = 736, /* widget of panel state 8 */
    UI_CASE_8_2CF = 737, /* widget of panel state 8 */
    UI_CASE_8_2CB = 739, /* widget of panel state 8 */
    UI_CASE_9_2C6 = 681, /* widget of panel state 9 */
    UI_CASE_9_2C8 = 684, /* widget of panel state 9 */
    UI_CASE_9_2C7 = 682, /* widget of panel state 9 */
    UI_CASE_10_2A4 = 685, /* widget of panel state 10 */
    UI_CASE_11_2D1 = 726, /* widget of panel state 11 */
    UI_CASE_11_2D2 = 728, /* widget of panel state 11 */
    UI_CASE_12_2F2 = 689, /* widget of panel state 12 */
    UI_CASE_12_2F3 = 690, /* widget of panel state 12 */
    UI_CASE_13_2AF = 759, /* widget of panel state 13 */
    UI_CASE_13_2B6 = 766, /* widget of panel state 13 */
    UI_CASE_17_2A5 = 743, /* widget of panel state 17 */
    UI_CASE_15_2EF = 747, /* widget of panel state 15 */
    UI_CASE_15_2F1 = 749, /* widget of panel state 15 */
    UI_CASE_16_2B7 = 705, /* widget of panel state 16 */
    UI_CASE_16_2B9 = 707, /* widget of panel state 16 */
    UI_CASE_16_2BA = 706, /* widget of panel state 16 */
    UI_CASE_21_2E1 = 729, /* widget of panel state 21 */
    UI_CASE_21_2E2 = 731, /* widget of panel state 21 */
    UI_CASE_23_2AC = 702, /* widget of panel state 23 */
    UI_CASE_23_2AE = 704, /* widget of panel state 23 */
    UI_CASE_24_2A9 = 686, /* widget of panel state 24 */
    UI_CASE_24_2AA = 687, /* widget of panel state 24 */
    UI_CASE_25_2EA = 700, /* widget of panel state 25 */
    UI_CASE_25_2EB = 701, /* widget of panel state 25 */
    UI_CASE_26_2A6 = 697, /* widget of panel state 26 */
    UI_CASE_26_2A7 = 698, /* widget of panel state 26 */
    UI_CASE_28_2DE = 717, /* widget of panel state 28 */
    UI_CASE_28_2DF = 719, /* widget of panel state 28 */
    UI_CASE_29_2BF = 715, /* widget of panel state 29 */
    UI_CASE_29_2C0 = 716, /* widget of panel state 29 */
};
#else
/**
 * Widget and string ids that the pak profile panels look up, numbered for this version's menu resources.
 * @behavior UI_CASE_<state>_<tag> names an id used while a panel is in that state; the tag only tells the ids of one state apart.
 */
enum {
    SETUP_LABEL_ID = 645, /* slot widget shown while a player is being set up */
    PANEL_ROOT_ID = 705, /* root widget of an idle panel */
    PANEL_TEXT_ID = 709, /* text widget of an idle panel */
    MODE_DEFAULT_ID = 836, /* idle panel string for every other frontend mode */
    MODE_PROFILE_SELECT_ID = 840, /* idle panel string of the profile select mode */
    MODE_PAK_EVENT_ID = 838, /* idle panel string of the pak event mode */
    MODE_TIMED_RESET_ID = 839, /* idle panel string of the timed reset mode */
    MODE_PAK_DIALOG_ID = 841, /* idle panel string of the pak dialog mode */
    MODE_POST_RESULTS_ID = 837, /* idle panel string of the post results mode */
    MODE_HIDE_ID = 708, /* widget hidden on the idle panel */
    SLOT_DEFAULT_ID = 651, /* label of player slot 0, see PAK_SLOT_LABEL_ID */
    CHECK_DEFAULT_ID = 671, /* last controller check label, see PAK_CHECK_LABEL_ID */
    UI_CASE_1_2EC = 748, /* widget of panel state 1 */
    UI_CASE_1_2EE = 750, /* widget of panel state 1 */
    UI_CASE_2_2D4 = 724, /* widget of panel state 2 */
    UI_CASE_3_2BB = 699, /* widget of panel state 3 */
    UI_CASE_3_2BC = 700, /* widget of panel state 3 */
    UI_CASE_4_2D5 = 725, /* widget of panel state 4 */
    UI_CASE_4_2DA = 730, /* widget of panel state 4 */
    UI_CASE_6_2E4 = 740, /* widget of panel state 6 */
    UI_CASE_6_2E8 = 744, /* widget of panel state 6 */
    UI_CASE_7_2CA = 714, /* widget of panel state 7 */
    UI_CASE_7_2CC = 716, /* widget of panel state 7 */
    UI_CASE_7_2CB = 715, /* widget of panel state 7 */
    UI_CASE_8_2CE = 718, /* widget of panel state 8 */
    UI_CASE_8_2CF = 719, /* widget of panel state 8 */
    UI_CASE_8_2CB = 715, /* widget of panel state 8 */
    UI_CASE_9_2C6 = 710, /* widget of panel state 9 */
    UI_CASE_9_2C8 = 712, /* widget of panel state 9 */
    UI_CASE_9_2C7 = 711, /* widget of panel state 9 */
    UI_CASE_10_2A4 = 676, /* widget of panel state 10 */
    UI_CASE_11_2D1 = 721, /* widget of panel state 11 */
    UI_CASE_11_2D2 = 722, /* widget of panel state 11 */
    UI_CASE_12_2F2 = 754, /* widget of panel state 12 */
    UI_CASE_12_2F3 = 755, /* widget of panel state 12 */
    UI_CASE_13_2AF = 687, /* widget of panel state 13 */
    UI_CASE_13_2B6 = 694, /* widget of panel state 13 */
    UI_CASE_17_2A5 = 677, /* widget of panel state 17 */
    UI_CASE_15_2EF = 751, /* widget of panel state 15 */
    UI_CASE_15_2F1 = 753, /* widget of panel state 15 */
    UI_CASE_16_2B7 = 695, /* widget of panel state 16 */
    UI_CASE_16_2B9 = 697, /* widget of panel state 16 */
    UI_CASE_16_2BA = 698, /* widget of panel state 16 */
    UI_CASE_21_2E1 = 737, /* widget of panel state 21 */
    UI_CASE_21_2E2 = 738, /* widget of panel state 21 */
    UI_CASE_23_2AC = 684, /* widget of panel state 23 */
    UI_CASE_23_2AE = 686, /* widget of panel state 23 */
    UI_CASE_24_2A9 = 681, /* widget of panel state 24 */
    UI_CASE_24_2AA = 682, /* widget of panel state 24 */
    UI_CASE_25_2EA = 746, /* widget of panel state 25 */
    UI_CASE_25_2EB = 747, /* widget of panel state 25 */
    UI_CASE_26_2A6 = 678, /* widget of panel state 26 */
    UI_CASE_26_2A7 = 679, /* widget of panel state 26 */
    UI_CASE_28_2DE = 734, /* widget of panel state 28 */
    UI_CASE_28_2DF = 735, /* widget of panel state 28 */
    UI_CASE_29_2BF = 703, /* widget of panel state 29 */
    UI_CASE_29_2C0 = 704, /* widget of panel state 29 */
};
#endif
/* Slot and controller-check label strings sit two string ids apart: slot labels after SLOT_DEFAULT_ID, check labels before CHECK_DEFAULT_ID. */
#define PAK_SLOT_LABEL_ID(slot) (SLOT_DEFAULT_ID + 2 * (slot))
#define PAK_CHECK_LABEL_ID(controller) (CHECK_DEFAULT_ID - 6 + 2 * (controller))

extern s32 PAKInterface_AddPlayerProfileLink(s32 first, s32 second);

extern int PAKInterface_ArePlayerLinksEmpty(void);

extern int PAKInterface_AreProfileSlotsEmpty(int player);

extern void PAKInterface_BeginLinkedProfileTransfer(s32 player);

extern void PAKInterface_BeginScreenExit(int focusEntry);

extern void PAKInterface_BuildSavePacket(s32 index);

extern void PAKInterface_CopyActiveProfilesToPakSlots(s32 player);

extern int PAKInterface_CountActivePlayerPanels(void);

extern s32 PAKInterface_CountPendingPlayerPanels(void);

extern s32 PAKInterface_CountUnfinishedPlayerPanels(void);

extern void PAKInterface_EnablePlayerPanel(s32 index);

extern int PAKInterface_FindEmptyPlayerLink(void);

extern int PAKInterface_FindEmptyProfileSlot(int player);

extern int PAKInterface_FindPlayerProfileLink(int id, int value);

extern int PAKInterface_GetRecordsNoteSize(void);

extern s32 PAKInterface_JoinChosenProfile(s32 player);

extern void PAKInterface_LabelActiveProfileRows(s32 player);

extern void PAKInterface_LoadLinkedPlayerProfile(s32 linkIndex);

extern void PAKInterface_PulseIdlePanelLabels(s32 index);

extern void PAKInterface_ReassignLocalProfiles(void);

extern int PAKInterface_RemovePlayerProfileLink(int id, int value);

extern void PAKInterface_RestoreSavePacket(s32 index);

extern void PAKInterface_ReturnWithoutAction(void);
/* Screen-manager, wipe, flicker, sound and memory-card services the PAK interface screen calls; the owning modules have no header of their own yet. */
extern void Sound__PlayFXGlobal(s32 n);
extern void SMFL_StartFlickerNow(void *f, s32 n);
extern s32 SMFL_IsFlickerDone(void *f);
extern void SMFL_Stop(void *f);
extern void SM_ScreenLink(s32 n);
#if VERSION_US
extern s32 SMMU_GetActiveControlID(void *apUserList, s32 anUser);
extern void SMMU_SetActiveControl(void *apUserList, s32 anUser, s16 anControl);
extern s32 x_atoi(char *apString);
extern s32 x_stricmp(char *apA, char *apB);
extern void PAK_UpdateSingle(s32 anUser);
extern s32 PAK_Repair(s32 anUser);
extern void CPersistentPlayerData_MakeQuickPlayer(s32 anUser);
extern void *alloc_debug(s32 anSize, char *apFile, s32 anLine);
extern void CWipeScreen_InitWipe(void *apWipe, s32 anA, s32 anB, s32 anC, s32 anD);
extern void *SMMU_MakeScreenMultiUser(s32 anScreen, s32 anUsers);
extern void *SMFL_MakeFlicker(s32 anId, s32 anAlpha);
extern void SetMemoryCardActive(s32 anUser);
extern void Video_SetNextMode(s32 anMode);
extern void k_PortalAfterIsMiddleListEmpty(s32 anValue);
extern s32 CWipeScreen_GetState(void *apWipe);
extern void CWipeScreen_DrawWipe(void *apWipe);
extern void CWipeScreen_UpdateWipe(void *apWipe);
extern char *SM_GetStringByID(s32 anId);
extern void OptionsData_ReplaceString(char *apText, const char *apToken, const char *apValue);
extern void SM_DLSetHighlighted(struct PAKUserWidget *apObject, s32 anHighlighted);
extern void SMMU_BlockUser(void *apUserList, s32 anUser, s32 anBlocked);
extern void CWipeScreen_StartWipe(void *apWipe);
#endif
/* Globals and shared services of the PAK interface screen, declared for every version. */
extern struct Pulse *g_profileResetScreen;
/**
 * One row of the pak dialog handler table.
 * @behavior Pairs an event and a widget id with the function that handles it, so the dispatcher can find the right handler.
 */
typedef struct PAKDialogHandler {
    s32 message; /* event the row answers */
    s32 control; /* id of the widget the row answers, 30000 for any */
    s32 (*invoke)(struct Widget *, s32, s32, s32, s32); /* handler; a null pointer ends the table */
} PAKDialogHandler;
extern struct PAKDialogHandler g_pakInterfaceHandlers[];
extern char s_pakNoteExtendedLabelFormatEuropean[], s_pakNoteLabelFormatEuropean[];
extern void Sound_PlayFXGlobal(s32 anSound);
extern s32 x_abs(s32 anValue);
/* Panel row and note list services used by the panel selection handlers. */
struct WidgetNode;
struct MenuWidget;
#include "SmpOverlay/smp_overlay.h"
extern void PAKInterface_RelabelSlotRows(s32);
extern void PAKInterface_UpdatePlayerControlRows(s32);
extern void PAKInterface_ScrollNoteList(s32, s32);
extern void PAKInterface_DecrementNameCharacter(s32);
extern s32 PAKInterface_HandlePlayerPanelBack(void *element, void *eventId, u16 player);
extern s32 PAKInterface_ActivatePlayerPanelAction(s32 element, s32 eventId, s32 playerEntryId);
extern s32 PAKInterface_HandlePakMenuConfirm(s32 element, s32 eventId, s32 packedPlayerEvent, s32 pressState, s32 fifth);
extern s32 PAKInterface_HandleNextPanelSelection(s32 unusedWidget, s32 unusedEventId, s32 playerEntryId, s32 selectionPressed, s32 fifth);
extern s32 PAKInterface_MoveNameCursorForward(s32 unusedA, s32 unusedB, s32 index, s32 mode);
extern s32 PAKInterface_MoveNameCursorBackward(s32 element, s32 eventId, s32 playerEntryId, s32 selectionPressed);
extern s32 PAKInterface_SavePlayerRecords(s32 channel);
#endif
