#ifndef MENU_BUILT_MENU_H
#define MENU_BUILT_MENU_H
#include "types.h"
#include "Common/vector.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
struct MenuBuildDefinition;
struct MenuBuildItem;
struct MenuBuildEntry;
struct MenuBuildState;
struct Player;
struct Binding;
struct MessageList;
struct ControllerProfile;
typedef struct MenuBuildState MenuBuildState;
typedef struct MenuBuildEntry MenuBuildEntry;
/**
 * The 3D model a menu entry draws.
 * @behavior A menu model is drawn from its kind, model, variant, offset, scale, size and rotation speed.
 */
typedef struct MenuModelDefinition {
    s32 kind, model, variant;
    CVector3 offset, scale;
    s32 width, height;
    f32 rotationSpeed;
} MenuModelDefinition;
/* The hold result requests closing. Update results are ignored; activate returns
   zero to keep the menu open. Construction invokes that same activate callback. */
typedef s32 (*MenuBuildHoldCallback)(struct MenuBuildState *, void *);
typedef s32 (*MenuBuildItemCallback)(struct MenuBuildEntry *, struct MenuBuildState *, void *);
/**
 * One row of a menu definition's item table (0x24 bytes).
 * @behavior Describes one item to build, its type, position, colour, resource and its update and activate callbacks.
 */
typedef struct MenuBuildItem {
    s16 type;
    u16 unusedAfterType;
    u32 flags;
    s16 x, y;
    u8 red, green, blue, alpha;
    s32 resource;
    u32 resourceCallback; /* encoded cartridge callback */
    MenuBuildItemCallback update;
    MenuBuildItemCallback activate;
    union {
        s32 parameter;
        struct {
            s16 availabilityKind;
            s16 availabilitySlot;
        };
    };
} MenuBuildItem;
/**
 * The definition a menu is built from: its item table and count, an optional setup callback and its
 * screen position (unit view of struct Dialog).
 * @behavior Tells the menu builder which items to create, where the menu sits and which callbacks run at setup, draw and hold.
 */
typedef struct MenuBuildDefinition {
    struct MenuBuildItem *items;
    s16 count;
    u16 unusedAfterCount;
    void (*initialize)(struct MenuBuildState *, struct MessageList *);
    void (*finalize)(struct MenuBuildState *, struct MessageList *);
    u32 drawCallback; /* encoded cartridge callback */
    MenuBuildHoldCallback hold;
    s16 x, y, kind;
    u16 unusedAfterKind;
    s32 value;
} MenuBuildDefinition;
/**
 * A live menu entry built from one item (0x28 bytes); `extra` points at its private block.
 * @behavior Holds the current state of one menu entry, which the menu updates on input and draws each frame.
 */
struct MenuBuildEntry {
    s32 index;
    s16 type;
    u16 unusedAfterType;
    s32 flags;
    s16 x, y;
    u8 red, green, blue, alpha;
    union {
        s32 resource;
        char *text; /* label entries hold their text pointer here */
        struct Binding *binding; /* binding entries hold the control binding they edit here */
        void *table; /* entries whose text is chosen at run time hold the address of the text slot or table here */
        struct Variable *variable; /* debug variable entries hold the variable they adjust here */
    };
    struct MenuBuildItem *definition;
    union {
        s32 selection;
        struct Player *player; /* the player dialog row links its player here */
    };
    u8 *extra;
    struct MenuBuildState *menu;
};
/**
 * The menu block: this header, then `count` entries, then the private blocks of the entries that
 * need one.
 * @behavior Holds the whole state of a live menu, its entries, selection, fade, input and draw vertices, which the menu code steps each frame.
 */
struct MenuBuildState {
    s16 selected, y, kind;
    u16 unusedAfterKind;
    void **allocation;
    struct MenuBuildEntry *entries;
    s32 count;
    struct MenuBuildDefinition *definition;
    s32 openMode, player;
    struct ControllerProfile *input;
    s32 extraArgument;
    s16 state;
    u16 ownerSlot;
    f32 fade, openA, openB;
    s32 active, clearedAfterActive;
    void *context;
    struct MessageList *owner;
    Vtx_t vertices[2][8];
    u8 padAfterVertices[0x1C8 - 0x148];
    s32 pulseFrame, pulseActive;
    u32 unusedAfterPulse;
    struct MenuBuildState *next;
};
#endif
