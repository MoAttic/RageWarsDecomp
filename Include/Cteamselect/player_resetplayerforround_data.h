#ifndef CTEAMSELECT_PLAYER_RESETPLAYERFORROUND_DATA_H
#define CTEAMSELECT_PLAYER_RESETPLAYERFORROUND_DATA_H
void TeamSelect_CloseTeamWheel(void *record);
void TeamSelect_DrawTeamWheelSprites(s32 menu, s32 viewContext, s32 player);
struct TeamMenu;
void TeamSelect_ResetTeamWheel(struct TeamMenu *menu);

s32 Cteamselect_TryConfirmTeamChoice(void *menu, void *player);

extern const char s_selectTeamText[];
#endif
