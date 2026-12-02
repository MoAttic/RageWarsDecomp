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

unsigned int k_cteamselectFragment[2] = {
    0x00000000, 0x2129FFFF,
};
#endif
