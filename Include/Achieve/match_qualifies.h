#ifndef ACHIEVE_MATCH_QUALIFIES_H
#define ACHIEVE_MATCH_QUALIFIES_H
#include "Pr/ultratypes.h"
#include "types.h"

struct Player;

extern s32 Achieve_MatchQualifies(void);
void Achieve_ApplyPlayerOptionOverrides(struct Player *p);

#endif
