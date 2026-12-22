#include "types.h"

const float g_weaponSlotXOffsetVector[4] __attribute__((aligned(4))) = { 3.0f, 0.0f, 0.0f, 0.0f };

#if defined(VERSION_US_REV1)
#include "Ai/Weapon/weapon.h"
#include "Common/shared_particleinstance.h"
#include "Gfxdata/audio_decodeframe_data.h"
#include "WeaponStateTables/weapon_state_tables.h"
#include "Data/WeaponSpinCallbacks/weapon_spin_and_side_yaw_callback_addresses.h"
#include "Resources/weapon_slot_behavior_words.h"
#include "Data/WeaponSpinCallbacks/weapon_spin_and_side_yaw_callback_addresses.h"
#include "Data/Ovl1G/weapon_update_callback_addresses.h"
#include "Data/Ovl1G/weapon_update_callback_addresses.h"
#include "Frontend/frontend_data_address_symbols.h"
#include "MenuLabelSlots/menu_label_slots.h"
#include "Data/WeaponEventTranslation/weaponai_initializeswitchandrequestidle_data.h"

extern char addrLow_Weapon_TranslateEventSixByPitch[];

/* Pickup and weapon code use WeaponInfo. The particle search walks
 * the same records as two lists of three ammo requirements. */
typedef union WeaponDefinition {
    struct {
        u8 *resource;
        u16 model;
        u16 icon;
        s16 capacity;
        s16 slots[5];
        u32 flags;
        f32 chargeRate;
        f32 angle;
        u16 *human[3];
        u16 *computer[3];
        f32 extent[3];
        f32 scopeBounds[4];
        void *animation;
        void *enter;
        void *update;
    } definition;
    WeaponInfo info;
    struct ParticleKindEntrySets particles;
} WeaponDefinition;

typedef char WeaponDefinitionSizeCheck[sizeof(WeaponDefinition) == 96 ? 1 : -1];

