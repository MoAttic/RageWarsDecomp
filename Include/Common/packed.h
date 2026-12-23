#ifndef COMMON_PACKED_H
#define COMMON_PACKED_H
#include "types.h"
#include "Common/vector.h"
struct GeometryEdge;
struct Packed;
struct Packed;
/**
 * @behavior Holds a packed collision region record with its kind, flags, two sets of three halfword offsets and a mask.
 */
struct Packed {
    unsigned short kind;
    unsigned short flags;
    unsigned short first[3];
    unsigned short second[3];
    int mask;
};

struct Packed;
typedef struct Packed Packed;
/* Cached path-node plane normals (Graphu64_CrossVectors edge cross products). */
extern CVector3 g_regionCachedEdgeCross;
extern CVector3 g_regionCachedUnitNormal;

struct CGameRegion_t;
/**
 * @behavior Holds a decoded game region with its kind, flags, two sets of three pointers and a mask.
 */
struct CGameRegion_t {
    short kind;
    short flags;
    void *first[3];
    void *second[3];
    int mask;
};

struct CGameRegion_t;
typedef struct CGameRegion_t CGameRegion;
/* Cached path-node plane normal (Graphu64_CrossVectors edge cross product). */
extern CVector3 g_cachedCeilingCrossProduct;

extern void Region_DecodePackedRegion(CGameRegion *dst, struct Packed *src, char *base, int vertexCount, char *extra);

extern float g_wrappedAngleUpperConstants;

extern void Graphu64_ResetRandomSeeds(void);

extern float g_regionWallSlopeThreshold;

extern void Graphu64_ReturnWithoutWork(void);




extern void Region_ScaleWordsToFloats(void *wordStorage);

extern float g_wrappedAngleLowerConstants;

extern s32 Graphu64_NextRandomValue(void);

extern float g_cachedSurfaceDefaultNormalY;

struct GeometryEdgeDirectionView;
/**
 * @behavior Views a geometry edge and exposes its direction vector at offset 0x18 and its unit direction vector at offset 0x24.
 */
struct GeometryEdgeDirectionView {
    char pad0[0x18];
    f32 directionX;
    char pad18[0x1C - 0x18 - sizeof(f32)];
    f32 directionY;
    char pad1C[0x20 - 0x1C - sizeof(f32)];
    f32 directionZ;
    char pad20[0x24 - 0x20 - sizeof(f32)];
    f32 unitDirectionX;
    char pad24[0x28 - 0x24 - sizeof(f32)];
    f32 unitDirectionY;
    char pad28[0x2C - 0x28 - sizeof(f32)];
    f32 unitDirectionZ;
};

extern const float g_randomFloatRangeScale;

extern float g_regionWordToFloatScaleDe;

extern void Graphu64_BuildLookAtMatrix(float mf[4][4], float xEye, float yEye, float zEye, float xAt, float yAt, float zAt, float xUp, float yUp, float zUp);

extern float g_defaultCeilingNormalY;

extern f32 Graphu64_GetNegatedWrappedDifference(f32 angleA, f32 angleB);

struct Triangle;
/**
 * @behavior Holds a collision triangle with its flags and pointers to three vertices.
 */
struct Triangle {
    char pad0[2];
    u16 flags;
    CVector3 *vertices[3];
};

extern s32 Graphu64_IsPointOnPositiveEdgeSide(struct GeometryEdge *geometryEdge, void *pointPosition);


struct Triangle;
typedef struct Triangle Triangle;

extern void Graphu64_NormalizeEdgeDirection(struct GeometryEdgeDirectionView *geometryEdge);


struct GeometryEdgeDirectionView;
typedef struct GeometryEdgeDirectionView GeometryEdgeDirectionView;

extern void Graphu64_NormalizeEdgeHorizontal(struct GeometryEdgeDirectionView *geometryEdge);

extern float g_cachedSurfaceCeilingAverageScale;

extern float g_randomBlendScale;


extern double g_randomUnsignedFloatCorrection;

extern void Graphu64_InitializeEdge(struct GeometryEdge *geometryEdge, void *startPoint, void *endPoint);

extern s32 Graphu64_IntegrateBoundedInteger(s32 value, s32 step, s32 limit);

extern float g_randomBlendUnitScale;

extern float g_wrappedDifferenceUpperConstants;

extern float g_regionUpQuaternionHalfAngleScale;

extern f32 Graphu64_NegateWrappedValue(f32 value);

extern float g_wrappedDifferenceLowerConstants;

extern s32 Graphu64_GetHorizontalIntersectionParameter(f32 *point, f32 *edgeStart, f32 *edgeEnd);

/**
 * @behavior Holds the start and end points of an edge plus the direction, unit direction and normal that the edge helpers derive.
 */
typedef struct GeometryEdge {
    CVector3 start;
    CVector3 end;
    CVector3 direction;
    CVector3 unitDirection;
    CVector3 normal;
} GeometryEdge;
#endif
