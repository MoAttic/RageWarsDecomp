#include "Ai/Nav/farthest.h"
#include "Menu/Items/Scene/selection_preview_operations.h"
#include "Menu/Pak/menu_istrackrequestitem.h"
#include "Engine/session.h"
#include "Ovlgame/ovlgame_initializeplayerpool.h"
#include "Cache/cache.h"
#include "Common/soundinfo.h"
#include "Common/osviscale.h"
#include "Scene/cache_allocateresourceat.h"
#include "Ai/Player/playerai_findtransientplayer.h"
#include "Ai/Player/player_startplayeranimation.h"
#include "Common/packed_callback_symbols.h"
#include "Cache/cache_allocateresourceat.h"
#include "../../Sdk/Include/LIBC.H"
#include "Common/level_spawn.h"
#include "Common/game_player_and_menu_state.h"
#include "Weapons/aim_types.h"
#include "Engine/scene_grid_and_geometry_operations.h"
#include "Engine/Instance/simpinst.h"
#include "Engine/scene_drawtransitioncoloroverlay.h"
#include "Geometry/geometry_drawblendparts.h"
#include "Gobjinst/gobjinst_findnearestbonebounds.h"
#include "Menu/Items/Scene/ovlscene_findplacedobjectsbykey.h"
#include "Menu/Items/Scene/scene_buildplacedactors.h"
#include "Engine/scene.h"
#include "Statinst/statinst_acquiregeometry.h"
#include "Simpinst/simpinst_drawgroundshadow.h"
#include "Engine/defs.h"
#include "Menu/Items/game_and_player_options.h"
#include "Menu/Items/Scene/scene_updatependingobjects.h"
#include "Render/rangenode.h"
#include "Ovlgame/scene_dispatchandrecyclequeuedtriggers.h"
#include "Common/world.h"
#include "Common/scene_frame_and_effect_updates.h"
#include "Menu/Items/Scene/scene_loadlevelresources.h"
#include "Menu/Items/Scene/scene_findactortriggerrange.h"
#include "Cbarrel/barrel_spawnflaggedeffects.h"
#include "Engine/Audio/T2soundelement/sound_context_control.h"
#include "Rsp/random_direction_and_affine_math.h"
#include "Engine/ppdecom.h"

/**
 * Resets the scene state, then requests every pack section and directory of the cartridge bank into the scene and loads the level resources.
 * @param sceneToLoad World whose resource handles and counters are filled.
 * @param cartridgeBankKey Cartridge bank key that selects the level data.
 * @behavior The scene is reset and all the level's packs, directories and resources are requested so the level can be built.
 */
