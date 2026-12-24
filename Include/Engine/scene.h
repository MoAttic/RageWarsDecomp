#ifndef ENGINE_SCENE_H
#define ENGINE_SCENE_H
#include "types.h"
struct Shared_World;
extern void *Scene_GetBlLevelData(struct Shared_World *world, s32 record);
#include "types.h"
struct Shared_World;
extern void *Scene_FindActorDefinition(struct Shared_World *world, s32 selection, s32 modelKind);
#include "types.h"
struct Shared_World;
struct LevelActor;
extern void Scene_RegisterActorInSceneLists(struct Shared_World *world, struct LevelActor *object);
#include "types.h"
struct Shared_World;
struct LevelActor;

#include "Common/small_records.h"
#include "Common/packed_callback_symbols.h"
#include "Common/triple.h"
#include "Frontend/frontend_address_symbols.h"
#include "Data/CharacterPreview/character_preview.h"
#include "Common/level_actor.h"
#include "Common/runtime_declarations.h"
struct ResultsHeadingCharacter;
#include "Common/scene_switch.h"
struct Shared_World;
struct LevelActor;
struct SceneLightVolume;
/* Clip-ratio words the scene code loads with gMoveWd(G_MW_CLIP) in the F3DEX2 display lists. */
#define FRUSTRATIO_1 1
#define FRUSTRATIO_2 2
#include "Common/objb.h"
#include "Common/world.h"
#include "Common/scene_switch.h"
#include "Engine/map.h"
#include "types.h"
#include "Common/hud_effects.h"
#include "Common/sharedplayer.h"
#include "Common/colorentry.h"
#include "Scene/sceneprimaryactors.h"

/**
 * Table of fixed-size records.
 *
 * @behavior Holds the byte stride of one record, the number of records, and the first byte of the record data.
 */
struct StridedTable {
    s32 stride;
    s32 count;
    char data[1];
};
typedef struct StridedTable StridedTable;


/**
 * One cell of the floor grid.
 *
 * @behavior Holds the x and z bounds of the cell and the number of floor polygons that lie inside them.
 */
typedef struct FloorCell {
    Bounds2D37 bounds;
    u32 count;
} FloorCell;


/**
 * Set of animation pose frames.
 *
 * @behavior Holds the byte stride of one frame, the number of frames, and the first frame.
 */
typedef struct AnimationPoseFrameSet {
    s32 stride;
    s32 count;
    AnimationPoseFrame frames[1];
} AnimationPoseFrameSet;


typedef struct Shared_SceneActorTables Shared_SceneActorTables;

/**
 * Actor tables of a scene.
 *
 * @behavior Holds the ten kind tables, the primary actor tables and the table of the last kind, 0x40 bytes in all.
 */
struct Shared_SceneActorTables {
    void * kind64e[10];
    Shared_ScenePrimaryActors primary;
    void * kindBd6;
};

typedef char Shared_SceneActorTables_size_check[(sizeof(Shared_SceneActorTables) == 0x40) ? 1 : -1];















































