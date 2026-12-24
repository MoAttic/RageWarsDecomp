#ifndef COMMON_SESSION_STATE_H
#define COMMON_SESSION_STATE_H
#include "types.h"
#include "Common/gameplay_settings.h"

struct CMenu_t;
/**
 * The open menus of one owner: an intrusive list of menu nodes and the slot the next menu takes.
 * @behavior Head of the on-screen menu list, with its link offsets, live node count and list rotation.
 */
typedef struct MessageList {
    /** Newest menu of the list. @behavior Null when the list is empty. */
    struct CMenu_t *head;
    /** Oldest menu of the list. @behavior Drawing starts here. */
    struct CMenu_t *tail;
    /** Byte offset of the previous link inside a node. @behavior Set when the list is initialized. */
    s32 prevOffset;
    /** Byte offset of the next link inside a node. @behavior Set when the list is initialized. */
    s32 nextOffset;
    /** Number of linked menus. @behavior Zero while no menu is open. */
    s32 flag;
    /** Slot given to the next menu. @behavior Cycles from 0 to 3 as menus are added. */
    s16 rotation;
} MessageList;

/**
 * Roster record of one player slot, 0x96 bytes apart.
 * @behavior Session code reads whether the slot is active and which team it plays for.
 */
typedef struct RosterEntry {
    char pad0[0x78];
    /** Nonzero while the slot takes part. @behavior The human team is read from the first active slot. */
    u8 active;
    char pad79[0x92 - 0x79];
    /** Team of the slot. @behavior Compared with the index of a team point total. */
    u8 team;
    char pad93[0x96 - 0x93];
} RosterEntry;

/**
 * The option bytes and eight player roster at the start of the game settings record.
 * @behavior Session settings block that holds the trial kind, an allowed flag and a roster of eight player entries.
 */
typedef struct Settings580 {
    /** Option bits. @behavior MUST match the game settings record. */
    u32 flags;
    /** One bit per unlocked level. @behavior Tested with the level bit. */
    s32 unlockedLevels;
    /** Scene bits. @behavior Tested against each actor definition. */
    u32 sceneMask;
    /** Automatic slope pitch option. @behavior Chosen on the options screen. */
    u8 autoSlopePitch;
    /** Controller mode and trial kind. @behavior Zero outside a trial. */
    u8 trialKind;
    /** Lighting gamma option. @behavior Chosen on the options screen. */
    u32 lightingGamma;
    /** Packed option bits. @behavior Chosen on the options screens. */
    u16 packedOptions;
    /** Hud fade option. @behavior Chosen on the options screen. */
    u8 hudFade;
    /** Stereo option. @behavior Chosen on the audio screen. */
    u8 stereo;
    /** The three audio option bytes. @behavior Chosen on the audio screen. */
    u8 volume[3];
    /** Blood option. @behavior Chosen on the options screen. */
    u8 bloodMode;
    /** Debug option. @behavior Zero in normal play. */
    u8 debugMode;
    /** Local player input flag. @behavior The round clock runs only while it is nonzero. */
    u8 allowed;
    /** Option byte at 0x1E. @behavior MUST match the game settings record. */
    u8 mode1E;
    /** Two player split layout option. @behavior Zero stacks the two views. */
    u8 twoPlayerScreenPreference;
    /** Game speed factor. @behavior Scales the match speed. */
    f32 speedFactor;
    /** Laps of a race match. @behavior Chosen on the rules screen. */
    s8 laps;
    /** Number of players. @behavior Chosen on the rules screen. */
    s8 players;
    /** Trial setting read when frag tag starts. @behavior Chosen before the match. */
    s8 trialOther;
    /** Trial score setting. @behavior Chosen before the match. */
    s8 trialScore;
    /** Multiplayer rule bytes. @behavior MUST match the game settings record. */
    u8 multiplayerRuleBytes[3];
    /** Nonzero shows the bonus hud icon. @behavior Chosen on the rules screen. */
    u8 bonusIcon;
    /** Enable flag of the first multiplayer weapon. @behavior Chosen on the weapons screen. */
    u8 firstMultiplayerWeaponEnabled;
    /** On and off rows of the options list. @behavior MUST match the game settings record. */
    u8 menuToggles[9];
    char pad36[0x3A - 0x36];
    /** Record a new player starts from. @behavior Copied into a slot when a player joins. */
    Shared_PlayerSettingsRecord defaults;
    /** The eight player slots. @behavior MUST stay indexed by player slot. */
    RosterEntry roster[8];
} Settings580;

struct GameRules;
typedef struct GameRules GameRules;
/**
 * The match clock, limits, scores and frag tag and capture the flag state, laid out as CGameStatus.
 * @behavior Rules and running match state inside the owning GameSession, including time and score limits, team points, rounds and the human won flag.
 */
