#ifndef COMMON_PAK_ENTER_PLAYER_OPTIONS_H
#define COMMON_PAK_ENTER_PLAYER_OPTIONS_H
#include "types.h"
#include "Common/aiprofile.h"
#include "Menu/built_menu.h"
typedef struct ActorPakEnterPlayerOptions ActorPakEnterPlayerOptions;
extern const float g_multiplayerNameEntryTimingLimits;

struct NameSpinnerMenu;

struct ActorPakEnterPlayerOptions;
/**
 * The menu entries of the player options screen, read for the flags of entries 3 and 4.
 * @behavior Entering the screen MUST set or clear the drawn bit of both entries together.
 */
struct ActorPakEnterPlayerOptions {
    /** Entries 0 to 2. @behavior Entering the screen MUST NOT change them. */
    MenuBuildEntry precedingEntries[3];
    char pad78[0x80 - 0x78];
    /** Flags of entry 3. @behavior Its bit 0x800000 MUST match entry 4. */
    s32 mask80;
    char pad84[0xA8 - 0x84];
    /** Flags of entry 4. @behavior Its bit 0x800000 MUST match entry 3. */
    s32 maskA8;
};
struct ActorPakEnterPlayerOptions;
struct PlayerOptionsEntry;

struct PlayerOptionsEntry;

struct Spinner;
typedef struct Spinner Spinner;

struct StyleMultiDrawNameCursor;

struct NameSpinnerEntry;

struct NameEditMenuContext;

struct NameSpinnerEntry;

extern float g_multiplayerNameCursorWidthScale;

struct StyleMultiDrawNameCursor;

struct PlayerNameTextEntry;
typedef struct PlayerNameTextEntry PlayerNameTextEntry;

struct Spinner;

struct NameSpinnerMenu;

struct PlayerNameTextEntry;

struct NameEditMenuContext;

struct Field;

typedef u8 SavedPlayerName[24];
extern u8 g_multiplayerSavedPlayerNames[];

extern void Control_SaveControllerSetup(void);
#endif