void Scene_LoadSceneResources(struct Shared_World *sceneToLoad, s32 cartridgeBankKey) {
    s32 *cartridgeDirectory;
    s32 *bloodlustLevelDirectory;
    void **bloodlustWeaponResource;
    void **warpDestinationsResource;
    void **bloodlustLevelResource;
    s32 levelDirectoryKey;
    s32 textureDirectoryKey;
    s32 objectDirectoryKey;
    s32 binaryDirectoryKey;
    s32 graphicsetDirectoryKey;
    s32 sectionEighteenKey;
    s32 linkGroupTypeData;
    s32 sectionTwelveData;

    Scene_ClearSceneObjectCounts(sceneToLoad);
    sceneToLoad->mode = 0;
    Scene_ResetSelectionState((char *)sceneToLoad);
    sceneToLoad->previewLoaded = 0;
    sceneToLoad->sceneResourceResetState = 0;
    sceneToLoad->level = -1;
    sceneToLoad->eventPhase = 0;
    sceneToLoad->elapsed = 0;
    sceneToLoad->offset.x = 0;
    sceneToLoad->offset.y = 0;
    sceneToLoad->offset.z = 0;
    sceneToLoad->count = 0;
    sceneToLoad->specialActorCount = 0;
    sceneToLoad->sceneLoadResetState = 0;
    /* The global is the holder storage; its canonical scalar declaration is incomplete. */
    ((void (*)(void *))Player_RefreshActivePlayerSceneState)(&g_playerViewRenderContext);
    /* The original resource API passes the null arena argument. */
    Cache_DrainAndCompactResources(0);
    Cache_RequestWordCountedResourcePinned(0, (void **)&cartridgeDirectory, cartridgeBankKey, &g_cartridgeIndex);
    levelDirectoryKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 5);
    sceneToLoad->resourceBank = levelDirectoryKey;
    Cache_RequestWordCountedResourcePinned(0, &sceneToLoad->resourceDirectory, levelDirectoryKey, &g_sceneDirectoryResourceTag);
    textureDirectoryKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 3);
    sceneToLoad->textureBank = textureDirectoryKey;
    Cache_RequestWordCountedResourcePinned(0, (void **)&sceneToLoad->textureDirectory, textureDirectoryKey, &g_textureSetsIndex);
    sceneToLoad->modelIds = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 2, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_objectTypesText);
    objectDirectoryKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 0);
    sceneToLoad->indexedBank = objectDirectoryKey;
    Cache_RequestWordCountedResourcePinned(0, &sceneToLoad->indexedDirectory, objectDirectoryKey, &g_objectsIndex);
    sceneToLoad->actorDefinitions = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 1, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_sceneGeometrySectionTag, &g_sceneGeometryResourceTag);
    sceneToLoad->slotPoolDefinition = (s32 *)Cache_RequestPackSection(0, (s32)cartridgeDirectory, 4, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_sceneParticleEffectSectionTag, &g_particleEffects);
    sceneToLoad->lookupTable = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 10, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_objectTypesText);
    binaryDirectoryKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 9);
    sceneToLoad->lookupBank = binaryDirectoryKey;
    Cache_RequestWordCountedResourcePinned(0, &sceneToLoad->lookupDirectory, binaryDirectoryKey, &g_binariesIndexText);
    sceneToLoad->objectSections = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 11, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_particleSwooshes);
    sectionTwelveData = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 12, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_dynamicLightsResourceTag);
    sceneToLoad->bitSections = &g_worldSnapshotNoteData;
    sceneToLoad->records = sectionTwelveData;
    sceneToLoad->previewDirectoryKey = SetN64_LocatePackSection((s32)cartridgeDirectory, cartridgeBankKey, 6, &sceneToLoad->noteCount);
    sceneToLoad->secondaryLevels = &g_sceneCollisionStorage;
    sceneToLoad->previewResourceKey = SetN64_LocatePackSection((s32)cartridgeDirectory, cartridgeBankKey, 7, &sceneToLoad->previewResourceBank);
    warpDestinationsResource = Cache_RequestPackSection(0, (s32)cartridgeDirectory, 8, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_warpDests);
    sceneToLoad->warpDestinationsResourceHandle = warpDestinationsResource;
    sceneToLoad->placedObjectTable = (s32) *warpDestinationsResource;
    sceneToLoad->stridedRecords = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 13, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_curves);
    sceneToLoad->eventClipDefinitions = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 14, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_rumbleLabels);
    sceneToLoad->eventClipGroups = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 15, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_rumbleTypesResourceTag);
    sceneToLoad->resourceKindTable = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 17, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_graphicsetType);
    graphicsetDirectoryKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 16);
    sceneToLoad->resourceKindBank = graphicsetDirectoryKey;
    Cache_RequestWordCountedResourcePinned(0, &sceneToLoad->resourceKindDirectory, graphicsetDirectoryKey, &g_graphicsetIndex);
    sectionEighteenKey = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 18);
    sceneToLoad->trackLookup = sectionEighteenKey;
    Cache_RequestWordCountedResourcePinned(0, &sceneToLoad->trackBundle, sectionEighteenKey, &g_cinemasIndexText);
    Menu_RequestTrackBundle();
    linkGroupTypeData = (s32) *Cache_RequestPackSection(0, (s32)cartridgeDirectory, 19, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)&g_cResource_UnpackRequestEntry, &g_linkGroupTypes);
    sceneToLoad->challengeFile = 0;
    sceneToLoad->challengeFileSize = 0;
    sceneToLoad->resourceHandle = 0;
    sceneToLoad->resourceKey = -1;
    sceneToLoad->triggerCounterIds = linkGroupTypeData;
    if (*cartridgeDirectory >= 22) {
        sceneToLoad->challengeFile = SetN64_GetDirectoryEntry(cartridgeDirectory, cartridgeBankKey, 21);
        bloodlustLevelResource = /* This callee returns its allocated resource handle, not an integer ID. */
            ((void **(*)(s32,void **,s32,void *,s32))Cache_RequestWordCountedResource)(0, (void **)&bloodlustLevelDirectory, sceneToLoad->challengeFile, &g_constructBlLevelDataIndex, 1);
        if (bloodlustLevelResource != 0) {
            sceneToLoad->challengeFileSize = (s32) (((*bloodlustLevelDirectory * 4) + 15) & ~7);
            Cache_ReleaseResource(0, bloodlustLevelResource);
        } else {
            sceneToLoad->challengeFile = 0;
        }
    }
    if (*cartridgeDirectory >= 24) {
        bloodlustWeaponResource = Cache_RequestPackSection(0, (s32)cartridgeDirectory, 23, cartridgeBankKey, (s32)sceneToLoad, (intptr_t)g_cResource_UnpackRequestEntry, &g_bloodlustWeaponData);
        Portal_LoadCollisionTable(*bloodlustWeaponResource);
        Cache_ReleaseResource(0, bloodlustWeaponResource);
    }
    Scene_InitPreview((Shared_World *)sceneToLoad, cartridgeBankKey);
    g_screenImageResourcesEnabled = 1;
    Scene_CopySimpleModelHeader(sceneToLoad, &sceneToLoad->simpleModelHeaders[0], 3500);
    Scene_CopySimpleModelHeader(sceneToLoad, &sceneToLoad->simpleModelHeaders[1], 3501);
    Scene_CopySimpleModelHeader(sceneToLoad, &sceneToLoad->simpleModelHeaders[2], 3502);
    Scene_CopySimpleModelHeader(sceneToLoad, &sceneToLoad->simpleModelHeaders[3], 3503);
    Scene_CopySimpleModelHeader(sceneToLoad, &sceneToLoad->simpleModelHeaders[4], 3504);
    sceneToLoad->navPointsResourceHandle = 0;
    sceneToLoad->navLinksResourceHandle = 0;
    sceneToLoad->navVisionResourceHandle = 0;
    sceneToLoad->cachedGeometryHandle = 0;
    sceneToLoad->cachedGeometryPack = 0;
    sceneToLoad->cachedDisplayLists[0] = 0;
    sceneToLoad->cachedDisplayLists[1] = 0;
    Scene_LoadLevelResources(sceneToLoad, 0, 0);
}

/**
 * Copies the level's ambient and directional light into the player model lighting and normalizes the light direction.
 * @param scene World whose level info supplies the lighting.
 * @behavior The level's ambient and directional light become the player model lighting, and the light direction is normalised.
 */
void Scene_LoadSceneLight(Shared_World *scene) {
    s32 i;
    u8 c;
    f32 v[3];
    f32 length;
    u8 *light;
    for (i = 0; i < 3; i++) {
        c = scene->levelInfo->m_AmbientLight[i];
        light = g_playerModelLighting[0].ambient;
        light[i] = c;
        g_savedPlayerModelLighting[i] = c;
        c = scene->levelInfo->m_DirectionalLight[i];
        light[i + 8] = c;
        g_savedSecondaryMenuByteOptions[i] = c;
        g_sceneLightDirection[i] = scene->levelInfo->m_Direction[i];
    }
    v[0] = scene->levelInfo->m_Direction[0];
    v[1] = scene->levelInfo->m_Direction[1];
    v[2] = scene->levelInfo->m_Direction[2];
    length = Gu_Sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (length != 0.0f) {
        Graphu64_ScaleVector(v, v, g_lightDirectionLength / length);
        scene->lightDirection[0] = v[0];
        scene->lightDirection[1] = v[1];
        scene->lightDirection[2] = v[2];
    }
}

void SoundVoicePool_StopAll(void *);
s32 * SoundVoicePool_GetGlobalState(void);
void Scene_ReleaseCachedGeometry(struct Shared_World *);

/**
 * Stops the voices, releases every scene resource handle and frees the navigation search nodes.
 * @param sceneToFree World whose resources are released.
 * @behavior All sound stops and every resource of the scene is released.
 */
