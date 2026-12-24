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

Finds the file system record of a Controller Pak.

Parameters:

- `ch`: Controller channel.

Returns: The file system record.

### Note_EncodeUppercaseFilename_noteCreateandwritenote

```c
static inline void Note_EncodeUppercaseFilename_noteCreateandwritenote(u8 *dst, u8 *src, s32 n);
```

Uppercases a file name in place and encodes it in the pak font. A character the font lacks becomes 0.

Parameters:

- `dst`: Receives the font codes.
- `src`: Name to encode.
- `n`: Number of characters.

### Note_RefreshNotes

```c
s32 Note_RefreshNotes(s32 ch);
```

Reloads the note table of a controller pak channel.

Behavior:

- Reads the file state of all 16 note slots, retrying once on error, and stores the free space of the pak.

Parameters:

- `ch`: controller port.

Returns: zero on success, otherwise a pak error code.

### Note_UpdateStatus

```c
s32 Note_UpdateStatus(s32 ch);
```

Mounts the pak of a channel and records its status.

Behavior:

- Reports no pak when the controller has none, and retries the mount a few times before it gives up.

Parameters:

- `ch`: controller port.

Returns: zero when the pak is usable, otherwise a pak error code.

### Note_ProbeAllChannels

```c
void Note_ProbeAllChannels(void);
```

Probes all four controller ports for a pak.

Behavior:

- Reads the controllers once, marks each port present or not, and refreshes the status of every port that has a pak.

### Note_CreateAndWriteNote

```c
s32 Note_CreateAndWriteNote(s32 ch, s32 size, void *data, u8 *game_name, s32 *file_no, u8 *ext_name, u8 *company, u8 *code);
```

Creates a note on a pak and writes data into it.

Behavior:

- Creates the file with the given names and codes and writes the data. A failed write leaves no new note behind.

Parameters:

- `ch`: controller port.
- `size`: note size in bytes.
- `data`: data to write.
- `game_name`: encoded game name of the note.
- `file_no`: receives the file number.
- `ext_name`: encoded extension name.
- `company`: company code.
- `code`: game code.

Returns: zero on success, -2 when the pak is not ready, otherwise a pak error code.

### Pak_DecodeNoteName_noteReadnoteinfo

```c
static inline void Pak_DecodeNoteName_noteReadnoteinfo(u8 *src, u8 *dst, s32 n);
```

Inline copy of Note_DecodeNoteText: decodes pak font codes into text. Codes from 0x42 up become '~', leading zero codes become blanks, trailing blanks are trimmed and the text is terminated.

Parameters:

- `src`: Font codes.
- `dst`: Receives the text.
- `n`: Number of codes.

### Note_ReadFileIntoBuffer_noteReadnoteinfo

```c
static inline s32 Note_ReadFileIntoBuffer_noteReadnoteinfo(s32 ch, s32 file_no, void *dst, s32 size);
```

Reads a Controller Pak note into a buffer through a scratch block rounded up to whole 256 byte pages.

Parameters:

- `ch`: Controller channel.
- `file_no`: Note number.
- `dst`: Receives the data.
- `size`: Number of bytes wanted.

Returns: The file system result, or -2 when the pak is not ready.

### Note_ReadNoteInfo

```c
s32 Note_ReadNoteInfo(s32 ch, s32 index, s32 *exists, u8 *name, u8 *ext, s32 *size, u8 *company, u8 *code);
```

Reads the descriptive fields of one note.

Behavior:

- Fills the outputs from the cached note table and reports an empty slot through the exists flag.

Parameters:

- `ch`: controller port.
- `index`: note slot.
- `exists`: receives one when the slot holds a note.
- `name`: receives the game name.
- `ext`: receives the extension.
- `size`: receives the size in 256 byte pages.
- `company`: receives the company code.
- `code`: receives the game code.

Returns: zero, or -2 when the pak is not ready.

### Note_DeleteNote

```c
s32 Note_DeleteNote(s32 ch, s32 index);
```

Deletes one note from a pak.

Behavior:

- Removes the file of the slot and refreshes the cached note table.

Parameters:

- `ch`: controller port.
- `index`: note slot.

Returns: zero on success, -2 when the pak is not ready, otherwise a pak error code.

### Note_SaveNote

```c
s32 Note_SaveNote(s32 ch, s32 size, void *data, u8 *name, u8 *ext, u8 *code);
```

Saves data as a note on a pak.

Behavior:

- Rounds the size up to whole 256 byte pages, then creates the note and writes the data, retrying on a transient error.

Parameters:

- `ch`: controller port.
- `size`: data size in bytes.
- `data`: data to save.
- `name`: encoded note name.
- `ext`: encoded extension.
- `code`: game code.

Returns: zero on success, -2 when the pak is not ready, otherwise a pak error code.

### Pak_PeekNoteGameName_noteReadnoteinfo

```c
static inline s32 Pak_PeekNoteGameName_noteReadnoteinfo(s32 channel, s32 note, u8 **gameName);
```

