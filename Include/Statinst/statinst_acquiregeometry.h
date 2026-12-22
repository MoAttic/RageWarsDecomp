#ifndef STATINST_STATINST_ACQUIREGEOMETRY_H
#define STATINST_STATINST_ACQUIREGEOMETRY_H
#include "Engine/Instance/statinst.h"
#include "types.h"
#include "Common/animation.h"
struct CacheResourceNode;
struct ResourceOwner;
void *Statinst_AcquireGeometry(struct ResourceOwner *owner,s32 index);

extern const char g_statObjectIndexText[];



#endif
