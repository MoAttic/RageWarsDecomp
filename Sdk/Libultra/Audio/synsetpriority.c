#include "../../Include/VOICE_START_AND_PARAMETER_UPDATE_VIEWS.H"

/** Store the supplied priority in the voice. */
void alSynSetPriority(ALSynth *unused, ALVoice *object, s16 value) {
    object->priority = value;
}

