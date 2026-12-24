#include "Common/obj.h"
#include "Engine/gregion.h"
#include "Engine/scene_drawopaqueactors.h"
#include "Graphu64/graphu64_buildlookatmatrix.h"
#include "Engine/folded_constants.h"
#include "Rsp/random_direction_and_affine_math.h"

/* GREGION.CPP */


/**
 * Computes the edge between two points.
 * @param out Receives the edge.
 * @param a End point.
 * @param b Start point.
 */
static inline void edge(CVector3 *out, CVector3 *a, CVector3 *b) {
    Graphu64_SubtractVectors(out, a, b);
}

/**
 * Copies a vector and normalizes the copy.
 * @param out Receives the unit vector.
 * @param in Vector to copy.
 */
static inline void normalize_copy(CVector3 *out, CVector3 *in) {
    *out = *in;
    Graphu64_NormalizeVec3(out);
}

/**
 * Gives the rotation that tilts the up axis onto a polygon's unit normal.
 *
 * @behavior The normal is recomputed from the polygon edges and cached whenever the polygon differs from the last one, and points straight up for no polygon. The result is the half-angle quaternion about up cross normal, the identity when the normal is vertical, and the half-angle sine is recorded in the turret aim sine.
 * @param out Receives the quaternion.
 * @param polygon Polygon whose normal is used, or 0.
 * @return The out pointer.
 */
CQuatern *Region_GetPolygonUpQuat(CQuatern *out, Triangle *polygon) {
    CVector3 normal;
    CVector3 up;
    CVector3 axis;
    CQuatern result;
    CVector3 edge0;
    CVector3 edge1;
    f32 one;
    f32 len;
    f32 angle;
    f32 scale;

    if (polygon == 0) {
        *(s32 *)&g_regionCachedUnitNormal = 0;
        g_regionNormalDefaultUpZ = 0;
        g_regionNormalDefaultUpY = 1.0f;
    } else if (polygon != g_regionCachedNormalPolygon) {
        if (polygon == 0) {
            *(s32 *)&g_regionCachedEdgeCross = 0;
            g_regionEdgeDefaultUpZ = 0;
            g_regionEdgeDefaultUpY = 1.0f;
        } else if (polygon != g_regionCachedEdgePolygon) {
            edge(&edge0, polygon->vertices[1], polygon->vertices[0]);
            edge(&edge1, polygon->vertices[2], polygon->vertices[1]);
            Graphu64_CrossVectors(&g_regionCachedEdgeCross, &edge0, &edge1);
        }
        g_regionCachedEdgePolygon = polygon;
        normalize_copy(&g_regionCachedUnitNormal, &g_regionCachedEdgeCross);
    }
    one = 1.0f;
    g_regionCachedNormalPolygon = polygon;
    normal = g_regionCachedUnitNormal;
    up.x = 0.0f;
    up.y = one;
    up.z = 0.0f;
    Graphu64_CrossVectors(&axis, &up, &normal);
    len = Gu_Sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    if (len == 0.0f) {
        result.z = 0.0f;
        result.y = 0.0f;
        result.x = 0.0f;
        result.w = one;
    } else {
        Graphu64_ScaleVector(&axis, &axis, one / len);
        angle = Graphu64_ArcCos(up.x * normal.x + up.y * normal.y + up.z * normal.z);
        angle *= 0.5f;
        scale = Gu_Sinf(angle);
        result.x = axis.x * scale;
        result.y = axis.y * scale;
        result.z = axis.z * scale;
        g_turretAimSine = scale;
        result.w = Math_Cosf(angle);
    }
    *out = result;
    return out;
}

/**
 * Gives the rotation that tilts the up axis onto a polygon's cached surface normal.
 *
 * @behavior Takes the cached surface normal of the polygon and builds the half-angle quaternion about up cross normal. A vertical normal gives the identity. The half-angle sine is recorded in the turret aim sine.
 * @param out Receives the quaternion.
 * @param polygon Polygon whose normal is used.
 * @return The out pointer.
 */
CQuatern *Region_GetCachedUpQuat(CQuatern *out, Triangle *polygon) {
    CVector3 a;
    CVector3 up;
    CVector3 axis;
    CQuatern result;
    float len;
    float angle;
    float scale;
    float one;

    Graphu64_GetCachedSurfaceNormal(&a, polygon);
    one = g_regionUpQuaternionConstants[1];
    up.x = 0;
    up.y = one;
    up.z = 0;
    Graphu64_CrossVectors(&axis, &up, &a);
    len = Gu_Sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
    if (len == 0) {
        result.z = 0;
        result.y = 0;
        result.x = 0;
        result.w = one;
    } else {
        Graphu64_ScaleVector(&axis, &axis, one / len);
        angle = Graphu64_ArcCos(up.x * a.x + up.y * a.y + up.z * a.z);
        angle *= g_regionUpQuaternionHalfAngleScale;
        scale = Gu_Sinf(angle);
        result.x = axis.x * scale;
        result.y = axis.y * scale;
        result.z = axis.z * scale;
        g_turretAimSine = scale;
        result.w = Math_Cosf(angle);
    }
    *out = result;
    return out;
}

