#ifndef GSKY_SKY_DRAWLENSFLARE_H
#define GSKY_SKY_DRAWLENSFLARE_H
struct GameplayCamera;
void Gsky_DrawObjectFlares(struct GameplayCamera *view);
struct LensFlareEffectState;
void Sky_InitializeLensFlareState(struct LensFlareEffectState *effectState);
#endif
