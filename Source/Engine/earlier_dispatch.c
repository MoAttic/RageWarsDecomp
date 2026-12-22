#include "Engine/engine_address_symbols.h"
/* Dispatch records from earlier images. Repeated cases point to the same
 * destination. The shared tables have identical case order in both ROMs. */

#if defined(VERSION_EU)
const unsigned int *g_earlyGeometryDispatch[73] = {
    g_earlyGeometryCase0,
    g_earlyGeometryCase1,
    g_earlyGeometryCase2,
    g_earlyGeometryCase3,
    g_earlyGeometryCase4,
    g_earlyGeometryCase5,
    g_earlyGeometryCase6,
    g_earlyGeometryCase7,
    g_earlyGeometryCase8,
    g_earlyGeometryCase9,
    g_earlyGeometryCase10,
    g_earlyGeometryCase11,
    g_earlyGeometryCase12,
    g_earlyGeometryCase13,
    g_earlyGeometryCase14,
    g_earlyGeometryCase15,
    g_earlyGeometryCase16,
    g_earlyGeometryCase17,
    g_earlyGeometryCase18,
    g_earlyGeometryCase19,
    g_earlyGeometryCase20,
    g_earlyGeometryCase21,
    g_earlyGeometryCase22,
    g_earlyGeometryCase23,
    g_earlyGeometryCase24,
    g_earlyGeometryCase25,
    g_earlyGeometryCase26,
    g_earlyGeometryCase27,
    g_earlyGeometryCase28,
    g_earlyGeometryCase29,
    g_earlyGeometryCase30,
    g_earlyGeometryCase31,
    g_earlyGeometryCase32,
    g_earlyGeometryCase33,
    g_earlyGeometryCase34,
    g_earlyGeometryCase35,
    g_earlyGeometryCase36,
    g_earlyGeometryCase37,
    g_earlyGeometryCase38,
    g_earlyGeometryCase39,
    g_earlyGeometryCase40,
    g_earlyGeometryCase41,
    g_earlyGeometryCase42,
    g_earlyGeometryCase43,
    g_earlyGeometryCase44,
    g_earlyGeometryCase45,
    g_earlyGeometryCase46,
    g_earlyGeometryCase47,
    g_earlyGeometryCase48,
    g_earlyGeometryCase49,
    g_earlyGeometryCase50,
    g_earlyGeometryCase51,
    g_earlyGeometryCase52,
    g_earlyGeometryCase53,
    g_earlyGeometryCase54,
    g_earlyGeometryCase55,
    g_earlyGeometryCase56,
    g_earlyGeometryCase57,
    g_earlyGeometryCase58,
    g_earlyGeometryCase59,
    g_earlyGeometryCase60,
    g_earlyGeometryCase61,
    g_earlyGeometryCase62,
    g_earlyGeometryCase63,
    g_earlyGeometryCase64,
    g_earlyGeometryCase65,
    g_earlyGeometryCase66,
    g_earlyGeometryCase67,
    g_earlyGeometryCase68,
    g_earlyGeometryCase69,
    g_earlyGeometryCase70,
    g_earlyGeometryCase71,
    g_earlyGeometryCase72,
};

const unsigned int *g_earlyGeometryFirstSevenWayDispatch[7] = {
    g_earlyGeometryFirstSevenWayCase0,
    g_earlyGeometryFirstSevenWayCase0,
    g_earlyGeometryFirstSevenWayCase2,
    g_earlyGeometryFirstSevenWayCase3,
    g_earlyGeometryFirstSevenWayCase3,
    g_earlyGeometryFirstSevenWayCase5,
    g_earlyGeometryFirstSevenWayCase6,
};

const unsigned int *g_earlyGeometrySecondSevenWayDispatch[7] = {
    g_earlyGeometrySecondSevenWayCase0,
    g_earlyGeometrySecondSevenWayCase0,
    g_earlyGeometrySecondSevenWayCase2,
    g_earlyGeometrySecondSevenWayCase3,
    g_earlyGeometrySecondSevenWayCase3,
    g_earlyGeometrySecondSevenWayCase5,
    g_earlyGeometrySecondSevenWayCase6,
};

const unsigned int *g_earlyGeometryThirdSevenWayDispatch[7] = {
    g_earlyGeometryThirdSevenWayCase0,
    g_earlyGeometryThirdSevenWayCase0,
    g_earlyGeometryThirdSevenWayCase2,
    g_earlyGeometryThirdSevenWayCase3,
    g_earlyGeometryThirdSevenWayCase3,
    g_earlyGeometryThirdSevenWayCase5,
    g_earlyGeometryThirdSevenWayCase6,
};

#endif

