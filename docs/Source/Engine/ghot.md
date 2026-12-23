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

Spawns the effects attached to an actor's model.

Behavior:

- Walks the attachment list and skips each entry whose effect mask does not match the actor render flags. It places the entry at its node matrix position and spawns the effect the mask selects. Mask 64 spawns the attack particle groups only for the matching actor poses, and masks 0x10000000, 0x800000 and 0x1000000 store a second position or a particle life range instead.

Parameters:

- `effectAttachments`: First attachment entry.
- `attachmentsRemaining`: Number of entries to walk.
- `attachmentMatrices`: Node matrices that place each entry.
- `actor`: Actor that owns the attachments.
- `attachmentNodes`: Node table giving the byte stride and node kind.

---

## Related

- Uses: [animationtriggerdefinition](../../Include/Common/animationtriggerdefinition.md), [sharedplayer](../../Include/Common/sharedplayer.md), [vector4f](../../Include/Common/vector4f.md), [engine_data_source](../../Include/System/engine_data_source.md), [types](../../Include/types.md)
- Used By: [gobjinst](Instance/gobjinst.md)
- Related Blobs: none
