<!-- cakeunbake:generated, do not edit by hand -->

[Prev](geometry.md) | [Up](../../Home.md) | [Next](graphics_math.md)

# ghot

Source: `Include/Engine/ghot.h`, `Source/Engine/ghot.c`

## Data

### struct AttachmentEffectFields

```c
struct AttachmentEffectFields
```

Eight-byte attachment effect payload.

Behavior:

- Holds the particle life base and range, the chance, a modifier byte, and the count base and range. The event dispatcher writes halfwords at 0 and 2 and bytes at 4 through 7, then passes the two words by value. It is the bounded call payload, distinct from the larger persistent effect parameters.

### struct AttachmentEffectArgs

```c
struct AttachmentEffectArgs
```

Attachment effect payload as it is passed to a call.

Behavior:

- Holds the same payload as the field view and as the two O32 words it is transported in. The union gives it the measured four-byte alignment without compiler attributes.

### struct AttachmentEffectBinding

```c
struct AttachmentEffectBinding
```

Binding of an attachment effect to a bone.

Behavior:

- Holds the effect mask that selects the effect and the index of the bone it attaches to.

### struct ModelAttachmentEffect

```c
struct ModelAttachmentEffect
```

Attachment effect entry of a model.

Behavior:

- Holds the effect mask and the bone the effect is attached to.

### struct AttachmentTable

```c
struct AttachmentTable
```

Table of attachment nodes of a model.

Behavior:

- Holds the byte stride of one node and the first byte of the node data, where each node's first byte is its node kind.

## Functions

### Ghot_DispatchAttachmentEffects

```c
void Ghot_DispatchAttachmentEffects(ModelAttachmentEffect *effectAttachments, s32 attachmentsRemaining, struct MatrixF *attachmentMatrices, LevelActor *actor, AttachmentTable *attachmentNodes);
```

Runs the per-frame effects of the model attachment points that an actor's render flags enable.

Behavior:

- Skips entries whose effect mask shares no bit with the actor render flags. It transforms each entry's local position by its bone matrix, scales it by 1/65536 and acts on the mask: most bits spawn a fixed actor effect, 0x10000000 stores secondaryAttachmentPosition, and 64 stores attachmentPosition and spawns particle groups for the matching poses. Bits 0x800000 to 0x4000000 deliver a type 3 contact effect with particle life range 5 to 20.

Parameters:

- `effectAttachments`: First of the attachment entries; each gives a local position, an effect mask and a bone index.
- `attachmentsRemaining`: Number of entries to walk.
- `attachmentMatrices`: Bone matrices, indexed by each entry's bone index.
- `actor`: Actor that owns the attachments; supplies the render flags, definition kind and pose, and receives the stored positions.
- `attachmentNodes`: Node table indexed by bone index; a node whose first byte is 5 adds effect flag 2.

Note: The mask is matched as a whole value, so an entry with several bits set runs none of the cases. Masks 2 and 8 spawn effects only in non-DE builds.
Note: Mask 64 emits particle group 138 for definition kind 1 at animation marker 33, or kind 11 in player pose 38; it also emits group 230 while motionThreshold is below the emission threshold.

---

## Related

- Uses: [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector4f](../../Include/Common/vector4f.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md)
- Used By: [gobjinst](Instance/gobjinst.md)
- Related Blobs: none
