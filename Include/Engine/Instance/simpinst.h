#ifndef ENGINE_INSTANCE_SIMPINST_H
#define ENGINE_INSTANCE_SIMPINST_H
struct LevelActor;
#include "Common/propgeometry.h"
#include "World/static_model_instance_views.h"

extern f32 InstHdr_GetActorShadowRadius(struct LevelActor *);

extern void Simpinst_RefreshModelResourceUsage(struct ObjB *staticObject);
struct ObjB;
void Simpinst_RegisterModelVariantResources(struct ObjB *object, s32 camera);
extern void Simpinst_UpdateModelAndScale(void *staticObject);
struct ObjB;
extern void Simple_DrawCachedModel(struct ObjB *obj);
struct CROMSimpleInstance;
extern void Simple_InitSimpleInstance(struct ObjB *inst, struct CROMSimpleInstance *rec, s32 owner, char *segments);

struct Bounds;
struct FixedPointMatrix;
extern s32 Lighting_BuildLitModel(s32 modelResource, void *lightResource, struct Bounds *bounds, struct FixedPointMatrix *matrices, s32 skinned, u8 *wanted);
#endif
