<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../CharacterPreview/character_preview.md) | [Up](../../../Home.md) | [Next](../Ui/event_handler_record.md)

# decode

Source: `Include/Data/Decode/decode.h`

## Data

### struct Huffman5ZeroRuns

```c
struct Huffman5ZeroRuns
```

Huffman table of five bit zero runs.

Behavior:

- The decoder reads its description and 546 table words from this record.

### struct Huffman9ZeroRuns

```c
struct Huffman9ZeroRuns
```

Huffman table of nine bit zero runs.

Behavior:

- The decoder reads its description and 986 table words from this record.

### struct HuffmanSingleZeroRuns

```c
struct HuffmanSingleZeroRuns
```

Huffman table of single zero runs.

Behavior:

- The decoder reads its description and 106 table words from this record.

## Functions

None.

---

## Related

- Uses: [rest_source_records](../rest_source_records.md), [types](../../types.md)
- Used By: [decoder](../../../Source/Engine/Audio/decoder.md)
- Related Blobs: none
