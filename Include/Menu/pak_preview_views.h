#ifndef MENU_PAK_PREVIEW_VIEWS_H
#define MENU_PAK_PREVIEW_VIEWS_H
#include "types.h"
/**
 * Partial view of a pak controller request whose button flags view sits at offset 0x20.
 * @behavior Lets pak code reach the controller button flags of a request.
 */
struct PakControllerRequestView {
    char pad[0x20];
    struct ControllerButtonFlagsView *inner;
};
/**
 * Partial view of a pak preview selection whose target pointer sits at offset 0xC.
 * @behavior Lets pak code reach the target that a disabled preview selection points at.
 */
struct PakPreviewSelectionView {
    char pad[0xC];
    struct TargetPakDisablePreviewSelection *target;
};
/**
 * Partial view of a pak channel result with its result code at offset 0x1C and its pak slot.
 * @behavior Reports how a pak channel operation ended and which slot it ran on.
 */
struct PakChannelResultView {
    char pad[0x1C];
    s32 result;
    struct PakMenuSlot *inner;
};
/**
 * The pak preview block g_controllerPakSnapshotPayload: a position, a packed value and the colour depth.
 * @behavior Holds the preview image data a pak snapshot saves, its position, packed value, handle and colour depth.
 */
struct PakPreview {
    char pad0[0xC];
    f32 x;
    f32 y;
    f32 z;
    char pad18[0x1C - 0x18];
    s32 value; /* shown shifted down eight bits */
    char pad20[0x24 - 0x20];
    s32 handle;
    char pad28[0x90 - 0x28];
    unsigned int depth;
};
/**
 * Partial view of a selected prompt with two values at offset 0x1C and a resource pointer.
 * @behavior Gives pak prompts the two values and the resource of the choice made.
 */
struct PakSelectedPromptView {
    char pad[0x1C];
    s32 first;
    s32 second;
    void *resource;
};
#endif