/**
 * Tells whether a polygon counts as a wall.
 *
 * @behavior A null polygon is not a wall. Without flag 0x2000 the answer is the polygon's flag 8. With it, the polygon's unit normal is taken, recomputed from its edges and cached whenever the polygon differs from the last one, and the answer is whether the normal's upward component is at most the wall slope threshold.
 * @param polygon Polygon to test.
 * @return Nonzero when the polygon is a wall, otherwise 0.
 */
s32 Region_TestPolygonSlopeFlag(Triangle *polygon) {
    CVector3 up;
    CVector3 normal;
    CVector3 edge0;
    CVector3 edge1;

    if (polygon == 0) {
        return 0;
    }
    if (!(polygon->flags & 0x2000)) {
        return polygon->flags & 8;
    }
    up.x = 0.0f;
    up.y = *(&g_regionUpQuaternionHalfAngleScale + 1);
    up.z = 0.0f;
    if (polygon != g_regionCachedNormalPolygon) {
        if (polygon == 0) {
            *(s32 *)&g_regionCachedEdgeCross = 0;
            g_regionEdgeDefaultUpY = *(&g_regionUpQuaternionHalfAngleScale + 1);
            g_regionEdgeDefaultUpZ = 0;
        } else if (polygon != g_regionCachedEdgePolygon) {
            edge(&edge0, polygon->vertices[1], polygon->vertices[0]);
            edge(&edge1, polygon->vertices[2], polygon->vertices[1]);
            Graphu64_CrossVectors(&g_regionCachedEdgeCross, &edge0, &edge1);
        }
        g_regionCachedEdgePolygon = polygon;
        normalize_copy(&g_regionCachedUnitNormal, &g_regionCachedEdgeCross);
    }
    normal = g_regionCachedUnitNormal;
    g_regionCachedNormalPolygon = polygon;
    if (normal.x * up.x + normal.y * up.y + normal.z * up.z <= g_regionWallSlopeThreshold) {
        return 1;
    }
    return 0;
}

/**
 * Finds the axis-aligned bounds of a list of points.
 *
 * @behavior Seeds the six bounds floats with the first point, then folds in the rest. Writes nothing for an empty list.
 * @param pointBounds Receives minimum x, y, z then maximum x, y, z.
 * @param pointCount Number of points.
 * @param pointCursor First point.
 */
void Region_ComputePointBounds(f32 *pointBounds, s32 pointCount, CVector3 *pointCursor)
{
    s32 i;

    i = 0;
    if (pointCount != 0) {
        pointBounds[0] = pointCursor->x;
        pointBounds[1] = pointCursor->y;
        pointBounds[2] = pointCursor->z;
        pointBounds[3] = pointCursor->x;
        pointBounds[4] = pointCursor->y;
        pointCount -= 1;
        pointBounds[5] = pointCursor->z;
        pointCursor += 1;

        if (pointCount > 0) {
bounds_loop:
                {
                    f32 value = pointCursor->x;
                    f32 bound = pointBounds[0];
                    if (!(value <= bound)) {
                        value = bound;
                    }
                    pointBounds[0] = value;
                }

                {
                    f32 value = pointCursor->y;
                    f32 bound = pointBounds[1];
                    if (!(value <= bound)) {
                        value = bound;
                    }
                    pointBounds[1] = value;
                }

                {
                    f32 value = pointCursor->z;
                    f32 bound = pointBounds[2];
                    if (!(value <= bound)) {
                        value = bound;
                    }
                    pointBounds[2] = value;
                }

                {
                    f32 value = pointCursor->x;
                    f32 bound = pointBounds[3];
                    if (!(bound <= value)) {
                        value = bound;
                    }
                    pointBounds[3] = value;
                }

                {
                    f32 value = pointCursor->y;
                    f32 bound = pointBounds[4];
                    if (!(bound <= value)) {
                        value = bound;
                    }
                    pointBounds[4] = value;
                }

                {
                    f32 value = pointCursor->z;
                    f32 bound = pointBounds[5];
                    if (!(bound <= value)) {
                        value = bound;
                    }
                    pointBounds[5] = value;
                }

                i += 1;
                pointCursor += 1;
            if (i < pointCount) goto bounds_loop;
        }
    }
}

