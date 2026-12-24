#ifndef ENGINE_GHOT_H
#define ENGINE_GHOT_H
#include "types.h"
#include "Common/sharedplayer.h"
#include "Common/vector4f.h"
typedef struct AttachmentTable AttachmentTable;
typedef struct ModelAttachmentEffect ModelAttachmentEffect;
typedef struct AttachmentEffectBinding AttachmentEffectBinding;

/**
 * Eight-byte attachment effect payload.
 *
 * @behavior Holds the particle life base and range, the chance, a modifier byte, and the count base and range. The event dispatcher writes halfwords at 0 and 2 and bytes at 4 through 7, then passes the two words by value. It is the bounded call payload, distinct from the larger persistent effect parameters.
 */
typedef struct AttachmentEffectFields {
    s16 lifeBase;
    s16 lifeRange;
    s8 chance;
    s8 modifier;
    s8 countBase;
    s8 countRange;
} AttachmentEffectFields;

/**
 * Attachment effect payload as it is passed to a call.
 *
 * @behavior Holds the same payload as the field view and as the two O32 words it is transported in. The union gives it the measured four-byte alignment without compiler attributes.
 */
typedef union AttachmentEffectArgs {
    AttachmentEffectFields fields;
    s32 words[2];
} AttachmentEffectArgs;

/**
 * Binding of an attachment effect to a bone.
 *
 * @behavior Holds the effect mask that selects the effect and the index of the bone it attaches to.
 */
struct AttachmentEffectBinding {
    u32 effectMask;
    u16 boneIndex;
    char pad4[0xE];
};
/**
 * Attachment effect entry of a model.
 *
 * @behavior Holds the effect mask and the bone the effect is attached to.
 */
struct ModelAttachmentEffect {
    char pad0[0xC];
    u32 effectMask;
    u16 bone;
    u16 reserved;
};
/**
 * Table of attachment nodes of a model.
 *
 * @behavior Holds the byte stride of one node and the first byte of the node data, where each node's first byte is its node kind.
 */
struct AttachmentTable {
    s32 stride;
    u8 pad4[0x6A];
    u8 bytes[1];
};

struct ModelAttachmentEffect;
struct AttachmentTable;
struct MatrixF;
struct LevelActor;
extern void Ghot_DispatchAttachmentEffects(struct ModelAttachmentEffect *effectAttachments, s32 attachmentsRemaining, struct MatrixF *attachmentMatrices, struct LevelActor *actor, struct AttachmentTable *attachmentNodes);
#endif
