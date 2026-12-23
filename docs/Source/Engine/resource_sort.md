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

- Partitions around the middle element, pushes one side onto a 30-entry stack and continues with the other, and hands ranges of eight or fewer records to PpDecom_SelectionSortRange. Fewer than two records or a zero width return at once.

Parameters:

- `base`: First record.
- `num`: Number of records.
- `width`: Size of one record in bytes.
- `compare`: Orders two records, positive when the first is greater.
- `swap`: Exchanges two records.

### PpDecom_SelectionSortRange

```c
void PpDecom_SelectionSortRange(u32 firstRecord, u32 lastRecord, s32 width, s32 (*compareRecords)(u32, u32), void (*swapRecords)(u32, u32));
```

Sorts a short range of fixed-stride records by selection.

Behavior:

- Repeatedly finds the greatest record in the unsorted range and swaps it to the end of that range, then shrinks the range by one record.

Parameters:

- `firstRecord`: Address of the first record.
- `lastRecord`: Address of the last record.
- `width`: Size of one record in bytes.
- `compareRecords`: Orders two records, positive when the first is greater.
- `swapRecords`: Exchanges two records.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