/**
 * Computes the cross product of a polygon's two edges and keeps it for the last polygon seen. Without a polygon it
 * points up.
 * @param out Receives the product.
 * @param node Polygon node, or null.
 * @return The output address.
 */
static inline CVector3 *cross_edges(CVector3 *out, Node75 *node) {
    CVector3 a;
    CVector3 b;

    if (node == 0) {
        g_regionCachedEdgeCross.x = 0;
        g_regionCachedEdgeCross.z = 0;
        g_regionCachedEdgeCross.y = g_regionCachedEdgeDefaultUp;
    } else if ((Triangle *)node != g_regionCachedEdgePolygon) {
        Graphu64_SubtractVectors(&a, node->cur, node->prev);
        Graphu64_SubtractVectors(&b, node->next, node->cur);
        Graphu64_CrossVectors(&g_regionCachedEdgeCross, &a, &b);
    }
    g_regionCachedEdgePolygon = (Triangle *)node;
    *out = g_regionCachedEdgeCross;
    return out;
}

/**
 * Converts four integer words to floats in place.
 *
 * @behavior Reads four s32 words and stores each, multiplied by the word to float scale, back over the same storage as an f32.
 * @param wordStorage Four words, converted in place.
 */
void Region_ScaleWordsToFloats(void *wordStorage) {
    s32 *ip = (s32 *)wordStorage;
    f32 *fp = (f32 *)wordStorage;
    f32 scale = g_regionWordToFloatScaleDe;
    fp[0] = (f32)ip[0] * scale;
    fp[1] = (f32)ip[1] * scale;
    fp[2] = (f32)ip[2] * scale;
    fp[3] = (f32)ip[3] * scale;
}

/**
 * Decodes a packed region header into its runtime form.
 *
 * @behavior Copies the kind, flags and mask. For each of three channels it resolves a 16-byte-scaled offset against base and a 32-byte-scaled offset against extra, leaving the latter null when it is 0xFFFF.
 * @param dst Runtime region to fill.
 * @param src Packed region header.
 * @param base Base address of the first channel offsets.
 * @param vertexCount Number of vertices, not used.
 * @param extra Base address of the second channel offsets.
 */
void Region_DecodePackedRegion(CGameRegion *dst, Packed *src, char *base, int vertexCount, char *extra) {
    int i;

    dst->kind = src->kind;
    dst->flags = src->flags;
    dst->mask = src->mask;
    for (i = 0; i < 3; i++) {
        dst->first[i] = base + src->first[i] * 16;
        if (src->second[i] == 0xFFFF) {
            dst->second[i] = 0;
        } else {
            dst->second[i] = extra + src->second[i] * 32;
        }
    }
}

/**
 * Tests whether a point lies inside a triangle when seen from above.
 *
 * @behavior A null triangle contains every point. Otherwise it checks the point against each of the three edges in the x and z plane and fails when it lies on the negative side of any edge.
 * @param triangle Triangle to test.
 * @param x World x of the point.
 * @param z World z of the point.
 * @return 1 when the point is inside or the triangle is null, otherwise 0.
 */
s32 Region_IsPointInTriangleXZ(Node75 *triangle, f32 x, f32 z) {
    s32 i;
    CVector3 *vertexA;
    CVector3 *vertexB;

    if (triangle == 0) {
        return 1;
    }

    for (i = 0; i < 3; i++) {
        vertexA = ((Triangle *)triangle)->vertices[i];
        vertexB = ((Triangle *)triangle)->vertices[(i + 1) % 3];
        if (((vertexB->z -
              vertexA->z) *
             (x - vertexA->x)) +
                ((vertexA->x - vertexB->x) *
                 (z - vertexA->z)) <
            0.0f) {
            return 0;
        }
    }

    return 1;
}

/**
 * Gives the cross product of a path node's two edges.
 *
 * @behavior Returns the cross product of the node's two edge vectors, cached for the last node seen. A null node gives a vector straight up.
 * @param out Receives the cross product.
 * @param node Path node, or 0.
 * @return The out pointer.
 */
CVector3 *Region_GetNodeEdgeCross(CVector3 *out, Node75 *node) {
    CVector3 a;
    CVector3 b;
    CVector3 *bPtr;

    if (node == 0) {
        g_regionCachedEdgeCross.x = 0;
        g_regionCachedEdgeCross.z = 0;
        g_regionCachedEdgeCross.y = g_regionEdgeCrossDefaultUp[0];
    } else if ((Triangle *)node != g_regionCachedEdgePolygon) {
        Graphu64_SubtractVectors(&a, node->cur, node->prev);
        bPtr = &b;
        Graphu64_SubtractVectors(bPtr, node->next, node->cur);
        Graphu64_CrossVectors(&g_regionCachedEdgeCross, &a, bPtr);
    }
    *out = g_regionCachedEdgeCross;
    g_regionCachedEdgePolygon = (Triangle *)node;
    return out;
}

