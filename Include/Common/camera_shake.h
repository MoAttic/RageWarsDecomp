#ifndef COMMON_CAMERA_SHAKE_H
#define COMMON_CAMERA_SHAKE_H
#include "types.h"
#include "Common/vector.h"

typedef struct CShakeAxis_t CShakeAxis;
/**
 * @behavior Holds one 0x14-byte shake waveform with its mode, value, last shake, amplitude and angle, embedded once per axis in each shake.
 */
struct CShakeAxis_t {
    s32 mode;
    f32 value;
    f32 m_LastShake;
    f32 m_Amp;
    f32 m_Angle;
};

struct CShake_t;
typedef struct CShake_t CShake;

/**
 * @behavior Represents one camera shake with a link to the next shake, a world position, a radius and an x, y and z waveform.
 */
struct CShake_t {
    s32 m_pLast;
    CShake *next;
    CVector3 m_vPos;
    f32 m_Radius;
    CShakeAxis x;
    CShakeAxis y;
    CShakeAxis z;
};
#endif
