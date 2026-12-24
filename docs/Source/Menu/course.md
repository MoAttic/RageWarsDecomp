<!-- cakeunbake:generated, do not edit by hand -->

[Prev](choice.md) | [Up](../../Home.md) | [Next](encoded.md)

# course

Source: `Include/Menu/course.h`, `Source/Menu/course.c`

## Data

### struct CourseSelectionState

```c
struct CourseSelectionState
```

The German course options screen state.

## Functions

### Menu_CreateGermanCourseOptions

```c
s32 Menu_CreateGermanCourseOptions(s32 owner);
```

Creates the course options screen of the German build.

Behavior:

- Allocates the course selection state, shows the first overlay slot and builds the option widgets.

Parameters:

- `owner`: screen that hosts the options.

Returns: zero.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
