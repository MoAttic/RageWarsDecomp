<!-- cakeunbake:generated, do not edit by hand -->

[Prev](model_instance.md) | [Up](../../Home.md) | [Next](model_tree_region_operations.md)

# model_preview_transform

Source: `Include/Common/model_preview_transform.h`

## Data

### struct ModelPreviewRotationSpeedView

```c
struct ModelPreviewRotationSpeedView
```

No docblock yet.

Behavior:

- Model preview view exposing the rotation speed vector at offset 0x28.

### struct ModelPreviewPositionView

```c
struct ModelPreviewPositionView
```

No docblock yet.

Behavior:

- Model preview view exposing the position vector at offset 0x10.

### struct StateFrontendInitModelPreviewTransform

```c
struct StateFrontendInitModelPreviewTransform
```

No docblock yet.

Behavior:

- Initial transform of a model preview with two vectors, rotation and rotation speed stored as float bit words, and a model id.

### struct PreviewRotationView

```c
struct PreviewRotationView
```

No docblock yet.

Behavior:

- Model preview view exposing the rotation vector at offset 0x1C.

## Functions

None.

---

## Related

- Uses: [small_records](small_records.md)
- Used By: [menu_model_preview](menu_model_preview.md), [menu_screen_setup](menu_screen_setup.md), [Include/Frontend/frontend](../Frontend/frontend.md)
- Related Blobs: none