#if defined(VERSION_EU) || defined(VERSION_EU_X)
const unsigned int *g_earlyMaterialFirstDispatch[11] = {
    g_earlyMaterialFirstCase0,
    g_earlyMaterialFirstCase1,
    g_earlyMaterialFirstCase2,
    g_earlyMaterialFirstCase3,
    g_earlyMaterialFirstCase4,
    g_earlyMaterialFirstCase5,
    g_earlyMaterialFirstCase6,
    g_earlyMaterialFirstCase7,
    g_earlyMaterialFirstCase8,
    g_earlyMaterialFirstCase9,
    g_earlyMaterialFirstCase10,
};

const unsigned int *g_earlyMaterialSecondDispatch[11] = {
    g_earlyMaterialSecondCase0,
    g_earlyMaterialSecondCase1,
    g_earlyMaterialSecondCase2,
    g_earlyMaterialSecondCase3,
    g_earlyMaterialSecondCase4,
    g_earlyMaterialSecondCase5,
    g_earlyMaterialSecondCase6,
    g_earlyMaterialSecondCase7,
    g_earlyMaterialSecondCase8,
    g_earlyMaterialSecondCase9,
    g_earlyMaterialSecondCase10,
};

const unsigned int *g_particleElevenCaseJumpTableFirst[11] = {
    g_earlyParticleFirstCase0,
    g_earlyParticleFirstCase1,
    g_earlyParticleFirstCase2,
    g_earlyParticleFirstCase3,
    g_earlyParticleFirstCase4,
    g_earlyParticleFirstCase5,
    g_earlyParticleFirstCase6,
    g_earlyParticleFirstCase7,
    g_earlyParticleFirstCase8,
    g_earlyParticleFirstCase8,
    g_earlyParticleFirstCase8,
};

const unsigned int *g_particleElevenCaseJumpTableSecond[11] = {
    g_earlyParticleSecondCase0,
    g_earlyParticleSecondCase1,
    g_earlyParticleSecondCase2,
    g_earlyParticleSecondCase3,
    g_earlyParticleSecondCase4,
    g_earlyParticleSecondCase5,
    g_earlyParticleSecondCase6,
    g_earlyParticleSecondCase7,
    g_earlyParticleSecondCase8,
    g_earlyParticleSecondCase8,
    g_earlyParticleSecondCase8,
};

const unsigned int *g_earlyParticleSixWayDispatch[6] = {
    g_earlyParticleSixWayCase0,
    g_earlyParticleSixWayCase1,
    g_earlyParticleSixWayCase2,
    g_earlyParticleSixWayCase3,
    g_earlyParticleSixWayCase4,
    g_earlyParticleSixWayCase5,
};

const unsigned int *g_earlyParticleSevenWayDispatch[7] = {
    g_earlyParticleSevenWayCase0,
    g_earlyParticleSevenWayCase1,
    g_earlyParticleSevenWayCase2,
    g_earlyParticleSevenWayCase3,
    g_earlyParticleSevenWayCase4,
    g_earlyParticleSevenWayCase5,
    g_earlyParticleSevenWayCase6,
};

const unsigned int *g_earlySceneDispatch[5] = {
    g_earlySceneCase0,
    g_earlySceneCase1,
    g_earlySceneCase0,
    g_earlySceneCase1,
    g_earlySceneCase1,
};

const unsigned int *g_earlySceneResourcesDispatch[12] = {
    g_earlySceneResourcesCase0,
    g_earlySceneResourcesCase1,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase2,
    g_earlySceneResourcesCase10,
    g_earlySceneResourcesCase11,
};

const unsigned int *g_schedJumpTable[7] = {
    g_earlySchedulerCase0,
    g_earlySchedulerCase1,
    g_earlySchedulerCase2,
    g_earlySchedulerCase0,
    g_earlySchedulerCase0,
    g_earlySchedulerCase1,
    g_earlySchedulerCase1,
};

const unsigned int *g_textloadTwelveCaseJumpTable[12] = {
    g_earlyTextureLoadCase0,
    g_earlyTextureLoadCase1,
    g_earlyTextureLoadCase2,
    g_earlyTextureLoadCase3,
    g_earlyTextureLoadCase4,
    g_earlyTextureLoadCase5,
    g_earlyTextureLoadCase6,
    g_earlyTextureLoadCase7,
    g_earlyTextureLoadCase8,
    g_earlyTextureLoadCase9,
    g_earlyTextureLoadCase10,
    g_earlyTextureLoadCase11,
};

const unsigned int *g_textloadSixCaseJumpTable[6] = {
    g_earlyTextureSixWayCase0,
    g_earlyTextureSixWayCase1,
    g_earlyTextureSixWayCase2,
    g_earlyTextureSixWayCase3,
    g_earlyTextureSixWayCase4,
    g_earlyTextureSixWayCase5,
};

