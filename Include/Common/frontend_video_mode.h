#ifndef COMMON_FRONTEND_VIDEO_MODE_H
#define COMMON_FRONTEND_VIDEO_MODE_H
struct LayeredText;
struct Shared_PakMenu;
struct Player;
struct Player;
#include "types.h"
#include "Common/pak_menu.h"
#include "Common/sharedplayer.h"
#include "Common/textlayermetrics.h"
#include "Common/gameplay_camera.h"

extern int g_geometryTexturePerspectiveOverride;

extern int g_frontendViDitherFilterEnabled;

struct Shared_PakMenu;


struct Shared_PakMenu;


struct FrontendScreenViewport;
typedef struct FrontendScreenViewport FrontendScreenViewport;

struct FrontendVideoModeParameters;

/**
 * Parameters of one frontend video mode.
 * @behavior Setting a mode MUST apply the size, offsets and borders together.
 */
struct FrontendVideoModeParameters {
    int width; /* framebuffer width */
    int viewportHeight; /* active height */
    int offsetX; /* horizontal display offset */
    int offsetY; /* vertical display offset */
    int borderX; /* horizontal border removed from the active area */
    int borderY; /* vertical border removed from the active area */
    int reservedWord; /* not read by the mode code */
};

extern int g_frontendVideoModeCounts[];


struct FrontendVideoDimensions;

/**
 * Size of a frontend video mode.
 * @behavior Readers MUST step through the mode table by the whole record.
 */
struct FrontendVideoDimensions {
    int width; /* pixels */
    int height; /* pixels */
    int rest[5]; /* remaining mode words */
};

extern int g_geometryTextureFilterOverride;

struct Shared_PakMenu;

struct FrontendScreenViewport;

/**
 * Gameplay camera resized as a screen view.
 * @behavior A video mode change MUST reset the view origin and size of every linked camera.
 */
struct FrontendScreenViewport {
    GameplayCamera camera; /* the camera whose view rectangle changes */
};

/**
 * Camera group header followed by the default view.
 * @behavior The default view MUST be resized even when the linked list is empty.
 */
struct VideoViewList {
    FrontendScreenViewport *head; /* first linked view */
    FrontendScreenViewport *tail; /* last linked view */
    s32 previousOffset; /* list link offset */
    s32 nextOffset; /* list link offset */
    s32 count; /* linked views */
    u32 lastMode; /* camera mode of the last layout */
    s32 layoutTimer; /* time left in a layout change */
    s32 alignmentWord; /* aligns the default view */
    FrontendScreenViewport defaultView; /* view used without split screen */
};



extern int g_frontendStartupState;

struct Shared_PakMenu;


struct FrontendVideoDimensions;
typedef struct FrontendVideoDimensions FrontendVideoDimensions;





struct Shared_PakMenu;
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
s32 Pak_FormatOperationChannelLabel(struct LayeredText *field, struct Shared_PakMenu *holder);
#endif
#endif
