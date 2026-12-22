#include "types.h"

#if defined(VERSION_EU) || defined(VERSION_EU_X)
/* The embedded scene.cpp retains three runs separated by address tables. */

const struct {
    char sourcePath[44];
    char blockCount[40];
    char cartridgeIndex[16];
    char levelsIndex[16];
    char textureSets[20];
    char objectTypes[16];
    char objectsIndex[16];
    char intelligence[16];
    char particleEffects[20];
    char binaries[16];
    char particleSwooshes[20];
    char dynamicLights[16];
    char warpDestinations[12];
    char curves[8];
    char rumbles[8];
    char rumbleTypes[16];
    char graphicSetType[16];
    char graphicSetIndex[20];
    char cinemas[16];
    char linkGroups[20];
    char construct[40];
    char bloodlustWeapon[24];
    char scene[8];
    char instance[8];
    char instanceInfo[20];
    char intelType[48];
    char allocateActive[32];
    char allocateEnemy[32];
    char allocateAuto[32];
    char allocateThrow[36];
    char allocateSpecial[36];
    char allocateCollision[28];
    char allocateNodeCollision[36];
    char allocateTransparent[32];
    char allocateStatic[36];
    char loadSavePointer[36];
    char loadSaveCount[36];
    char loadSaveData[28];
    char data[8];
    char dataPointer[16];
    char persistentSize[48];
    char gamePointer[32];
    char gameCount[32];
    char gameData[24];
    char gameSize[44];
    char cartridgeSize[80];
    char rootData[24];
    char levelLimit[56];
    char firstIndex[12];
    char lastIndex[16];
    char minimumSize[20];
    char maximumSize[24];
    char bytes[8];
    char indexLimit[36];
    char intel[8];
    char loadSaveSet[36];
    char firstGroup[16];
    char lastGroup[20];
    char count[8];
    char collisionCapacity[28];
    char nodeCapacity[32];
    char staticCapacity[40];
    char activeCapacity[36];
    char enemyCapacity[32];
    char autoCapacity[28];
    char throwableCapacity[36];
    char coverCapacity[36];
    char specialCapacity[40];
    char transparentCapacity[36];
    f32 angleStep;
    char failure[8];
    u32 reserved;
} g_sceneResourceChecks = {
    "C:/Projects/DM/n64/Source/Engine/scene.cpp",
    "CISet__GetBlockCount(pisSections) == 1",
    "cartridge index",
    "levels index",
    "texture sets index",
    "object types",
    "objects index",
    "intelligence",
    "particle effects",
    "binaries index",
    "particle swooshes",
    "dynamic lights",
    "warp dests",
    "curves",
    "rumbles",
    "rumble types",
    "graphicset type",
    "graphicset index",
    "Cinemas index",
    "link group types",
    "CScene__Construct: BLLevelData Index",
    "Bloodlust Weapon Data",
    "pThis",
    "pInst",
    "pInst->ah.ih.m_pI",
    "pInst->ah.ih.m_pI->m_nType < TOTAL_INTEL_TYPES",
    "alloc more active inst entries",
    "alloc more enemy inst entries",
    "alloc more auto inst entries",
    "alloc more throwable inst entries",
    "alloc more spcl targ inst entries",
    "alloc more col inst entries",
    "alloc more node col inst entries",
    "alloc more trans inst entries",
    "alloc more stat evnt inst entries",
    "pThis->m_rpLoadSavePersistentData",
    "pThis->m_LoadSavePersistentDataSize",
    "load save persistent data",
    "pmeData",
    "pmeData->pData",
    "LOAD_SAVE_PERSISTENT_DATA_SIZE >= pmeData->Size",
    "pThis->m_rpGamePersistentData",
    "pThis->m_GamePersistentDataSize",
    "game persistent data",
    "GAME_PERSISTENT_DATA_SIZE >= pmeData->Size",
    "CART_LOAD_SAVE_PERSISTENT_DATA_isLevels == CART_GAME_PERSISTENT_DATA_isLevels",
    "pisRootPersistentData",
    "nLevel < CISet__GetBlockCount(pisLevelsPersistentData)",
    "nIndex >= 0",
    "nIndex < nCount",
    "BlockSize >= Size",
    "BlockSize <= (Size+8)",
    "Bytes",
    "nIndex < pThis->m_nAnimInstances",
    "pIntel",
    "pThis->m_pisLoadSavePersistentData",
    "nGroupID >= 0",
    "nGroupID < nGroups",
    "pCount",
    "pThis->m_nColInstances >= 0",
    "pThis->m_nNodeColInstances >= 0",
    "pThis->m_nStaticEventsInstances >= 0",
    "pThis->m_nActiveAnimInstances >= 0",
    "pThis->m_nActiveEnemies >= 0",
    "pThis->m_nAutoDevices >= 0",
    "pThis->m_nThrowableInstances >= 0",
    "pThis->m_nTakeCoverInstances >= 0",
    "pThis->m_nSpecialTargetInstances >= 0",
    "pThis->m_nTransparentInstances >= 0",
    0.0872664601f,
    "FALSE",
    0,
};

