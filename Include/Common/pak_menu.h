#ifndef COMMON_PAK_MENU_H
#define COMMON_PAK_MENU_H
struct Shared_PakMenu;
struct ControllerProfile;
struct Player;
struct MenuBuildEntry;
#include "Common/runtime_declarations.h"
#include "Common/sharedplayer.h"
/**
 * The menu block of a Controller Pak screen as its callbacks see it.
 *
 * @behavior Note enumeration and selection callbacks reach the cursor, entries, follow-up dialog, player and controller through it.
 * @invariant The layout is that of the head of MenuBuildState.
 */
typedef struct Shared_PakMenu {
    /** Selected entry. @behavior Selecting an empty slot MUST move it to entry 20. */
    s16 selected;
    /** Vertical offset of the menu. @behavior MUST alias the menu block offset. */
    s16 y;
    /** Menu kind. @behavior MUST alias the menu block kind. */
    s16 kind;
    /** Allocation handle of the block. @behavior Callbacks MUST NOT release it. */
    void **allocation;
    /** First menu entry. @behavior It MUST be indexed within count. */
    struct MenuBuildEntry *items;
    /** Number of entries. @behavior Entry indices MUST stay below it. */
    s32 count;
    /** Definition the menu was built from. @behavior Dialogs that follow a note action receive it. */
    struct MenuBuildDefinition *dialogData;
    /** Dialog to return to, or null. @behavior Callbacks MUST NOT change it. */
    struct MenuBuildDefinition *returnDialog;
    /** Player that owns the menu. @behavior MAY be null. */
    struct Player *player;
    union {
        /** Controller profile of the menu. @behavior MUST be valid while the menu is open. */
        struct ControllerProfile *owner;
        /** Same controller profile. @behavior MUST alias owner. */
        struct ControllerProfile *slot;
    };
    /** Extra word of the menu. @behavior Pak status prompts use it as a dialog. */
    struct MenuBuildDefinition *dialogText;
} Shared_PakMenu;
void Snapshot_MarkSaveNotes(struct Shared_PakMenu *menu);
#endif
