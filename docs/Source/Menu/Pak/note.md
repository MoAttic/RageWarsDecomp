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

Gives the file system record of a controller port.

Behavior:

- Computes an address only.

Parameters:

- `ch`: Controller port, 0 to 3, not checked.

Returns: Address of g_controllerPakFileSystems[ch].

### Note_EncodeUppercaseFilename_noteCreateandwritenote

```c
static inline void Note_EncodeUppercaseFilename_noteCreateandwritenote(u8 *dst, u8 *src, s32 n);
```

Converts an ASCII file name to the pak character codes the file system stores.

Behavior:

- Uppercases each source byte and writes its index in g_controllerPakFilenameAlphabet to dst, or 0 when it is not among the 66 entries.

Parameters:

- `dst`: Receives n codes.
- `src`: Name to encode, at least n bytes. It is uppercased in place.
- `n`: Number of bytes to convert; no terminator is honoured.

### Note_RefreshNotes

```c
s32 Note_RefreshNotes(s32 ch);
```

Pointer hazard: Only the note loop checks for a null g_controllerPakNoteLists; the free space store does not.

Reloads the cached note table and free space of one controller port from its mounted Controller Pak.

Behavior:

- Reads all 16 file states into g_controllerPakNoteLists[ch], retrying once on an error other than "invalid". Invalid slots get size, codes and the first name and extension bytes zeroed. Stores the free byte count when the query succeeds.

Parameters:

- `ch`: Controller port, 0 to 3. The pak MUST have been mounted and the controller lock held.

Returns: The result of the free space query: 0 on success, otherwise the SDK pak error code. Per note errors are not reported.

### Note_UpdateStatus

```c
s32 Note_UpdateStatus(s32 ch);
```

Mounts the Controller Pak of a port and records the outcome, reloading its note table on success.

Behavior:

- Writes g_controllerPakChannelStatuses[ch]: -2 no controller or no pak, -3 controller or device error, -4 damaged ID, 0 mounted. A successful mount also sets the channel state to 3 and runs Note_RefreshNotes, a refresh failure giving -4. Errors other than no pak are retried up to 4 attempts.

Parameters:

- `ch`: Controller port, 0 to 3. The controller lock MUST be held and the controller status read.

Returns: 1 when the cached status ends as 0 or -4 (damaged ID), otherwise 0, including when no controller answers.

Note: An SDK result that is not listed leaves the previous cached status in place.

### Note_ProbeAllChannels

```c
void Note_ProbeAllChannels(void);
```

Detects what accessory each of the four controller ports holds and records it.

Behavior:

- Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2. For each port, records whether a Rumble Pak initialises (state 2). Otherwise mounts a Controller Pak with Note_UpdateStatus, giving state 3 on success and 1 on failure.

### Note_CreateAndWriteNote

```c
s32 Note_CreateAndWriteNote(s32 ch, s32 size, void *data, u8 *game_name, s32 *file_no, u8 *ext_name, u8 *company, u8 *code);
```

Pointer hazard: Names shorter than 16 or 4 bytes are still read in full, so the buffers MUST be that large and writable.

Creates a new note on a mounted Controller Pak and writes its contents.

Behavior:

- Under the controller lock, allocates the file and writes it, deleting it if the write fails, then remounts the pak with Note_UpdateStatus.

Parameters:

- `ch`: Controller port, 0 to 3.
- `size`: Data size in bytes, rounded up to a multiple of 256.
- `data`: Source data; MUST be readable for the rounded size.
- `game_name`: ASCII note name; 16 bytes are read and uppercased in place.
- `file_no`: Receives the file number; valid only on success.
- `ext_name`: ASCII extension; 4 bytes are read and uppercased in place.
- `company`: Two character company code.
- `code`: Four character game code.

Returns: 0 on success, -2 when the port is not ready, -1 when creation or writing fails, otherwise the cached nonzero pak status.

### Pak_DecodeNoteName_noteReadnoteinfo

```c
static inline void Pak_DecodeNoteName_noteReadnoteinfo(u8 *src, u8 *dst, s32 n);
```

Decodes pak character codes into a trimmed, terminated string.

Behavior:

