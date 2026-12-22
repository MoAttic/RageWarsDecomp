#ifndef SIMPINST_SIMPINST_DRAWGROUNDSHADOW_H
#define SIMPINST_SIMPINST_DRAWGROUNDSHADOW_H
#include "types.h"
struct ObjB;
void Simpinst_SpawnModelEffect(struct ObjB *actor, void **resource);

void **Simpinst_RequestModelVariant(void *staticObject, s32 modelVariant);

extern const char g_simpObjectIndexText[];
#endif
