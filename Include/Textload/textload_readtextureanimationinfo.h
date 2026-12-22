#ifndef TEXTLOAD_TEXTLOAD_READTEXTUREANIMATIONINFO_H
#define TEXTLOAD_TEXTLOAD_READTEXTUREANIMATIONINFO_H
struct Shared_AnimInfo;
void Textload_ReadTextureAnimationInfo(s32 **textureResource, struct Shared_AnimInfo *animInfo);

extern const char s_textureText[];

void Textload_LocateTextureResource(s32 *resourcePair, s32 sectionIndex);

s32 **Textload_RequestTextureVariation(s32 *resource, s32 variation);
#endif
