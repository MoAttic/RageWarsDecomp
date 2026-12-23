#ifndef COMMON_PAK_ENTER_PLAYER_OPTIONS_H
#define COMMON_PAK_ENTER_PLAYER_OPTIONS_H
#include "types.h"
#include "Common/aiprofile.h"
extern const float g_multiplayerNameEntryTimingLimits;


struct NameSpinnerMenu;

struct ActorPakEnterPlayerOptions;
/**
 * @behavior Views an actor entering the player options screen and exposes the two option masks at offsets 0x80 and 0xA8.
 */
struct ActorPakEnterPlayerOptions {
    char pad0[0x80];
    s32 mask80;
    char pad84[0xA8 - 0x84];
    s32 maskA8;
};
struct ActorPakEnterPlayerOptions;
struct PlayerOptionsEntry;

struct PlayerOptionsEntry;
typedef struct PlayerOptionsEntry PlayerOptionsEntry;


struct Spinner;
typedef struct Spinner Spinner;

struct StyleMultiDrawNameCursor;


struct NameSpinnerEntry;



struct NameEditMenuContext;



struct NameSpinnerEntry;
typedef struct NameSpinnerEntry NameSpinnerEntry;

struct LocalizedInputState;
/**
 * @behavior Views the input state block and exposes the language byte at offset 0x1809.
 */
struct LocalizedInputState {
    u8 reserved[0x1809];
    u8 language;
};

extern float g_multiplayerNameCursorWidthScale;

struct StyleMultiDrawNameCursor;
typedef struct StyleMultiDrawNameCursor StyleMultiDrawNameCursor;

struct PlayerNameTextEntry;
typedef struct PlayerNameTextEntry PlayerNameTextEntry;

struct Spinner;


struct NameSpinnerMenu;
typedef struct NameSpinnerMenu NameSpinnerMenu;

struct LocalizedInputState;
typedef struct LocalizedInputState LocalizedInputState;


struct PlayerNameTextEntry;

struct NameEditMenuContext;
typedef struct NameEditMenuContext NameEditMenuContext;

struct Field;

typedef u8 SavedPlayerName[24];
extern u8 g_multiplayerSavedPlayerNames[];

extern void Control_SaveControllerSetup(void);
#endif