void Scene_FreeSceneResources(Shared_World *sceneToFree) {
    s32 firstPlayer;
    void *firstOptionalResource;
    void *secondOptionalResource;
    void *thirdOptionalResource;
    void *nextAllocationNode;
    void *allocationBase;
    NavigationSearchNode *allocationNode;
    firstPlayer = Playerai_GetFirstPlayer(&g_playerViewRenderContext);
    if (firstPlayer != 0) {
        Player_ReleaseObjectHandles((void *) firstPlayer);
    }
    SoundVoicePool_StopAll(SoundVoicePool_GetGlobalState());
    SoundElement_ClearVoiceFlags();
    SoundElement_StopAudioByMask(0x1000);
    Cache_ReleaseResource(NULL, sceneToFree->visibilityResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->levelIndexResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->collisionResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->gridBoundsResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->sceneIndexResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->levelInfoResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->animatedInstancesResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->actorLinksResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->levelPathsResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->skyLayersResourceHandle);
    Cache_ReleaseResource(NULL, sceneToFree->resource);
    firstOptionalResource = sceneToFree->navPointsResourceHandle;
    if (firstOptionalResource != NULL) {
        Cache_ReleaseResource(NULL, firstOptionalResource);
    }
    secondOptionalResource = sceneToFree->navLinksResourceHandle;
    if (secondOptionalResource != NULL) {
        Cache_ReleaseResource(NULL, secondOptionalResource);
    }
    thirdOptionalResource = sceneToFree->navVisionResourceHandle;
    if (thirdOptionalResource != NULL) {
        Cache_ReleaseResource(NULL, thirdOptionalResource);
    }
    Scene_ReleaseCachedGeometry(sceneToFree);
    allocationBase = sceneToFree->navigation.searchNodes.head;
    allocationNode = allocationBase;
    if (allocationBase != NULL) {
        do {
            nextAllocationNode = allocationNode->next;
            List_RemoveIntrusive(&sceneToFree->navigation.searchNodes, allocationNode);
            allocationNode = nextAllocationNode;
        } while (allocationNode != NULL);
    }
    Cache_FreeMemory(allocationBase);
}
/**
 * Tests a bit of the current level's visibility group bitmap.
 * @param world World whose current level selects the bitmap.
 * @param n Bit index to test.
 * @return Nonzero when the bit is set, otherwise 0.
 */
static inline s32 groupHas(Shared_World *world, s32 n) {
    s32 index;
    void *g;
    u8 *bits;
    s32 mask;
    index = world->level;
    g = SetN64_GetPackSection(SetN64_GetPackSection(SetN64_GetPackSection(world->bitSections, 0), index), 2);
    SetN64_GetPackSection(g, 0);
    SetN64_GetPackSectionSize(g, 1);
    bits = SetN64_GetPackSection(g, 1);
    mask = 1 << (n & 7);
    return bits[n / 8] & mask;
}
/**
 * Binds a loaded collision mesh to the world: records the vertex and face lists, files the 48 trigger timers and sets the flags of each record by its visibility group.
 * @param world World that receives the record arrays and trigger timers.
 * @param handle Resource handle of the unpacked mesh.
 * @behavior The collision mesh is unpacked and the world gets its record lists and trigger timers.
 */
void Scene_UnpackVisibilityGeometry(Shared_World *world, void ***handle) {
    void *node;
    struct IntPair *l0;
    struct IntPair *l1;
    struct IntPair *l2;
    struct IntPair *l3;
    s32 k;
    s32 i;
    s32 n;
    s32 count;
    WorldTrigger *face;
    if (Ppdecom_UnpackResource(handle, 0) != 0) {
        node = **handle;
        l0 = SetN64_GetPackSection(node, 0);
        l1 = SetN64_GetPackSection(node, 1);
        l2 = SetN64_GetPackSection(node, 2);
        l3 = SetN64_GetPackSection(node, 3);
        count = l0->second;
        world->recordIndex = (s32 *)&((ResidentDataChunk *)(l0))->data[0];
        world->recordArray = (WorldTrigger *)&((ResidentDataChunk *)(l1))->data[0];
        world->recordCount = count;
        count = l2->second;
        world->alternateRecordIndex = (s32 *)&((ResidentDataChunk *)(l2))->data[0];
        world->alternateRecordArray = (WorldTrigger *)&((ResidentDataChunk *)(l3))->data[0];
        world->alternateRecordCount = count;
        List_InitializeIntrusive(&world->activeTriggerTimers, 0, 4);
        List_InitializeIntrusive(&world->freeTriggerTimers, 0, 4);
        for (k = 0; k < 48; k++) {
            List_AppendIntrusive(&world->freeTriggerTimers, &world->triggerTimers[k]);
        }
        n = world->recordCount;
        for (i = 0; i < n; i++) {
            face = &world->recordArray[i];
            if (face->kind != 0) {
                face->flags &= 0xFE;
            }
            if (groupHas(world, face->visibilityGroup)) {
                face->flags |= 0xF0;
            }
        }
        n = world->alternateRecordCount;
        for (i = 0; i < n; i++) {
            face = &world->alternateRecordArray[i];
            if (face->kind != 0) {
                face->flags &= 0xFE;
            }
            if (groupHas(world, face->visibilityGroup)) {
                face->flags |= 0xF0;
            }
        }
    }
}

/* Packs a collision mesh into one allocated block: copies the node's vertex list, the triangle source
   and the trailing chunk behind a five-offset header, builds a 0x20-byte triangle record per source
   face, lowers the world's minimum height to every triangle vertex, and flags triangles whose group
   bit, callback or neighbours mark them with the default surface mask. */
struct CacheResourceNode;

/**
 * Tests a bit in a byte array.
 * @param n Bit index to test.
 * @param bits Byte array holding the bits.
 * @return Nonzero when the bit is set, otherwise 0.
 */
static inline s32 testBit(s32 n, u8 *bits) {
    s32 mask = 1 << (n & 7);

    return bits[n / 8] & mask;
}

/**
 * Packs a collision mesh into one allocated block, building a triangle record per face and flagging triangles by group bit, callback and neighbours.
 * @param world World whose minimum collision height is lowered to the vertices.
 * @param handle Resource handle of the unpacked mesh, replaced by the built block.
 * @behavior The collision mesh becomes one block of triangle records that the game can test shots and movement against.
 */