/**
 * Gives the unit normal of a path node.
 *
 * @behavior Returns the normalised cross product of the node's two edges, cached for the last node seen. A null node gives a vector straight up.
 * @param out Receives the unit normal.
 * @param node Path node, or 0.
 * @return The out pointer.
 */
CVector3 *Region_GetNodeNormal(CVector3 *out, Node75 *node) {
    if (node == 0) {
        g_regionCachedUnitNormal.x = 0;
        g_regionCachedUnitNormal.z = 0;
        g_regionCachedUnitNormal.y = g_regionNormalDefaultUp[0];
    } else if ((Triangle *)node != g_regionCachedNormalPolygon) {
        cross_edges(&g_regionCachedUnitNormal, node);
        Graphu64_NormalizeVec3(&g_regionCachedUnitNormal);
    }
    *out = g_regionCachedUnitNormal;
    g_regionCachedNormalPolygon = (Triangle *)node;
    return out;
}

/**
 * Computes the cross product of a polygon's two edges into the region's cached vector.
 * @param node Polygon node.
 */
static inline void cross_node_edges(Node75 *node) {
    CVector3 a;
    CVector3 b;

    Graphu64_SubtractVectors(&a, node->cur, node->prev);
    Graphu64_SubtractVectors(&b, node->next, node->cur);
    Graphu64_CrossVectors(&g_regionCachedEdgeCross, &a, &b);
}


/**
 * Gives the height of a path node's triangle plane at a point.
 *
 * @behavior A null node gives the missing polygon height. Otherwise it uses the cached edge cross product of the node and solves the plane for the height at (x, z), or returns the mean vertex height when the plane is vertical.
 * @param node Path node, or 0.
 * @param x World x.
 * @param z World z.
 * @return Plane height at the point.
 */
f32 Region_GetPolygonHeight(Node75 *node, f32 x, f32 z) {
    CVector3 normal;
    CVector3 point;

    if (node == 0) {
        return g_regionMissingPolygonHeight[0];
    }
    if ((Triangle *)node != g_regionCachedEdgePolygon) {
        cross_node_edges(node);
    }
    normal = g_regionCachedEdgeCross;
    g_regionCachedEdgePolygon = (Triangle *)node;
    if (normal.y == 0.0f) {
        return (node->prev->y + node->cur->y + node->next->y) * g_regionVerticalPolygonMeanScale;
    }
    point = *node->prev;
    return (((point.z - z) * normal.z) +
            ((point.x - x) * normal.x) + (point.y * normal.y)) /
           normal.y;
}

/**
 * Gives the cross product of a path node's ceiling edges.
 *
 * @behavior Builds the two edges of the node from the vertex ceiling heights and returns their cross product, cached for the last node seen. A null node gives a vector straight up.
 * @param out Receives the cross product.
 * @param node Path node, or 0.
 * @return The out pointer.
 */
CVector3 *Region_GetCachedCeilingNormal(CVector3 *out, Node75 *node) {
    CVector3 a;
    CVector3 b;
    CollisionBuildVertex *p;
    CollisionBuildVertex *q;

    if (node == 0) {
        g_cachedCeilingCrossProduct.x = 0;
        g_cachedCeilingCrossProduct.z = 0;
        g_cachedCeilingCrossProduct.y = g_regionCeilingDefaultUp[0];
    } else if ((int)node != g_cachedCeilingCrossProductNode) {
        p = node->cur;
        q = node->prev;
        a.x = p->x - q->x;
        p = node->cur;
        q = node->prev;
        a.y = p->ceiling - q->ceiling;
        p = node->cur;
        q = node->prev;
        a.z = p->z - q->z;
        p = node->next;
        q = node->cur;
        b.x = p->x - q->x;
        p = node->next;
        q = node->cur;
        b.y = p->ceiling - q->ceiling;
        p = node->next;
        q = node->cur;
        b.z = p->z - q->z;
        Graphu64_CrossVectors(&g_cachedCeilingCrossProduct, &b, &a);
    }
    *out = g_cachedCeilingCrossProduct;
    g_cachedCeilingCrossProductNode = (int)node;
    return out;
}

/**
 * Reads blend byte 58 of a model record.
 *
 * @behavior Looks the model up by index and returns its byte at offset 58.
 * @param modelId Model index.
 * @return The byte, or 0 when the model record is missing.
 */
