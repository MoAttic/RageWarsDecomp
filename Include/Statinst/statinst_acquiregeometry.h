#ifndef STATINST_STATINST_ACQUIREGEOMETRY_H
#define STATINST_STATINST_ACQUIREGEOMETRY_H
#include "Engine/Instance/statinst.h"
#include "types.h"
#include "Common/animation.h"
struct CacheResourceNode;
struct ResourceOwner;
void *Statinst_AcquireGeometry(struct ResourceOwner *owner,s32 index);
extern void Cache_LockResource(void *,struct CacheResourceNode *);

extern const char g_statObjectIndexText[];



void Statinst_RegisterGeometryResources(void *owner, void *camera);
#endif
