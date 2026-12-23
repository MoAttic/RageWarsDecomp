#ifndef MENU_TRACK_TYPES_H
#define MENU_TRACK_TYPES_H
#include "types.h"
#include "Common/sharedplayer.h"

/**
 * The leading 0x54 bytes of a track object, with its position at offset 8.
 * @behavior Gives track playback the position of a tracked object.
 */
typedef struct SharedTrackObjectPrefix {
    u32 reservedElements[2];
    CVector3 position;
    u8 reservedBytes[0x3C];
} SharedTrackObjectPrefix;

/**
 * A tracked object with its prefix and its yaw.
 * @behavior Holds the position and facing that track playback writes for an object.
 */
typedef struct SharedTrackObject {
    SharedTrackObjectPrefix prefix;
    u8 reservedBytes1[0x1C];
    f32 yaw;
} SharedTrackObject;

/**
 * A tracked camera with its distance, pitch and position.
 * @behavior Holds the camera placement that track playback writes each frame.
 */
typedef struct SharedTrackCamera {
    u8 reservedBytes2[0x28];
    f32 distance;
    f32 pitch;
    u8 reservedBytes3[8];
    CVector3 position;
} SharedTrackCamera;


#endif
