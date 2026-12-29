#ifndef FRONTEND_NODEPAIR_H
#define FRONTEND_NODEPAIR_H
#include "types.h"

#if defined(VERSION_US)
int Frontend_WrapNodePairUs(void);
#endif
#if defined(VERSION_EU)
int Frontend_WrapNodePairEuropean(void);
#endif
#if defined(VERSION_DE) || defined(VERSION_EU_X)
int Frontend_WrapNodePairGerman(void);
#endif

#endif
