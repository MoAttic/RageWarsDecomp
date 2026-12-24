<!-- cakeunbake:generated, do not edit by hand -->

[Prev](ppdecom.md) | [Up](../../Home.md) | [Next](rumble.md)

# resource_sort

Source: `Source/Engine/resource_sort.c`

## Data

None.

## Functions

### PpDecom_QuickSortRecords

```c
void PpDecom_QuickSortRecords(char *base, u32 num, u32 width, s32 (*compare)(char *, char *), void (*swap)(char *, char *));
```

Sorts fixed-width records in place with an iterative quicksort.

Behavior:

- Partitions around the middle element, pushes the larger side onto a 30-entry stack and continues with the smaller, and hands ranges of eight or fewer records to PpDecom_SelectionSortRange. Fewer than two records or a zero width return at once. The sort is not stable.

Parameters:

- `base`: First record.
- `num`: Number of records.
- `width`: Size of one record in bytes.
- `compare`: Orders two records, positive when the first is greater.
- `swap`: Exchanges two records; it MAY be called with the same record twice.

### PpDecom_SelectionSortRange

```c
void PpDecom_SelectionSortRange(u32 firstRecord, u32 lastRecord, s32 width, s32 (*compareRecords)(u32, u32), void (*swapRecords)(u32, u32));
```

Sorts a short range of fixed-width records by selection.

Behavior:

- Repeatedly finds the greatest record in the unsorted range, swaps it to the end of that range and shrinks the range by one record. Does nothing unless firstRecord is below lastRecord.

Parameters:

- `firstRecord`: Address of the first record.
- `lastRecord`: Address of the last record, a whole number of widths after the first.
- `width`: Size of one record in bytes; positive.
- `compareRecords`: Orders two records, positive when the first is greater.
- `swapRecords`: Exchanges two records; it MAY be called with the same record twice.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