- Clears dst, maps codes below 66 through g_controllerPakFilenameAlphabet and others to '~', turns zero codes before the first nonzero one into spaces, trims trailing spaces and nulls and forces dst[n - 1] to 0.

Parameters:

- `src`: Pak codes, n bytes.
- `dst`: Receives n bytes of text.
- `n`: Buffer size including the terminator; MUST be at least 1.

### Note_ReadFileIntoBuffer_noteReadnoteinfo

```c
static inline s32 Note_ReadFileIntoBuffer_noteReadnoteinfo(s32 ch, s32 file_no, void *dst, s32 size);
```

Pointer hazard: The scratch allocation is dereferenced before it is checked for null.

Reads the start of a note into a caller buffer by way of a temporary page sized block.

Behavior:

- May set the resource activity state to 1, allocates a scratch resource, reads under the controller lock, then compacts the cache and releases the block.

Parameters:

- `ch`: Controller port, 0 to 3.
- `file_no`: Note file number, 0 to 15.
- `dst`: Receives size bytes.
- `size`: Bytes wanted; the pak read is rounded up to a multiple of 256.

Returns: 0 on success, -2 when the port is not ready, -1 when the read fails, otherwise the cached nonzero pak status.

### Note_ReadNoteInfo

```c
s32 Note_ReadNoteInfo(s32 ch, s32 index, s32 *exists, u8 *name, u8 *ext, s32 *size, u8 *company, u8 *code);
```

Original bug: The name decode writes 17 bytes. Callers in this codebase that pass a 16 byte buffer, including Note_FindFreeNoteExtension, are overrun by one zero byte.

Returns the descriptive fields of one note from the cached note table.

Behavior:

- Reads cached data only. For an empty slot only *exists is written.

Parameters:

- `ch`: Controller port, 0 to 3.
- `index`: Note slot, 0 to 15, not checked.
- `exists`: Receives 1 when the slot holds a note, else 0.
- `name`: Receives the decoded game name. MUST hold at least 17 bytes.
- `ext`: Receives the decoded extension, at most 3 characters. MUST hold 4 bytes.
- `size`: Receives the size in 256 byte pages.
- `company`: Receives the 2 byte company code and terminator (3 bytes).
- `code`: Receives the 4 byte game code and terminator (5 bytes).

Returns: 0, or -2 when the port is not ready.

### Note_DeleteNote

```c
s32 Note_DeleteNote(s32 ch, s32 index);
```

Deletes the note in one slot of a mounted Controller Pak.

Behavior:

- Under the controller lock, deletes the file identified by the cached codes, name and extension of the slot, then remounts the pak and reloads the table.

Parameters:

- `ch`: Controller port, 0 to 3.
- `index`: Note slot, 0 to 15, not checked.

Returns: 0 on success, -2 when the port is not ready, -1 when the delete fails, otherwise the cached nonzero pak status.

### Note_SaveNote

```c
s32 Note_SaveNote(s32 ch, s32 size, void *data, u8 *name, u8 *ext, u8 *code);
```

Original bug: A verify failure is not reported: if every attempt mismatches, or the delete fails, the return value is still 0.

Pointer hazard: The buffer allocation is not checked for null.

Writes data as a new note under this game's company code and verifies it by reading it back.

Behavior:

- Allocates a temporary buffer and makes up to 4 attempts: create and write, read back, compare the first size bytes, and delete the note on a mismatch. Releases the buffer. The pak's note table is refreshed by each write and delete.

Parameters:

- `ch`: Controller port, 0 to 3.
- `size`: Data size in bytes.
- `data`: Data to save; MUST be readable up to size rounded up to 256.
- `name`: ASCII note name, 16 bytes, uppercased in place.
- `ext`: ASCII extension, 4 bytes, uppercased in place.
- `code`: Four character game code.

Returns: -2 when the port is not ready, otherwise the last result of Note_CreateAndWriteNote.

### Pak_PeekNoteGameName_noteReadnoteinfo

```c
static inline s32 Pak_PeekNoteGameName_noteReadnoteinfo(s32 channel, s32 note, u8 **gameName);
```

Points at the encoded game name of a note in the cached table.

Behavior:

- Reads cached data only.

Parameters:

- `channel`: Controller port, 0 to 3.
- `note`: Note slot, 0 to 15, not checked.
- `gameName`: Receives the address of the name; unchanged when the port is not ready.

