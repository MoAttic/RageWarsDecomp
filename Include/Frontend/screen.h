#ifndef FRONTEND_SCREEN_H
#define FRONTEND_SCREEN_H
#include "types.h"
/**
 * The render settings the frontend applies with a video mode: dither filter, antialiasing, video mode variant and the texture filter and perspective overrides.
 * @behavior Selects how the frontend renders, which the video mode code reads when it applies a mode.
 */
struct FrontendRenderConfig {
    s32 viDitherFilterEnabled;
    s32 antialiasingEnabled;
    s32 videoModeVariant;
    s32 textureFilterOverride;
    s32 texturePerspectiveOverride;
};
typedef struct FrontendRenderConfig FrontendRenderConfig;
extern void Frontend_ApplyVideoMode(void);
extern void Frontend_SetVideoViewport(s32 width, s32 height, s32 x, s32 y, s32 borderX, s32 borderY);
extern void Frontend_AdvanceVideoMode(void);
extern void Frontend_ApplyScreenModeValue(s32 value);
extern void Frontend_StartScreenModeFade(void);
extern void Frontend_UpdateScreenMode(void);
int *Frontend_GetScreenModePalette(void);
#endif
