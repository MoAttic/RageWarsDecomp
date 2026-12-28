#ifndef PARTICLE_PARTICLE_RELEASEOWNERLISTONEEFFECTS_H
#define PARTICLE_PARTICLE_RELEASEOWNERLISTONEEFFECTS_H
struct EffectSystem;
s32 Particle_CountOwnerListOneEffects(struct EffectSystem *effectSystem, void *ownerAddress);
void Particle_ReleaseOwnerListOneEffects(struct EffectSystem *effectSystem, void *ownerAddress);
void Particle_ReleaseOwnerListTwoEffects(struct EffectSystem *effectSystem, void *ownerAddress);
struct EffectSystem;
int Particle_GetLastSpawnedEffect(struct EffectSystem *effectSystem);

#endif
