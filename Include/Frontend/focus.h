#ifndef FRONTEND_FOCUS_H
#define FRONTEND_FOCUS_H
#include "Pr/ultratypes.h"
#include "types.h"

extern void Focus_RefreshUnlockedFocusLabel(void);
extern void Focus_RefreshProfileStatistics(void);
extern void Focus_UpdateFocusCaption(void);
extern void Focus_ShowUnlockedEntries(s32 style);
extern void Focus_AdvanceActiveSlot(int *cursor);
s32 Focus_FreeMenuBlock(void);

#endif