const struct {
    f32 constants[5];
    char instance[12];
    char monkeyCounter[60];
    char matrices[12];
    char matrixEntry[28];
    char levelIndex[12];
    char collision[12];
    char gridBounds[12];
    char sections[20];
    char visibility[12];
    char tempVisibility[12];
    char links[8];
    char paths[12];
    char levelInfo[12];
    char navigationNodes[16];
    char navigationLinks[16];
    char navigationVision[20];
    char skyLayers[12];
    char animatedBlock[60];
    char animatedInstances[20];
    f32 maximumDistance;
    char activeLink[12];
    f32 limit;
    char binary[16];
    char firstNibble[8];
    char secondNibble[8];
    char graphicSet[12];
    char attributeSize[60];
    char cornerSize[56];
    char regionSize[56];
    char memoryEntry[12];
    char gameRegionSize[44];
    char endOffset[20];
    char minimumInstances[16];
    char objectSize[60];
    char instanceSize[64];
    char instances[12];
    char warp[8];
    char warpLevel[36];
    f32 warpConstants[7];
    char validIndex[60];
    char nonzeroIndex[56];
    char objectType[60];
    char blockCount[40];
    char eventStatics[100];
    char statics[88];
    char simples[88];
    char lights[72];
    char eventStaticSize[68];
    char staticSize[60];
    char simpleSize[60];
    char lightSize[40];
    char lightLimit[36];
    f32 gridConstants[3];
} g_sceneLoadChecks = {
    { 4.65661287e-10f, -2.0f, -2.0f, -2.0f, 127.0f },
    "pInstance",
    "monkeyPointCounter < MAX_FRAG_TAG_ACTION_DEVICES_PER_LEVEL",
    "Matrices",
    "pThis->m_pmeMatrices->pData",
    "level index",
    "collision",
    "grid bounds",
    "grid sections index",
    "Visibility",
    "temp vis",
    "links",
    "level paths",
    "level info",
    "level nav nodes",
    "level nav links",
    "level nav vision",
    "sky layers",
    "CUSet__GetBlockSize(pusSkyLayers) == sizeof(CROMSkyLayer)",
    "animated instances",
    3.40282347e+38f,
    "pActiveLink",
    15.0f,
    "binary block",
    "a <= 15",
    "b <= 15",
    "graphicset",
    "CUSet__GetBlockSize(pusAttributes) == sizeof(CROMRegionSet)",
    "CUSet__GetBlockSize(pusCorners) == sizeof(CROMCorner)",
    "CUSet__GetBlockSize(pusRegions) == sizeof(CROMRegion)",
    "pMemEntry",
    "sizeof(CGameRegion) >= sizeof(CROMRegion)",
    "offset == newSize",
    "nInstances >= 1",
    "sizeof(CGameObjectInstance) >= sizeof(CROMObjectInstance)",
    "CUSet__GetBlockSize(pusInstances) == sizeof(CROMObjectInstance)",
    "nInstances",
    "pWarp",
    "pWarp->m_nLevel == pThis->m_nLevel",
    {
        3.40282347e+38f, 204.799988f, 3.14159274f, -3.14159274f, 3.14159274f,
        32767.0f, 3.14159274f,
    },
    "(index >= 0) && (index < CUSet__GetBlockCount(pusRegions))",
    "!nIndex || (nIndex < CUSet__GetBlockCount(pusRegions))",
    "nObjType < CUSet__GetBlockCount(pThis->m_pusObjectTypes)",
    "CISet__GetBlockCount(pisGridSection)",
    "(!nEStatics) || (CUSet__GetBlockSize(pusEStaticInstances) == sizeof(CROMEfficientStaticInstance))",
    "(!nStatics) || (CUSet__GetBlockSize(pusStaticInstances) == sizeof(CROMStaticInstance))",
    "(!nSimples) || (CUSet__GetBlockSize(pusSimpleInstances) == sizeof(CROMSimpleInstance))",
    "(!nLights) || (CUSet__GetBlockSize(pusGridLights) == sizeof(CROMLight))",
    "sizeof(CGameStaticInstance) >= sizeof(CROMEfficientStaticInstance)",
    "sizeof(CGameStaticInstance) >= sizeof(CROMStaticInstance)",
    "sizeof(CGameSimpleInstance) >= sizeof(CROMSimpleInstance)",
    "sizeof(CGameLight) >= sizeof(CROMLight)",
    "nLights < MAX_GRID_SECTION_LIGHTS",
    { 0.5f, 1.0f, 0.0f },
};

