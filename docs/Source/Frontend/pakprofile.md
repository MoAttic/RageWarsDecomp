<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pak.md) | [Up](../../Home.md) | [Next](player.md)

# pakprofile

Source: `Source/Frontend/pakprofile.c`

## Data

None.

## Functions

### Frontend_CreatePakProfileScreen

```c
s32 Frontend_CreatePakProfileScreen(void *screen);
```

No docblock yet.

### Frontend_UpdatePakScreenExit

```c
s32 Frontend_UpdatePakScreenExit(void *element, void *eventId, s32 event);
```

No docblock yet.

### Frontend_UpdatePakScreenPanels

```c
s32 Frontend_UpdatePakScreenPanels(s32 element, s32 eventId, s32 event);
```

No docblock yet.

### Frontend_HandlePakProfileInput

```c
s32 Frontend_HandlePakProfileInput(s32 a,s32 b,u32 event,s32 key);
```

No docblock yet.

### Frontend_ResetLinkedLocalProfile

```c
void Frontend_ResetLinkedLocalProfile(s32 index);
```

No docblock yet.

### Frontend_FindProfileOwner

```c
s32 Frontend_FindProfileOwner(s32 id, s32 kind);
```

No docblock yet.

### Frontend_CheckOwnedProfileIds

```c
s32 Frontend_CheckOwnedProfileIds(s32 player);
```

No docblock yet.

### Frontend_SetPlayerProfileLink

```c
void Frontend_SetPlayerProfileLink(s32 first, s32 second, s32 index);
```

No docblock yet.

### Frontend_ReturnProfileEventZero

```c
s32 Frontend_ReturnProfileEventZero(void);
```

No docblock yet.

### Frontend_DestroyPakProfileScreen

```c
s32 Frontend_DestroyPakProfileScreen(void);
```

No docblock yet.

### Frontend_ResetNameRepeatOnEvent

```c
int Frontend_ResetNameRepeatOnEvent(int element, int eventId, unsigned int message, int arg);
```

No docblock yet.

### Frontend_DispatchPakProfileEvent

```c
s32 Frontend_DispatchPakProfileEvent(void *eventTarget, s32 event, s32 eventValue, s32 eventData, s32 eventContext);
```

No docblock yet.

---

## Related

- Uses: [archivedata](../../Include/Frontend/archivedata.md), [ovl1_j](../../Include/Pakinterfacescreen/ovl1_j.md), [rangenode](../../Include/Render/rangenode.md)
- Used By: none
- Related Blobs: none
