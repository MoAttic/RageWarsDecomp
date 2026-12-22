#ifndef CAMERA_CAMERA_POSTSCREENMESSAGE_H
#define CAMERA_CAMERA_POSTSCREENMESSAGE_H
#include "types.h"
struct CCameraText_t;
struct GameplayCamera;
struct ScreenMessageOwner;
extern struct CCameraText_t *Camera_PostScreenMessage(struct ScreenMessageOwner *owner, struct GameplayCamera *pool, u8 *text);
#endif