s32 Region_GetModelBlendByte58(s32 modelId) {
    ModelBlend *blend = Scene_GetModelRecordByIndexPointer(&g_world, modelId);
    if (blend == 0) {
        return 0;
    }
    return blend->byte58;
}

/**
 * Reads blend byte 59 of a model record.
 *
 * @behavior Looks the model up by index and returns its byte at offset 59.
 * @param modelId Model index.
 * @return The byte, or 0 when the model record is missing.
 */
s32 Region_GetModelBlendByte59(s32 modelId) {
    ModelBlend *blend = Scene_GetModelRecordByIndexPointer(&g_world, modelId);
    if (blend == 0) {
        return 0;
    }
    return blend->byte59;
}

/**
 * Gives the direction angle of one triangle edge in the ground plane.
 *
 * @behavior Takes the edge from vertex edgeIndex to the next vertex and returns the arc cosine of its x share of its horizontal length, negated unless its z change is negative. A zero length edge gives 0.
 * @param triangle Triangle.
 * @param edgeIndex Edge number, 0 to 2.
 * @return Edge angle in radians.
 */
f32 Region_GetTriangleEdgeAngle(Triangle *triangle, s32 edgeIndex) {
    CVector3 *edgeEnd;
    CVector3 *edgeStart;
    f32 dx, dz;
    f32 mag;
    f32 result;

    edgeStart = triangle->vertices[edgeIndex];
    edgeEnd = triangle->vertices[(edgeIndex + 1) % 3];
    dx = edgeEnd->x - edgeStart->x;
    dz = edgeEnd->z - edgeStart->z;
    mag = Gu_Sqrtf((dx * dx) + (dz * dz));
    if (mag == 0.0f) {
        return 0.0f;
    }
    result = Graphu64_ArcCos(dx / mag);
    if (!(dz < 0.0f)) {
        result = -result;
    }
    return result;
}

/**
 * Sets the group flag of a model tree node.
 *
 * @behavior A node flagged 2 sets flag 4 on itself and the nodes that share its model id. Other nodes are left alone.
 * @param modelTreeNode Model tree node, or 0.
 */
void Region_SetNodeGroupFlag(struct ModelTreeNode *modelTreeNode) {
    if ((modelTreeNode != 0) && (modelTreeNode->flags & 2)) {
        Region_MarkMatchingNodes(modelTreeNode, modelTreeNode->modelId);
    }
}

/**
 * Clears the group flag of a model tree node.
 *
 * @behavior A node flagged 2 clears flag 4 on itself and the nodes that share its model id. Other nodes are left alone.
 * @param modelTreeNode Model tree node, or 0.
 */
void Region_ClearNodeGroupFlag(struct ModelTreeNode *modelTreeNode) {
    if ((modelTreeNode != 0) && (modelTreeNode->flags & 2)) {
        Region_UnmarkMatchingNodes(modelTreeNode, modelTreeNode->modelId);
    }
}

/**
 * Sets the height of a node group's vertices.
 *
 * @behavior A null node changes nothing. Otherwise it sets the vertex heights of the nodes that share the node's model id.
 * @param modelTreeNode Model tree node, or 0.
 * @param height Height to store.
 * @return The height, or the result of the vertex update.
 */
f32 Region_SetNodeGroupHeight(u16 *modelTreeNode, f32 height) {
    f32 result = height;
    if (modelTreeNode != 0) {
        result = Region_SetMatchingVertexHeights(modelTreeNode, height, *modelTreeNode);
    }
    return result;
}

/**
 * Sets flag 4 on a model tree node and its matching branches.
 *
 * @behavior When the node's model id matches and flag 4 is clear, it sets the flag and recurses into each of the three branches. Other nodes are left alone.
 * @param modelTreeNode Model tree node.
 * @param matchingModelId Model id to match.
 */
void Region_MarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 matchingModelId) {
    u16 modelId;
    u16 flags;
    void *branch;

    modelId = modelTreeNode->modelId;
    if (modelId == matchingModelId) {
        flags = modelTreeNode->flags;
        if (!(flags & 4)) {
            branch = modelTreeNode->branches[0];
            modelTreeNode->flags = flags | 4;
            if (branch != 0) {
                Region_MarkMatchingNodes(branch, modelId);
            }
            branch = modelTreeNode->branches[1];
            if (branch != 0) {
                Region_MarkMatchingNodes(branch, modelId);
            }
            branch = modelTreeNode->branches[2];
            if (branch != 0) {
                Region_MarkMatchingNodes(branch, modelId);
            }
        }
    }
}

/**
 * Clears flag 4 on a model tree node and its matching branches.
 *
 * @behavior When the node's model id matches and flag 4 is set, it clears the flag and recurses into each of the three branches. Other nodes are left alone.
 * @param modelTreeNode Model tree node.
 * @param matchingModelId Model id to match.
 */
