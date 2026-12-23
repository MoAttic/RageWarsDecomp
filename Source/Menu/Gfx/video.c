#include "Common/texture.h"
#include "Menu/Gfx/video.h"

/**
 * Blinks the video output forever, as a fatal error signal, unless bypassed.
 * @param bypass value 5 skips the blink and returns.
 * @behavior Returns at once for a bypass of 5. For any other value it never returns and toggles the video blanking in a steady rhythm.
 */
void Gfx_BlinkVideoUnlessBypassed(s32 bypass) {
    s32 i = 0;

    while (bypass != 5) {
        s32 bit = i & 0x100000;

        i++;
        osViBlack(bit != 0);
    }
}