Returns: 0, or -2 when the port is not ready.

### Note_FindNoteByName

```c
s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex);
```

Pointer hazard: The port MUST be ready: the lookup error is ignored and an uninitialized pointer would be decoded.

Searches the cached note table of a port for a note with the given decoded name.

Behavior:

- Decodes the first 15 characters of each of the 16 slot names and compares them exactly.

Parameters:

- `name`: Terminated text to match.
- `channel`: Controller port, 0 to 3.
- `noteIndex`: Receives the first matching slot; MAY be null. Unchanged when nothing matches.

Returns: 1 when a note matches, otherwise 0.

### Note_AllocateScratchBuffer

```c
void Note_AllocateScratchBuffer(void);
```

Creates the buffer that caches the note tables and free space of all four ports.

Behavior:

- Allocates a 2064 byte resource, stores it in g_controllerPakProbeResource and its data in g_controllerPakNoteLists, zeroes it and sets g_controllerPakProbeActive.

Note: A second call without Note_FreeScratchBuffer leaks the first buffer. The allocation is not checked for null.

### Note_FreeScratchBuffer

```c
void Note_FreeScratchBuffer(void);
```

Releases the note table cache.

Behavior:

- Compacts the resource cache. When a buffer exists, releases it and clears its handle and g_controllerPakNoteLists. Always clears g_controllerPakProbeActive, so it is safe without a buffer.

### Note_ProbeStatus

```c
void Note_ProbeStatus(s32 kind);
```

Detects what accessory one controller port holds and records the result.

Behavior:

- Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2. Sets the port's channel state to 2 when a Rumble Pak initialises, otherwise to 3 when Note_UpdateStatus mounts a Controller Pak (which also reloads its note table), else 1.

Parameters:

- `kind`: Controller port, 0 to 3, not checked.

### Note_GetStatus

```c
s32 Note_GetStatus(s32 index);
```

Gives the cached Controller Pak status of a port.

Behavior:

- Reads cached state only; the pak is not accessed.

Parameters:

- `index`: Controller port, 0 to 3, not checked.

Returns: -2 when the channel state is not 3, otherwise the cached status (0 mounted, -2 no pak, -3 device error, -4 damaged ID).

### Note_IsChannelReady

```c
s32 Note_IsChannelReady(s32 index);
```

Tells whether the last probe found a Rumble Pak on a port.

Behavior:

- Reads cached state only.

Parameters:

- `index`: Controller port, 0 to 3, not checked.

Returns: 1 when the channel state is 2 (Rumble Pak), otherwise 0.

Note: A port holding a usable Controller Pak (state 3) returns 0.

### Note_ReadNoteData

```c
s32 Note_ReadNoteData(s32 slot, s32 noteIndex, s32 destination, s32 length);
```

Pointer hazard: The scratch allocation is dereferenced before it is checked for null.

Reads the start of a note from a mounted Controller Pak into a buffer.

Behavior:

- May set the resource activity state to 1, reads whole pages into a scratch resource under the controller lock, copies length bytes on success, then compacts the cache and releases the block.

Parameters:

- `slot`: Controller port, 0 to 3.
- `noteIndex`: Note file number, 0 to 15.
- `destination`: Address of the destination, at least length bytes.
- `length`: Bytes wanted; the pak read is rounded up to a multiple of 256.

Returns: 0 on success, -2 when the port is not ready, -1 when the read fails, otherwise the cached nonzero pak status.

### Note_CountFreeNotes

```c
s32 Note_CountFreeNotes(s32 ch, s32 *count);
```

Counts the unused note slots of a pak.

Behavior:

- Reads cached data only.

Parameters:

- `ch`: Controller port, 0 to 3.
- `count`: Receives the number of cached slots with zero size; 0 when the status is not 0. Unchanged on -2.

Returns: -2 when the port is not ready, otherwise the cached pak status.

### Note_GetFreePages

```c
int Note_GetFreePages(int slot, int *score);
```

Reports the free space of a pak in 256 byte pages.

Behavior:

- Reads cached data only.

Parameters:

- `slot`: Controller port, 0 to 3.
- `score`: Receives the free page count, or 0 when the status is not 0. Unchanged on -2.