const struct {
    char instanceBlock[56];
    char instances[12];
    f32 distance;
    char gridCount[48];
    char dimensions[12];
    char section[16];
    char visibility[12];
    char gridEntry[32];
    char lockLimit[40];
    char dynamicLimit[48];
    char displayListLimit[64];
    char multiplayerData[20];
    char multiplayerEntry[28];
    char multiplayerSet[28];
    char staticInfo[28];
    char staticType[40];
    char simpleInfo[20];
    char simpleType[36];
    char regionIndex[68];
    char lightLimit[40];
    f32 constants[64];
    char instanceHeader[12];
    char previousPosition[12];
    char currentPosition[16];
    char device[8];
    char pool[8];
    char types[8];
    char rumble[12];
    char intel[28];
    char indexLimit[56];
    char output[12];
    char countLimit[12];
    f32 scales[2];
    char warpPointCount[52];
    char warpFormat[36];
    char warpPoints[12];
    char sceneWarps[24];
    char lookupCapacity[40];
    char warpPoint[12];
    f32 distanceLimit;
    char firstPath[12];
    char lastPath[48];
    char firstPoint[12];
    char lastPoint[44];
    char position[8];
    f32 invalidIndex;
    char levels[24];
    char firstLevel[12];
    char lastLevel[56];
    char buffer[8];
    char bufferSize[16];
    char levelName[12];
    f32 nameConstants[2];
    char lookup[44];
    char index[12];
    char levelLimit[40];
    char levelData[40];
    char memoryEntry[44];
    char entryData[60];
    char levelCount[40];
    f32 value;
    char scenario[24];
    char rom[20];
} g_sceneGridChecks = {
    "CUSet__GetBlockSize(pusPoints) == sizeof(CROMPathPoint)",
    "instances",
    3000.0f,
    "(nXs*nZs) == CUSet__GetBlockCount(pusBounds)",
    "nXs && nZs",
    "grid section",
    "Vis Info",
    "grids[cGrid].m_pmeGridSection",
    "ppmeLocks < &pmeLocksList[MP_MAX_LOCKS]",
    "ppDynInsts < &pDynInstsList[MP_MAX_DYN_INSTS]",
    "(pDList - GetCurrentFrameData()->m_pDisplayList) < GLIST_LEN",
    "Multi player data",
    "pThis->m_pmeMultiPlayerData",
    "pThis->m_pisMultiPlayerData",
    "pStaticInstance->ih.m_pI",
    "pStaticInstance->ih.m_Type == I_STATIC",
    "pSimple->ah.ih.m_pI",
    "pSimple->ah.ih.m_Type == I_SIMPLE",
    "pRegion->m_nRegionSet < CUSet__GetBlockCount(pusRegionAttributes)",
    "nPickedLights < MAX_GRID_SECTION_LIGHTS",
    {
        0.0f, 30.0f, 0.0f, 255.0f, 0.5f,
        1.0f, -1.0f, 1.0f, 1.0f, 0.5f,
        1.0f, 255.0f, 5.0f, 255.0f, 255.0f,
        5.0f, 1.0f, 255.0f, 255.0f, 5.0f,
        255.0f, 255.0f, 5.0f, 1.0f, 255.0f,
        255.0f, 5.0f, 255.0f, 255.0f, 5.0f,
        1.0f, 255.0f, 255.0f, 5.0f, 255.0f,
        255.0f, 5.0f, 1.0f, 255.0f, 255.0f,
        5.0f, 255.0f, 255.0f, 5.0f, 1.0f,
        255.0f, 255.0f, 5.0f, 255.0f, 255.0f,
        5.0f, 1.0f, 255.0f, 2.14748365e+09f, 2.14748365e+09f,
        2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 2.14748365e+09f, 127.0f,
        127.0f, 127.0f, 3.40282347e+38f, 3.40282347e+38f,
    },
    "pInstHdr",
    "pvPrevPos",
    "pvCurrentPos",
    "pDevice",
    "pPool",
    "pTypes",
    "pROMRumble",
    "pThis->m_pisIntelligence",
    "nIndex < CISet__GetBlockCount(pThis->m_pisIntelligence)",
    "ppOutList",
    "Count < Max",
    { 255.0f, 2.14748365e+09f },
    "nWarpPoints == CUSet__GetBlockCount(pusWarpDests)",
    "Warp ID - %d, Level %d, Name %s\r\n",
    "pWarpPoints",
    "pThis->m_pisWarpPoints",
    "LookupList.Size <= MAX_WARPS_IN_LEVEL",
    "pWarpPoint",
    3.40282347e+38f,
    "nPath >= 0",
    "nPath < CISet__GetBlockCount(pThis->m_pisPaths)",
    "nPoint >= 0",
    "nPoint < CUSet__GetBlockCount(pusPoints)",
    "pvPos",
    -1.0f,
    "pThis->m_pisLevelsIndex",
    "nLevel >= 0",
    "nLevel < CISet__GetBlockCount(pThis->m_pisLevelsIndex)",
    "pBuffer",
    "BufferLenth > 0",
    "level name",
    { 6553600.0f, 262144.0f },
    "CScene__GetBLLevelData: bllevel data index",
    "pisIndex",
    "nLevel < CISet__GetBlockCount(pisIndex)",
    "CScene__GetBLLevelData: bllevel data",
    "pThis->m_pmeBLLevelData->Size >= DataSize",
    "pThis->m_pmeBLLevelData->Size >= sizeof(CROMBLLevelData)",
    "pThis->m_nBLLevelDataLoaded == nLevel",
    75.0f,
    "pScenarioData != NULL",
    "pROMData != NULL",
};
#endif

#if defined(VERSION_EU)
const char g_sceneFormatString[4] = "%s";
#endif
