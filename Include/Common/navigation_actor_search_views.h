#ifndef COMMON_NAVIGATION_ACTOR_SEARCH_VIEWS_H
#define COMMON_NAVIGATION_ACTOR_SEARCH_VIEWS_H
#include <Pr/abi.h>
#include "Common/audio_callbacks.h"
#include "Common/vector4f.h"
#include "Common/sharedplayer.h"
#include "Common/aiprofile.h"
#include "Common/actor_definition.h"
#include "Engine/control.h"
#include "Common/runtime_declarations.h"
#include "Common/argb_color.h"
#include "Pr/ultratypes.h"
#include "Pr/rcp.h"
#include "Pr/os_thread.h"
#include "Pr/os_message.h"
#include "Pr/os_exception.h"
#include "Pr/os_tlb.h"
#include "Pr/os_pi.h"
#include "Pr/os_vi.h"
#include "Pr/os_ai.h"
#include "Pr/os_time.h"
#include "Pr/os_cont.h"
#include "Pr/os_pfs.h"
#include "Pr/os_gbpak.h"
#include "Pr/os_voice.h"
#include "Pr/os_cache.h"
#include "Pr/os_debug.h"
#include "Pr/os_system.h"
#include "Pr/os_eeprom.h"
#include "Pr/os_flash.h"
#include "Pr/os_host.h"
#include "Pr/os_convert.h"
#include "Pr/os_rdp.h"
#include "Pr/os_motor.h"
#include "Pr/os_libc.h"
#include "Pr/region.h"
#include "Pr/rmon.h"
#include "Pr/sptask.h"
#include "Pr/mbi.h"
#include "Pr/libaudio.h"
#include "Pr/gu.h"
#include "Pr/ramrom.h"
#include "Pr/sp.h"
#include "Pr/ucode.h"
#include "Pr/ultraerror.h"
#include "Pr/ultralog.h"
#include "Common/multiplayeroptions.h"
#include "Common/loadout.h"
#include "Common/virtual_pager.h"
#include "Common/group.h"
#include "Common/object_instance_transform_and_render_views.h"
#include "Common/manager.h"
#include "Common/cartridgereadworker.h"
#include "Common/audio_voice_slots.h"
#include "Common/soundvoicepool.h"
#include "Common/lightdata.h"
#include "Common/geometry_blend_and_instance_views.h"
#include "Common/mtx.h"
#include "Common/packed_callback_symbols.h"
#include "Common/colorentry.h"
#include "Common/worldsortentry.h"
#include "Common/results.h"
#include "Common/round_session.h"
#include "Common/menu_screen_elements.h"
#include "Common/hud_effects.h"
#include "Common/albank_s.h"
#include "Common/sequence_timing.h"
#include "Common/alparam_s.h"
#include "Common/audio_effect_chain.h"
#include "Common/packed_callback_symbols.h"
#include "Common/osviscale.h"
#include "Common/ctx.h"
#include "Common/audio_loaddecodedsamples.h"
#include "Common/cheatcode.h"
#include "Common/note_state.h"
#include "Common/frontend_video_mode.h"
#include "Common/archive_chunk_images.h"
#include "Common/texture.h"
#include "Common/label.h"
#include "Common/player_join_requests.h"
#include "Common/characterselectionroot.h"
#include "types.h"
#include "Common/level_actor.h"
#include "Menu/optionscene.h"
#include "Common/weapon_unlock_presets.h"
#include "Common/resultsoptionsscreen.h"
#include "Common/match_settings.h"
#include "Common/menu_model_preview.h"
#include "Common/player_item_inventory.h"
#include "Common/objb.h"
#include "types.h"
#include "Ai/source.h"
#include "Common/packed_callback_symbols.h"
#include "Common/packed_callback_symbols.h"
#include "Common/navigation_node_and_route_views.h"




extern float g_pickupCategoryNodeCost;


























extern float g_navigationNodeTickCostScale;







extern float g_linkedActorNodeDefaultCost;





extern s32 Weapon_PickRandomArmedWeapon(void *player);
/**
 * A character definition as weapon selection reads it.
 * @behavior Selection MUST take one of the three slot groups.
 */
typedef struct WeaponSelectionDefinition {
    /** Common definition header. @behavior MUST describe a character. */
    ActorDefinitionHeader header;
    /** Words weapon selection does not read. @behavior Selection MUST NOT depend on them. */
    s32 wordsBeforeAmmoGroups[29];
    /** Preferred weapon slots, three groups of eight. @behavior A negative entry MUST be skipped. */
    s32 ammoGroups[3][8]; /* 0x8C */
} WeaponSelectionDefinition;

struct PlayerWeaponsGetAmmoCapacity;
/**
 * A player as the ammo capacity lookup sees it.
 * @behavior The lookup MUST use the character definition unless a match uses profile bonuses.
 */
struct PlayerWeaponsGetAmmoCapacity {
    /** The player. @behavior Its definition MUST be a character definition. */
    Player record;
};
typedef struct PlayerWeaponsGetAmmoCapacity PlayerWeaponsGetAmmoCapacity;

struct PlayerViewRenderListNode;
/**
 * A listed player as first person weapon drawing sees it.
 * @behavior Drawing MUST match the player camera against the view.
 */
struct PlayerViewRenderListNode {
    /** The player. @behavior Its link MUST lead to the next listed player. */
    Player record;
};
typedef struct PlayerViewRenderListNode PlayerViewRenderListNode;

struct PlayerViewListNode;
/**
 * A listed player as third person drawing sees it.
 * @behavior Drawing MUST skip the player whose camera is the view.
 */
struct PlayerViewListNode {
    /** The player. @behavior Its link MUST lead to the next listed player. */
    Player record;
};
typedef struct PlayerViewListNode PlayerViewListNode;

struct Node_Weapons_EndRound;
/**
 * A listed player as the round end sees it.
 * @behavior The round end MUST flag every listed player.
 */
struct Node_Weapons_EndRound {
    /** The player. @behavior Its profile MUST be non null. */
    Player record;
};
typedef struct Node_Weapons_EndRound Node_Weapons_EndRound;

struct PlayerTimeScaleListNode;
/**
 * A listed player as the time scale broadcast sees it.
 * @behavior The broadcast MUST reach every listed player.
 */
struct PlayerTimeScaleListNode {
    /** The player. @behavior Its damage cooldown word MUST receive the factor. */
    Player record;
};
typedef struct PlayerTimeScaleListNode PlayerTimeScaleListNode;

struct PlayerPositionListNode;
/**
 * A listed player as the nearest player search sees it.
 * @behavior The search MUST compare squared distances.
 */
struct PlayerPositionListNode {
    /** The player. @behavior Its position MUST be current. */
    Player record;
};
typedef struct PlayerPositionListNode PlayerPositionListNode;

struct StickInput;
/**
 * A controller profile as the stick readers see it.
 * @behavior Readers MUST take the stick position from the previous sample bytes.
 */
struct StickInput {
    /** The controller profile. @behavior MUST belong to the reading player. */
    ControllerProfile profile;
};
typedef struct StickInput StickInput;

struct StickPlayer;
/**
 * A player as the four way stick lookup sees it.
 * @behavior The lookup MUST read the stick through the player controller.
 */
struct StickPlayer {
    /** The player. @behavior Its controller MUST be non null. */
    Player record;
};
typedef struct StickPlayer StickPlayer;
#endif