const unsigned int *g_earlyCollisionFirstDispatch[8] = {
    g_earlyCollisionFirstCase0,
    g_earlyCollisionFirstCase1,
    g_earlyCollisionFirstCase2,
    g_earlyCollisionFirstCase3,
    g_earlyCollisionFirstCase4,
    g_earlyCollisionFirstCase5,
    g_earlyCollisionFirstCase6,
    g_earlyCollisionFirstCase0,
};

const unsigned int *g_earlyCollisionSecondDispatch[9] = {
    g_earlyCollisionSecondCase0,
    g_earlyCollisionSecondCase0,
    g_earlyCollisionSecondCase0,
    g_earlyCollisionSecondCase0,
    g_earlyCollisionSecondCase4,
    g_earlyCollisionSecondCase5,
    g_earlyCollisionSecondCase6,
    g_earlyCollisionSecondCase7,
    g_earlyCollisionSecondCase8,
};

const unsigned int *g_earlyJointCollisionDispatch[6] = {
    g_earlyJointCollisionCase0,
    g_earlyJointCollisionCase1,
    g_earlyJointCollisionCase2,
    g_earlyJointCollisionCase3,
    g_earlyJointCollisionCase4,
    g_earlyJointCollisionCase5,
};

const unsigned int *g_earlyInstanceNineWayDispatch[9] = {
    g_earlyInstanceNineWayCase0,
    g_earlyInstanceNineWayCase0,
    g_earlyInstanceNineWayCase2,
    g_earlyInstanceNineWayCase2,
    g_earlyInstanceNineWayCase0,
    g_earlyInstanceNineWayCase2,
    g_earlyInstanceNineWayCase2,
    g_earlyInstanceNineWayCase0,
    g_earlyInstanceNineWayCase0,
};

const unsigned int *g_earlyInstanceThirteenWayDispatch[13] = {
    g_earlyInstanceThirteenWayCase0,
    g_earlyInstanceThirteenWayCase1,
    g_earlyInstanceThirteenWayCase2,
    g_earlyInstanceThirteenWayCase3,
    g_earlyInstanceThirteenWayCase4,
    g_earlyInstanceThirteenWayCase4,
    g_earlyInstanceThirteenWayCase3,
    g_earlyInstanceThirteenWayCase4,
    g_earlyInstanceThirteenWayCase8,
    g_earlyInstanceThirteenWayCase3,
    g_earlyInstanceThirteenWayCase4,
    g_earlyInstanceThirteenWayCase11,
    g_earlyInstanceThirteenWayCase12,
};

const unsigned int *g_earlyInstanceBinaryDispatch[15] = {
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase1,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase1,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase1,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase1,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
    g_earlyInstanceBinaryCase0,
};

const unsigned int *g_earlyInstanceElevenWayDispatch[11] = {
    g_earlyInstanceElevenWayCase0,
    g_earlyInstanceElevenWayCase1,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase4,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase7,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase2,
    g_earlyInstanceElevenWayCase10,
};

const unsigned int *g_earlyInstanceFirstDispatch[15] = {
    g_earlyInstanceFirstCase0,
    g_earlyInstanceFirstCase1,
    g_earlyInstanceFirstCase2,
    g_earlyInstanceFirstCase2,
    g_earlyInstanceFirstCase4,
    g_earlyInstanceFirstCase5,
    g_earlyInstanceFirstCase6,
    g_earlyInstanceFirstCase7,
    g_earlyInstanceFirstCase8,
    g_earlyInstanceFirstCase2,
    g_earlyInstanceFirstCase10,
    g_earlyInstanceFirstCase11,
    g_earlyInstanceFirstCase12,
    g_earlyInstanceFirstCase13,
    g_earlyInstanceFirstCase14,
};

const unsigned int *g_earlyInstanceSecondDispatch[15] = {
    g_earlyInstanceSecondCase0,
    g_earlyInstanceSecondCase1,
    g_earlyInstanceSecondCase2,
    g_earlyInstanceSecondCase3,
    g_earlyInstanceSecondCase4,
    g_earlyInstanceSecondCase5,
    g_earlyInstanceSecondCase3,
    g_earlyInstanceSecondCase7,
    g_earlyInstanceSecondCase8,
    g_earlyInstanceSecondCase3,
    g_earlyInstanceSecondCase10,
    g_earlyInstanceSecondCase11,
    g_earlyInstanceSecondCase12,
    g_earlyInstanceSecondCase13,
    g_earlyInstanceSecondCase14,
};
#endif
