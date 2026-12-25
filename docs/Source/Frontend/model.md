<!-- cakeunbake:generated, do not edit by hand -->

[Prev](menuimage.md) | [Up](../../Home.md) | [Next](node.md)

# model

Source: `Source/Frontend/model.c`

## Data

None.

## Functions

### Model_SetPreviewModel

```c
s32 Model_SetPreviewModel(struct StateFrontendInitModelPreviewTransform *record, s32 count);
```

Chooses which model a preview record shows.

Behavior:

- Stores the model id in the record, then stores the world's index for that id, or -1 when the id is not positive.

Parameters:

- `record`: preview record to update.
- `count`: model id to show; 0 or less shows none.

Returns: the stored model index, or -1.

### Model_GetModelRecordCount

```c
s32 Model_GetModelRecordCount(s32 *record);
```

Reads the model id a preview record was last given, which callers test for nonzero before drawing it.

Behavior:

- Changes nothing.

Parameters:

- `record`: preview record, passed as a word pointer.

Returns: the stored model id; 0 or less means no model.

### Model_SetPreviewRenderFlags

```c
void Model_SetPreviewRenderFlags(struct MenuModelItem *object, s32 value);
```

Writes the render flags word at offset 0xB8 of a preview record.

Behavior:

- Stores value without validating it.

Parameters:

- `object`: preview record.
- `value`: flags word to store.

### Model_GetPreviewPosition

```c
struct Triple Model_GetPreviewPosition(struct StateFrontendInitModelPreviewTransform *object);
```

Reads where a model preview is placed.

Behavior:

- Changes nothing.

Parameters:

- `object`: preview transform.

Returns: a copy of the position vector.

### Model_SetModelPreviewPosition

```c
void Model_SetModelPreviewPosition(struct StateFrontendInitModelPreviewTransform *object, struct Triple vector);
```

Places a model preview.

Behavior:

- Overwrites the preview's position vector.

Parameters:

- `object`: preview transform.
- `vector`: new position.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
