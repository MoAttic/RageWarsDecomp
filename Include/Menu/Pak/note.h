#ifndef MENU_PAK_NOTE_H
#define MENU_PAK_NOTE_H
#include "types.h"
struct RenderBufferResources;
extern s32 Note_RefreshNotes(s32 ch);
extern s32 Note_UpdateStatus(s32 ch);
extern void Note_ProbeAllChannels(void);
extern s32 Note_CreateAndWriteNote(s32 ch, s32 size, void *data, u8 *game_name, s32 *file_no, u8 *ext_name, u8 *company, u8 *code);
extern s32 Note_ReadNoteInfo(s32 ch, s32 index, s32 *exists, u8 *name, u8 *ext, s32 *size, u8 *company, u8 *code);
extern s32 Note_DeleteNote(s32 ch, s32 index);
extern s32 Note_SaveNote(s32 ch, s32 size, void *data, u8 *name, u8 *ext, u8 *code);
extern s32 Note_FindNoteByName(void *name, s32 channel, s32 *noteIndex);
extern void Note_AllocateScratchBuffer(void);
extern void Note_FreeScratchBuffer(void);
extern void Note_ProbeStatus(s32 kind);
extern s32 Note_GetStatus(s32 index);
extern s32 Note_IsChannelReady(s32 index);
extern s32 Note_ReadNoteData(s32 slot, s32 noteIndex, s32 destination, s32 length);
extern s32 Note_CountFreeNotes(s32 ch, s32 *count);
extern int Note_GetFreePages(int slot, int *score);
extern s32 Note_RepairIdIfNeeded(s32 channel);
extern s32 Note_RepairId(s32 channel);
extern s32 Note_GetNoteGameName(s32 index, s32 entry, char **out);
extern s32 Note_GetNoteExtension(s32 index, s32 entry, char **out);
extern s32 Note_GetNotePageCount(s32 index, s32 entry, s32 *out);
extern s32 Note_FindFreeNoteExtension(s32 ch, u8 *ext);
extern s32 Note_NeedsIdRepair(s32 index);
extern s32 Note_ProbeAccessoryPresence(s32 channel);
extern void Note_DecodeNoteText(const char *encodedText, u8 *noteText, s32 characterCount);
extern void Note_EncodeNoteText(u8 *text, s8 *encodedText, s32 characterCount);
extern s32 Note_ContainsInvalidNameByte(u8 *text, s32 count);
extern u32 Note_BytesToPakPages(u32 bytes);
extern u32 Note_Crc32(const void *data, u32 byteCount, u32 initialCrc);
extern s32 Note_HasScratchBuffer(void);
extern int Note_AllocateRenderBuffers(struct RenderBufferResources *record);
extern void Note_ClearRenderRecord(struct RenderBufferResources *record);
extern void Note_ReleaseRenderBuffers(struct RenderBufferResources *record);
#endif