void Region_UnmarkMatchingNodes(struct ModelTreeNode *modelTreeNode, u16 matchingModelId) {
    u16 modelId;
    u16 flags;
    void *branch;

    modelId = modelTreeNode->modelId;
    if (modelId == matchingModelId) {
        flags = modelTreeNode->flags;
        if (flags & 4) {
            branch = modelTreeNode->branches[0];
            modelTreeNode->flags = flags & 0xFFFB;
            if (branch != 0) {
                Region_UnmarkMatchingNodes(branch, modelId);
            }
            branch = modelTreeNode->branches[1];
            if (branch != 0) {
                Region_UnmarkMatchingNodes(branch, modelId);
            }
            branch = modelTreeNode->branches[2];
            if (branch != 0) {
                Region_UnmarkMatchingNodes(branch, modelId);
            }
        }
    }
}

/**
 * Sets the height of every vertex of the matching nodes of a model tree.
 *
 * @behavior A node whose model id matches and whose three vertices are not all at the height sets all three vertex heights and then recurses into each of its three branches. Nodes with another model id are left alone.
 * @param modelTreeNode Model tree node, whose first word is its model id.
 * @param height Height to store.
 * @param modelId Model id to match.
 * @return No meaningful value. The function ends without a return statement.
 */
f32 Region_SetMatchingVertexHeights(u16 *modelTreeNode, f32 height, u16 modelId) {
    u16 *node = modelTreeNode;
    u16 id = modelId;

    if (*node == id) {
        if (((Node75 *)node)->prev->y != height ||
            ((Node75 *)node)->cur->y != height ||
            ((Node75 *)node)->next->y != height) {
            ((Node75 *)node)->prev->y = height;
            ((Node75 *)node)->cur->y = height;
            ((Node75 *)node)->next->y = height;

            if (((struct ModelTreeNode *)node)->branches[0] != 0) {
                Region_SetMatchingVertexHeights((u16 *)((struct ModelTreeNode *)node)->branches[0], height, id);
            }
            if (((struct ModelTreeNode *)node)->branches[1] != 0) {
                Region_SetMatchingVertexHeights((u16 *)((struct ModelTreeNode *)node)->branches[1], height, id);
            }
            if (((struct ModelTreeNode *)node)->branches[2] != 0) {
                Region_SetMatchingVertexHeights((u16 *)((struct ModelTreeNode *)node)->branches[2], height, id);
            }
        }
    }
}

/**
 * Widens three-dimensional bounds to hold more points.
 *
 * @behavior Folds each point into the six bounds floats: minimum x, y, z then maximum x, y, z.
 * @param bounds Six floats, widened in place.
 * @param pointCount Number of points.
 * @param points First point.
 */
void Region_ExpandPointBounds(f32 *bounds, s32 pointCount, CVector3 *points)
{
    s32 i;
    i = 0;
    if (pointCount > 0) {
        do {
            {
                f32 value = points[i].x;
                f32 bound = bounds[0];
                if (!(value <= bound)) {
                    value = bound;
                }
                bounds[0] = value;
            }
            {
                f32 value = points[i].y;
                f32 bound = bounds[1];
                if (!(value <= bound)) {
                    value = bound;
                }
                bounds[1] = value;
            }
            {
                f32 value = points[i].z;
                f32 bound = bounds[2];
                if (!(value <= bound)) {
                    value = bound;
                }
                bounds[2] = value;
            }
            {
                f32 value = points[i].x;
                f32 bound = bounds[3];
                if (!(bound <= value)) {
                    value = bound;
                }
                bounds[3] = value;
            }
            {
                f32 value = points[i].y;
                f32 bound = bounds[4];
                if (!(bound <= value)) {
                    value = bound;
                }
                bounds[4] = value;
            }
            {
                f32 value = points[i].z;
                f32 bound = bounds[5];
                if (!(bound <= value)) {
                    value = bound;
                }
                bounds[5] = value;
            }
            i += 1;
        } while (i < pointCount);
    }
}

/**
 * Finds the horizontal bounds of a list of points.
 *
 * @behavior Seeds the four bounds floats with the first point's x and z, then folds in the rest through Gregion_ExpandHorizontalBounds. Writes nothing for an empty list.
 * @param boundsStorage Receives minimum x, minimum z, maximum x, maximum z.
 * @param pointCount Number of points.
 * @param pointStorage First point.
 */