extern void Scene_CopySimpleModelHeader(void *,void *,s32);
extern int Scene_GetModelIdAtIndex(struct Shared_World *world, int modelIndex);
extern void CScene_StartEventClips(struct Shared_World *scene,s32 resource,s32 group,Triple pos,f32 firstValue,f32 secondValue);
extern void *Scene_GetStridedWorldRecord(struct Shared_World *object, int index);
extern void Scene_ActivateTriggersOfKind(struct Shared_World *world, s32 triggerKind);
extern void Scene_ReleaseCachedLevelData(struct Shared_World *world);
extern void Scene_ShowResultsGoal(void);
#if defined(VERSION_US_REV1)
extern const unsigned char s_matricesText[9];
#endif
extern const char s_collisionText[10];
extern const char s_linksText[6];
extern const char s_levelPathsText[12];
extern const unsigned char s_levelInfoText[11];
extern const char g_levelNavigationResourceNames[32];
extern const unsigned char s_levelNavVisionText[17];
#if defined(VERSION_US_REV1)
extern const unsigned char s_animatedInstancesText[19];
#else
extern const char s_animatedInstancesText[19];
#endif
extern void Scene_FindLightVolumes(struct Shared_World *world, CVector3 *point, struct SceneLightVolume **volumes, s32 *total);
extern void Scene_LoadLevelResources(struct Shared_World *table, s32 target, s32 allowTransition);
#if defined(VERSION_DE)
extern const char s_graphicsetText[12];
#else
extern const char s_graphicsetText[11];
#endif
extern char *g_resultsPlayerOrLivesSingularFormat;
extern char *g_resultsLivesPluralFormat;
extern char *g_resultsGoalLabelFormat;
extern char *g_resultsGoalSingularFormat;
extern char *g_resultsGoalsPluralFormat;
extern char *g_resultsGoalValueFormat;
extern char *g_resultsSingleLapsPluralFormat;
extern char *g_resultsSingleLapSingularFormat;
extern char *g_resultsLapSingularFormat;
extern char *g_resultsLapsControllerModeFormat;
extern char *g_resultsLapsPluralFormat;
extern char *g_resultsMinuteSingularFormat;
extern char *g_resultsMinuteSecondsSingularFormat;
extern char *g_resultsMinutesSecondsPluralFormat;
extern char *g_resultsMinutesPluralFormat;
extern char *g_resultsRoundsControllerModeFormat;
extern char *g_resultsRoundsPluralFormat;
extern char *g_resultsTimeLimitFormat;
extern char *g_resultsModeMessage[];
#if !defined(VERSION_DE)
extern char addrLow_SetN64_AdvanceIntroForMemorySize_us_rev1[];
extern char addrLow_SetN64_AdvanceIntroTextToOpeningCinema_us_rev1[];
extern char addrLow_SetN64_DrawCenteredIntroText_us_rev1[];
extern char addrLow_SetN64_DrawIntroBackdrop_us_rev1[];
extern char addrLow_SetN64_DrawRoundTimeoutSession_us_rev1[];
extern char addrLow_SetN64_ExitSessionAndDisablePaks_us_rev1[];
extern char addrLow_SetN64_InitializeFrontendScreenState_us_rev1[];
extern char addrLow_SetN64_InitializeIntroText_us_rev1[];
extern char addrLow_SetN64_ResetSceneForIntro_us_rev1[];
#endif
extern s32 g_textureVariationBypassEnabled;
extern unsigned char g_navigationLinksResourceName[];
extern unsigned char g_sceneAnimatedInstancesLoaderEntry[];
extern unsigned char g_sceneCollisionLoaderEntry[];
extern unsigned char g_sceneIndexResourceTag[];
extern unsigned char g_sceneLevelPathsLoaderEntry[];
extern unsigned char g_sceneLinksLoaderEntry[];
extern unsigned char g_spatialSoundPoolNodes[];
extern unsigned char g_visibilityHeaderResourceTag[];
extern struct LevelActor *g_fragTagObjectiveActor;
extern struct LevelActor *g_sceneFlagReturnPickupActor;
extern struct LevelActor *g_sceneTrackedActors[4];
extern struct ResultsHeadingCharacter g_resultCharacterHeadings[];
extern const char g_levelNameText[];
extern char g_resultsNameFormat_de[];
extern char g_scene_CompareDistanceDescendingEntry[];
extern char g_scene_SwapDistanceSortEntriesEntry[];
extern s32 g_scene_UnpackImagesWithHighBoostEntry;
extern s32 g_scene_UnpackImagesWithLowBoostEntry;
extern struct Shared_SceneResources g_tutorialStatusBars;
extern struct LevelActor *g_sceneSpecialActorTables[];
extern unsigned char g_cResource_UnpackRequestEntry[];
struct ObjectSceneRegisterActorInSceneLists;
struct WorldTrigger;
extern s32 Scene_QueueTriggerTimer(struct Shared_World *world, struct WorldTrigger *trigger);
extern const char g_gridBoundsAndSectionsIndexText[];
extern const unsigned char s_skyLayersText[];
extern const unsigned char s_visibilityText[];
extern const char g_loadSavePersistentData[];
extern void Scene_UpdateActorVisibility(struct Shared_World *world);
#endif