void Scene_BuildCollisionGeometry(Shared_World *world, CollisionBuildMeshHandle **handle) {
    s32 size0;
    s32 size1;
    s32 size3;
    void *chunk;
    s32 tableSize;
    char *base;
    CollisionBuildVertex *verts;
    CollisionBuildTriangle *tris;
    CollisionBuildMeshHandle *block;
    int *node;
    void *first;
    CollisionBuildVertexList *vlist;
    CollisionBuildList *flist;
    s32 ntris;
    CollisionBuildHeader *hdr;
    s32 offset;
    char *dst;
    char *vdst;
    CollisionBuildVertexList *copiedVertices;
    CollisionBuildTriangleList *copiedTriangles;
    s32 nverts;
    s32 i;
    s32 j;
    s32 k;
    CollisionBuildTriangle *tri;
    CollisionBuildFace *face;
    f32 y;
    int *group;
    s32 index;
    u8 *bits;

    if (Ppdecom_UnpackResource((void*)handle, 1) != 0) {
        node = (*handle)->payload.data;
        first = ((void *(*)(int *,s32,s32 *))SetN64_GetSizedPackSection)(node, 0, &size0);
        vlist = ((void *(*)(int *,s32,s32 *))SetN64_GetSizedPackSection)(node, 1, &size1);
        flist = (void*)SetN64_GetPackSection(node, 2);
        ntris = flist->count;
        chunk = ((void *(*)(int *,s32,s32 *))SetN64_GetSizedPackSection)(node, 3, &size3);
        tableSize = (ntris << 5) | 8;
        block = (void*)Cache_AllocResourceBlock(0, handle, size0 + 24 + size1 + tableSize + size3);
        if (block != 0) {
            offset = 24;
            hdr = block->payload.data;
            i = 0;
            hdr->count = 0;
            hdr->offsets[0] = offset;
            SetN64_TransposeRecords(first, (char *) hdr + offset, 0);
            hdr->count = 1;
            offset += size0;
            vdst = (char *) hdr + offset;
            hdr->offsets[1] = offset;
            SetN64_TransposeRecords(vlist, vdst, 0);
            hdr->count = 2;
            offset += size1;
            dst = (char *) hdr + offset;
            hdr->offsets[2] = offset;
            SetN64_TransposeRecords(flist, dst, 1);
            face = flist->items;
            copiedTriangles=(void*)dst;
            copiedTriangles->kind = 32;
            copiedTriangles->count = ntris;
            base = (char *) hdr;
            tris = copiedTriangles->items;
            nverts = vlist->count;
            copiedVertices=(void*)vdst;
            verts = copiedVertices->items;
            for (i = 0; i < nverts; i++) {
                Region_ScaleWordsToFloats(&verts[i]);
            }
            for (j = 0; j < ntris; j++) {
                tri = &tris[j];
                /* The caller supplies a sixth bounds value; the decoder uses the first five. */
                ((void (*)(CGameRegion *,Packed *,char *,int,char *,int))Region_DecodePackedRegion)(&tri->canonical, &face[j], (char*)verts, nverts, (char*)tris, ntris);
                for (i = 0; i < 3; i++) {
                    y = tri->fields.v[i]->y;
                    if (!(y <= world->minimumCollisionY)) {
                        y = world->minimumCollisionY;
                    }
                    world->minimumCollisionY = y;
                }
                index = world->level;
                group = (void*)SetN64_GetPackSection((void*)SetN64_GetPackSection((void*)SetN64_GetPackSection(world->secondaryLevels, 0), index), 0);
                SetN64_GetPackSection(group, 0);
                SetN64_GetPackSectionSize(group, 1);
                bits = (void*)SetN64_GetPackSection(group, 1);
                if (testBit(j, bits)) {
                    tri->fields.flags |= 0x400;
                }
                if (!(tri->fields.mask & g_defaultCameraSurfaceType)) {
                    tri->fields.mask = g_defaultCameraSurfaceType;
                }
                if (Cinema_IsSequenceInWindow() != 0) {
                    tri->fields.mask = g_defaultCameraSurfaceType;
                }
                if (tri->fields.flags & 0x2000) {
                    tri->fields.mask = g_defaultCameraSurfaceType;
                }
            }
            for (j = 0; j < ntris; j++) {
                tri = &tris[j];
                for (k = 0; k < 3; k++) {
                    if (tri->fields.adj[k] != 0 && (tri->fields.adj[k]->fields.flags & 0x2000)) {
                        { s32 *surface = &tri->fields.mask; *surface = g_defaultCameraSurfaceType; }
                    }
                }
            }
            offset += tableSize;
            hdr->count = 3;
            hdr->offsets[3] = offset;
            SetN64_TransposeRecords(chunk, base + offset, 0);
            hdr->count = 4;
            offset += size3;
            hdr->offsets[4] = offset;
        }
        Cache_ReplaceResourceBlock(0, (void*)handle, (void*)block);
    }
}

/* Loads every still-empty cell of the level's tile grid: for each row and column whose cell
   record has no resource, fetches the cell's block through SetN64_LocatePackSection and Cache_RequestResource,
   binds and spawns each object of its two object lists (0xE8- and 0x1C8-byte records) and
   releases the spawned handles and the block. */





/* Runs Scene_LoadPreviewBufferA_SceneBuildplacedactors and Scene_LoadPreviewBufferB_SceneBuildplacedactors on a large state block, then clears its word at offset
   0x1B444, sets the word at 0x1B448 to 0x15 and copies g_menuOptionAvailabilityFlags into the word at 0x1B44C. */



/**
 * Builds the placed actor array from the resource, assigns spawn points to the players and links each actor to its nearest peer.
 * @param world World that receives the actor array and counts.
 * @param handle Resource handle of the placed actor records.
 * @behavior The level's actors are created and the players are given their spawn points.
 */