void Region_ComputeHorizontalBounds(void *boundsStorage, s32 pointCount, void *pointStorage) {
    f32 *bounds = boundsStorage;
    CVector3 *points = pointStorage;
    f32 pointX;
    f32 pointZ;

    if (pointCount != 0) {
        pointX = points->x;
        bounds[2] = pointX;
        bounds[0] = pointX;
        pointZ = points->z;
        bounds[3] = pointZ;
        bounds[1] = pointZ;
        Gregion_ExpandHorizontalBounds(boundsStorage, pointCount - 1, points + 1);
    }
}

#if !(defined(VERSION_US_REV1))
const float g_regionUnitHalfPair[2] = {
    1.0f, 0.5f,
};
#endif

#if defined(VERSION_US_REV1)
const float g_regionUnitHalfPair[2] = {
    1.0f, 0.5f,
};
#endif

#if !(defined(VERSION_US_REV1))

#endif

#if defined(VERSION_US_REV1)

#endif







#if defined(VERSION_EU_X)
float g_regionEpsilonPair[2] = {
    -1.0e-06f, 1.0e-06f,
};
#endif

/* GREGION_EXPANDHORIZONTALBOUNDS.CPP */

/**
 * Widens horizontal bounds to hold more points.
 *
 * @behavior Folds each point's x and z into the four bounds floats: minimum x, minimum z, maximum x, maximum z.
 * @param bounds Four floats, widened in place.
 * @param pointCount Number of points.
 * @param points First point.
 */
void Gregion_ExpandHorizontalBounds(f32 *bounds, s32 pointCount, CVector3 *points)
{
    f32 value;
    f32 bound;
    s32 i;
    i = 0;
    if (pointCount > 0) {
        do {
            value = points[i].x;
            bound = bounds[0];
            if (!(value <= bound)) {
                value = bound;
            }
            bounds[0] = value;
            value = points[i].z;
            bound = bounds[1];
            if (!(value <= bound)) {
                value = bound;
            }
            bounds[1] = value;
            value = points[i].x;
            bound = bounds[2];
            if (!(bound <= value)) {
                value = bound;
            }
            bounds[2] = value;
            value = points[i].z;
            bound = bounds[3];
            if (!(bound <= value)) {
                value = bound;
            }
            bounds[3] = value;
            i += 1;
        } while (i < pointCount);
    }
}
/**
 * Empty entry point that sits directly after Gregion_ExpandHorizontalBounds.
 *
 * @behavior Returns at once and touches no state.
 */
void Gregion_NoOperation(void)
{
}

#if defined(VERSION_US)
/* Bytes the original holds up to the next 16-byte object boundary; no instruction reads them. */
unsigned char g_horizontalBoundsPaddingBytes[4] = { 0x00, 0x06, 0x00, 0x00 };
#endif

/* GREGION_SHIFTCOLORHUE.CPP */

/**
 * Rotates the hue of a color.
 *
 * @behavior A hue of 0 copies the channels unchanged. Otherwise it weights the three channels by their distance on a hue circle of 255 steps around the three primaries, mixes the channels by those weights, and rescales the mix so its largest channel keeps the brightest channel of the input.
 * @param hue Signed hue shift.
 * @param redArg Red channel.
 * @param greenArg Green channel.
 * @param blueArg Blue channel.
 * @param redOut Receives the red channel.
 * @param green_out Receives the green channel.
 * @param blue_out Receives the blue channel.
 */
