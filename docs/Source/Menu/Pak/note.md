<!-- cakeunbake:generated, do not edit by hand -->

[Prev](button.md) | [Up](../../../Home.md) | [Next](profile.md)

# note

Source: `Source/Menu/Pak/note.c`

## Data

None.

## Functions

### pak27_noteCreateandwritenote

```c
static inline void *pak27_noteCreateandwritenote(s32 ch);
```

No docblock yet.

### Note_EncodeUppercaseFilename_noteCreateandwritenote

```c
static inline void Note_EncodeUppercaseFilename_noteCreateandwritenote(u8 *dst, u8 *src, s32 n);
```

No docblock yet.

### Note_RefreshNotes

```c
s32 Note_RefreshNotes(s32 ch);
```

No docblock yet.

### Note_UpdateStatus

```c
s32 Note_UpdateStatus(s32 ch);
```

No docblock yet.

### Note_ProbeAllChannels

```c
void Note_ProbeAllChannels(void);
```

No docblock yet.

### Note_CreateAndWriteNote

```c
s32 Note_CreateAndWriteNote(s32 ch, s32 size, void *data, u8 *game_name, s32 *file_no, u8 *ext_name, u8 *company, u8 *code);
```

No docblock yet.

### Pak_DecodeNoteName_noteReadnoteinfo

```c
static inline void Pak_DecodeNoteName_noteReadnoteinfo(u8 *src, u8 *dst, s32 n);
```

No docblock yet.

### Note_ReadFileIntoBuffer_noteReadnoteinfo

```c
static inline s32 Note_ReadFileIntoBuffer_noteReadnoteinfo(s32 ch, s32 file_no, void *dst, s32 size);
```

No docblock yet.

### Note_ReadNoteInfo

```c
s32 Note_ReadNoteInfo(s32 ch, s32 index, s32 *exists, u8 *name, u8 *ext, s32 *size, u8 *company, u8 *code);
```

No docblock yet.

### Note_DeleteNote

```c
s32 Note_DeleteNote(s32 ch, s32 index);
```

No docblock yet.

### Note_SaveNote

```c
s32 Note_SaveNote(s32 ch, s32 size, void *data, u8 *name, u8 *ext, u8 *code);
```

No docblock yet.

### Pak_PeekNoteGameName_noteReadnoteinfo

```c
static inline s32 Pak_PeekNoteGameName_noteReadnoteinfo(s32 channel, s32 note, u8 **gameName);
```

No docblock yet.

### Note_FindNoteByName

```c
s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex);
```

No docblock yet.

### Note_AllocateScratchBuffer

```c
void Note_AllocateScratchBuffer(void);
```

No docblock yet.

### Note_FreeScratchBuffer

```c
void Note_FreeScratchBuffer(void);
```

No docblock yet.

### Note_ProbeStatus

```c
void Note_ProbeStatus(s32 kind);
```

No docblock yet.

### Note_GetStatus

```c
s32 Note_GetStatus(s32 index);
```

No docblock yet.

### Note_IsChannelReady

```c
s32 Note_IsChannelReady(s32 index);
```

No docblock yet.

### Note_ReadNoteData

```c
s32 Note_ReadNoteData(s32 slot, s32 noteIndex, s32 destination, s32 length);
```

No docblock yet.

### Note_CountFreeNotes

```c
s32 Note_CountFreeNotes(s32 ch, s32 *count);
```

No docblock yet.

### Note_GetFreePages

```c
int Note_GetFreePages(int slot, int *score);
```

No docblock yet.

### Note_RepairIdIfNeeded

```c
s32 Note_RepairIdIfNeeded(s32 channel);
```

No docblock yet.

### Note_RepairId

```c
s32 Note_RepairId(s32 channel);
```

No docblock yet.

### Note_GetNoteGameName

```c
s32 Note_GetNoteGameName(s32 index, s32 entry, char **out);
```

No docblock yet.

### Note_GetNoteExtension

```c
s32 Note_GetNoteExtension(s32 index, s32 entry, char **out);
```

No docblock yet.

### Note_GetNotePageCount

```c
s32 Note_GetNotePageCount(s32 index, s32 entry, s32 *out);
```

No docblock yet.

### Note_FindFreeNoteExtension

```c
s32 Note_FindFreeNoteExtension(s32 ch, u8 *ext);
```

No docblock yet.

### Note_NeedsIdRepair

```c
s32 Note_NeedsIdRepair(s32 index);
```

No docblock yet.

### Note_ProbeAccessoryPresence

```c
s32 Note_ProbeAccessoryPresence(s32 channel);
```

No docblock yet.

### Note_DecodeNoteText

```c
void Note_DecodeNoteText(const char *encodedText, u8 *noteText, s32 characterCount);
```

No docblock yet.

### Note_EncodeNoteText

```c
void Note_EncodeNoteText(u8 *text, s8 *encodedText, s32 characterCount);
```

No docblock yet.

### Note_ContainsInvalidNameByte

```c
s32 Note_ContainsInvalidNameByte(u8 *text, s32 count);
```

No docblock yet.

### Note_BytesToPakPages

```c
u32 Note_BytesToPakPages(u32 bytes);
```

No docblock yet.

### Note_Crc32

```c
u32 Note_Crc32(const void *data, u32 byteCount, u32 initialCrc);
```

No docblock yet.

### Note_HasScratchBuffer

```c
s32 Note_HasScratchBuffer(void);
```

No docblock yet.

### Note_AllocateRenderBuffers

```c
int Note_AllocateRenderBuffers(struct RenderBufferResources *record);
```

No docblock yet.

### Note_ClearRenderRecord

```c
void Note_ClearRenderRecord(struct RenderBufferResources *record);
```

No docblock yet.

### Note_ReleaseRenderBuffers

```c
void Note_ReleaseRenderBuffers(struct RenderBufferResources *record);
```

No docblock yet.

---

## Related

- Uses: [pakqueuestate](../../../Include/Common/pakqueuestate.md), [Include/Menu/menu](../../../Include/Menu/menu.md), [pak_directory_views](../../../Include/Menu/pak_directory_views.md), [defs](../../Engine/defs.md)
- Used By: none
- Related Blobs: none
