#include "Engine/Unicol/plane.h"
#include "Rsp/random_direction_and_affine_math.h"

/* CCOLLISION_COPYPOSITIONANDGETMODELFLAGS.CPP */

/**
 * Accepts a probe position unchanged.
 *
 * @behavior Copies t to outputPoint; touches nothing else.
 * @param unusedActor Unused.
 * @param t Position to copy.
 * @param room Unused.
 * @param unusedRadius Unused.
 * @param outputPoint Receives the position.
 * @return Always 1.
 */
s32 CCollision_CopyProbePosition(struct LevelActor *unusedActor, CVector3 t, struct Node75 *room, s32 unusedRadius,CVector3 *outputPoint) {
    char frameScratch[0xB60];
    *outputPoint = t;
    return 1;
}

/**
 * Copies a probe position and returns the model's flags.
 *
 * @behavior Copies t to the output; touches nothing else.
 * @param modelStorage Model record.
 * @param unusedFlags Unused.
 * @param t Position to copy.
 * @param unusedRoom Unused.
 * @param unusedRadius Unused.
 * @param outputStorage Receives the position (CVector3).
 * @return The flags field of the model.
 */
s32 CCollision_CopyPositionAndGetModelFlags(void *modelStorage, s32 unusedFlags, CVector3 t, struct Node75 *unusedRoom, s32 unusedRadius,void *outputStorage) {
    ActorDefinitionHeader *model = modelStorage;
    CVector3 *output = outputStorage;
    Triple unused1;
    Triple unused2;
    *output = t;
    return model->flags;
}

/* PLANE.CPP */

/**
 * Tests whether a point is inside a polygon's edge prism or within a radius of its edges.
 *
 * @behavior A one-vertex polygon always passes. For each edge (normal x edge points outward) that the point is outside of, types 3 and 4 require a distance to the edge segment of at most radius; other types require the distance to the edge line, with the projection past either end by at most radius. The height above the polygon plane is not tested.
 * @param polygon Polygon to test.
 * @param point Point to test.
 * @param radius Allowed distance; zero or less accepts only points inside the edges.
 * @return 1 when every edge passes, otherwise 0.
 */
