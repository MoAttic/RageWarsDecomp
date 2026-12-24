#ifndef COMMON_PACKED_H
#define COMMON_PACKED_H
#include "types.h"
#include "Common/vector.h"
struct GeometryEdge;
struct Packed;
struct Packed;
/**
 * A packed collision region record as the level stores it.
 *
 * @behavior Region_DecodePackedRegion MUST expand it into a CGameRegion.
 */
struct Packed {
    /** Region set of the record. @behavior The decoder MUST copy it. */
    unsigned short kind;
    /** Surface flag bits. @behavior The decoder MUST copy them. */
    unsigned short flags;
    /** Indices of the three corner vertices. @behavior Each index MUST select a 16 byte vertex. */
    unsigned short first[3];
    /** Indices of the three neighbours. @behavior 0xFFFF MUST mean no neighbour. */
    unsigned short second[3];
    /** Visibility bit mask. @behavior The decoder MUST copy it. */
    int mask;
};

struct Packed;
typedef struct Packed Packed;
/* Cached path-node plane normals (Graphu64_CrossVectors edge cross products). */
extern CVector3 g_regionCachedEdgeCross;
extern CVector3 g_regionCachedUnitNormal;

struct CGameRegion_t;
/**
 * A decoded game region with its kind, flags, two sets of three pointers and a mask.
 *
 * @behavior Collision and drawing walk the level through these records.
 */
struct CGameRegion_t {
    /** Region set of the region. @behavior It MUST select the region attributes. */
    short kind;
    /** Surface flag bits. @behavior Collision code MAY change them at run time. */
    short flags;
    /** Corner vertices. @behavior MUST point at three vertices. */
    void *first[3];
    /** Neighbour regions. @behavior MUST be null where an edge has no neighbour. */
    void *second[3];
    /** Visibility bit mask. @behavior Visibility code MUST test it. */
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

struct GeometryEdge;

extern const float g_randomFloatRangeScale;

extern float g_regionWordToFloatScaleDe;

extern void Graphu64_BuildLookAtMatrix(float mf[4][4], float xEye, float yEye, float zEye, float xAt, float yAt, float zAt, float xUp, float yUp, float zUp);

extern float g_defaultCeilingNormalY;

extern f32 Graphu64_GetNegatedWrappedDifference(f32 angleA, f32 angleB);

struct Triangle;
/**
 * A collision triangle with its flags and pointers to three vertices.
 *
 * @behavior Gives the slope and containment tests the fields they read from a decoded region.
 */
struct Triangle {
    /** Region set the triangle belongs to. @behavior It MUST follow the packed region record. */
    u16 regionSet; /* 0x0 */
    /** Surface flag bits. @behavior Slope tests MUST read them. */
    u16 flags; /* 0x2 */
    /** Corner vertices. @behavior MUST point at three vertices in one winding. */
    CVector3 *vertices[3]; /* 0x4 */
};

extern s32 Graphu64_IsPointOnPositiveEdgeSide(struct GeometryEdge *geometryEdge, void *pointPosition);


struct Triangle;
typedef struct Triangle Triangle;

extern void Graphu64_NormalizeEdgeDirection(struct GeometryEdge *geometryEdge);


struct GeometryEdge;

extern void Graphu64_NormalizeEdgeHorizontal(struct GeometryEdge *geometryEdge);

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
 * Start and end of an edge with the vectors that the edge helpers derive.
 *
 * @behavior Graphu64_InitializeEdge MUST fill it before the other edge helpers read it.
 */
typedef struct GeometryEdge {
    /** First point of the edge. @behavior MUST be set by Graphu64_InitializeEdge. */
    CVector3 start;
    /** Second point of the edge. @behavior MUST be set by Graphu64_InitializeEdge. */
    CVector3 end;
    /** Vector from start to end. @behavior MUST follow the two points. */
    CVector3 direction;
    /** Normalized direction. @behavior Normalize helpers MUST set it. */
    CVector3 unitDirection;
    /** Normal of the edge. @behavior Point side tests MUST use it. */
    CVector3 normal;
} GeometryEdge;
#endif
