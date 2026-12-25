#ifndef AI_DEVICES_PLAYERMATRIX_PLAYERMATRIX_H
#define AI_DEVICES_PLAYERMATRIX_PLAYERMATRIX_H
extern void PlayerMatrix_UpdateOpeningDelay(void *object, void *state);
extern void PlayerMatrix_RequestOpen(struct LevelActor *actor, int *motionFlags);
extern void PlayerMatrix_RequestClose(struct LevelActor *actor, int *motionFlags);
extern void PlayerMatrix_ActivateMotion(struct LevelActor *actor);
extern void PlayerMatrix_DeactivateMotion(struct LevelActor *actor);
#endif