Returns: -2 when the port is not ready, otherwise the cached pak status.

### Note_RepairIdIfNeeded

```c
s32 Note_RepairIdIfNeeded(s32 channel);
```

Repairs a pak's ID area only when the cached status says it is damaged.

Behavior:

- Under the controller lock, reads controller states and sets g_controllerPakFrontendState to 2; for status -4 runs the SDK ID repair and remounts the pak.

Parameters:

- `channel`: Controller port, 0 to 3.

Returns: -2 when the port is not ready. For status -4, 0 on success or -1 on failure; otherwise the unchanged cached status.

### Note_RepairId

```c
s32 Note_RepairId(s32 channel);
```

Repairs a pak's ID area regardless of its cached status.

Behavior:

- Under the controller lock, sets g_controllerPakFrontendState to 2, runs the SDK ID repair on the pak and remounts it.

Parameters:

- `channel`: Controller port, 0 to 3.

Returns: 0 on success, -1 on failure, -2 when the port is not ready.

### Note_GetNoteGameName

```c
s32 Note_GetNoteGameName(s32 index, s32 entry, char **out);
```

Gives the encoded game name of a note slot.

Behavior:

- Returns a pointer into the cached note table, which the next reload overwrites.

Parameters:

- `index`: Controller port, 0 to 3.
- `entry`: Note slot, 0 to 15, not checked.
- `out`: Receives a pointer to the 16 pak codes (not terminated ASCII); unchanged on -2.

Returns: 0, or -2 when the port is not ready.

### Note_GetNoteExtension

```c
s32 Note_GetNoteExtension(s32 index, s32 entry, char **out);
```

Gives the encoded extension of a note slot.

Behavior:

- Returns a pointer into the cached note table, which the next reload overwrites.

Parameters:

- `index`: Controller port, 0 to 3.
- `entry`: Note slot, 0 to 15, not checked.
- `out`: Receives a pointer to the 4 pak codes; unchanged on -2.

Returns: 0, or -2 when the port is not ready.

### Note_GetNotePageCount

```c
s32 Note_GetNotePageCount(s32 index, s32 entry, s32 *out);
```

Gives the size of a note in 256 byte pages.

Behavior:

- Reads cached data only.

Parameters:

- `index`: Controller port, 0 to 3.
- `entry`: Note slot, 0 to 15, not checked.
- `out`: Receives the page count, rounded up; unchanged on -2.

Returns: 0, or -2 when the port is not ready.

### Note_FindFreeNoteExtension

```c
s32 Note_FindFreeNoteExtension(s32 ch, u8 *ext);
```

Picks a single letter extension, A to P, that no note on the pak already starts with.

Behavior:

- Scans the cached extensions of all 16 slots, of any game, then writes the first unused letter followed by three zeros. When all are taken, ext is left holding 'Q'.

Parameters:

- `ch`: Controller port, 0 to 3.
- `ext`: Buffer of at least 4 bytes; used as scratch and receives the letter.

Returns: 0 on success, -1 when all 16 letters are taken or a note read fails, -2 when the port is not ready.

Note: A non letter first character is not filtered; the shift count wraps at 32, so some such characters mark an unrelated letter as used.

### Note_NeedsIdRepair

```c
s32 Note_NeedsIdRepair(s32 index);
```

Tells whether a mounted pak reports a damaged ID area.

Behavior:

- Reads cached state only.

Parameters:

- `index`: Controller port, 0 to 3, not checked.

Returns: 1 when the channel state is 3 and the cached status is -4, otherwise 0.

### Note_ProbeAccessoryPresence

```c
s32 Note_ProbeAccessoryPresence(s32 channel);
```

Checks whether a Rumble Pak answers on a controller port.

Behavior:

- Stores the result in the port's record in g_controllerPakChannelRecords, initialising its motor handle. The channel state table is not updated.

Parameters:

- `channel`: Controller port, 0 to 3, not checked.

Returns: 1 when motor initialisation succeeds, otherwise 0, including when the port's controller status byte is nonzero.

Note: Takes no controller lock itself; the caller SHOULD ensure SI access is safe.

### Note_DecodeNoteText

```c
void Note_DecodeNoteText(const char *encodedText, u8 *noteText, s32 characterCount);
```