Inline copy of Note_GetNoteGameName: finds a note's encoded game name in the cached pak directory.

Parameters:

- `channel`: Controller channel.
- `note`: Note number.
- `gameName`: Receives the address of the name. It is left alone when the pak is not ready.

Returns: 0, or -2 when the pak is not ready.

### Note_FindNoteByName

```c
s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex);
```

Looks for a note with a given name.

Behavior:

- Compares the decoded name of each of the 16 slots with the given name and stops at the first match.

Parameters:

- `name`: decoded name to match.
- `channel`: controller port.
- `noteIndex`: receives the slot of the match, may be null.

Returns: zero when found, otherwise nonzero.

### Note_AllocateScratchBuffer

```c
void Note_AllocateScratchBuffer(void);
```

Allocates the scratch buffer that holds the note tables of all channels.

Behavior:

- Leaves a cleared 2064 byte buffer in place and marks the probe as active.

### Note_FreeScratchBuffer

```c
void Note_FreeScratchBuffer(void);
```

Frees the note table scratch buffer.

Behavior:

- Releases the buffer when it exists and marks the probe as inactive. Calling it with no buffer is safe.

### Note_ProbeStatus

```c
void Note_ProbeStatus(s32 kind);
```

Probes one controller port for a pak and records the result.

Behavior:

- Marks the port absent when no controller pak is there. Otherwise it mounts the pak and records the port as ready, or as not usable when the mount fails.

Parameters:

- `kind`: controller port.

### Note_GetStatus

```c
s32 Note_GetStatus(s32 index);
```

Returns the last pak status of a channel.

Behavior:

- Reads the stored status only and never touches the pak.

Parameters:

- `index`: controller port.

Returns: the pak status, or -2 when the channel is not ready.

### Note_IsChannelReady

```c
s32 Note_IsChannelReady(s32 index);
```

Tells whether a channel has been probed and is ready.

Behavior:

- Reads the stored channel state only.

Parameters:

- `index`: controller port.

Returns: one when the channel is ready, otherwise zero.

### Note_ReadNoteData

```c
s32 Note_ReadNoteData(s32 slot, s32 noteIndex, s32 destination, s32 length);
```

Reads the data of a note into a buffer.

Behavior:

- Reads whole 256 byte pages through a temporary buffer and copies the requested length into the destination.

Parameters:

- `slot`: controller port.
- `noteIndex`: note slot.
- `destination`: destination buffer.
- `length`: number of bytes to read.

Returns: zero on success, -2 when the pak is not ready, otherwise a pak error code.

### Note_CountFreeNotes

```c
s32 Note_CountFreeNotes(s32 ch, s32 *count);
```

Counts the unused note slots of a pak.

Behavior:

- Counts only when the pak status is clean and leaves the count at zero otherwise.

Parameters:

- `ch`: controller port.
- `count`: receives the number of free slots.

Returns: the pak status, or -2 when the channel is not ready.

### Note_GetFreePages

```c
int Note_GetFreePages(int slot, int *score);
```

Reports the free space of a pak in 256 byte pages.

Behavior:

- Gives zero free pages when the pak status is not clean.

Parameters:

- `slot`: controller port.
- `score`: receives the free pages.

Returns: the pak status, or -2 when the channel is not ready.

### Note_RepairIdIfNeeded

```c
s32 Note_RepairIdIfNeeded(s32 channel);
```

Repairs the pak id block when the pak reports it as damaged.

Behavior:

- Does nothing for a healthy pak and runs the id repair when the status is the id error.

Parameters:

- `channel`: controller port.

Returns: the resulting pak status, or -2 when the channel is not ready.

### Note_RepairId

```c
s32 Note_RepairId(s32 channel);
```

Repairs the id block of a pak.

Behavior:

- Runs the pak id repair unconditionally.

Parameters:

- `channel`: controller port.

Returns: zero on success, -1 on failure, or -2 when the channel is not ready.

### Note_GetNoteGameName

```c
s32 Note_GetNoteGameName(s32 index, s32 entry, char **out);
```

Returns the game name stored in a note slot.

Behavior:

- Hands out a pointer into the cached note table, so the name stays valid until the table is reloaded.

Parameters:

- `index`: controller port.
- `entry`: note slot.
- `out`: receives a pointer to the name.

Returns: zero, or -2 when the channel is not ready.

### Note_GetNoteExtension

```c
s32 Note_GetNoteExtension(s32 index, s32 entry, char **out);
```

Returns the extension stored in a note slot.

Behavior:

- Hands out a pointer into the cached note table, so the extension stays valid until the table is reloaded.

Parameters:

- `index`: controller port.
- `entry`: note slot.
- `out`: receives a pointer to the extension.

Returns: zero, or -2 when the channel is not ready.

### Note_GetNotePageCount

```c
s32 Note_GetNotePageCount(s32 index, s32 entry, s32 *out);
```