struct GameRules {
    /** Game clock in fifteenths. @behavior Advanced once per frame. */
    f32 m_GameTimeFifteenth;
    /** Game clock seconds. @behavior Carries from the fifteenths. */
    f32 m_GameTimeSeconds;
    /** Game clock minutes. @behavior Carries from the seconds. */
    f32 m_GameTimeMinutes;
    /** Game clock hours. @behavior Carries from the minutes. */
    f32 m_GameTimeHours;
    /** Delay before the game over. @behavior Counted down by the frame time. */
    f32 m_GameOverTimer;
    /** Time left in the round. @behavior The round ends when it reaches zero. */
    f32 timeLimit;
    /** Score that ends the round. @behavior Zero or less disables the limit. */
    s32 scoreLimit;
    /** Nonzero after the round has ended. @behavior Round limits are not checked again. */
    s32 locked;
    /** Round state word. @behavior MUST match the game status record. */
    s32 state;
    /** Nonzero in a team match. @behavior Selects team markers. */
    s32 teams;
    /** Current round number. @behavior MUST match the game status record. */
    s32 round;
    /** Scores of the five teams. @behavior MUST match the game status record. */
    s32 scores[5];
    /** Point totals of the five teams. @behavior Compared with the point target. */
    s32 teamPoints[5];
    /** Nonzero while frag tag is on. @behavior The score limit does not end such a round. */
    s32 sudden;
    /** Summed score that wins the match. @behavior Zero disables the check. */
    s32 totalScoreTarget;
    /** Frag tag player position. @behavior MUST match the game status record. */
    s32 m_FragTagPlayerPos;
    /** Frag tag chosen player. @behavior MUST match the game status record. */
    s32 m_FragTagPlayerChosen;
    /** Frag tag selection type. @behavior Set when the round starts. */
    s32 m_FragTagSelectionType;
    /** Frag tag flip timer. @behavior MUST match the game status record. */
    s32 m_FragTagFlipTimer;
    /** Game status mask word. @behavior MUST match the game status record. */
    s32 mask;
    /** Frag tag skin. @behavior Tints the tagged player. */
    s32 m_nFragTagSkin;
    /** Frag tag mode. @behavior MUST match the game status record. */
    s32 m_FragTagMode;
    /** Nonzero while capture the flag is on. @behavior Enables the team rule. */
    s32 teamRule;
    /** Team point total that wins the match. @behavior Zero disables the check. */
    s32 pointTarget;
    /** Player holding the flag. @behavior MUST match the game status record. */
    s32 m_CTFPlayerWithFlag;
    /** Capture the flag mode. @behavior MUST match the game status record. */
    s32 m_CTFMode;
    /** Game status word at 0x88. @behavior MUST match the game status record. */
    s32 first;
    /** Nonzero once the credits were seen. @behavior MUST match the game status record. */
    s32 m_bCreditsSeenOnce;
    /** Nonzero while the phoenix room is active. @behavior MUST match the game status record. */
    s32 m_bPhoenixRoomActive;
    /** End of game warp word. @behavior MUST match the game status record. */
    s32 m_EndOfGameWarp;
    /** Nonzero in a last player standing match. @behavior The round ends when every player is out. */
    s32 lastStanding;
    /** Rounds counter of the talset lives. @behavior The special character match waits for three. */
    s32 rounds;
    /** Bastille shield word. @behavior MUST match the game status record. */
    s32 m_nBastilleShield;
    /** Bastille timer word. @behavior MUST match the game status record. */
    s32 m_nBastilleTimer;
    /** Nonzero when a human player won. @behavior Set when the round is decided. */
    s32 humanWon;
};
struct GameSessionState;
typedef struct GameSessionState GameSessionState;
/**
 * The fallback camera message list, the globals up to the game settings and the settings record, as one run of memory.
 * @behavior Game session record that combines the message list, session settings and match rules at their measured offsets.
 */
struct GameSessionState {
    /** Menus owned by the session. @behavior The round clock waits while any menu is open. */
    MessageList messages;
    char pad18[0xCAC - 0x18];
    /** Start of the game settings record. @behavior MUST sit at the game settings address. */
    Settings580 settings;
    char pad122C[0x1278 - 0x122C];
    /** Nonzero while simple objects and the round clock are paused. @behavior Shares its word with GameSession.clockPaused. */
    s32 clockPaused;
    /** Player spawn selector. @behavior MUST match the game settings record. */
    s32 playerSpawnSelector;
    char pad1280[0x1284 - 0x1280];
    /** Match rules and state. @behavior MUST sit at the game status counters of the settings record. */
    GameRules rules[1];
};
#endif