void Scene_BuildPlacedActors(Shared_World *world, struct CacheResourceNode **handle) {
    Shared_Placed spawns[8];
    Shared_Placed extra;
    s32 n;
    LevelActor *objects;
    struct Node75 *mode;
    struct CacheResourceNode *block;
    s32 nspawns;
    LevelNode *node;
    LevelPlacedActorRecord *records;
    LevelBlock *hdr;
    s32 i;
    s32 peerIndex;
    s32 playerIndex;
    s32 spawnIndex;
    s32 specialSet;
    s32 *definition;
    LevelPlacedActorRecord *rec;
    LevelPlacedActorRecord *recWalk;
    LevelActor *objWalk;
    SlotSelectionPlayerConfig *slot;
    s16 value;
    LevelActor *obj;
    LevelActor *other;
    Player *player;
    Shared_Placed *spawn;
    f32 angle;
    f32 best;
    f32 dist;

    if (Ppdecom_UnpackResource(handle, 1) != 0) {
        mode = Scene_GetModelSectionTwoRecord(world, 0);
        node = (*handle)->data;
        n = node->count;
        block = Cache_AllocResourceBlock(0, handle, n * (sizeof(LevelActor)) + 8);
        if (block != 0) {
            SetN64_TransposeRecords(node, block->data, 1);
            hdr = block->data;
            hdr->size = sizeof(LevelActor);
            hdr->count = n;
            records = node->records;
            objects = hdr->objects;
            if (world->selectionFlags == 0) {
                world->selectionValues[0] = Scene_FindNearestPlacedObject(world, node->records[0].vec4, world->level, &world->selectionSpawn);
                if (world->selectionValues[0] != 0) {
                    world->selectionFlags = 1;
                }
            }
            spawnIndex = 0;
            nspawns = 0;
            if (world->selectionFlags != 0) {
                nspawns = Scene_FindPlacedObjectsByKey(world, world->level, world->selectionValues[0], spawns, 8);
            }
            world->actors = objects;
            world->actorCapacity = n;
            i = 0;
            if (i < n) {
                objWalk = objects;
                recWalk = records;
                while (i < n) {
                    rec = recWalk;
                    obj = objWalk;
                    i++;
                    obj->definition = Scene_GetActorDefinition(world, rec->resource22);
                    objWalk = obj + 1;
                    recWalk = rec + 1;
                }
            }
            world->createdActorCount = 0;
            for (i = 0; i < n; i++) {
                rec = &records[i];
                obj = &objects[i];
                specialSet = 3101;
                Gobjinst_InitializePlacedActor(obj, rec, mode, i);
                definition = Scene_GetActorDefinition(world, rec->resource22);
                if (*definition != 11 && i != 0) {
                    continue;
                }
                world->createdActorCount++;
                memcpy(&g_spawnReferencePosition, rec->vec4, sizeof(CVector3));
                g_spawnReferencePosition.y += 204.79998779296875f;
                g_spawnReferenceFloorPolygon = Scene_FindFloorPolygon(world, rec->vec4);
                playerIndex = 0;
                if (playerIndex < g_playerCount) {
                    slot = g_playerSettings;
                    do {
                        player = &g_gamePlayerAndMenuState.entries[playerIndex];
                        if (nspawns != 0) {
                            if (slot->kind == 12 && player->computer != 0 && world->level == 9) {
                                Scene_FindPlacedObjectsByKey(world, 9, specialSet, &extra, 1);
                                spawn = &extra;
                            } else {
                                spawn = &spawns[spawnIndex];
                            }
                            rec->resource20 = (u16)spawn->modelSectionIndex;
                            Graphu64_WrapPeriodicValue(&spawn->heading);
                            angle = spawn->heading;
                            if (!(angle > 3.1415927f)) {
                                if (!(angle < -3.1415927f)) {
                                    if (!(angle > 3.1415927f)) {
                                        value = angle * 10430.06f;
                                    } else {
                                        value = 0x7FFF;
                                    }
                                } else {
                                    value = -0x7FFF;
                                }
                            } else {
                                value = 0x7FFF;
                            }
                            rec->amount24 = value;
                            memcpy(rec->vec4, &spawn->pos, sizeof(CVector3));
                            world->offset.x = 0;
                            world->offset.y = 0;
                            world->offset.z = 0;
                            spawnIndex++;
                            if (spawnIndex >= nspawns) {
                                spawnIndex = 0;
                            }
                        }
                        Player_InitActorParts(player, rec, mode, i);
                        slot++;
                        playerIndex++;
                    } while (playerIndex < g_playerCount);
                }
            }
            for (i = world->createdActorCount; i < n; i++) {
                obj = &objects[i];
                best = 3.4028235e38f;
                obj->controller = 0;
                if (Insthdr_GetModelPropertyFlag2(obj) == 0) {
                    continue;
                }
                for (peerIndex = world->createdActorCount; peerIndex < n; peerIndex++) {
                    other = &objects[peerIndex];
                    if (obj->definition->kind == other->definition->kind && Insthdr_GetModelPropertyFlag1(other) != 0 && obj != other) {
                        if (obj->controller != 0) {
                            dist = Barrel_GetEyeDistanceSquared(obj, other->position0);
                            if (dist < best) {
                                obj->controller = other;
                                best = dist;
                            }
                        } else {
                            obj->controller = other;
                            best = Barrel_GetEyeDistanceSquared(obj, other->position0);
                        }
                    }
                }
            }
        }
        Cache_ReplaceResourceBlock(0, handle, block);
        world->kind1Cursor = 0;
    }
}
/**
 * Loads every empty cell of the level tile grid, registers the geometry and model variants of its objects and releases the temporary handles.
 * @param level World whose grid bounds and sections are scanned.
 * @behavior Every cell of the level grid is loaded with the geometry and models its objects need.
 */
void Scene_LoadGridCells(Shared_World *level) {
    s32 size;
    s32 width;
    s32 row;
    s32 lastCol;
    s32 lastRow;
    s32 rows;
    WorldSectorExtent *cells;
    WorldSectorExtent *cell;
    s32 col;
    s32 firstCol;
    s32 key;
    void **block;
    void *node;
    ResourceManagerState *list;
    s32 i;
    s32 n;
    s32 m;
    ObjA *a;
    ObjA *objsA;
    ObjB *objsB;
    ObjB *b;
    void *handle;

    width = ((ResourceManagerState *) SetN64_GetPackSection(level->gridBoundsAndSections, 0))->count;
    row = 0;
    rows = ((ResourceManagerState *) SetN64_GetPackSection(level->gridBoundsAndSections, 2))->count;
    cells = ((WorldSectorExtentTable *)SetN64_GetPackSection(level->gridBoundsAndSections, 4))->cells;
    lastRow = rows - 1;
    lastCol = width - 1;
    /* scan every cell: columns firstCol..lastCol of each row */
    firstCol = 0;
    for (; row <= lastRow; row++) {
        for (col = firstCol; col <= lastCol; col++) {
            cell = &cells[col + row * width];
            if (cell->occupied != 0) {
                continue;
            }
            key = SetN64_LocatePackSection((s32)level->sceneIndexData, level->sceneDirectoryKey, col + row * width, &size);
            block = Cache_RequestResource(0, key, key, size, 4, level, g_scene_BuildPlacedInstancesEntry, s_gridSectionText, 1);
            if (block == 0) {
                continue;
            }
            node = *block;
            if (*(s32 *) node != 0) {
                list = SetN64_GetPackSection(node, 0);
                n = list->count;
                objsA = (ObjA *) (list + 1);
                for (i = 0; i < n; i++) {
                    a = &objsA[i];
                    a->block = block;
                    Statinst_RegisterGeometryResources(a, 0);
                    handle = Statinst_AcquireGeometry(a, a->type);
                    if (handle != 0) {
                        Geometry_UnlockMaterialResources(handle);
                        Cache_UnlockResource(0, handle);
                    }
                }
                list = SetN64_GetPackSection(node, 1);
                m = list->count;
                objsB = (ObjB *) (list + 1);
                for (i = 0; i < m; i++) {
                    b = &objsB[i];
                    b->block = block;
                    Simpinst_RegisterModelVariantResources(b, 0);
                    handle = Simpinst_RequestModelVariant(b, b->type);
                    if (handle != 0) {
                        Geometry_UnlockMaterialResources(handle);
                        Cache_UnlockResource(0, handle);
                    }
                }
            }
            Cache_UnlockResource(0, block);
        }
    }
}
/**
 * Loads both preview buffers and resets the preview state and timer.
 * @param world World whose preview state is reset.
 * @param level Level number, unused.
 * @behavior The preview starts from its two stored buffers with its timer set.
 */
