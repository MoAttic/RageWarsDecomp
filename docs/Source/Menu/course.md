<!-- cakeunbake:generated, do not edit by hand -->

[Prev](choice.md) | [Up](../../Home.md) | [Next](encoded.md)

# course

Source: `Include/Menu/course.h`, `Source/Menu/course.c`

## Data

### struct CourseSelectionState

```c
struct CourseSelectionState
```

The 32 byte state of the German course options screen, laid out as CourseOptionsScreen.

Behavior:

- Menu_CreateGermanCourseOptions MUST allocate it for the whole life of the screen.

## Functions

### Menu_CreateGermanCourseOptions

```c
extern s32 Menu_CreateGermanCourseOptions(s32 owner);
```

Builds the course options screen of the German version.

Behavior:

- The screen state MUST be freed when the screen closes.

Parameters:

- `owner`: address of the screen's root widget.

Returns: 0.

### Menu_CreateGermanCourseOptions

```c
s32 Menu_CreateGermanCourseOptions(s32 owner);
```

Pointer hazard: The allocation and widget lookups are not checked.

Builds the course options screen of the German version.

Behavior:

- Allocates the 32 byte g_courseOptionsScreen state, creates an overlay node and shows widget 899 in its four slots, sets byte 16 (alpha) of widget 901 to 140 and hides it when the previous screen owner is 22. It records the three rows and the used join slot count, redraws the rows, activates controller handling and shows the cursor (widget 908) of the first row only.

Parameters:

- `owner`: Address of the screen's root widget; MUST contain widgets 901, 902, 911 and 912.

Returns: 0.

---

## Related

- Uses: [player_join_requests](../../Include/Common/player_join_requests.md), [types](../../Include/types.md)
- Used By: none
- Related Blobs: none
