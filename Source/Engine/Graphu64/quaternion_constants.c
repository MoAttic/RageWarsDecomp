#include "types.h"

/* Matrix conversion and interpolation use separate copies of the unit scales. */
f32 g_quaternionMatrixUnitScale = 1.0f / 65536.0f;
f32 g_quaternionInterpolationUnitScale = 1.0f / 65536.0f;
f32 g_matrixAndSlerpUnitConstants[2] = { 1.0f, 1.0f };
f32 g_quaternionInterpolationThresholdConstants = 0.70710677f;
f32 k_quaternionInterpolationThresholdConstantsTail = 1.0f;
f32 g_quaternionSlerpUnitScale = 1.0f;

/* Random direction generation centers each component and scales its range. */
f32 g_randomDirectionNormalizeScale = 1.0f;
f32 g_inputDirectionNormalizeScale[2] = { 1.0f, 0.0001f };
f32 g_randomDirectionPairNormalizeConstants[2] = { 1.0f, 1.0f };
f32 g_randomDirectionYRangeConstants = 10000.0f;
f32 k_randomDirectionYRangeConstantsTail = 0.0001f;
f32 g_randomDirectionRotationNormalizeConstants[2] = { 1.0f, 1.0f };
f32 g_randomDirectionZRangeConstants = 10000.0f;
f32 k_randomDirectionZRangeConstantsTail = 0.0001f;
f32 g_quaternionNormalizeConstants[2] = { 1.0f, 1.0f };

f32 g_quaternionIdentityW = 1.0f;
f32 g_quaternionDirectionUnitScale = 1.0f;
f32 g_quaternionOppositeDirectionThreshold = 0.99999f;
f32 g_quaternionParallelDirectionThreshold = 0.99999f;
f32 g_quaternionAxisNormalizeScale = 1.0f;
f32 g_quaternionHalfAngleScale = 0.5f;
