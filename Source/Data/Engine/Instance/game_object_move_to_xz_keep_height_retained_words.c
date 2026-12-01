#if defined(VERSION_EU_X)

















































































































































































































































#include "Engine/Cache/cache.h"




typedef struct Shared_PoseJointRef Shared_PoseJointRef;


struct Shared_PoseJointRef {
    s16 pos;
    s16 rot;
};


typedef struct Shared_PoseDefaultFrame Shared_PoseDefaultFrame;


struct Shared_PoseDefaultFrame {
    CVector3 pos;
    s16 rot[4];
};


typedef struct Shared_PoseTrack Shared_PoseTrack;


struct Shared_PoseTrack {
    Shared_PoseJointRef *joints;
    Shared_PoseDefaultFrame *frames;
    void *posTable;
    void *rotTable;
    s32 rotFrame0;
    s32 rotFrame1;
    s32 posFrame0;
    s32 posFrame1;
    f32 blend;
};


typedef struct Shared_PoseFlags Shared_PoseFlags;


struct Shared_PoseFlags {
    s32 frame;
    s32 blend;
    s32 mode;
};


typedef struct Shared_FrameProfile Shared_FrameProfile;


struct Shared_FrameProfile {
    u64 start;
    u32 unknown08[2];
    s32 frame;
    s32 prevCount;
    s32 count;
    u32 reservedWord;
    f32 prev;
    f32 cur;
    f32 avg;
};


typedef f32 PoseMatrix[4][4];


typedef void (*PoseCallback)(PoseMatrix, Shared_PoseContext *);


typedef struct SceneModelRef {
    u8 pad0[0x1C];
    u32 viewMask;
} SceneModelRef;


typedef struct SceneObject SceneObject;


typedef struct DrawContext {
    s32 visible;
    s32 hasSecond;
    struct GameplayCamera *camera;
    void *first;
    void *second;
    f32 *offset;
    s32 pad;
} DrawContext;


struct SceneObject {
    u8 pad0;
    s8 firstKey;
    s8 secondKey;
    u8 pad3[0x11];
    SceneModelRef *model;
    u8 pad18[0x5C];
    f32 transform[16];
    u8 padB4[0xC];
    Gfx *cached;
    s32 resource;
    u8 padC8[8];
    s32 resourceFlags;
    u8 padD4[0x14];
    Box bounds;
    u32 flags;
    u8 pad104[0x6C];
    s32 behaviorFlags;
    u8 pad174[0x108];
    void (*draw)(SceneObject *, void *, DrawContext *);
    u8 pad280[0xC];
    void (*update)(SceneObject *, void *);
};





typedef struct InteractionDescriptor { s32 kind; char pad4[0x10]; s32 flags; } InteractionDescriptor;


typedef struct InteractionLink { char pad0[0x1C]; s32 flags; char pad20[0x83C]; s32 linked; } InteractionLink;


typedef struct InteractionActor {
    u8 kind; char pad1[0x17]; InteractionDescriptor *descriptor;
    char pad1C[0xE4]; s32 flags; char pad104[0x9C]; InteractionLink *attached;
    char pad1A4[0x34]; InteractionLink *player;
} InteractionActor;

struct {
    s32 g_collisionMovementCount;
    s32 g_collisionPeakMovementCount;
    s32 g_collisionSweepCount;
    s32 g_collisionPeakSweepCount;
    s32 g_cinemaLastUpdatedFrame;
    u8 retainedFloatWords[12];
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4))) = {
    0,
    0,
    0,
    0,
    -1,
    { 0x3f, 0xc6, 0xcf, 0x43, 0x3f, 0xc6, 0xaf, 0x3a, 0x3f, 0xc6, 0x8f, 0x30 }
};
#endif

#if defined(VERSION_US)

















































































































































































































































#include "Engine/Cache/cache.h"




typedef struct Shared_PoseJointRef Shared_PoseJointRef;


struct Shared_PoseJointRef {
    s16 pos;
    s16 rot;
};


typedef struct Shared_PoseDefaultFrame Shared_PoseDefaultFrame;


struct Shared_PoseDefaultFrame {
    CVector3 pos;
    s16 rot[4];
};


typedef struct Shared_PoseTrack Shared_PoseTrack;


struct Shared_PoseTrack {
    Shared_PoseJointRef *joints;
    Shared_PoseDefaultFrame *frames;
    void *posTable;
    void *rotTable;
    s32 rotFrame0;
    s32 rotFrame1;
    s32 posFrame0;
    s32 posFrame1;
    f32 blend;
};


typedef struct Shared_PoseFlags Shared_PoseFlags;


struct Shared_PoseFlags {
    s32 frame;
    s32 blend;
    s32 mode;
};


typedef struct Shared_FrameProfile Shared_FrameProfile;


struct Shared_FrameProfile {
    u64 start;
    u32 unknown08[2];
    s32 frame;
    s32 prevCount;
    s32 count;
    u32 reservedWord;
    f32 prev;
    f32 cur;
    f32 avg;
};


typedef f32 PoseMatrix[4][4];


typedef void (*PoseCallback)(PoseMatrix, Shared_PoseContext *);


typedef struct SceneModelRef {
    u8 pad0[0x1C];
    u32 viewMask;
} SceneModelRef;


typedef struct SceneObject SceneObject;


typedef struct DrawContext {
    s32 visible;
    s32 hasSecond;
    struct GameplayCamera *camera;
    void *first;
    void *second;
    f32 *offset;
    s32 pad;
} DrawContext;


struct SceneObject {
    u8 pad0;
    s8 firstKey;
    s8 secondKey;
    u8 pad3[0x11];
    SceneModelRef *model;
    u8 pad18[0x5C];
    f32 transform[16];
    u8 padB4[0xC];
    Gfx *cached;
    s32 resource;
    u8 padC8[8];
    s32 resourceFlags;
    u8 padD4[0x14];
    Box bounds;
    u32 flags;
    u8 pad104[0x6C];
    s32 behaviorFlags;
    u8 pad174[0x108];
    void (*draw)(SceneObject *, void *, DrawContext *);
    u8 pad280[0xC];
    void (*update)(SceneObject *, void *);
};





typedef struct InteractionDescriptor { s32 kind; char pad4[0x10]; s32 flags; } InteractionDescriptor;


typedef struct InteractionLink { char pad0[0x1C]; s32 flags; char pad20[0x83C]; s32 linked; } InteractionLink;


typedef struct InteractionActor {
    u8 kind; char pad1[0x17]; InteractionDescriptor *descriptor;
    char pad1C[0xE4]; s32 flags; char pad104[0x9C]; InteractionLink *attached;
    char pad1A4[0x34]; InteractionLink *player;
} InteractionActor;

struct {
    s32 g_collisionMovementCount;
    s32 g_collisionPeakMovementCount;
    s32 g_collisionSweepCount;
    s32 g_collisionPeakSweepCount;
    s32 g_cinemaLastUpdatedFrame;
    u8 retainedParticleTagText[12];
} g_gameObjectMoveToXzKeepHeightRetainedWords __attribute__((aligned(4))) = {
    0,
    0,
    0,
    0,
    -1,
    { 0x50, 0x41, 0x52, 0x54, 0x49, 0x43, 0x4c, 0x45, 0x5f, 0x49, 0x4d, 0x50 }
};
#endif
