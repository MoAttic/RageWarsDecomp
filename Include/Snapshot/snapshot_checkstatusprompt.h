#ifndef SNAPSHOT_SNAPSHOT_CHECKSTATUSPROMPT_H
#define SNAPSHOT_SNAPSHOT_CHECKSTATUSPROMPT_H
struct MenuPakBeginProfileLoad;
s32 Snapshot_CheckStatusPrompt(struct MenuPakBeginProfileLoad *menu, s32 channel, s32 quiet);
void Snapshot_CreateSaveSnapshot(u8 *player);

extern const char g_digitDotFormat[];

extern const char g_pakFormatDottedTriple[];

extern const char g_pakProfileRankScoreFormat[];

extern const char g_pakTimerPreviewValueFormat[];
#endif
