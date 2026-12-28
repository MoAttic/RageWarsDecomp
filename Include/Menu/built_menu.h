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
struct ControllerProfile;
typedef struct MenuBuildState MenuBuildState;
typedef struct MenuBuildEntry MenuBuildEntry;
/**
 * The 3D model a menu entry draws.
 * @behavior A menu model MUST be drawn from its kind, model, variant, offset, scale, size and rotation speed.
 */
typedef struct MenuModelDefinition {
    /** Actor kind, model and variant to look up. @behavior The lookup MUST use all three. */
    s32 kind, model, variant;
    /** Placement and size of the model. @behavior Drawing MUST apply both. */
    CVector3 offset, scale;
    /** Screen box of the preview. @behavior Layout MUST reserve this box. */
    s32 width, height;
    /** Turn rate of the preview. @behavior The model MUST rotate by it each update. */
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
    /** Kind of the item. @behavior The builder MUST select the private block size by it. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    u32 flags;
    /** Position of the item. @behavior The built entry MUST start there. */
    s16 x, y;
    /** Colour of the item. @behavior The built entry MUST copy it. */
    u8 red, green, blue, alpha;
    /** Resource or text of the item. @behavior The built entry MUST copy it. */
    s32 resource;
    /** Encoded callback that supplies the resource. @behavior It MUST be decoded before it is called. */
    u32 resourceCallback; /* encoded cartridge callback */
    /** Per frame handler of the entry. @behavior It MAY be null. */
    MenuBuildItemCallback update;
    /** Confirm handler of the entry. @behavior A zero return MUST keep the menu open. */
    MenuBuildItemCallback activate;
    /** Word passed to the item handlers. @behavior MUST be read as one word or as two halfwords. */
    union {
        /** Whole word view. @behavior MUST alias the halfword pair. */
        s32 parameter;
        struct {
            /** Availability rule of the item. @behavior MUST select how the slot is tested. */
            s16 availabilityKind;
            /** Availability slot of the item. @behavior MUST be tested under the rule. */
            s16 availabilitySlot;
        };
    };
} MenuBuildItem;
/**
 * The definition a menu is built from: its item table and count, an optional setup callback and its screen position.
 * @behavior Tells the menu builder which items to create, where the menu sits and which callbacks run at setup, draw and hold.
 */
typedef struct MenuBuildDefinition {
    /** Item table. @behavior MUST hold count items. */
    struct MenuBuildItem *items;
    /** Number of items. @behavior MUST match the table. */
    s16 count;
    /** Setup callback. @behavior It MAY be null. */
    void (*initialize)(struct MenuBuildState *, struct MessageList *);
    /** Teardown callback. @behavior It MAY be null. */
    void (*finalize)(struct MenuBuildState *, struct MessageList *);
    /** Encoded draw callback. @behavior List dispatch MUST call it. */
    u32 drawCallback; /* encoded cartridge callback */
    /** Hold callback that may request closing. @behavior It MAY be null. */
    MenuBuildHoldCallback hold;
    /** Position and kind of the menu. @behavior The menu MUST copy them. */
    s16 x, y, kind;
    /** Dialog that menus opened from this word return to, or null. @behavior The opened menu MUST copy it. */
    struct MenuBuildDefinition *returnDialog;
} MenuBuildDefinition;
/**
 * A live menu entry built from one item (0x28 bytes); `extra` points at its private block.
 * @behavior Holds the current state of one menu entry, which the menu updates on input and draws each frame.
 */
