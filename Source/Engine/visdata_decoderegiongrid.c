#include "Common/frustum.h"
#include "Engine/visdata.h"
#include "Render/rangenode.h"
#include "Animpool/animpool_spawndescribedsceneeffect.h"
#include "Common/approachlocation.h"
#include "Engine/animpool.h"
#include "Engine/visdata_decoderegiongrid.h"
#include "Engine/session.h"

/* VISDATA_DECODEREGIONGRID.CPP */


/**
 * Decodes the 17 by 17 visibility grid of the region around a position.
 *
 * @behavior Stores the grid origin, points the grid's bit reader at the first stream from 1 whose bounds strictly contain the position, or at stream 0, and decodes a 2-bit code per cell. Code 0 stores -3 (hidden), code 1 stores -2 (visible) and code 2 stores the bit offset of the cell's data, skipping each by its 9-bit length.
 * @param grid Grid to fill.
 * @param originX Region cell index along world x of the grid centre.
 * @param originZ Region cell index along world z of the grid centre.
 * @param source Pack of visibility streams; streams past 0 start with six 32-bit float bounds.
 * @param position World position tested against the stream bounds.
 * @hazard The grid's bit reader points into source, which MUST stay loaded while the grid is read.
 * @hazard Cell bit offsets are stored in 16 signed bits, so an offset above 32767 reads back negative.
 * @note A code of 3 is stored as 3, which the readers treat as a data offset rather than as the -1 they also test for.
 */
void Visdata_DecodeRegionGrid(ResourceBitGrid *grid, s32 originX, s32 originZ,
                   Pack *source, CVector3 *position) {
    CVector3 minimum, maximum;
    u32 streamCount, streamIndex;
    s32 row, column, cellCode, index;
    s32 *streamTable = &source->count;
    grid->originX = originX;
    grid->originY = originZ;
    streamCount = *streamTable;
    streamIndex = 1;
    while (streamIndex < streamCount) {
        AnimPool_InitializeBitReader(&grid->reader, SetN64_GetPackSection(streamTable, streamIndex));
        /* Each bound is a 32-bit float bit pattern stored through an s32 lvalue into an f32 member of the same width,
         * so the store is endian-neutral and portable. Its spelling is kept: gcc 2.8.1 marks a store through a union
         * member as in-struct, which pins the sixth store ahead of the comparisons instead of in the bc1f delay slot
         * (a field union, six scalar unions, a vector/word union and a union read helper all change the code). */
        *(s32 *)&minimum.x = CBitReader_ReadBits(&grid->reader, 32);
        *(s32 *)&minimum.y = CBitReader_ReadBits(&grid->reader, 32);
        *(s32 *)&minimum.z = CBitReader_ReadBits(&grid->reader, 32);
        *(s32 *)&maximum.x = CBitReader_ReadBits(&grid->reader, 32);
        *(s32 *)&maximum.y = CBitReader_ReadBits(&grid->reader, 32);
        *(s32 *)&maximum.z = CBitReader_ReadBits(&grid->reader, 32);
        if (position->x > minimum.x && position->x < maximum.x &&
            position->y > minimum.y && position->y < maximum.y &&
            position->z > minimum.z && position->z < maximum.z) break;
        streamIndex++;
    }
    if (streamIndex == streamCount) {
        AnimPool_InitializeBitReader(&grid->reader, SetN64_GetPackSection(streamTable, 0));
    }
    for (index = row = 0; row < 17; row++) {
        for (column = 0; column < 17; column++, index++) {
            cellCode = CBitReader_ReadBits(&grid->reader, 2);
            if (cellCode != 1) {
                if (cellCode != 0) {
                    if (cellCode != 2) {
                        if (cellCode == 3) grid->cells[index] = cellCode;
                    } else grid->cells[index] = 0;
                } else grid->cells[index] = -3;
            } else grid->cells[index] = -2;
        }
    }
    for (index = row = 0; row < 17; row++) {
        for (column = 0; column < 17; column++, index++) {
            if (grid->cells[index] == 0) {
                grid->cells[index] = (u16)grid->reader.bitPos;
                grid->reader.bitPos += CBitReader_ReadBits(&grid->reader, 9);
            }
        }
    }
}


