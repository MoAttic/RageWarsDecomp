#ifndef ENGINE_GHOT_H
#define ENGINE_GHOT_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector.h"
#include "Common/vector4f.h"
typedef struct AttachmentTable AttachmentTable;
typedef struct ModelAttachmentEffect ModelAttachmentEffect;
typedef struct AttachmentEffectBinding AttachmentEffectBinding;

/**
 * Eight byte attachment effect payload.
 *
 * @behavior The event dispatcher writes the halfwords and bytes, then passes the two words by value.
 */
typedef struct AttachmentEffectFields {
    /** Base particle life. @behavior MUST be scaled by the model particle scale. */
    s16 lifeBase;
    /** Random life range. @behavior MUST be in the same units as lifeBase. */
    s16 lifeRange;
    /** Spawn chance byte. @behavior The attachment dispatch MUST write zero. */
    s8 chance;
    /** Modifier byte. @behavior The attachment dispatch MUST write zero. */
    s8 modifier;
    /** Base particle count. @behavior The attachment dispatch MUST write zero. */
    s8 countBase;
    /** Random count range. @behavior The attachment dispatch MUST write zero. */
    s8 countRange;
} AttachmentEffectFields;

/**
 * Attachment effect payload as it is passed to a call.
 *
 * @behavior Gives the field view and the two O32 words the same storage with four byte alignment.
 */
typedef union AttachmentEffectArgs {
    /** Field view. @behavior Writers MUST fill it. */
    AttachmentEffectFields fields;
    /** Word view. @behavior Calls MUST pass it by value. */
    s32 words[2];
} AttachmentEffectArgs;

/**
 * Binding of an attachment effect to a bone.
 *
 * @behavior Views the mask and bone of a model attachment entry.
 */
struct AttachmentEffectBinding {
    /** Effect mask. @behavior It MUST select the effect. */
    u32 effectMask;
    /** Bone index. @behavior It MUST select the bone matrix and node. */
    u16 boneIndex;
};
/**
 * Attachment effect entry of a model.
 *
 * @behavior Gives the local position, the effect mask and the bone of one attachment.
 */
struct ModelAttachmentEffect {
    /** Position in bone space, in fixed point. @behavior MUST be transformed by the bone matrix and scaled by 1/65536. */
    CVector3 position;
    /** Effect mask. @behavior Entries whose mask misses the actor render flags MUST be skipped. */
    u32 effectMask;
    /** Bone index. @behavior MUST index the matrices and nodes. */
    u16 bone;
};
/**
 * Skeleton node of a model, named after the original CROMNode record.
 *
 * @behavior Holds the fields the attachment dispatch reaches; records are spaced by the table stride.
 */
typedef struct AttachmentNode {
    /** Corners of the node bounds. @behavior The dispatch MUST NOT change them. */
    CVector3 boundsCorners[8];
    /** Largest extent of the bounds. @behavior The dispatch MUST NOT change it. */
    f32 maxBounds;
    /** Index of the parent node. @behavior A negative value MUST mean the root. */
    s8 parentIndex;
    /** Symbol of the node. @behavior The dispatch MUST NOT change it. */
    u8 symbol;
    /** Material type of the node. @behavior Type 5 MUST add effect flag 2. */
    u8 materialType;
} AttachmentNode;

/**
 * Node section of a model.
 *
 * @behavior Ghot_DispatchAttachmentEffects finds the node of a bone by the stride.
 */
struct AttachmentTable {
    /** Byte stride of one node. @behavior Node lookups MUST step by it. */
    s32 stride;
    /** Number of nodes. @behavior Bone indices MUST stay below it. */
    s32 count;
    /** First node. @behavior Later nodes MUST follow at the stride. */
    AttachmentNode nodes[1];
};

struct ModelAttachmentEffect;
struct AttachmentTable;
struct MatrixF;
struct LevelActor;
extern void Ghot_DispatchAttachmentEffects(struct ModelAttachmentEffect *effectAttachments, s32 attachmentsRemaining, struct MatrixF *attachmentMatrices, struct LevelActor *actor, struct AttachmentTable *attachmentNodes);
#endif
