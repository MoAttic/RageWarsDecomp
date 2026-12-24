#include "Common/weapon_special_fire.h"
#include "Common/weapon_screen_message_operations.h"
#include "Weaponshake/weaponshake.h"

/**
 * Advances one axis of a view shake, letting it oscillate and die out.
 * @behavior Raises m_LastShake to value and m_Amp to twice m_LastShake, resetting m_Angle first when m_Amp is 0.
 *    Decays value and m_LastShake. Mode 1 advances m_Angle by the amplitude and decays m_Amp at the active rate;
 *    mode 0 only decays m_Amp at the idle rate.
 * @param state Shake axis to update. MUST NOT be null.
 * @return 1 when m_Amp is 0 after the update, otherwise 0.
 * @note value and m_LastShake are passed a rate already multiplied by frame time, so it is applied twice.
 */
u32 Weapon_UpdateShakeAxis(CShakeAxis *state) {
    f32 scale;
    f32 step;

    if (state->value > state->m_LastShake) {
        state->m_LastShake = state->value;
    }
    if (state->m_Amp == 0.0f) {
        state->m_Angle = g_weaponShakeInitialAngle;
    }
    if (state->m_Amp < state->m_LastShake + state->m_LastShake) {
        state->m_Amp = state->m_LastShake + state->m_LastShake;
    }

    step = g_frameElapsedTime;
    scale = g_weaponShakeAngleRate;
    state->value = Graphu64_DecayToZero(state->value, step * scale);
    state->m_LastShake = Graphu64_DecayToZero(state->m_LastShake, g_frameElapsedTime * scale);

    switch (state->mode) {
    case 1:
        if (state->m_Amp > 0.0f) {
            state->m_Angle += (state->m_Amp + state->m_Amp) * (g_frameElapsedTime * scale);
            state->m_Amp = Graphu64_DecayToZero(state->m_Amp, g_weaponShakeActiveDecay);
        }
        break;
    case 0:
        if (state->m_Amp > 0.0f) {
            state->m_Amp = Graphu64_DecayToZero(state->m_Amp, g_weaponShakeIdleDecay);
        }
        break;
    }

    return state->m_Amp == 0.0f;
}
