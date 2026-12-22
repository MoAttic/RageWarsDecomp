<!-- cakeunbake:generated, do not edit by hand -->

[Prev](image.md) | [Up](../../Home.md) | [Next](match.md)

# join

Source: `Source/Frontend/join.c`

## Data

None.

## Functions

### Frontend_SelectPreviousJoinModel

```c
s32 Frontend_SelectPreviousJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### Frontend_SelectNextJoinModel

```c
s32 Frontend_SelectNextJoinModel(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### Join_UpdateJoinRequestDisplay

```c
void Join_UpdateJoinRequestDisplay(s32 index);
```

No docblock yet.

### Join_SeatJoinRequests

```c
void Join_SeatJoinRequests(void);
```

No docblock yet.

### entryScore

```c
static inline s32 entryScore(void);
```

No docblock yet.

### activeCount

```c
static inline s32 activeCount(void);
```

No docblock yet.

### Join_GetJoinRequestRank

```c
s32 Join_GetJoinRequestRank(void);
```

No docblock yet.

### Join_RandomizeJoinRequestEntries

```c
void Join_RandomizeJoinRequestEntries(s32 count, s32 level);
```

No docblock yet.

### Join_ResetJoinRequestEntries

```c
void Join_ResetJoinRequestEntries(void);
```

No docblock yet.

### Join_CountOpenPlayerSlots

```c
s32 Join_CountOpenPlayerSlots(void);
```

No docblock yet.

### Join_CountUsedSlots

```c
s32 Join_CountUsedSlots(void);
```

No docblock yet.

### Join_GetJoinRankThreshold

```c
s32 Join_GetJoinRankThreshold(s32 column, s32 row);
```

No docblock yet.

### Join_ScoreJoinRequestEntries

```c
s32 Join_ScoreJoinRequestEntries(void);
```

No docblock yet.

### Join_FindJoinModelIndex

```c
s32 Join_FindJoinModelIndex(s32 row, s32 id);
```

No docblock yet.

### Join_DestroyJoinOptionsMenu

```c
s32 Join_DestroyJoinOptionsMenu(void);
```

No docblock yet.

### Join_PulseJoinSelectionHighlight

```c
s32 Join_PulseJoinSelectionHighlight(void *element, void *eventId, s32 delta);
```

No docblock yet.

### Join_RequestJoinOptionsExit

```c
s32 Join_RequestJoinOptionsExit(void);
```

No docblock yet.

### Join_RequestJoinOptionsExitAlternate

```c
s32 Join_RequestJoinOptionsExitAlternate(void);
```

No docblock yet.

### Join_SelectPreviousJoinRow

```c
s32 Join_SelectPreviousJoinRow(s32 element, s32 eventId, s32 eventPayload, s32 eventValue);
```

No docblock yet.

### Join_SelectNextJoinRow

```c
s32 Join_SelectNextJoinRow(s32 unusedObject, s32 unusedEvent, s32 unusedEventData, s32 eventValue);
```

No docblock yet.

### Join_CycleJoinRequestRank

```c
s32 Join_CycleJoinRequestRank(s32 element, s32 eventId, u32 eventData, s32 eventValue);
```

No docblock yet.

### Join_DispatchJoinOptionsEvent

```c
s32 Join_DispatchJoinOptionsEvent(MenuWidget *object, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

No docblock yet.

### Frontend_DispatchUsJoinOptionsEvent

```c
s32 Frontend_DispatchUsJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

No docblock yet.

### Join_DispatchEuJoinOptionsEvent

```c
s32 Join_DispatchEuJoinOptionsEvent(ActorDefinitionHeader *actor, s32 event, s32 eventData, s32 eventValue, s32 eventContext);
```

No docblock yet.

### Join_CreateUsJoinOptionsMenu

```c
s32 Join_CreateUsJoinOptionsMenu(void *root);
```

No docblock yet.

### Join_SelectPreviousUsJoinModel

```c
s32 Join_SelectPreviousUsJoinModel(void *sender, void *context, void *argument, s32 event);
```

No docblock yet.

### CJoinCharacter_CycleModelSelection

```c
s32 CJoinCharacter_CycleModelSelection(void *element, void *eventId, void *eventPayload, s32 event);
```

No docblock yet.

### Frontend_CreateCourseOptionsMenu

```c
s32 Frontend_CreateCourseOptionsMenu(void *root);
```

No docblock yet.

---

## Related

- Uses: [menulistscreen](../../Include/Common/menulistscreen.md), [player_join_requests](../../Include/Common/player_join_requests.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