void Scene_InitPreview(Shared_World *world, s32 level) {
    Scene_LoadPreviewBufferA((Shared_World *)world);
    Scene_LoadPreviewBufferB((char *)world);
    world->previewState = 0;
    world->previewTimer = 21;
    world->previewStart = ((struct MemoryUsageStats *)&g_menuOptionAvailabilityFlags)->value;
}
/* Loads a selected resource into the shared buffer and releases the temporary allocation. */
struct Shared_World;
/* extern */
/**
 * Loads the persistent preview resource into the shared note buffer when no snapshot is active.
 * @param previewToLoad World that supplies the preview resource keys.
 * @behavior The saved preview data is copied into the shared note buffer unless a snapshot is active.
 */
void Scene_LoadPreviewBufferA(Shared_World *previewToLoad) {
    s32 *persistentDataResource;
    s32 bufferSize;

    if (Control_IsSnapshotActive() == 0) {
        persistentDataResource = Cache_RequestResource(0, previewToLoad->previewDirectoryKey, previewToLoad->previewDirectoryKey, previewToLoad->noteCount, 0, 0, &g_cResource_UnpackRequestEntry, &g_loadSavePersistentData, 1);
        Libc_CopyBytes(&g_worldSnapshotNoteData, (const void *)*persistentDataResource, 22528);
        Cache_ReleaseResource(0, persistentDataResource);
        previewToLoad->previewLoaded = 1;
    }
}

/* Loads the preview resource into the sound buffer when idle, while the adjacent helper resets a changed selection. */


/**
 * Loads the second preview resource into the scene collision storage when no snapshot is active.
 * @param state World that supplies the preview resource keys.
 * @behavior The second preview data is copied into the collision storage unless a snapshot is active.
 */
void Scene_LoadPreviewBufferB(Shared_World *state) {
 int *resource;
 int id;
 if(Control_IsSnapshotActive()==0) {
  resource=Cache_RequestResource(0,state->previewResourceKey,state->previewResourceKey,state->previewResourceBank,0,0,g_cResource_UnpackRequestEntry,g_gamePersistentData,1);
  Libc_CopyBytes(&g_sceneCollisionStorage,(const void *)*resource,0x5000);
  Cache_ReleaseResource(0,resource);
 }
}
/* Loads the preview resource into the sound buffer when idle, while the adjacent helper resets a changed selection. */

/**
 * Resets the selection and starts the selection change when the level differs from the current one.
 * @param state World whose selection is reset.
 * @param selection Level selection to switch to.
 * @behavior Choosing a different level clears the selection flags and starts the selection change.
 */
void Scene_ChangePreviewSelection(Shared_World *state,int selection) {
 if(selection!=state->level) {
  state->selectionFlags=0;
  Scene_SetSelection(state,~selection,0);
 }
}
/**
 * Resets the selection state to 2 and clears the frozen flag, timer, flags and values.
 * @param state World state block to reset.
 * @behavior The selection starts over in its idle state with nothing frozen.
 */
void Scene_ResetSelectionState(char *state) {
    ((Shared_World *)state)->selectionState = 2;
    ((Shared_World *)state)->frozen = 0;
    ((Shared_World *)state)->selectionTimer = 0;
    ((Shared_World *)state)->selectionFlags = 0;
    ((Shared_World *)state)->selectionValues[0] = 0;
    ((Shared_World *)state)->selectionValues[1] = 0;
    ((Shared_World *)state)->selectionValues[2] = 0;
    ((Shared_World *)state)->selectionValues[3] = 0;
}
/**
 * Copies up to max placed objects of the given kind whose key matches into the output array.
 * @param world World whose placed object table is searched.
 * @param kind Object kind to match, or -1 for any kind.
 * @param key Key to look up in the sorted key table.
 * @param out Output array that receives the matching objects.
 * @param max Maximum number of objects to copy.
 * @return Number of objects copied.
 * @behavior A caller gets the placed objects of a kind that share the key.
 */
s32 Scene_FindPlacedObjectsByKey(void *world, s32 kind, s32 key, Shared_Placed *out, s32 max) {
    Shared_World *track = world;
    ListRec list;
    Node_Items_FindPlacedObjectsByKey nodes[64];
    s32 first;
    s32 last;
    s32 found;
    s32 *keys;
    s32 *objectTable;
    Shared_Placed *objects;
    Node_Items_FindPlacedObjectsByKey *node;
    s32 i;
    s32 match;
    s32 count;

    found = 0;
    count = (keys = SetN64_GetPackSection(track->placedObjectTable, 0))[1];
    keys += 2;
    objectTable = SetN64_GetPackSection(track->placedObjectTable, 1);
    objects = (Shared_Placed *)(objectTable + 2);
    if (Defs_FindSortedGroupRange(keys, count, key, &first, &last) != 0) {
        List_InitializeIntrusive(&list, 4, 8);
        node = nodes;
        for (i = first; i <= last; i++) {
            match = 1;
            if (kind != -1) {
                match = objects[i].kind == kind;
            }
            if (match) {
                node->index = i;
                List_PrependIntrusive(&list, node);
                node++;
            }
        }
        for (max--; max != -1; max--) {
            if (list.count == 0) {
                return found;
            }
            node = List_CountIntrusiveNodes(&list);
            out[found++] = objects[node->index];
            List_RemoveIntrusive(&list, node);
        }
    }
    return found;
}
/**
 * Section 0 of the placed object table: one key per placed object.
 * @behavior Keys MUST be in the same order as the objects of section 1.
 */
typedef struct PlacedObjectKeys {
    /** Section tag. @behavior The search MUST NOT read it. */
    s32 tag;
    /** Number of keys. @behavior The search MUST stay below it. */
    s32 count;
    /** Object kind keys. @behavior A key MUST describe the object of the same index. */
    s32 keys[1];
} PlacedObjectKeys;
/**
 * Section 1 of the placed object table: the placed objects.
 * @behavior Objects MUST be in the same order as the keys of section 0.
 */
