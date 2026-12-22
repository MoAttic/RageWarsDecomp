/* Fact-only constants at linker fill slots, bytes as the reference ROM holds them (TASK-56). */

#if defined(VERSION_DE) || defined(VERSION_US)
unsigned char g_actorApproachRadiusMargin[4] = { 0x42, 0x4C, 0xCC, 0xCC };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_audioEnvelopeSourceAssertText[4] = { 0x45, 0x58, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_barrelApproachClearance[4] = { 0x42, 0x4C, 0xCC, 0xCC };
#endif
#if defined(VERSION_DE) || defined(VERSION_US)
unsigned char g_barrelInitialBestTargetDistance[4] = { 0x7F, 0x7F, 0xFF, 0xFF };
#endif
#if defined(VERSION_DE)
unsigned char g_characterPortraitRecords[20] = { 0x00, 0x00, 0x00, 0x23, 0x3E, 0x0F, 0x5C, 0x29, 0x3E, 0x0F, 0x5C, 0x29, 0x3E, 0x0F, 0x5C, 0x29, 0x3E, 0x0F, 0x5C, 0x29 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_effectContributionInitialScale[8] = { 0x43, 0x7F, 0x00, 0x00, 0x43, 0x7F, 0x00, 0x00 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_formatUppercaseHexDigits[20] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x00, 0x00, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_frontendActiveVideoModeIndex[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
#endif
#if defined(VERSION_DE)
unsigned char g_hudSpriteHorizontalOffsets[4] = { 0xC2, 0xEC, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_menuModelPreviewLighting[32] = { 0x96, 0x96, 0x96, 0x00, 0x96, 0x96, 0x96, 0x00, 0xC8, 0xC8, 0xC8, 0x00, 0xC8, 0xC8, 0xC8, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4F, 0x4E, 0x5F, 0x43, 0x48, 0x41, 0x52, 0x47 };
#endif
#if defined(VERSION_DE)
unsigned char g_playerAimMarkerDepth[4] = { 0x40, 0x40, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterANumberXOffset[4] = { 0x40, 0xC0, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterANumberYOffset[4] = { 0x40, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterBNumberXOffset[4] = { 0x40, 0xC0, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterBNumberYOffset[4] = { 0x40, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterCNumberXOffset[4] = { 0x40, 0xC0, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoCounterCNumberYOffset[4] = { 0x40, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoNumberOffsetAlternate[4] = { 0x41, 0x20, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoNumberOffsetStandard[4] = { 0xC1, 0x10, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoNumberScaleAlternate[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerAmmoNumberScaleStandard[4] = { 0x3F, 0x66, 0x66, 0x66 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_playerOutOfBoundsAndMarkerHeightConstants[4] = { 0x45, 0xA0, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerPrimaryLightForwardOffset[4] = { 0x43, 0x4C, 0xCC, 0xCC };
#endif
#if defined(VERSION_US)
unsigned char g_playerPrimaryLightRadius[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerRangeLightFlickerInterval[4] = { 0x42, 0x8C, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerRangeLightRadius[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerRangeLightRapidFlickerInterval[4] = { 0x41, 0xA0, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_playerRideBumpThreshold[4] = { 0x43, 0xC8, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_playerSecondaryLightForwardOffset[4] = { 0x44, 0x19, 0x99, 0x99 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_playerSurfaceAudioBaseLevel[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_playerSurfaceAudioHeightScale[4] = { 0x3A, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_playerSurfaceAudioHeightThreshold[4] = { 0x44, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US_REV1)
unsigned char g_profileQuantityFormat[8] = { 0x25, 0x30, 0x32, 0x64, 0x00, 0x00, 0x00, 0x00 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_trackSplineOutputBounds[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_US)
unsigned char g_uiFrameCounter[8] = { 0x00, 0x00, 0x00, 0x00, 0x50, 0x41, 0x43, 0x54 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char k_actionFadeStrengthScale[4] = { 0x41, 0x08, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US)
unsigned char k_barrelTargetAimOffsets[8] = { 0x42, 0x4C, 0xCC, 0xCC, 0x40, 0x49, 0x0F, 0xDB };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char k_breakableDamageScale[4] = { 0x3C, 0x01, 0x02, 0x04 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char k_turretInitialSpeeds[8] = { 0xBF, 0xC9, 0x0F, 0xDC, 0xBF, 0xC9, 0x0F, 0xDC };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char k_turretStateTimeout[4] = { 0x44, 0x28, 0xC0, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char k_xmathAtanQuadrantOffsets[16] = { 0x00, 0x00, 0x00, 0x00, 0x40, 0x49, 0x0F, 0xDB, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x49, 0x0F, 0xDB };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_menuDefaultEventWord[4] = { 0x3F, 0x80, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_menuTimeTickScale[8] = { 0x40, 0x8F, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US) || defined(VERSION_US_REV1)
unsigned char g_sinePolynomialCoefficients[8] = { 0x3F, 0xF0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
#endif
#if defined(VERSION_DE) || defined(VERSION_US)
unsigned char g_frontendMenuModelFlag[4] = { 0x00, 0x00, 0x00, 0x01 };
#endif
#if defined(VERSION_DE)
unsigned char k_hudSpriteHorizontalOffsetsTrailingFloatWords[12] = { 0x42, 0x94, 0x00, 0x00, 0x42, 0x94, 0x00, 0x00, 0xC2, 0xEC, 0x00, 0x00 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_overlaysOneConstantsFloatConstantWords_usrev1_C7788[8] = { 0x43, 0xC0, 0x00, 0x00, 0x3F, 0xC9, 0x0F, 0xDC };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_overlayOneHalfScaleFloats_usrev1_C7EE4[12] = { 0x44, 0x80, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0x00 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_overlaysNineConstantsConstantWords_usrev1_E1CE4[12] = { 0x00, 0x43, 0xC6, 0xE4, 0x00, 0x43, 0xC6, 0xD4, 0x00, 0x43, 0xC7, 0x04 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_FrontendEncodedWordsBlock_usrev1_E2654[12] = { 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x08 };
#endif
#if defined(VERSION_DE)
unsigned char g_geometryMaterialLightDirection[16] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0xC9, 0x0F, 0xDB };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_geometryMaterialLightDirection[16] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0xB5, 0x2A, 0xB7, 0x3D, 0x9C, 0xE1, 0xDE };
#endif
#if defined(VERSION_DE)
unsigned char g_uiFrameCounter[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_uiFrameCounter[8] = { 0x00, 0x00, 0x00, 0x00, 0x20, 0x62, 0x6F, 0x72 };
#endif
#if defined(VERSION_DE)
unsigned char g_frontendKeyEntries[4] = { 0x00, 0x00, 0x00, 0x90 };
#endif
#if defined(VERSION_DE)
unsigned char g_profileQuantityStaleFormatText_de_DEEE4[8] = { 0x00, 0x00, 0x00, 0x00, 0x25, 0x33, 0x64, 0x00 };
#endif
#if defined(VERSION_US_REV1)
unsigned char g_trackCameraInterpolationUnitConstants_usrev1_E175C[4] = { 0x3F, 0x80, 0x00, 0x00 };
unsigned char k_initialDataFloatConstantWords[4] = { 0x42, 0xF0, 0x00, 0x00 };
#endif