WeaponDefinition g_weaponDefinitions[22] = {
    {{
        &g_backdropTextLines[132], 1219, 3000, 0, { -1, -1, -1, -1, 0 },
        3, 0.0f, 0.0f,
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.alternateTrigger, 0, g_weapon_EaseSpinAndUpdateFeedbackEntry
    }},
    {{
        &g_backdropTextLines[136], 1235, 0xFFFF, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[140], 1236, 0xFFFF, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[144], 1220, 3001, 0, { -1, -1, 760, 761, 0 },
        3, 0.0f, 0.8726646900177002f,
        { g_weaponAmmoRequirementPairs[0], g_weaponAmmoRequirementPairs[2], 0 },
        { g_weaponAmmoRequirementPairs[0], g_weaponAmmoRequirementPairs[2], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.animatedFire, 0, g_weaponNoOperationCallbackAddress
    }},
    {{
        &g_backdropTextLines[148], 1221, 3002, 3203, { -1, -1, 730, 730, 0 },
        35, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[4], g_weaponAmmoRequirementPairs[6], 0 },
        { g_weaponAmmoRequirementPairs[62], g_weaponAmmoRequirementPairs[64], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[152], 1222, 3003, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 1.047197699546814f,
        { g_weaponAmmoRequirementPairs[8], g_weaponAmmoRequirementPairs[10], 0 },
        { g_weaponAmmoRequirementPairs[66], g_weaponAmmoRequirementPairs[68], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.ammoCost, 0, 0
    }},
    {{
        &g_backdropTextLines[156], 1223, 3004, 0, { -1, -1, 730, 730, 0 },
        7, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[12], g_weaponAmmoRequirementPairs[14], 0 },
        { g_weaponAmmoRequirementPairs[70], g_weaponAmmoRequirementPairs[72], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.alternateAmmo, 0, 0
    }},
    {{
        &g_backdropTextLines[160], 1224, 3005, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[16], g_weaponAmmoRequirementPairs[18], 0 },
        { g_weaponAmmoRequirementPairs[74], g_weaponAmmoRequirementPairs[76], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[164], 1225, 3006, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[20], 0, 0 },
        { g_weaponAmmoRequirementPairs[78], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &k_weaponResourceBehaviorPointers, g_Weapon_ApplyScaledSideYawAddress, g_Weaponai_DecaySpinAndActivateEffectAddress
    }},
    {{
        &g_backdropTextLines[168], 1226, 3007, 3203, { -1, -1, 730, 730, 0 },
        39, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[22], g_weaponAmmoRequirementPairs[24], 0 },
        { g_weaponAmmoRequirementPairs[80], g_weaponAmmoRequirementPairs[82], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[172], 1227, 3008, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[26], g_weaponAmmoRequirementPairs[28], 0 },
        { g_weaponAmmoRequirementPairs[84], g_weaponAmmoRequirementPairs[86], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[176], 1228, 3009, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[30], g_weaponAmmoRequirementPairs[32], 0 },
        { g_weaponAmmoRequirementPairs[88], g_weaponAmmoRequirementPairs[90], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.heldFire, 0, 0
    }},
    {{
        &g_backdropTextLines[180], 1229, 3010, 0, { -1, -1, -1, -1, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[34], g_weaponAmmoRequirementPairs[36], 0 },
        { g_weaponAmmoRequirementPairs[92], g_weaponAmmoRequirementPairs[94], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.alternateFire, 0, 0
    }},
    {{
        &g_backdropTextLines[184], 1230, 3011, 0, { -1, -1, 730, 730, 0 },
        7, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[38], 0, 0 },
        { g_weaponAmmoRequirementPairs[96], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.forceMarker, 0, 0
    }},
    {{
        &g_backdropTextLines[188], 1231, 3012, 0, { -1, -1, -1, -1, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[40], 0, 0 },
        { g_weaponAmmoRequirementPairs[98], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.specialFire, 0, 0
    }},
    {{
        &g_backdropTextLines[192], 1232, 3013, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[42], g_weaponAmmoRequirementPairs[44], 0 },
        { g_weaponAmmoRequirementPairs[100], g_weaponAmmoRequirementPairs[102], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.toggleFire, g_weapon_ApplySideDependentYawEntry, g_weaponSettleSpinToAnimationSectorEntry
    }},
    {{
        &g_backdropTextLines[196], 1233, 3014, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[46], g_weaponAmmoRequirementPairs[48], 0 },
        { g_weaponAmmoRequirementPairs[104], g_weaponAmmoRequirementPairs[106], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponSpinFireStateTable, 0, g_weapon_EaseSpinAndUpdateFeedbackEntry
    }},
    {{
        &g_backdropTextLines[200], 1234, 3015, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[50], g_weaponAmmoRequirementPairs[52], 0 },
        { g_weaponAmmoRequirementPairs[108], g_weaponAmmoRequirementPairs[110], 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponStateScripts.chargedAlternate, addrLow_Weapon_TranslateEventSixByPitch, 0
    }},
    {{
        &g_backdropTextLines[204], 1237, 3016, 0, { -1, -1, 710, 711, 0 },
        3, 4.0f, 0.7853982448577881f,
        { g_weaponAmmoRequirementPairs[54], 0, 0 },
        { g_weaponAmmoRequirementPairs[112], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[208], 1238, 3017, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[114], 0, 0 },
        { g_weaponAmmoRequirementPairs[56], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[212], 1239, 3018, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[60], 0, 0 },
        { g_weaponAmmoRequirementPairs[118], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
    {{
        &g_backdropTextLines[220], 1241, 3020, 0, { -1, -1, 730, 730, 0 },
        3, 0.0f, 0.0f,
        { g_weaponAmmoRequirementPairs[58], 0, 0 },
        { g_weaponAmmoRequirementPairs[116], 0, 0 },
        { 6.0f, 7.0f, 10.0f }, { 0.0f, 0.0f, 1.0f, 1.0f },
        &g_weaponFireStateCallbackTable, 0, 0
    }},
};

struct ParticleKindEntrySets *g_weaponInfoByType[22] = {
    &g_weaponDefinitions[0].particles,
    &g_weaponDefinitions[3].particles,
    &g_weaponDefinitions[4].particles,
    &g_weaponDefinitions[5].particles,
    &g_weaponDefinitions[6].particles,
    &g_weaponDefinitions[7].particles,
    &g_weaponDefinitions[8].particles,
    &g_weaponDefinitions[9].particles,
    &g_weaponDefinitions[10].particles,
    &g_weaponDefinitions[11].particles,
    &g_weaponDefinitions[12].particles,
    &g_weaponDefinitions[13].particles,
    &g_weaponDefinitions[14].particles,
    &g_weaponDefinitions[15].particles,
    &g_weaponDefinitions[16].particles,
    &g_weaponDefinitions[17].particles,
    &g_weaponDefinitions[1].particles,
    &g_weaponDefinitions[2].particles,
    &g_weaponDefinitions[18].particles,
    &g_weaponDefinitions[19].particles,
    &g_weaponDefinitions[20].particles,
    &g_weaponDefinitions[21].particles,
};

struct {
    u32 previousReserved;
    s16 ammoClassIconIds[8];
    void * indexedValues[7];
    s32 indexedSentinel;
    s32 cameraModes[3];
    void * cameraCallback;
} g_weaponAmmoClassIconAndCameraModeRecord __attribute__((aligned(4))) = {
    0x0,
    { 3050, 3051, 3052, -1, 3053, 3054, 3055, 3056 },
    { (void *)&g_itemLabelSlots, &g_itemLabelSlots[1], &g_itemLabelSlots[2], &g_itemLabelSlots[3], &g_itemLabelSlots[4],
    &g_itemLabelSlots[5], &g_itemLabelSlots[6] },
    -1,
    { 1, 1, 0 },
    (void *)&g_Gsky_FloorSurfaceNoOpAddress
};
typedef char g_weaponAmmoClassIconAndCameraModeRecordSizeCheck[
    (sizeof(g_weaponAmmoClassIconAndCameraModeRecord) == 68) ? 1 : -1];
#endif