void Gregion_ShiftColorHue(s8 hue, u8 redArg, u8 greenArg, u8 blueArg,
    u8 *redOut, u8 *green_out, u8 *blue_out) {
    s32 phase;
    s32 distance0, distance1, distance2;
    s32 phase2;
    s32 w0, w1, w2;
    s32 red, green, blue;
    s32 p0, p1, p2, p3, p4, p5, p6, p7, p8;
    s32 mixedRed, mixed_green, mixed_blue, largest;
    f32 originalMax, mixed_max;

    phase = (s8)hue;
    if (phase != 0) {
        if (phase < 0) {
            distance0 = phase + 85;
            if (distance0 >= 0) w0 = (s32)((f32)(distance0 * 100) * g_regionHueWeightScales[0]);
            else w0 = 0;
        } else {
            distance0 = 85 - phase;
            if (distance0 >= 0) w0 = (s32)((f32)(distance0 * 100) * g_regionHueWeightScales[0]);
            else w0 = 0;
        }
        distance1 = (s8)hue;
        if (distance1 < -85) {
            distance1 += 170;
            w1 = (s32)((f32)(distance1 * 100) * g_regionHueWeightScales[1]);
        } else {
            distance1 = -distance1;
            if (distance1 >= 0) w1 = (s32)((f32)(distance1 * 100) * g_regionHueWeightScales[1]);
            else w1 = 0;
        }
        phase2 = (s8)hue;
        if (phase2 > 85) {
            distance2 = 170 - phase2;
            w2 = (s32)((f32)(distance2 * 100) * g_regionHueWeightScales[2]);
        } else {
            if (phase2 >= 0) w2 = (s32)((f32)(phase2 * 100) * g_regionHueWeightScales[2]);
            else w2 = 0;
        }

        blue = (u8)blueArg;
        red = (u8)redArg;
        green = (u8)greenArg;
        p0 = w1 * blue;
        p1 = w0 * red;
        p2 = w2 * green;
        p3 = w1 * red;
        p4 = w0 * green;
        p5 = w2 * blue;
        p6 = w1 * green;
        p7 = w0 * blue;
        p8 = w2 * red;
        mixedRed = p0 + p1 + p2;
        mixed_green = p3 + p4 + p5;
        mixed_blue = p6 + p7 + p8;
        originalMax = RW_MAX_GT((u8)redArg,
            RW_MAX_GT((u8)greenArg, (u8)blueArg));
        largest = mixed_blue;
        if (largest < mixed_green) largest = mixed_green;
        if (largest < mixedRed) largest = mixedRed;
        mixed_max = (f32)largest;
        if (mixed_max != 0.0f) {
            *redOut = (u32)((f32)mixedRed * originalMax / mixed_max);
            *green_out = (u32)((f32)mixed_green * originalMax / mixed_max);
            *blue_out = (u32)((f32)mixed_blue * originalMax / mixed_max);
        } else {
            *redOut = redArg;
            *green_out = greenArg;
            *blue_out = blueArg;
        }
    } else {
        *redOut = redArg;
        *green_out = greenArg;
        *blue_out = blueArg;
    }
}

/**
 * Blends a color toward the grey of its brightest channel.
 *
 * @behavior An amount of 0 copies the channels unchanged. Otherwise each output is (channel times (100 minus amount) plus the largest channel times amount) over 100.
 * @param amount Blend in percent, 0 to 100.
 * @param r Red channel.
 * @param g Green channel.
 * @param b Blue channel.
 * @param outR Receives the red channel.
 * @param outG Receives the green channel.
 * @param outB Receives the blue channel.
 */
void Gregion_DesaturateColor(u8 amount, u8 r, u8 g, u8 b, u8 *outR, u8 *outG, u8 *outB) {
    s32 rest;
    s32 top;
    if (amount != 0) {
        rest = 100 - amount;
        top = RW_MAX_GT(r, RW_MAX_GT(g, b));
        *outR = (r * rest + top * amount) * 0.01f;
        *outG = (g * rest + top * amount) * 0.01f;
        *outB = (b * rest + top * amount) * 0.01f;
    } else {
        *outR = r;
        *outG = g;
        *outB = b;
    }
}

/**
 * Darkens a color by a percentage.
 *
 * @behavior A nonzero percentage scales each channel by (100 minus the percentage) over 100. A percentage of 0 copies the channels unchanged.
 * @param percent Darkening in percent, 0 to 100.
 * @param r Red channel.
 * @param g Green channel.
 * @param b Blue channel.
 * @param outR Receives the red channel.
 * @param outG Receives the green channel.
 * @param outB Receives the blue channel.
 */
void Gregion_DarkenColor(unsigned char percent, unsigned char r, unsigned char g, unsigned char b,
                   unsigned char *outR, unsigned char *outG, unsigned char *outB) {
    int remaining;
    if (percent != 0) {
        remaining = 100 - percent;
        *outR = (unsigned int)(r * 0.01f * remaining);
        *outG = (unsigned int)(g * 0.01f * remaining);
        *outB = (unsigned int)(b * 0.01f * remaining);
    } else {
        *outR = r;
        *outG = g;
        *outB = b;
    }
}

/* Retained data for this translation unit. */
#if !(defined(VERSION_US_REV1))
const float g_getCachedUpQuatConstants[2] = {
    1.0f, 0.5f,
};
#endif
#if defined(VERSION_US_REV1)
const float g_testPolygonSlopeFlagConstants[2] = {
    1.0f, 0.5f,
};
#endif

const float g_scaleWordsToFloatsConstants[1] = {
    0.029296875f,
};

const float g_regionEdgeCrossDefaultUp[1] = {
    1.0f,
};

const float g_regionNormalDefaultUp[2] = {
    1.0f, 1.0f,
};

const float g_regionMissingPolygonHeight[2] = {
    -14336.0f, 0.33333334f,
};

const float g_regionCeilingDefaultUp[1] = {
    -1.0f,
};

const float g_regionHueWeightScales[3] = {
    0.011764706f, 0.011764706f, 0.011764706f,
};
