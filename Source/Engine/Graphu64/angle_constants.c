#include "types.h"

/* Periods and signed limits in the order used by the two angle routines. */
f32 g_wrappedDifferenceUpperPeriod = 6.2831855f;
f32 g_wrappedDifferenceAndApproachConstants[2] = { 6.2831855f, -3.1415927f };
f32 g_boundedApproachStepConstants[2] = { 6.2831855f, 3.1415927f };
f32 g_wrappedApproachStep = 6.2831855f;
