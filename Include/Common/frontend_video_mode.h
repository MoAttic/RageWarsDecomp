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

extern int g_geometryTexturePerspectiveOverride;

extern int g_frontendViDitherFilterEnabled;

struct Shared_PakMenu;


struct Shared_PakMenu;


struct FrontendScreenViewport;
typedef struct FrontendScreenViewport FrontendScreenViewport;

struct PakCancelActionView;
typedef struct PakCancelActionView PakCancelActionView;

struct FrontendVideoModeParameters;
/**
 * @behavior Holds the parameters of one frontend video mode, namely its width, viewport height, horizontal and vertical offsets and border sizes.
 */
struct FrontendVideoModeParameters {
    int width;
    int viewportHeight;
    int offsetX;
    int offsetY;
    int borderX;
    int borderY;
    int reservedWord;
};

extern int g_frontendVideoModeCounts[];


struct FrontendVideoDimensions;
/**
 * @behavior Holds the width and height of a frontend video mode, followed by five further mode words.
 */
struct FrontendVideoDimensions {
    int width;
    int height;
    int rest[5];
};

extern int g_geometryTextureFilterOverride;

struct Shared_PakMenu;

struct FrontendScreenViewport;
/**
 * @behavior Views a frontend screen viewport as a linked list node, exposing its width, height and x and y position.
 */
struct FrontendScreenViewport {
    int unused;
    struct FrontendScreenViewport *next;
    char pad[0x294];
    float width;
    float height;
    int x;
    int y;
};

struct PakCancelActionView;
/**
 * @behavior Views the pak menu state read when a pak action is cancelled, exposing the player, the controller index and the dialog list.
 */
struct PakCancelActionView {
    char a[28];
    struct Player *player;
    s32 controller;
    s32 dialogList;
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
