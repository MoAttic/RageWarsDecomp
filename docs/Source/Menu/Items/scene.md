<!-- cakeunbake:generated, do not edit by hand -->

[Prev](return.md) | [Up](../../../Home.md) | [Next](session.md)

# scene

Source: `Source/Menu/Items/scene.c`

## Data

None.

## Functions

### Scene_CopySimpleModelHeader

```c
void Scene_CopySimpleModelHeader(void *level, void *buffer, s32 name);
```

Loads a model of a level and copies its simple model header into a caller buffer.

Behavior:

- When the id is not in the level, stores 0 in the third word of buffer. Otherwise requests the model resources from the cache, copies the header and releases them. If any request fails, buffer is left unchanged.

Parameters:

- `level`: Loaded level that holds the model id table and the indexed model directory. MUST be valid.
- `buffer`: Destination SimpleModelHeader. MUST be large enough for one.
- `name`: Model id to find; only its low 16 bits are compared.

---

## Related

- Uses: [Source/Engine/scene](../../Engine/scene.md), [Source/Engine/session](../../Engine/session.md)
- Used By: none
- Related Blobs: none