/**
 * Adds 9 to a coordinate.
 *
 * @behavior Returns the sum and has no side effects.
 * @param v Value to shift.
 * @return v plus 9.
 */
static inline int offset(int v){return v+9;}



/**
 * Builds a clipping plane from two chained edges and a point on the plane.
 *
 * @behavior Sets the normal to the normalized cross product of the second edge and the first, and the distance to the normal's dot product with the point.
 * @param plane Plane to fill.
 * @param from Start of the first edge.
 * @param through End of the first edge and start of the second.
 * @param to End of the second edge.
 * @param point Point the plane passes through.
 */
static inline void make_plane(PlaneEquation *plane, CVector3 *from, CVector3 *through, CVector3 *to, CVector3 *point) {
    CVector3 a;
    CVector3 b;

    Graphu64_SubtractVectors(&a, through, from);
    Graphu64_SubtractVectors(&b, to, through);
    Graphu64_CrossVectors(&plane->normal, &b, &a);
    Graphu64_NormalizeVec3(&plane->normal);
    plane->distance = plane->normal.x * point->x + plane->normal.y * point->y + plane->normal.z * point->z;
}

/**
 * Tests whether any point lies on the inner side of a plane.
 *
 * @behavior Stops at the first point whose dot product with the normal does not exceed the plane distance. It writes nothing.
 * @param points Points to test.
 * @param count Number of points.
 * @param plane Normal x, y, z and distance of the plane.
 * @return 1 when a point is inside, otherwise 0.
 */
static inline s32 Visdata_AnyPointInsidePlane(CVector3 *points, s32 count, f32 *plane) {
    s32 i;
    s32 inside = 0;

    for (i = 0; i < count; i++) {
        if (plane[0] * points[i].x + plane[1] * points[i].y + plane[2] * points[i].z <= plane[3]) {
            inside = 1;
            break;
        }
    }
    return inside;
}

/**
 * Returns the visibility state of a grid cell.
 *
 * @behavior Reads the cell without moving the bit reader.
 * @param resourceGrid Decoded grid.
 * @param cellX Region cell index along world x.
 * @param cellY Region cell index along world z.
 * @return 0 when the cell is hidden (-3) or 9 or more cells from the origin on an axis, 1 when visible (-2), 3 for a cell of -1, otherwise 2.
 */
s32 Visdata_GetVisibilityCellState(ResourceBitGrid *resourceGrid, s32 cellX, s32 cellY) {
    s32 col;
    s32 row;
    s16 cell;
    if ((((f32) (cellX - resourceGrid->originX) < 0.0f) ? -(cellX - resourceGrid->originX) : (cellX - resourceGrid->originX)) >= 9) {
        return 0;
    }
    if ((((f32) (cellY - resourceGrid->originY) < 0.0f) ? -(cellY - resourceGrid->originY) : (cellY - resourceGrid->originY)) >= 9) {
        return 0;
    }
    col = (cellX - resourceGrid->originX) + 8;
    row = (cellY - resourceGrid->originY) + 8;
    cell = resourceGrid->cells[col + (row * 17)];
    if (cell == -2) {
        return 1;
    }
    if (cell == -3) {
        return 0;
    }
    if (cell == -1) {
        return 3;
    }
    return 2;
}

/**
 * Tests one visibility bit of a grid cell.
 *
 * @behavior Answers from the cell value for uniform cells. For a data cell it moves the grid's bit reader past the 9-bit length to the wanted bit and reads it.
 * @param grid Decoded grid.
 * @param x Region cell index along world x.
 * @param y Region cell index along world z.
 * @param z Bit index within the cell's data, the sector index in the scene draw. It is not checked against the cell's length.
 * @return 1 when visible, 0 when hidden or the cell is 9 or more cells from the origin on an axis.
 */
int Visdata_TestVisibilityGridBit(ResourceBitGrid *grid, int x, int y, int z)
{
    int cell;
    unsigned int bitIndex;

    if (!(RW_ABS(x - grid->originX) < 9 && RW_ABS(y - grid->originY) < 9)) {
        return 0;
    }
    cell = grid->cells[(x - grid->originX) + 8 + ((y - grid->originY) + 8) * 17];
    if (cell == -2) {
        return 1;
    }
    if (cell == -3) {
        return 0;
    }
    bitIndex = z + 9;
    grid->reader.bitPos = cell + bitIndex;
    return CBitReader_ReadBits(&grid->reader, 1) != 0;
}