Decodes pak character codes into a trimmed, terminated string.

Behavior:

- Clears the output, maps codes below 66 through g_controllerPakFilenameAlphabet and others to '~', turns zero codes before the first nonzero one into spaces, trims trailing spaces and nulls and forces the last byte to 0.

Parameters:

- `encodedText`: Pak codes, characterCount bytes.
- `noteText`: Receives characterCount bytes.
- `characterCount`: Buffer size including the terminator; MUST be at least 1.

### Note_EncodeNoteText

```c
void Note_EncodeNoteText(u8 *text, s8 *encodedText, s32 characterCount);
```

Converts ASCII text into pak character codes.

Behavior:

- Writes each character's index in the pak alphabet, or 0 when it has none.

Parameters:

- `text`: Text of at least characterCount bytes. It is uppercased in place.
- `encodedText`: Receives characterCount codes.
- `characterCount`: Number of bytes to convert; no terminator is honoured. Values of 0 or less do nothing.

### Note_ContainsInvalidNameByte

```c
s32 Note_ContainsInvalidNameByte(u8 *text, s32 count);
```

Checks decoded note text for '~', the stand in for characters that cannot be shown.

Behavior:

- Scans count + 1 bytes without stopping at a terminator.

Parameters:

- `text`: Bytes to scan; MUST be readable for count + 1 bytes.
- `count`: Index of the last byte to scan; MUST NOT be negative.

Returns: 1 when a '~' is found, otherwise 0.

### Note_BytesToPakPages

```c
u32 Note_BytesToPakPages(u32 bytes);
```

Converts a byte count to whole 256 byte pak pages.

Behavior:

- Pure computation.

Parameters:

- `bytes`: Size in bytes.

Returns: The size rounded up to pages.

Note: Sizes within 255 of the 32 bit maximum wrap around.

### Note_Crc32

```c
u32 Note_Crc32(const void *data, u32 byteCount, u32 initialCrc);
```

Computes the standard reflected CRC-32 (polynomial 0xEDB88320) used to check saved data.

Behavior:

- Builds a 256 word table on the stack on every call, then processes the data. No global side effects.

Parameters:

- `data`: Bytes to checksum.
- `byteCount`: Number of bytes.
- `initialCrc`: Starting value, or the previous result when continuing over consecutive blocks.

Returns: The checksum.

### Note_HasScratchBuffer

```c
s32 Note_HasScratchBuffer(void);
```

Tells whether the note table cache has been allocated.

Behavior:

- Reads the flag only.

Returns: g_controllerPakProbeActive: 1 after allocation, 0 after release.

### Note_AllocateRenderBuffers

```c
int Note_AllocateRenderBuffers(struct RenderBufferResources *record);
```

Pointer hazard: No allocation is checked for null before its data is used.

Claims and publishes the frame, depth, display list, RSP FIFO and audio buffers, sized by the installed RAM.

Behavior:

- Releases and clears the record's resources. With 6 MB or more, sets three frame buffers and places them and the Z buffer near the top of RAM; otherwise places the configured count plus a depth buffer below 4 MB. Zeroes them, allocates the other buffers, updates the render, display list, FIFO and audio globals and marks the record ready.

Parameters:

- `record`: Render buffer record; its handles MUST be valid or null.

Returns: Always 1.

### Note_ClearRenderRecord

```c
void Note_ClearRenderRecord(struct RenderBufferResources *record);
```

Resets a render buffer record without releasing anything.

Behavior:

- Clears the ready flag and all resource handles.

Parameters:

- `record`: Render buffer record.

Note: Any resource still held is leaked; use Note_ReleaseRenderBuffers to free them.

### Note_ReleaseRenderBuffers

```c
void Note_ReleaseRenderBuffers(struct RenderBufferResources *record);
```

Releases every resource held by a render buffer record.

Behavior:

- Releases each non null handle, then clears the handles and the ready flag. Global buffer pointers that referred to them are left unchanged.

Parameters:

- `record`: Render buffer record; its handles MUST be valid or null.

---

## Related

- Uses: [pak_profile_load](../../../Include/Common/pak_profile_load.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [pak_directory_views](../../../Include/Menu/pak_directory_views.md), [render_buffer_resources](../../../Include/Ovlgame/render_buffer_resources.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
