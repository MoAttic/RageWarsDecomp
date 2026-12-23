<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak_load.md) | [Up](../../Home.md) | [Next](pak_profile_prompt_views.md)

# pak_preview_views

Source: `Include/Menu/pak_preview_views.h`

## Data

### struct PakControllerRequestView

```c
struct PakControllerRequestView
```

Partial view of a pak controller request whose button flags view sits at offset 0x20.

Behavior:

- Lets pak code reach the controller button flags of a request.

### struct PakPreviewSelectionView

```c
struct PakPreviewSelectionView
```

Partial view of a pak preview selection whose target pointer sits at offset 0xC.

Behavior:

- Lets pak code reach the target that a disabled preview selection points at.

### struct PakChannelResultView

```c
struct PakChannelResultView
```

Partial view of a pak channel result with its result code at offset 0x1C and its pak slot.

Behavior:

- Reports how a pak channel operation ended and which slot it ran on.

### struct PakPreview

```c
struct PakPreview
```

The pak preview block g_controllerPakSnapshotPayload: a position, a packed value and the colour depth.

Behavior:

- Holds the preview image data a pak snapshot saves, its position, packed value, handle and colour depth.

### struct PakSelectedPromptView

```c
struct PakSelectedPromptView
```

Partial view of a selected prompt with two values at offset 0x1C and a resource pointer.

Behavior:

- Gives pak prompts the two values and the resource of the choice made.

## Functions

None.

---

## Related

- Uses: [types](../types.md)
- Used By: [snapshot_payload](Pak/snapshot_payload.md), [volume](../../Source/Engine/volume.md)
- Related Blobs: none