/**
 * Selects a grid cell for sequential bit reading.
 *
 * @behavior Does nothing 9 or more cells from the origin on an axis. Otherwise it stores cellState as 1 (visible), 0 (hidden), 3 (a cell of -1) or 2 (data). For data it moves the bit reader to the cell and reads its 9-bit length into cellValue.
 * @param resourceGrid Decoded grid.
 * @param x Region cell index along world x.
 * @param y Region cell index along world z.
 * @note Outside the grid the previous selection stays in effect.
 */
void Visdata_SelectVisibilityCell(ResourceBitGrid *resourceGrid, s32 x, s32 y)
{
    if (RW_ABS(x - resourceGrid->originX) >= 9) {
        return;
    }
    if (RW_ABS(y - resourceGrid->originY) >= 9) {
        return;
    }
    {
        s32 ddx = x - resourceGrid->originX;
        s32 ddy = y - resourceGrid->originY;
        s32 t = (ddy + 8) * 17 + 8;
        s16 val;
        ddx = ddx + t;
        val = resourceGrid->cells[ddx];
        if (val == -2) {
            resourceGrid->cellState = 1;
            return;
        }
        if (val == -3) {
            resourceGrid->cellState = 0;
            return;
        }
        if (val == -1) {
            resourceGrid->cellState = 3;
            return;
        }
        resourceGrid->cellState = 2;
        resourceGrid->reader.bitPos = val;
        resourceGrid->cellValue = CBitReader_ReadBits(&resourceGrid->reader, 9);
    }
}

/**
 * Reads the next visibility bit of the selected cell.
 *
 * @behavior For a data cell it reads one bit and advances the reader. For any other state it reads nothing.
 * @param resourceGrid Grid with a selected cell.
 * @return For data the next bit, otherwise 1 when the state is 1 and 0 when not. The result is 0 or 1.
 */
s32 Visdata_ReadNextVisibilityBit(ResourceBitGrid *resourceGrid) {
    s32 field;
    field = resourceGrid->cellState;
    if (field != 2) {
        return field == 1;
    }
    return CBitReader_ReadBits(&resourceGrid->reader, 1) != 0;
}

/**
 * Builds the six planes of a view frustum from its eye and far corners.
 *
 * @behavior Plane 2 is the far plane through c0, c1 and c3. Planes 0, 1, 3 and 4 are the sides through the eye. Plane 5 is the near plane, with the normal of plane 2 reversed, through the eye. Points inside have normal dot point not above the distance.
 * @param planes Six output planes.
 * @param eye Eye position.
 * @param c0 Far corner; the camera passes the one at view +x, +y.
 * @param c1 Far corner at view -x, +y.
 * @param c2 Far corner at view +x, -y.
 * @param c3 Far corner at view -x, -y.
 */
void Visdata_BuildFrustumPlanes(PlaneEquation *planes, CVector3 *eye, CVector3 *c0, CVector3 *c1, CVector3 *c2, CVector3 *c3) {
    make_plane(&planes[2], c0, c1, c3, c0);
    make_plane(&planes[0], eye, c0, c2, eye);
    make_plane(&planes[1], eye, c3, c1, eye);
    make_plane(&planes[4], eye, c1, c0, eye);
    make_plane(&planes[3], eye, c2, c3, eye);
    planes[5].normal.x = -planes[2].normal.x;
    planes[5].normal.y = -planes[2].normal.y;
    planes[5].normal.z = -planes[2].normal.z;
    planes[5].distance = planes[5].normal.x * eye->x + planes[5].normal.y * eye->y + planes[5].normal.z * eye->z;
}

/**
 * Builds a plane from three points.
 *
 * @behavior Sets the normal to the normalized cross product of the middle-to-left and right-to-middle edges, and the distance to the normal's dot product with the first point.
 * @param planeEquation Output plane.
 * @param rightVector First point, a CVector3.
 * @param middleVector Second point, a CVector3.
 * @param leftVector Third point, a CVector3.
 */
