#ifndef ENGINE_INSTANCE_STATINST_H
#define ENGINE_INSTANCE_STATINST_H
extern int g_staticObjectResourceSerial;
#include "types.h"
#include "Gobjinst/gameobject_getactorheight.h"
#include "Engine/Instance/Gobjinst/gobjinst_drawteammaskedmodel.h"
#include "Common/ballisticparams.h"
#include "Common/probe.h"
#include "Common/obj.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/runtime_declarations.h"
#include "Fx/sky_postscaledscreenmessage_data.h"
#include "Particle/graphu64_matrixfromeulerxyz.h"
#include "Ai/Player/player_getammocapacity.h"
#include "Game/builddirectionmatrix.h"
#include "Graphu64/graphu64_getangledistance.h"
#include "Common/approachlocation.h"

struct PackedPlacedPropDefinition;
struct PlacedPropRecord;
extern int Statinst_FindPlacedPropIndex(void *wanted,int key);
extern int Statinst_GetPropModelIndex(struct ObjA *object);
extern s32 Statinst_GetPropGeometryIndex(struct ObjA *object);
extern s32 *Statinst_CollectPropResources(void *prop, s32 model, s32 geometryVariant, s32 *nextResource);
extern void Statinst_DrawModel(struct ObjA *owner, void *camera);
extern void Statinst_RegisterGeometryResources(void *owner, void *camera);
extern s32 Statinst_UpdateDistanceFade(void *prop, s32 cameraAddress);
extern void Statinst_DrawDistanceFadedModel(struct ObjA *owner, void *camera);
extern void Statinst_DispatchAttachmentEvents(void *object, s32 all);
extern void Statinst_InitializePlacedProp(struct ObjA *prop, struct PackedPlacedPropDefinition *record, s32 owner, char *segments, f32 spacing);
extern void Statinst_InitPlacedProp(struct ObjA *prop, struct PlacedPropRecord *record, s32 owner, char *segments);

extern void MatrixFromQuaternion(f32 *q, f32 *m);
#endif