struct MenuBuildEntry {
    /** Position of the entry in the menu. @behavior MUST match its table row. */
    s32 index;
    /** Kind of the entry. @behavior MUST be copied from the item. */
    s16 type;
    /** Layout, style and behaviour bits. @behavior Drawing and input MUST honour them. */
    s32 flags;
    /** Position of the entry. @behavior Drawing MUST add the menu offset. */
    s16 x, y;
    /** Colour of the entry. @behavior Drawing MUST apply it. */
    u8 red, green, blue, alpha;
    /** Content of the entry. @behavior MUST be read through the member that matches the entry type. */
    union {
        /** Resource or text address. @behavior Label rows MAY replace it each frame. */
        s32 resource;
        /** Text of a label entry. @behavior MUST point at a terminated string. */
        char *text;
        /** Control binding the entry edits. @behavior Binding rows MUST edit it in place. */
        struct Binding *binding;
        /** Text slot or table of a run time label. @behavior The text MUST be chosen from it. */
        void *table;
        /** Debug variable the entry adjusts. @behavior Input MUST step it within its limits. */
        struct Variable *variable;
    };
    /** Item the entry was built from. @behavior Handlers MUST be read from it. */
    struct MenuBuildItem *definition;
    /** Selection of the entry. @behavior MUST be read as the entry type dictates. */
    union {
        /** Selected choice. @behavior MUST stay within the choices. */
        s32 selection;
        /** Player of a player dialog row. @behavior MUST alias selection. */
        struct Player *player;
    };
    /** Private block of the entry. @behavior It MAY be null when the type needs none. */
    u8 *extra;
    /** Menu that owns the entry. @behavior MUST point back at its block. */
    struct MenuBuildState *menu;
};
/**
 * The first 0x14 bytes shared by a live menu block and the parameter views of it.
 * @behavior Callbacks that receive a menu block MUST reach its cursor, placement and entries through these fields.
 */
typedef struct MenuBlockHead {
    /** Cursor, vertical offset and kind of the menu. @behavior Cursor code MUST keep the cursor within the entry count. */
    s16 selected, y, kind;
    /** Allocation handle of the block. @behavior Destroying the menu MUST release it. */
    void **allocation;
    /** First menu entry. @behavior It MUST be indexed within the entry count. */
    struct MenuBuildEntry *entries;
    /** Number of entries. @behavior Entry loops MUST stop at it. */
    s32 count;
} MenuBlockHead;
/**
 * The menu block: this header, then `count` entries, then the private blocks of the entries that need one.
 * @behavior Holds the whole state of a live menu, its entries, selection, fade, input and draw vertices, which the menu code steps each frame.
 */
struct MenuBuildState {
    /** Cursor, vertical offset and kind of the menu. @behavior Cursor code MUST keep the cursor within the entry count. */
    s16 selected, y, kind;
    /** Allocation handle of the block. @behavior Destroying the menu MUST release it. */
    void **allocation;
    /** First menu entry. @behavior It MUST be indexed within the entry count. */
    struct MenuBuildEntry *entries;
    /** Number of entries. @behavior Entry loops MUST stop at it. */
    s32 count;
    /** Definition the menu was built from. @behavior Callbacks MAY read it. */
    struct MenuBuildDefinition *definition;
    /** Dialog to return to, or null. @behavior The builder MUST store it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player the menu belongs to. @behavior It MAY be null. */
    struct Player *player;
    /** Controller that drives the menu. @behavior Closing MUST clear its button state. */
    struct ControllerProfile *input;
    /** Value given to the menu for its handlers, usually the dialog to open next. @behavior Handlers MAY read it. */
    void *extraArgument;
    /** Open and close state. @behavior The update MUST advance it. */
    s16 state;
    /** Rotation slot of the owning list. @behavior MUST be taken from the list at creation. */
    u16 ownerSlot;
    /** Fade level and the two opening factors. @behavior Drawing MUST apply them. */
    f32 fade, openA, openB;
    /** Activity flag and the word cleared with it. @behavior Creation MUST set active and clear the second. */
    s32 active, clearedAfterActive;
    /** Drawing context of the owning list. @behavior MUST be fetched from the list at creation. */
    void *context;
    /** List that holds the menu. @behavior MUST match the list it was added to. */
    struct MessageList *owner;
    /** Two vertex banks of the menu box. @behavior Creation MUST fill both. */
    Vtx_t vertices[2][8];
    u8 pad148[0x1C8 - 0x148];
    /** Frame and step of the selection pulse. @behavior The pulse MUST stop at frame 48. */
    s32 pulseFrame, pulseActive;
    /** Previous menu link of the owning list. @behavior List code MUST maintain it. */
    struct MenuBuildState *previous;
    /** Next menu link of the owning list. @behavior List code MUST maintain it. */
    struct MenuBuildState *next;
};
#endif