void Visdata_BuildPlaneFromPoints(PlaneEquation *planeEquation, void *rightVector, void *middleVector, void *leftVector) {
    CVector3 *point = rightVector;
    CVector3 edgeRightToMiddle;
    CVector3 edgeMiddleToLeft;
    Graphu64_SubtractVectors(&edgeRightToMiddle, middleVector, rightVector);
    Graphu64_SubtractVectors(&edgeMiddleToLeft, leftVector, middleVector);
    Graphu64_CrossVectors(planeEquation, &edgeMiddleToLeft, &edgeRightToMiddle);
    Graphu64_NormalizeVec3(planeEquation);
    planeEquation->distance = (planeEquation->normal.x * point->x)
                                  + (planeEquation->normal.y * point->y)
                                  + (planeEquation->normal.z * point->z);
}

/**
 * Returns the fraction along a segment at which its line meets a plane.
 *
 * @behavior Solves for the fraction from the normal dot products of both ends. When the two are equal it returns g_planeParallelSegmentFraction, 1.0.
 * @param plane Normal x, y, z and distance.
 * @param segmentStart Segment start point.
 * @param segmentEnd Segment end point.
 * @return 0 at the start and 1 at the end; the value is not clamped to that range.
 */
f32 Visdata_GetPlaneSegmentFraction(f32 *plane, f32 *segmentStart, f32 *segmentEnd) {
    f32 x;
    f32 y;
    f32 z;
    f32 dot1;
    f32 dot2;

    x = plane[0];
    y = plane[1];
    z = plane[2];
    dot1 = (x * segmentStart[0]) + (y * segmentStart[1]) + (z * segmentStart[2]);
    dot2 = (x * segmentEnd[0]) + (y * segmentEnd[1]) + (z * segmentEnd[2]);
    if (dot2 == dot1) {
        return g_planeParallelSegmentFraction[0];
    }
    return (plane[3] - dot1) / (dot2 - dot1);
}

/**
 * Returns the signed distance of a point from a plane.
 *
 * @behavior Subtracts the plane distance from the normal dot the point. It writes nothing.
 * @param a Plane as normal x, y, z and distance.
 * @param b Point.
 * @return Positive on the outer side, 0 on the plane, negative on the inner side, in world units for a unit normal.
 */
f32 Visdata_EvaluatePlaneAtPoint(f32 *a, f32 *b) {
    return (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) - a[3];
}

/**
 * Tests whether a point is inside all six planes of a frustum.
 *
 * @behavior Stops at the first plane whose normal dot the point exceeds its distance.
 * @param planes Six planes, each a normal and a distance.
 * @param point Point to test.
 * @return 1 when the point is on or inside every plane, otherwise 0.
 */
s32 Visdata_ContainsPoint(f32 (*planes)[4], f32 *point) {
    s32 i;
    f32 *plane;

    for (i = 0; i < 6; i++) {
        plane = planes[i];
        if (!(plane[0] * point[0] + plane[1] * point[1] + plane[2] * point[2] <= plane[3])) {
            return 0;
        }
    }
    return 1;
}


/**
 * Tests whether each of the six planes has some point on or inside it.
 *
 * @behavior Stops at the first plane with every point outside. Different planes may be satisfied by different points.
 * @param planes Six planes, normal in x, y, z and distance in w.
 * @param n Number of points.
 * @param points Points to test.
 * @return 1 when no plane has all points outside, otherwise 0.
 */
s32 Visdata_TestPointsAgainstFrustum(CQuatern *planes, s32 n, CVector3 *points) {
    s32 i;
    s32 j;
    s32 inside;

    for (i = 0; i < 6; i++) {
        inside = 0;
        for (j = 0; j < n; j++) {
            if (planes[i].x * points[j].x + planes[i].y * points[j].y + planes[i].z * points[j].z <= planes[i].w) {
                inside = 1;
                break;
            }
        }
        if (!inside) {
            return 0;
        }
    }
    return 1;
}

