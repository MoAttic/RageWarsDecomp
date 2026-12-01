#include "Engine/session.h"
#include "System/engine_data_source.h"

EngineSchedulerState g_schedulerState = {
    0.0f, 0.0f, 0.0f, 0.0f, 262144.0f, 1, 0, (void *)&g_schedulerStateBuffer,
    2048, 0, 0, 1, 1, 0, 0
};
