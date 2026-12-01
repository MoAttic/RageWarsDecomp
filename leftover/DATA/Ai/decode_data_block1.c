#if defined(VERSION_EU)

















































































#include "Ai/Cteamselect/cteamselect_initteamchoices.h"












typedef struct CWeapon_t {
    s8 m_bHolding;
    s8 m_nWeaponSlot;
} CWeapon;


struct TeamWeaponPlayer {
    u8 pad0[((char *)&((Player *)0)->weaponSlots - (char *)0)];
    CWeapon m_WeaponList[22];
    s16 m_CurrentWeapon;
};

DecodeEncodedWordsBlock1Layout k_decodeFragment = {
    { 0.09f, 0.05f, 0.5f },
    { 0x30000000, 0x00010000, 0x00050000, 0x00040000, 0x000C0000, 0x00080000, 0x000A0000, 0x00020000, 0x00030000 },
    { 3e+01f, 48.0f, 1.3e+02f },
};
#endif
