#ifndef MENU_TRACK_TYPES_H
#define MENU_TRACK_TYPES_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"

struct ActorDefinitionHeader;

/**
 * The first 0x50 bytes of a level actor, which track playback saves and restores.
 * @behavior Gives track playback the position of a tracked actor and a block to put back afterwards.
 */
typedef struct SharedTrackObjectPrefix {
    /** Actor kind. @behavior The restore MUST keep it. */
    u8 kind;
    /** Team of the actor. @behavior The restore MUST keep it. */
    s8 team;
    /** Spawn delay byte. @behavior The restore MUST keep it. */
    char spawnSecond;
    /** Draw pass of the actor. @behavior The restore MUST keep it. */
    s8 renderPass;
    /** Model index. @behavior The restore MUST keep it. */
    s16 modelIndex;
    /** World position. @behavior The collision sweep MUST move from it. */
    CVector3 position;
    /** Model word. @behavior The restore MUST keep it. */
    s32 model;
    /** Actor definition. @behavior The restore MUST keep it. */
    struct ActorDefinitionHeader *definition;
    /** Second position of the actor. @behavior The restore MUST keep it. */
    CVector3 position1;
    /** Motion angles. @behavior The restore MUST keep them. */
    CVector3 motionAngles;
    /** Attached object. @behavior The restore MUST keep it. */
    void *attached;
    /** Motion state. @behavior The restore MUST keep it. */
    s32 motionState;
    /** Motion index. @behavior The restore MUST keep it. */
    s32 motionIndex;
    /** Floor height. @behavior The restore MUST keep it. */
    f32 floorHeight;
    /** Floor normal. @behavior The restore MUST keep it. */
    CVector3 floorDirection;
} SharedTrackObjectPrefix;

/**
 * A level actor as track playback reads it: its saved prefix, scale, rotation and yaw.
 * @behavior Holds the position and facing that track playback reads for an actor.
 */
typedef struct SharedTrackObject {
    /** Saved leading block of the actor. @behavior MUST stay the first member. */
    SharedTrackObjectPrefix prefix;
    /** Scale of the actor. @behavior Playback MUST NOT change it. */
    CVector3 scale;
    /** Orientation of the actor. @behavior Playback MUST NOT change it. */
    CQuatern rotation;
    /** Heading of the actor. @behavior The track frame MUST rotate by it. */
    f32 yaw;
} SharedTrackObject;

/**
 * A tracked camera with its distance, pitch and position.
 * @behavior Holds the camera placement that track playback writes each frame.
 */
typedef struct SharedTrackCamera {
    u8 pad0[0x28];
    /** Horizontal angle of the view. @behavior Playback MUST reset it and add the yaw. */
    f32 distance;
    /** Vertical angle of the view. @behavior Playback MUST store the negated pitch. */
    f32 pitch;
    u8 pad30[8];
    /** Eye position. @behavior Playback MUST store the eye here. */
    CVector3 position;
} SharedTrackCamera;


#endif