/**
 * Tests points against a frustum while ignoring its far plane.
 *
 * @behavior For every plane except plane 2 it needs at least one point on or inside; it stops at the first plane with none.
 * @param frustum Frustum planes.
 * @param count Number of points.
 * @param points Points to test.
 * @return 1 when the five planes each have a point, otherwise 0.
 */
s32 Visdata_TestPointsAgainstFivePlanes(Frustum *frustum, s32 count, CVector3 *points) {
    s32 p;
    f32 *plane;

    for (p = 0; p < 6; p++) {
        if (p == 2) {
            continue;
        }
        plane = frustum->planes[p];
        if (!Visdata_AnyPointInsidePlane(points, count, plane)) {
            return 0;
        }
    }
    return 1;
}


/**
 * Tests whether an axis aligned box may touch the frustum.
 *
 * @behavior For each plane it takes the box corner furthest to the inner side and stops when even that corner is outside. The test is conservative: a box outside the frustum can still pass.
 * @param planes Six planes, each a normal and a distance.
 * @param boxBounds Minimum x, y, z followed by maximum x, y, z.
 * @return 1 when no plane rejects the box, otherwise 0.
 */
s32 Visdata_TestBoxAgainstFrustum(f32 (*planes)[4], f32 *boxBounds) {
    s32 i;
    s32 inside;
    f32 *plane;
    f32 normalX;
    f32 maximumXProduct;
    f32 normalY;
    f32 normalZ;
    f32 maximumYProduct;
    f32 maximumZProduct;
    f32 x;
    f32 y;
    f32 z;
    f32 sum;

    for (i = 0; i < 6; i++) {
        plane = planes[i];
        normalX = plane[0];
        maximumXProduct = boxBounds[3] * normalX;
        x = boxBounds[0] * normalX;
        if (!(x <= maximumXProduct)) {
            x = maximumXProduct;
        }
        normalY = plane[1];
        y = boxBounds[1] * normalY;
        maximumYProduct = boxBounds[4] * normalY;
        sum = x;
        if (!(y <= maximumYProduct)) {
            y = maximumYProduct;
        }
        sum += y;
        normalZ = plane[2];
        z = boxBounds[2] * normalZ;
        maximumZProduct = boxBounds[5] * normalZ;
        if (!(z <= maximumZProduct)) {
            z = maximumZProduct;
        }
        sum += z;
        inside = sum <= plane[3];
        if (!inside) {
            return 0;
        }
    }
    return 1;
}

/**
 * Tests whether any part of an axis aligned box is on the inner side of a plane.
 *
 * @behavior Compares the box corner furthest to the inner side with the plane distance.
 * @param plane Normal x, y, z and distance.
 * @param boxBounds Minimum x, y, z followed by maximum x, y, z.
 * @return 1 when that corner is on or inside the plane, otherwise 0.
 */
s32 Visdata_TestBoxAgainstPlane(f32 *plane, f32 *boxBounds) {
    f32 normalX;
    f32 maximumXProduct;
    f32 normalY;
    f32 normalZ;
    f32 maximumYProduct;
    f32 maximumZProduct;
    f32 x;
    f32 y;
    f32 z;
    f32 sum;

    normalX = plane[0];
    x = boxBounds[0] * normalX;
    maximumXProduct = boxBounds[3] * normalX;
    if (!(x <= maximumXProduct)) {
        x = maximumXProduct;
    }
    normalY = plane[1];
    y = boxBounds[1] * normalY;
    maximumYProduct = boxBounds[4] * normalY;
    sum = x;
    if (!(y <= maximumYProduct)) {
        y = maximumYProduct;
    }
    sum += y;
    normalZ = plane[2];
    z = boxBounds[2] * normalZ;
    maximumZProduct = boxBounds[5] * normalZ;
    if (!(z <= maximumZProduct)) {
        z = maximumZProduct;
    }
    sum += z;
    if (sum <= plane[3]) {
        return 1;
    }
    return 0;
}

const float g_planeParallelSegmentFraction[1] = {
    1.0f,
};

#if defined(VERSION_EU_X)
char g_creditsBrotherTextFragmentEuX[12] = "BROTHER. BE ";
#endif

#if defined(VERSION_US_REV1)
char g_visdataBytes[12] = "\000\000\000\000GREY THA";
#endif