typedef struct PlacedObjectList {
    /** Section tag. @behavior The search MUST NOT read it. */
    s32 tag;
    /** Number of objects. @behavior MUST match the number of keys. */
    s32 count;
    /** The objects. @behavior The search MUST copy the nearest one out. */
    Shared_Placed objects[1];
} PlacedObjectList;
/**
 * Finds the placed object of the given kind nearest to a position and copies it to the output.
 * @param world World whose placed object table is searched.
 * @param position Position to measure from.
 * @param kind Object kind to match.
 * @param out Output that receives the nearest object.
 * @return The key of the nearest object, or 0 when none is found or the nearest is object 0.
 * @behavior A caller gets the closest placed object of a kind to a point.
 */
s32 Scene_FindNearestPlacedObject(Shared_World *world, f32 *position, s32 kind, Shared_Placed *out) {
    s32 i;
    s32 nearest;
    PlacedObjectKeys *keys;
    PlacedObjectList *list;
    s32 *key;
    Shared_Placed *objects;
    s32 count;
    f32 distance;
    f32 nearestDistance;
    keys = SetN64_GetPackSection(world->placedObjectTable, 0);
    count = keys->count;
    key = keys->keys;
    list = SetN64_GetPackSection(world->placedObjectTable, 1);
    nearestDistance = 3.4028235e+38f;
    objects = list->objects;
    nearest = 0;
    for (i = 0; i < count; i++) {
        if (objects[i].kind == kind) {
            distance = Graphu64_GetPointDistance(&objects[i].pos.x, position);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
    }
    if (nearest != 0) {
        *out = objects[nearest];
    }
    if (nearest != 0) {
        return key[nearest];
    }
    return 0;
}

/* Sets the resource transition state and sound, while its adjacent helper refreshes the controller-option bit. */



/**
 * Freezes the scene, stores the selection state and value and plays the selection sound for mode 2.
 * @param state World whose selection is set.
 * @param selection Selection value to store.
 * @param mode Selection state, 2 plays the sound unless the selection is 999.
 * @behavior The scene freezes on a selection and plays its sound when it is a normal choice.
 */
void Scene_SetSelection(Shared_World *state,int selection,int mode) {
 state->frozen=1;
 state->selectionState=mode;
 state->selectionValues[1]=selection;
 if(mode==2 && selection!=999)SoundElement_PlayFlatSound(540);
}
/**
 * Loads the scene light and sets the fog effect flag from the level lighting flags.
 * @param state World whose level info supplies the lighting.
 * @behavior The scene light is loaded and the fog effect follows the level's lighting flags.
 */
void Scene_LoadSelectionLighting(Shared_World *state) {
 Scene_LoadSceneLight(state);
 g_geometryFogEffectEnabled=(state->levelInfo->lightingFlags>>2)&1;
}

/* Processes both pending object lists between update barriers. */

void Cinema_SetPlaybackFlag(void);
void Cinema_ClearPlaybackFlag(void);

/**
 * Dispatches the enabled trigger of every record in both record lists between the playback flag changes.
 * @param pendingWorld World whose record arrays are processed.
 * @behavior Every enabled trigger of the scene's two record lists is run once.
 */
void Scene_UpdatePendingObjects(Shared_World *pendingWorld) {
 s32 i,n;
 Cinema_ClearPlaybackFlag();
 n=pendingWorld->recordCount;
 for(i=0;i<n;i++) Scene_DispatchEnabledEntityTrigger(pendingWorld,(s32)pendingWorld->recordArray+i*20);
 n=pendingWorld->alternateRecordCount;
 for(i=0;i<n;i++) Scene_DispatchEnabledEntityTrigger(pendingWorld,(s32)pendingWorld->alternateRecordArray+i*20);
 Cinema_SetPlaybackFlag();
}

/**
 * Dispatches the load time triggers of both record arrays.
 * @behavior MUST dispatch the enabled trigger of every record with activation code 1, 2, 4 or 10. Cinema playback is flagged off for the duration and on afterwards.
 * @param level world whose two record arrays are walked
 */
void Scene_DispatchSelectedEntityKinds(Level *level) {
    s32 i;
    s32 n;
    ItemOvlSceneDispatchSelectedEntityKinds *item;

    Cinema_ClearPlaybackFlag();
    n = level->world.recordCount;
    for (i = 0; i < n; i++) {
        item = (ItemOvlSceneDispatchSelectedEntityKinds *)&level->world.recordArray[i];
        if (item->trigger.active == 1 || item->trigger.active == 4 || item->trigger.active == 2 || item->trigger.active == 10) {
            Scene_DispatchEnabledEntityTrigger(&level->world, (void *)item);
        }
    }
    n = level->world.alternateRecordCount;
    for (i = 0; i < n; i++) {
        item = (ItemOvlSceneDispatchSelectedEntityKinds *)&level->world.alternateRecordArray[i];
        if (item->trigger.active == 1 || item->trigger.active == 4 || item->trigger.active == 2 || item->trigger.active == 10) {
            Scene_DispatchEnabledEntityTrigger(&level->world, (void *)item);
        }
    }
    Cinema_SetPlaybackFlag();
}
/**
 * Runs every queued trigger and recycles its timer entry.
 * @behavior MUST dispatch each active entry and MUST move it to the free list.
 * @param scene world owning the trigger timer lists
 */
void Scene_DispatchAndRecycleQueuedTriggers(SceneTriggerQueueOwner *scene) {
    EntryOvlSceneDispatchAndRecycleQueuedTriggers *entry;
    EntryOvlSceneDispatchAndRecycleQueuedTriggers *next;

    entry = scene->world.activeTriggerTimers.head;
    while (entry != 0) {
        next = entry->next;
        Link_DispatchTrigger(entry->handle);
        List_RemoveIntrusive(&scene->world.activeTriggerTimers, entry);
        List_PrependIntrusive(&scene->world.freeTriggerTimers, entry);
        entry = next;
    }
}
/**
 * Resolves the model tags and section offsets of every particle effect piece after unpacking.
 * @param world World address used to look up the indexed model resources.
 * @param handle Resource handle of the unpacked particle effect data.
 * @behavior The particle effect data of a level becomes usable, with its model references and offsets resolved.
 */
void Scene_RelocateParticleEffectData(s32 world, void ***handle) {
    void *obj;
    PieceGroup *group;
    Piece *piece;
    s32 base;
    s32 count;
    s32 i;

    if (Ppdecom_UnpackResource(handle, 0) != 0) {
        obj = **handle;
        group = SetN64_GetPackSection(obj, 2);
        count = group->count;
        piece = group->pieces;
        i = 0;
        base = (s32) SetN64_GetPackSection(obj, i);
        if (count > 0) {
            do {
                if (piece[i].tag == -1) {
                    piece[i].tag = 0;
                } else {
                    piece[i].tag = Scene_GetIndexedModelResource(world, piece[i].tag);
                }
                piece[i].relocatedOffset18 = base + piece[i].relocatedOffset18;
                piece[i].relocatedOffset1C = base + piece[i].relocatedOffset1C;
                piece[i].relocatedOffset20 = base + piece[i].relocatedOffset20;
                piece[i].relocatedOffset24 = base + piece[i].relocatedOffset24;
                piece[i].relocatedOffset28 = base + piece[i].relocatedOffset28;
                piece[i].relocatedOffset2C = base + piece[i].relocatedOffset2C;
                piece[i].relocatedOffset30 = base + piece[i].relocatedOffset30;
                piece[i].relocatedOffset34 = base + piece[i].relocatedOffset34;
                piece[i].relocatedOffset38 = base + piece[i].relocatedOffset38;
                i++;
            } while (i < count);
        }
    }
}
/**
 * Scales actor definition dimensions after unpacking.
 * @behavior MUST act only when unpacking completes now, and MUST scale the dimensions of kind 1 and kind 11 definitions. MUST NOT change other kinds.
 * @param requestOwner unused
 * @param handle resource handle of the definition pack
 */
void Scene_ScaleDefinitionFields(s32 requestOwner, void ***handle) {
    f32 scale;
    void *obj;
    Ent *ent;
    s32 count;
    s32 i;

    scale = k_sceneDefinitionFieldScale_de;
    if (Ppdecom_UnpackResource(handle, 0) != 0) {
        obj = **handle;
        count = *(s32 *) obj;
        for (i = 0; i < count; i++) {
            ent = SetN64_GetPackSection(obj, i);
            switch (ent->header.kind) {
            case 1:
                ent->bodyRadius = ent->bodyRadius * scale;
                ent->bodyHeight = ent->bodyHeight * scale;
                ent->inactiveHeight = ent->inactiveHeight * scale;
                ent->typeOneExtent = ent->typeOneExtent * scale;
                ent->typeOneExtentB = ent->typeOneExtentB * scale;
                ent->typeOneExtentC = ent->typeOneExtentC * scale;
                break;
            case 11:
                ent->kind11CollisionReach = ent->kind11CollisionReach * scale;
                ent->kind11CollisionExtent = ent->kind11CollisionExtent * scale;
                break;
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
        }
    }
}
/**
 * Turns route frame item indexes into item pointers.
 * @behavior MUST act only when unpacking completes now. Each index inside the bank MUST become an item pointer and every other index null. MUST store the pack as the world route set.
 * @param scene world whose model section holds the item bank
 * @param handle resource handle of the route pack
 */
void Scene_ResolveFrameItemReferences(SceneTriggerQueueOwner *scene, void ***handle) {
    void *obj;
    ParticleEffectRelocationFrame *frame;
    SceneFrameItemBank *bank;
    struct SceneFrameItemReference *items;
    struct SceneFrameItemReference *item;
    ParticleEffectRelocationSlot *slot;
    s32 count;
    s32 inner;
    s32 i;
    s32 j;
    s32 index;

    if (Ppdecom_UnpackResource(handle, 0) != 0) {
        obj = **handle;
        count = *(s32 *) obj;
        for (i = 0; i < count; i++) {
            frame = SetN64_GetPackSection(SetN64_GetPackSection(obj, i), 1);
            inner = frame->count;
            j = 0;
            if (j < inner) {
                slot = frame->slots;
                do {
                    index = slot->item;
                    if (index != -1) {
                        bank = SetN64_GetPackSection(scene->world.modelSections, 2);
                        items = bank->items;
                        if ((index < 0) || (index >= bank->count)) {
                            item = 0;
                        } else {
                            item = &items[index];
                        }
                        slot->item = (s32) item;
                    } else {
                        slot->item = 0;
                    }
                    slot++;
                    j++;
                } while (j < inner);
            }
        }
        scene->world.routeCount = obj;
    }
}

#if !(defined(VERSION_US_REV1))
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_US)
const char g_sceneConstructMapObjectIndexText[35] =
    "CScene__ConstructMap: object index\000";
#endif
#if defined(VERSION_EU_X)
const char g_sceneConstructMapObjectIndexText[36] =
    "CScene__ConstructMap: object index\000\000";
#endif
#endif

#if defined(VERSION_US_REV1)

#endif

#if defined(VERSION_US_REV1)

#endif

#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)

#endif

#if defined(VERSION_EU) || defined(VERSION_US)

#endif

#if defined(VERSION_EU_X)

#endif

#if defined(VERSION_US_REV1)

#endif

#if defined(VERSION_US)

#endif

#if defined(VERSION_US_REV1)
const char g_cartridgeIndex[16] = "cartridge index";

#endif

/* Retained data for this translation unit. */
#if defined(VERSION_US_REV1)
const u8 g_constructMapObjectIndex[35] =
    "CScene__ConstructMap: object index";
#endif
#if defined(VERSION_US_REV1)
const u8 g_constructMapSimpleModel[35] =
    "CScene__ConstructMap: simple model";
#endif
#if defined(VERSION_DE) || defined(VERSION_EU) || defined(VERSION_EU_X)
const char k_constructMapSimpleModelStrings[75] =
    "CScene__ConstructMap: simp models index\0"
    "CScene__ConstructMap: simple model\0";
#endif
#if defined(VERSION_EU) || defined(VERSION_US)
const char k_ovlsceneLoadsceneresourcesDataTextBytes[29] =
    "cartridge index\000levels index";
#endif
#if defined(VERSION_EU_X)
const unsigned char s_sceneResourceIndexTagsEuX[29] = {
    0x63, 0x61, 0x72, 0x74, 0x72, 0x69, 0x64, 0x67, 0x65, 0x20, 0x69, 0x6E, 0x64, 0x65, 0x78, 0x00,
    0x6C, 0x65, 0x76, 0x65, 0x6C, 0x73, 0x20, 0x69, 0x6E, 0x64, 0x65, 0x78, 0x00,
};
#endif
#if defined(VERSION_US_REV1)
const char g_constructMapSimpModelsIndex[40] = "CScene__ConstructMap: simp models index";
#endif
#if defined(VERSION_US)
const char g_sceneConstructMapModelTextPool[75] =
    "CScene__ConstructMap: simp models index\0"
    "CScene__ConstructMap: simple model\0";
#endif
#if defined(VERSION_US_REV1)
const char k_levelsIndexText[13] = "levels index";
#endif
