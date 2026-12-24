#ifndef COMMON_MODEL_INSTANCE_H
#define COMMON_MODEL_INSTANCE_H
#include "types.h"
#include "Common/vector.h"
#include "Common/vector4f.h"
typedef struct ActorInstanceBody ActorInstanceBody;
typedef struct ObjectSceneChangeInstanceModel ObjectSceneChangeInstanceModel;

/**
 * Motion, orientation and resource block of an actor instance, from offset 0x1C to 0xE4.
 *
 * @behavior Gives the views of an actor record one layout for the data between its definition and its type flag,
 *    named after the original debug records of CGameObjectInstance.
 */
struct ActorInstanceBody {
    /** Velocity of the instance. @behavior A landed hit MUST add its impulse to it. */
    CVector3 velocity; /* +0x00 */
    /** Current that pushes the instance. @behavior Motion code MUST treat it as separate from velocity. */
    CVector3 current; /* +0x0C */
    /** Instance that this one stands on. @behavior MAY be null. */
    void *instanceBelow; /* +0x18 */
    /** Collision flag bits. @behavior Collision code MUST set them for the last move. */
    u32 collisionFlags; /* +0x1C */
    /** Material of the ground below. @behavior MUST follow the last ground test. */
    s32 groundMaterial; /* +0x20 */
    /** Height of the ground below. @behavior MUST follow the last ground test. */
    f32 groundHeight; /* +0x24 */
    /** Normal of the ground below. @behavior MUST follow the last ground test. */
    CVector3 groundNormal; /* +0x28 */
    /** Scale of the instance. @behavior Matrix building MUST apply it. */
    CVector3 scale; /* +0x34 */
    /** Orientation that tilts the instance to the ground. @behavior Matrix building MUST apply it. */
    CQuatern groundOrientation; /* +0x40 */
    /** Heading in radians. @behavior Turning toward a target MUST add to it. */
    f32 rotationY; /* +0x50 */
    /** Height of the collision volume above the origin. @behavior Collision code MUST offset by it. */
    f32 collisionYOffset; /* +0x54 */
    /** World matrix of the instance. @behavior MUST be rebuilt after the orientation changes. */
    f32 orientation[16]; /* +0x58 */
    /** Matrices of the current frame. @behavior MAY be null until the instance is drawn. */
    void *drawMatrices; /* +0x98 */
    /** Matrices of the previous frame. @behavior MAY be null until the instance is drawn. */
    void *lastFrameDrawMatrices; /* +0x9C */
    /** Shadow matrix. @behavior MAY be null when the instance casts no shadow. */
    void *shadowMatrix; /* +0xA0 */
    /** Display list of the instance. @behavior MAY be null. */
    void *displayList; /* +0xA4 */
    /** Object info resource. @behavior MUST be requested before the model is used. */
    void *objectInfo; /* +0xA8 */
    /** Animation resource. @behavior MUST be requested before an animation plays. */
    void *animations; /* +0xAC */
    /** Model index resource. @behavior MUST map a model number to its data. */
    void *modelsIndex; /* +0xB0 */
    /** Size of the object info resource. @behavior MUST match the loaded resource. */
    u32 objectInfoSize; /* +0xB4 */
    /** Size of the model index resource. @behavior MUST match the loaded resource. */
    u32 modelsIndexSize; /* +0xB8 */
    /** Model currently loaded. @behavior A change MUST request the new model data. */
    s32 currentModelIndex; /* +0xBC */
    /** Data of the loaded model. @behavior MAY be null while it loads. */
    void *modelData; /* +0xC0 */
    /** Size of the model data. @behavior MUST match the loaded resource. */
    u32 modelSize; /* +0xC4 */
};

/**
 * Actor record read when a scene switches its model.
 *
 * @behavior Views an actor or weapon instance so that its model number and type flag can change together.
 */
struct ObjectSceneChangeInstanceModel {
    /** Instance category. @behavior The model switch MUST leave it unchanged. */
    u8 type; /* +0x00 */
    /** Model number. @behavior The model switch MUST leave it unchanged. */
    s8 modelNumber; /* +0x01 */
    /** Shadow model number. @behavior The model switch MUST leave it unchanged. */
    s8 shadowModelNumber; /* +0x02 */
    /** Texture number. @behavior The model switch MUST leave it unchanged. */
    s8 textureNumber; /* +0x03 */
    /** Index of the model in the level table. @behavior MUST be updated before the model loads. */
    s16 index; /* +0x04 */
    /** Original record padding. @readers none. @behavior Callers MUST NOT rely on it. */
    u8 pad[2]; /* +0x06 */
    /** World position. @behavior The model switch MUST leave it unchanged. */
    CVector3 position; /* +0x08 */
    /** Collision region that holds the instance. @behavior MAY be null. */
    void *currentRegion; /* +0x14 */
    /** Actor definition. @behavior MAY be null. */
    void *definition; /* +0x18 */
    /** Motion and resource block. @behavior The model load MUST update its resource fields. */
    ActorInstanceBody body; /* +0x1C */
    /** Model id. @behavior A new id that differs MUST trigger a model load. */
    u16 id; /* +0xE4 */
} __attribute__((packed, aligned(2)));
#endif