s32 Plane_TestPointNearPolygon(Polygon *polygon, CVector3 *point, f32 radius)
{
    CVector3 outward;
    CVector3 edge;
    CVector3 delta;
    CVector3 *previousVertex;
    CVector3 *vertex;
    f32 projection;
    f32 side;
    f32 lengthSquared;
    f32 radiusSquared;
    f32 limit;
    s32 remaining;

    if (polygon->vertexCount == 1) {
        return 1;
    }
    previousVertex = &polygon->vertices[polygon->vertexCount - 1];
    vertex = polygon->vertices;
    radiusSquared = radius * radius;
    remaining = polygon->vertexCount;
    if (polygon->type == 3 || polygon->type == 4) {
        for (; --remaining != -1; previousVertex = vertex++) {
            Graphu64_SubtractVectors(&edge, vertex, previousVertex);
            Graphu64_CrossVectors(&outward, &polygon->normal, &edge);
            Graphu64_SubtractVectors(&delta, point, previousVertex);
            side = outward.x * delta.x + outward.y * delta.y + outward.z * delta.z;
            if (side > 0.0f) {
                if (radius > 0.0f) {
                    projection = edge.x * delta.x + edge.y * delta.y + edge.z * delta.z;
                    if (projection > 0.0f) {
                        lengthSquared = edge.x * edge.x + edge.y * edge.y + edge.z * edge.z;
                        if (lengthSquared <= projection) {
                            Graphu64_SubtractVectors(&delta, &delta, &edge);
                        } else {
                            Graphu64_ScaleVector(&edge, &edge, projection / lengthSquared);
                            Graphu64_SubtractVectors(&delta, &delta, &edge);
                        }
                    }
                    if (!(radiusSquared < delta.x * delta.x + delta.y * delta.y + delta.z * delta.z)) {
                        continue;
                    }
                }
                return 0;
            }
        }
    } else {
        for (; --remaining != -1; previousVertex = vertex++) {
            Graphu64_SubtractVectors(&edge, vertex, previousVertex);
            Graphu64_CrossVectors(&outward, &polygon->normal, &edge);
            Graphu64_SubtractVectors(&delta, point, previousVertex);
            side = outward.x * delta.x + outward.y * delta.y + outward.z * delta.z;
            if (side > 0.0f) {
                if (radius > 0.0f) {
                    projection = edge.x * delta.x + edge.y * delta.y + edge.z * delta.z;
                    lengthSquared = edge.x * edge.x + edge.y * edge.y + edge.z * edge.z;
                    projection /= lengthSquared;
                    if (projection < 0.0f) {
                        limit = -radius / Gu_Sqrtf(lengthSquared);
                        if (projection < limit) {
                            return 0;
                        }
                    } else if (1.0f < projection) {
                        limit = 1.0f + radius / Gu_Sqrtf(lengthSquared);
                        if (limit < projection) {
                            return 0;
                        }
                    }
                    Graphu64_ScaleVector(&edge, &edge, projection);
                    Graphu64_SubtractVectors(&delta, &delta, &edge);
                    if (!(radiusSquared < delta.x * delta.x + delta.y * delta.y + delta.z * delta.z)) {
                        continue;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

/**
 * Computes the height of a plane above a horizontal point.
 *
 * @behavior Solves the plane equation for y, or returns the anchor height when the normal has no vertical part. Writes nothing.
 * @param plane Plane to read.
 * @param x Horizontal x.
 * @param z Horizontal z.
 * @return The height.
 */
static inline f32 CPlane_GetHeightAt(Plane *plane, f32 x, f32 z) {
    CVector3 normal = plane->normal;
    CVector3 anchor;

    if (normal.y == 0) {
        return plane->vertices[0].y;
    }
    anchor = plane->vertices[0];
    return ((anchor.z - z) * normal.z + (anchor.x - x) * normal.x + anchor.y * normal.y) / normal.y;
}

/**
 * Returns the signed incline of a plane along a horizontal segment.
 *
 * @behavior Samples the plane height at both ends and takes the arc cosine of the horizontal to slant length ratio. Writes nothing.
 * @param plane Plane to measure, or NULL.
 * @param x0 Start x.
 * @param z0 Start z.
 * @param x1 End x.
 * @param z1 End z.
 * @return The angle from Graphu64_ArcCos, positive when the end is higher and negated otherwise; 0 for a NULL plane or a zero-length segment.
 */
f32 CPlane_GetSlopeAngle(Plane *plane, f32 x0, f32 z0, f32 x1, f32 z1) {
    f32 startHeight;
    f32 endHeight;
    f32 deltaX;
    f32 deltaZ;
    f32 deltaHeight;
    f32 horizontalSquared;
    f32 lengthSquared;
    f32 angle;

    if (plane == 0) {
        return 0;
    }
    startHeight = CPlane_GetHeightAt(plane, x0, z0);
    endHeight = CPlane_GetHeightAt(plane, x1, z1);
    deltaX = x1 - x0;
    deltaZ = z1 - z0;
    deltaHeight = endHeight - startHeight;
    horizontalSquared = deltaX * deltaX + deltaZ * deltaZ;
    lengthSquared = horizontalSquared + deltaHeight * deltaHeight;
    angle = 0.0f;
    if (lengthSquared != 0) {
        angle = Gu_Sqrtf(horizontalSquared / lengthSquared);
        angle = Graphu64_ArcCos(RW_MAX_GT(-1.0f, RW_MIN_LT(1.0f, angle)));
        if (!(startHeight < endHeight)) {
            angle = -angle;
        }
    }
    return angle;
}

/**
 * Resets a polygon contact record to no contact.
 *
 * @behavior Sets type and the input pointer to 0, index to -1 and the distance t to g_planeInitialContactDistance.
 * @param contactStorage Contact record (Polygon).
 */
void CPlane_ResetContact(void *contactStorage)
{
    struct Polygon *contact = contactStorage;
    int invalidContact;
    f32 initialContactDistance;
    initialContactDistance = (f32) g_planeInitialContactDistance;
    contact->type = 0;
    contact->input = 0;
    invalidContact = -1;
    contact->index = invalidContact;
    contact->t = initialContactDistance;
}

/**
 * Computes the normalized face normal of a quad from two of its edges.
 *
 * @behavior Crosses edge corner2 - corner1 with edge corner1 - corner0, normalizes and stores the result in quad->normal.
 * @note The edge vectors live in this helper: declared in a face function itself, GCC 2.8.1 keeps the second edge's frame address in a saved register and grows the frame.
 * @param quad Quad whose first three corners are read.
 */
static inline void quad_normal(struct Quad *quad) {
    CVector3 first;
    CVector3 second;

    Graphu64_SubtractVectors(&first, &quad->corner[1], &quad->corner[0]);
    Graphu64_SubtractVectors(&second, &quad->corner[2], &quad->corner[1]);
    Graphu64_CrossVectors(&quad->normal, &second, &first);
    Graphu64_NormalizeVec3(&quad->normal);
}

/**
 * Builds the unit normal of a triangle.
 *
 * @behavior Crosses edge v2 - v1 with edge v1 - v0, normalizes and stores the result in the query's normal.
 * @param query Polygon holding the three vertices; its normal receives the result (SurfaceHit).
 */
void CPlane_BuildTriangleNormal(void *query) {
    SurfaceHit *object = query;
    CVector3 firstEdge;
    CVector3 secondEdge;
    CVector3 *middleVertex;
    CVector3 *outputNormal;

    middleVertex = &object->vertices[1];
    Graphu64_SubtractVectors(&firstEdge, middleVertex, &object->vertices[0]);
    Graphu64_SubtractVectors(&secondEdge, &object->vertices[2], middleVertex);
    outputNormal = &object->normal;
    Graphu64_CrossVectors(outputNormal, &secondEdge, &firstEdge);
    Graphu64_NormalizeVec3(outputNormal);
}

/**
 * Builds the first face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 3, 2, 1 and 0 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace0(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[0];
    quad->corner[2] = points[1];
    quad->corner[1] = points[2];
    quad->corner[0] = points[3];
    quad_normal(quad);
}

/**
 * Builds the second face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 4, 5, 6 and 7 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace1(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[7];
    quad->corner[2] = points[6];
    quad->corner[1] = points[5];
    quad->corner[0] = points[4];
    quad_normal(quad);
}

/**
 * Builds the third face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 7, 6, 2 and 3 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace2(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[3];
    quad->corner[2] = points[2];
    quad->corner[1] = points[6];
    quad->corner[0] = points[7];
    quad_normal(quad);
}

/**
 * Builds the fourth face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 0, 1, 5 and 4 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace3(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[4];
    quad->corner[2] = points[5];
    quad->corner[1] = points[1];
    quad->corner[0] = points[0];
    quad_normal(quad);
}

/**
 * Builds the fifth face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 4, 7, 3 and 0 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace4(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[0];
    quad->corner[2] = points[3];
    quad->corner[1] = points[7];
    quad->corner[0] = points[4];
    quad_normal(quad);
}

/**
 * Builds the sixth face quad of a box.
 *
 * @behavior Sets vertexCount 4, sets corners 0 to 3 from box points 6, 5, 1 and 2 and computes the normal.
 * @param quad Quad to fill.
 * @param points The eight box corners.
 * @note The edge vectors belong to the normal helper; declared here, GCC 2.8.1 keeps the second edge's frame
 *    address in a saved register, grows the frame and breaks the ROM match.
 */
void Plane_BuildBoxFace5(struct Quad *quad, CVector3 *points) {
    quad->vertexCount = 4;
    quad->corner[3] = points[2];
    quad->corner[2] = points[1];
    quad->corner[1] = points[5];
    quad->corner[0] = points[6];
    quad_normal(quad);
}

/**
 * Tests whether a point lies behind a plane.
 *
 * @behavior Dots the plane normal with the offset from the plane position. Writes nothing.
 * @param plane Plane to test.
 * @param testPoint Point to test.
 * @return 0 when the dot product is zero or positive, otherwise 1.
 */
s32 CPlane_IsPointBehind(void *plane, CVector3 *testPoint) {
    Plane *object = plane;
    CVector3 offset;
    s32 outside;

    Graphu64_SubtractVectors(&offset, testPoint, &object->vertices[0]);
    outside = 0;
    if (!((object->normal.x * offset.x) + (object->normal.y * offset.y) + (object->normal.z * offset.z) >= 0.0f)) {
        outside = 1;
    }
    return outside;
}

/* CCOLLISION_INTERSECTFRONTPLANEPOINT.CPP */

/**
 * Finds the fraction along a segment where it meets the front of a polygon's plane.
 *
 * @behavior Rejects a polygon of kind 0 and writes nothing. Otherwise, a segment heading into the front face stores the fraction measured through vertex 0; any other segment stores g_frontPlaneIntersectionInitialFraction.
 * @param poly Polygon record.
 * @param start Segment start.
 * @param segmentEnd Segment end.
 * @param outputFraction Receives the fraction; left unwritten for kind 0.
 * @return 1 when the segment heads into the front face, otherwise 0.
 * @note The fraction is not range checked: it may lie outside 0..1, and the caller MUST check it.
 */
s32 CCollision_IntersectFrontPlaneFraction(void *poly, void *start, void *segmentEnd, f32 *outputFraction) {
    f32 segmentDirection[3];
    f32 planeToStart[3];
    f32 normalDotDirection;
    f32 hitFraction;
    s32 result;

    if (((Polygon *)(poly))->kind == 0) {
        return 0;
    }
    Graphu64_SubtractVectors(segmentDirection, segmentEnd, start);
    normalDotDirection = (((Polygon *)(poly))->normal.x * segmentDirection[0]) + (((Polygon *)(poly))->normal.y * segmentDirection[1]) + (((Polygon *)(poly))->normal.z * segmentDirection[2]);
    result = 0;
    if (!(normalDotDirection >= (f32)0)) {
        Graphu64_SubtractVectors(planeToStart, start, &((Polygon *)poly)->vertices[0]);
        result = 1;
        hitFraction = -((((Polygon *)(poly))->normal.x * planeToStart[0]) + (((Polygon *)(poly))->normal.y * planeToStart[1]) + (((Polygon *)(poly))->normal.z * planeToStart[2])) / normalDotDirection;
    } else {
        hitFraction = g_frontPlaneIntersectionInitialFraction;
    }
    *outputFraction = hitFraction;
    return result;
}

/**
 * Finds the point where a segment's line meets the front of a polygon's plane.
 *
 * @behavior Rejects a polygon of kind 0 or a segment not heading into the front face. Otherwise interpolates the point through Graphu64_InterpolateVector.
 * @param contactPlane Polygon record.
 * @param segmentStart Segment start.
 * @param segmentEnd Segment end.
 * @param outputPoint Receives the point; unwritten on failure.
 * @return 1 when a point was written, otherwise 0.
 * @note The fraction is not clamped, so the point may lie outside the segment.
 */
s32 CCollision_IntersectFrontPlanePoint(void *contactPlane, void *segmentStart, void *segmentEnd, void *outputPoint) {
    f32 segmentDirection[3];
    f32 planeToStart[3];
    f32 hitFraction;
    f32 normalDotDirection;
    s32 intersectsPlane;

    if (((Polygon *)(contactPlane))->kind == 0) {
        intersectsPlane = 0;
    } else {
        Graphu64_SubtractVectors(segmentDirection, segmentEnd, segmentStart);
        normalDotDirection = (((Polygon *)(contactPlane))->normal.x * segmentDirection[0]) + (((Polygon *)(contactPlane))->normal.y * segmentDirection[1]) + (((Polygon *)(contactPlane))->normal.z * segmentDirection[2]);
        intersectsPlane = 0;
        if (normalDotDirection >= (f32)0) {
            hitFraction = g_frontPlaneIntersectionFallbackFraction;
        } else {
            Graphu64_SubtractVectors(planeToStart, segmentStart, &((Polygon *)contactPlane)->vertices[0]);
            intersectsPlane = 1;
            hitFraction = -((((Polygon *)(contactPlane))->normal.x * planeToStart[0]) + (((Polygon *)(contactPlane))->normal.y * planeToStart[1]) + (((Polygon *)(contactPlane))->normal.z * planeToStart[2])) / normalDotDirection;
        }
    }
    if (intersectsPlane != 0) {
        ((void (*)(CVector3 *, u32, CVector3 *, CVector3 *))Graphu64_InterpolateVector)(outputPoint, *(u32 *)&hitFraction, segmentStart, segmentEnd);
        return 1;
    }
    return 0;
}

/**
 * Tests whether a point lies inside the edge prism of a convex polygon.
 *
 * @behavior A one-vertex polygon accepts every point. Otherwise returns 0 at the first edge whose outward vector (normal x edge) has a positive dot with the offset to the point. Writes nothing.
 * @param poly Polygon.
 * @param testPoint Point to test (CVector3).
 * @return 1 when inside or on every edge, otherwise 0.
 */
s32 CCollision_IsPointInsidePolygon(Polygon *poly, void *testPoint) {
    f32 edgePlaneNormal[3];
    f32 edgeVector[3];
    f32 vertexToPoint[3];
    s32 vertexTotal;
    void *vertexCursor;
    s32 remainingEdges;
    void *previousVertex;
    vertexTotal = ((PolygonCCollisionTestSegmentPolygon *)poly)->vertexCount;
    if (vertexTotal == 1) {
        return 1;
    }
    previousVertex = &((Polygon *)poly)->vertices[vertexTotal - 1];
    vertexCursor = ((PolygonCCollisionTestSegmentPolygon *)poly)->vertices;
    remainingEdges = vertexTotal;
    remainingEdges = remainingEdges - 1;
    for (; remainingEdges != -1; vertexCursor += sizeof(CVector3), remainingEdges--) {
        Graphu64_SubtractVectors(edgeVector, vertexCursor, previousVertex);
        Graphu64_CrossVectors(edgePlaneNormal, &((PolygonCCollisionTestSegmentPolygon *)poly)->normal, edgeVector);
        Graphu64_SubtractVectors(vertexToPoint, testPoint, previousVertex);
        previousVertex = vertexCursor;
        if (edgePlaneNormal[0]*vertexToPoint[0]+edgePlaneNormal[1]*vertexToPoint[1]+edgePlaneNormal[2]*vertexToPoint[2] > 0.0f) return 0;
    }
    return 1;
}

/**
 * Tests whether a point lies within a horizontal disk.
 *
 * @behavior Compares the x and z distance between point and testPoint with the radius; y is ignored.
 * @param poly Unused.
 * @param point Disk center (CVector3).
 * @param radius Disk radius.
 * @param testPoint Point to test (CVector3).
 * @return 1 when the distance is at most radius, otherwise 0.
 */
s32 CCollision_IsPointInsideDisk(void *poly, void *point, f32 radius, void *testPoint) {
    CVector3 *first = point;
    CVector3 *second = testPoint;
    f32 dx = first->x - second->x;
    f32 dz = first->z - second->z;
    s32 result = 1;
    if (!((dx * dx + dz * dz) <= (radius * radius))) {
        result = 0;
    }
    return result;
}

/**
 * Tests whether a point lies inside a four-corner footprint in the x-z plane.
 *
 * @behavior Checks each of the four edges, walking them reversed when the normal points down. Writes nothing.
 * @param fp Footprint polygon.
 * @param p Point to test; y is ignored.
 * @return 0 when the point is outside any edge, otherwise 1.
 */
s32 CCollision_IsPointInsideFootprint(struct Quad *fp, CVector3 *p)
{
    s32 i;
    CVector3 *a;
    CVector3 *b;
    f32 ax;

    for (i = 0; i < 4; i++) {
        if (fp->normal.y < 0.0f) {
            b = &fp->corner[i];
            a = &fp->corner[(i + 1) & 3];
        } else {
            a = &fp->corner[i];
            b = &fp->corner[(i + 1) & 3];
        }
        ax = a->x;
        if (0.0f < (b->z - a->z) * (p->x - ax) + (ax - b->x) * (p->z - a->z)) {
            return 0;
        }
    }
    return 1;
}

/**
 * Returns the height of a surface plane at x and z.
 *
 * @behavior Solves the plane equation for y, or returns the plane point's height when the normal has no vertical part. Writes nothing.
 * @param query Surface record with a first vertex and normal (SurfaceHit).
 * @param x X position.
 * @param z Z position.
 * @return The height.
 */
f32 CCollision_GetSurfaceHeight(void *query, f32 x, f32 z) {
    CVector3 normal;
    CVector3 point;

    normal = ((SurfaceHit *)query)->normal;
    if (normal.y == 0.0f) {
        return ((SurfaceHit *)query)->vertices[0].y;
    }
    point = ((SurfaceHit *)query)->vertices[0];
    return (((point.z - z) * normal.z) + ((point.x - x) * normal.x) + (point.y * normal.y)) / normal.y;
}

/**
 * Returns the yaw of the horizontal part of a contact normal.
 *
 * @behavior Reads the x and z of the normal at words 18 and 20, takes the arc cosine of the normalized z and negates it when x is not positive. Writes nothing.
 * @param contactRecord Contact record viewed as floats.
 * @return The yaw angle, or 0 when the horizontal part has no length.
 */
f32 CCollision_GetContactYaw(f32 *contactRecord) {
    f32 magnitude;
    f32 result;
    f32 zero;

    magnitude = Gu_Sqrtf((contactRecord[18] * contactRecord[18]) + (contactRecord[20] * contactRecord[20]));
    zero = 0.0f;
    if (magnitude == zero) {
        return zero;
    }
    result = Graphu64_ArcCos(contactRecord[20] / magnitude);
    if (!(zero < contactRecord[18])) {
        result = -result;
    }
    return result;
}

/* CCOLLISION_DISTANCETOSEGMENT.CPP */

/**
 * Returns the distance from a point to a line segment.
 *
 * @behavior Projects the point onto the segment, clamps to its ends and measures the remaining offset. Writes nothing.
 * @param a Segment start.
 * @param b Segment end.
 * @param p Point.
 * @return The distance.
 */
f32 CCollision_DistanceToSegment(CVector3 *a, CVector3 *b, CVector3 *p) {

    CVector3 offset;
    CVector3 dir;
    f32 value;
    f32 len;

    Graphu64_SubtractVectors(&offset, p, a);
    Graphu64_SubtractVectors(&dir, b, a);
    value = dir.x * offset.x + dir.y * offset.y + dir.z * offset.z;
    if (!(value < 0.0f)) {
        len = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        if (!(len <= value)) {
            Graphu64_ScaleVector(&dir, &dir, value / len);
        }
        Graphu64_SubtractVectors(&offset, &offset, &dir);
    }
    value = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    return Gu_Sqrtf(value);
}

/* CCOLLISION_INTERSECTFRONTPLANEFRACTION_DATA.CPP */

const float k_CcollisionIntersectfrontplanefraction[3] = {
    1.0f, 1.0f, 1.0f,
};

#if defined(VERSION_US)
char s_CcollisionIntersectfrontplanefractionDwChText[8] =
    "\000\016m_dwCh";
#endif

#if defined(VERSION_DE)
float k_CcollisionIntersectfrontplanefractionConstants[2] = {
    0.4096f, 0.4096f,
};
#endif