Returns the size of a note in 256 byte pages.

Behavior:

- Rounds the stored file size up to whole pages.

Parameters:

- `index`: controller port.
- `entry`: note slot.
- `out`: receives the page count.

Returns: zero, or -2 when the channel is not ready.

### Note_FindFreeNoteExtension

```c
s32 Note_FindFreeNoteExtension(s32 ch, u8 *ext);
```

Picks an unused extension letter for a new note.

Behavior:

- Marks the letters of the existing notes of this game and writes the first free letter, starting at A.

Parameters:

- `ch`: controller port.
- `ext`: receives the chosen extension.

Returns: zero on success, -1 when all 16 letters are taken or a read fails, or -2 when the pak is not ready.

### Note_NeedsIdRepair

```c
s32 Note_NeedsIdRepair(s32 index);
```

Tells whether a pak needs its id block repaired.

Behavior:

- Reads the stored status only and answers zero for a channel that is not ready.

Parameters:

- `index`: controller port.

Returns: one when the pak reports the id error, otherwise zero.

### Note_ProbeAccessoryPresence

```c
s32 Note_ProbeAccessoryPresence(s32 channel);
```

Checks whether an accessory is plugged into a controller port.

Behavior:

- Records the result on the port's pak record and answers zero when no controller is connected.

Parameters:

- `channel`: controller port.

Returns: one when the accessory answers, otherwise zero.

### Note_DecodeNoteText

```c
void Note_DecodeNoteText(const char *encodedText, u8 *noteText, s32 characterCount);
```

Decodes pak note characters into text.

Behavior:

- Clears the output first, skips leading padding, and maps each code to its letter or symbol.

Parameters:

- `encodedText`: pak encoded characters.
- `noteText`: receives the decoded text.
- `characterCount`: number of characters.

### Note_EncodeNoteText

```c
void Note_EncodeNoteText(u8 *text, s8 *encodedText, s32 characterCount);
```

Encodes text into pak note characters.

Behavior:

- Maps each character to its pak code and leaves a character with no code as the padding code.

Parameters:

- `text`: text to encode.
- `encodedText`: receives the pak encoded characters.
- `characterCount`: number of characters.

### Note_ContainsInvalidNameByte

```c
s32 Note_ContainsInvalidNameByte(u8 *text, s32 count);
```

Checks note text for the character that a note name cannot hold.

Behavior:

- Stops at the first tilde.

Parameters:

- `text`: text to scan.
- `count`: number of characters to scan, plus one.

Returns: one when a tilde is found, otherwise zero.

### Note_BytesToPakPages

```c
u32 Note_BytesToPakPages(u32 bytes);
```

Converts a byte count to pak pages.

Behavior:

- Rounds up, so any partial page counts as a whole page.

Parameters:

- `bytes`: size in bytes.

Returns: the number of 256 byte pages.

### Note_Crc32

```c
u32 Note_Crc32(const void *data, u32 byteCount, u32 initialCrc);
```

Computes a CRC-32 checksum.

Behavior:

- Uses the standard reflected polynomial, so chaining calls over consecutive blocks gives the checksum of the whole.

Parameters:

- `data`: bytes to check.
- `byteCount`: number of bytes.
- `initialCrc`: running value to continue from.

Returns: the updated checksum.

### Note_HasScratchBuffer

```c
s32 Note_HasScratchBuffer(void);
```

Tells whether the note table scratch buffer is in use.

Behavior:

- Reads the probe flag only.

Returns: nonzero while the probe is active.

### Note_AllocateRenderBuffers

```c
int Note_AllocateRenderBuffers(struct RenderBufferResources *record);
```

Allocates the frame buffers and display resources of the renderer.

Behavior:

- Frees what the record holds, then claims the frame, depth and audio buffers from the top of memory according to the installed RAM, and marks the record ready.

Parameters:

- `record`: render buffer record to fill.

Returns: one when the record is ready.

### Note_ClearRenderRecord

```c
void Note_ClearRenderRecord(struct RenderBufferResources *record);
```

Clears a render buffer record without freeing anything.

Behavior:

- Marks the record not ready and zeroes every handle it holds.

Parameters:

- `record`: render buffer record.

### Note_ReleaseRenderBuffers

```c
void Note_ReleaseRenderBuffers(struct RenderBufferResources *record);
```

Releases the resources held by a render buffer record.

Behavior:

- Frees every handle the record holds and clears the record.

Parameters:

- `record`: render buffer record.

---

## Related

- Uses: [pak_profile_load](../../../Include/Common/pak_profile_load.md), [pakqueuestate](../../../Include/Common/pakqueuestate.md), [pak_directory_views](../../../Include/Menu/pak_directory_views.md), [render_buffer_resources](../../../Include/Ovlgame/render_buffer_resources.md), [resmgr_string_memory](../../../Include/Resmgr/resmgr_string_memory.md), [types](../../../Include/types.md)
- Used By: none
- Related Blobs: none
