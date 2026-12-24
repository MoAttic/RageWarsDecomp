#ifndef LIBULTRA_PFS_PFS_H
#define LIBULTRA_PFS_PFS_H
#include "Common/player_pool_and_inode_cache_views.h"
#include "types.h"
/**
 * One 32 byte note directory entry of a Controller Pak.
 * @behavior A free entry MUST have a zero company code or game code.
 */
typedef struct __OSDir {
    /** Game code of the owner. @behavior MUST identify the game that saved the note. */
    u32 game_code;
    /** Publisher code of the owner. @behavior MUST pair with the game code. */
    u16 company_code;
    /** First page of the note. @behavior MUST head its chain in the inode table. */
    __OSInodeUnit start_page;
    /** Entry state. @behavior MUST record whether the note is complete. */
    u8 status;
    /** Checksum of the note data. @behavior MUST follow one alignment byte. */
    u16 data_sum;
    /** Note extension in pak character codes. @behavior MUST be fixed width. */
    u8 ext_name[4];
    /** Note name in pak character codes. @behavior MUST be fixed width. */
    u8 game_name[16];
} __OSDir;

/**
 * Checks that the pak in the slot is the one that was initialised.
 * @behavior MUST compare the ID block on the pak with the cached one.
 * @param pfs the pak file system
 * @return 0 on a match, otherwise a pak error
 */
extern s32 __osCheckId(OSPfs *pfs);
/**
 * Reads or writes the inode table of one bank.
 * @behavior A write MUST refresh the table checksum.
 * @param pfs the pak file system
 * @param inode table buffer
 * @param flag read or write selector
 * @param bank bank number
 * @return 0 on success, otherwise a pak error
 */
extern s32 Pfs_ReadWriteInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank);
/**
 * Selects the pak bank held in the file system state.
 * @behavior MUST precede block access to that bank.
 * @param pfs the pak file system
 * @return 0 on success, otherwise a pak error
 */
extern s32 Pfs_SelectActiveBank(OSPfs *pfs);
/**
 * Counts the inode slots that refer to one page.
 * @behavior The count MUST stop at 2, which marks a shared page.
 * @param pfs the pak file system
 * @param fpage page to look for
 * @param cache cached bank summary
 * @return the reference count, or a pak error
 */
extern s32 corrupted(OSPfs *pfs, __OSInodeUnit fpage, __OSInodeCache *cache);
extern s32 __osCheckPackId(OSPfs*pfs, __OSPackId*temp);
extern s32 __osRepairPackId(OSPfs*pfs, __OSPackId*badid, __OSPackId*newid);
#endif
