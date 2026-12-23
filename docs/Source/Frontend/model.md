<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menuimage.md) | [Up](../../Home.md) | [Next](node.md)

# model

Source: `Source/Frontend/model.c`

## Data

None.

## Functions

### Model_SetPreviewModel

```c
s32 Model_SetPreviewModel(struct RecordFrontendSetPreviewModel *record, s32 count);
```

Stores a model count in the record and looks up the model handle for it, or -1 when the count is not positive.

Behavior:

- Selects the preview model for a count and returns its handle. A count that is not positive yields -1.

Parameters:

- `record`: preview model record.
- `count`: model identifier to show.

Returns: the handle stored in the record.

### Model_GetModelRecordCount

```c
s32 Model_GetModelRecordCount(s32 *record);
```

Reads the model count of a preview record.

Behavior:

- Returns how many models the preview record holds.

Parameters:

- `record`: preview model record.

Returns: the count field.

### Model_SetPreviewRenderFlags

```c
void Model_SetPreviewRenderFlags(struct ObjectB8 *object, s32 value);
```

Stores the preview render flags of a model object.

Behavior:

- Sets the flags that control how the preview model is drawn.

Parameters:

- `object`: model object.
- `value`: render flags to store.

### Model_GetPreviewPosition

```c
struct Triple Model_GetPreviewPosition(struct StateFrontendInitModelPreviewTransform *object);
```

Reads the preview position vector of a model object.

Behavior:

- Returns where the preview model is placed.

Parameters:

- `object`: model object.

Returns: the position vector by value.

### Model_SetModelPreviewPosition

```c
void Model_SetModelPreviewPosition(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Stores the preview position vector of a model object.

Behavior:

- Moves the preview model to the given position.

Parameters:

- `object`: model object.
- `vector`: position vector to store.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
