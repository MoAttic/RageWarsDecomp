#include "Engine/Cache/heap.h"

/* HEAP.CPP */

/**
 * Claims an allocation at a requested address.
 *
 * @behavior Finds the free block whose free space holds the requested address and splits it: the bytes before the allocation stay with that block, the allocation gets its own header with the rest of the free space after it, and the physical chain is relinked. A block left with no free space leaves the free list. Fails when the free space is too small or none contains the address.
 * @param arena Arena that holds the free list.
 * @param requestedAddress Data address wanted.
 * @param requestedBytes Number of data bytes wanted.
 * @return The requested address, or 0 when it cannot be claimed.
 */
s32 Heap_AllocateAtAddress(s8 *arena, void *requestedAddress, s32 requestedBytes) {
    s32 alignedBlockBytes;
    s32 leadingFreeBytes;
    u32 followingFreeAddress;
    u32 unlinkSuccessorAddress;
    u32 candidateNextAddress;
    u32 replacementTailAddress;
    void *nextPhysicalBlock;
    void *previousFreeBlock;
    void *allocationEnd;
    void *freeSpanEnd;
    void *freeSpanStart;
    void *firstFreeBlock;
    void *allocationHeader;
    void *containingBlock;
    alignedBlockBytes = (requestedBytes + 47) & ~0xF;
    firstFreeBlock = ((struct HeapArena_Heap *)(arena))->head;
    if (firstFreeBlock != NULL) {
        containingBlock = firstFreeBlock;
        while ((u32) ((HeapArenaBlock *)(containingBlock))->next != 0) {
            candidateNextAddress = (u32) ((HeapArenaBlock *)(containingBlock))->next;
            if (candidateNextAddress >= (u32) requestedAddress) {
                break;
            }
            containingBlock = (void *) candidateNextAddress;
        }
        freeSpanStart = containingBlock + ((struct RegionAllocatedBlockSizeView *)(containingBlock))->value;
        freeSpanEnd = freeSpanStart + ((struct RegionFreeBlockSizeView *)(containingBlock))->value;
        allocationHeader = requestedAddress - sizeof(HeapArenaBlock);
        allocationEnd = allocationHeader + alignedBlockBytes;
        if ((u32) allocationHeader >= (u32) freeSpanStart) {
            if ((u32) freeSpanEnd >= (u32) allocationEnd) {
                s32 trailingFreeBytes = freeSpanEnd - allocationEnd;
                ((struct RegionAllocatedBlockSizeView *)(allocationHeader))->value = alignedBlockBytes;
                ((struct RegionFreeBlockSizeView *)(allocationHeader))->value = trailingFreeBytes;
                if (trailingFreeBytes != 0) {
                    ((HeapArenaBlock *)(requestedAddress))[-1].prev = containingBlock;
                    followingFreeAddress = (u32) ((HeapArenaBlock *)(containingBlock))->next;
                    ((HeapArenaBlock *)(allocationHeader))->next = (HeapArenaBlock *) followingFreeAddress;
                    if ((u32) ((HeapArenaBlock *)(containingBlock))->next != 0) {
                        *(void **) followingFreeAddress = allocationHeader;
                    }
                    ((HeapArenaBlock *)(containingBlock))->next = (HeapArenaBlock *) allocationHeader;
                    if (((struct HeapArena_Heap *)(arena))->tail == containingBlock) {
                        ((struct HeapArena_Heap *)(arena))->tail = allocationHeader;
                    }
                } else {
                    ((HeapArenaBlock *)(requestedAddress))[-1].prev = NULL;
                    ((HeapArenaBlock *)(allocationHeader))->next = NULL;
                }
                leadingFreeBytes = allocationHeader - (containingBlock + ((struct RegionAllocatedBlockSizeView *)(containingBlock))->value);
                ((struct RegionFreeBlockSizeView *)(containingBlock))->value = leadingFreeBytes;
                if (leadingFreeBytes == 0) {
                    previousFreeBlock = ((HeapArenaBlock *)(containingBlock))->prev;
                    if (previousFreeBlock != NULL) {
                        ((HeapArenaBlock *)(previousFreeBlock))->next = ((HeapArenaBlock *)(containingBlock))->next;
                    }
                    unlinkSuccessorAddress = (u32) ((HeapArenaBlock *)(containingBlock))->next;
                    if (unlinkSuccessorAddress != 0) {
                        *(void **) unlinkSuccessorAddress = ((HeapArenaBlock *)(containingBlock))->prev;
                    }
                    if (((struct HeapArena_Heap *)(arena))->head == containingBlock) {
                        ((struct HeapArena_Heap *)(arena))->head = ((HeapArenaBlock *)(containingBlock))->next;
                    }
                    if (((struct HeapArena_Heap *)(arena))->tail == containingBlock) {
                        replacementTailAddress = (u32) ((HeapArenaBlock *)(containingBlock))->next;
                        if (replacementTailAddress == 0) {
                            replacementTailAddress = (u32) ((HeapArenaBlock *)(containingBlock))->prev;
                        }
                        ((struct HeapArena_Heap *)(arena))->tail = (void *) replacementTailAddress;
                    }
                    ((HeapArenaBlock *)(containingBlock))->prev = NULL;
                    ((HeapArenaBlock *)(containingBlock))->next = NULL;
                }
                ((HeapArenaBlock *)(allocationHeader))->prev_phys = containingBlock;
                nextPhysicalBlock = ((HeapArenaBlock *)(containingBlock))->next_phys;
                ((HeapArenaBlock *)(allocationHeader))->next_phys = nextPhysicalBlock;
                if (((HeapArenaBlock *)(containingBlock))->next_phys != NULL) {
                    ((HeapArenaBlock *)(nextPhysicalBlock))->prev_phys = allocationHeader;
                }
                ((HeapArenaBlock *)(containingBlock))->next_phys = allocationHeader;
                return (s32) requestedAddress;
            }
        }
    }
    return 0;
}

/**
 * Merges every block that physically follows an arena's anchor block into its predecessor.
 *
 * @behavior Works like Heap_FreeAllocation, which absorbs one block. For each following block it first puts an empty predecessor on the free list, then grows the predecessor by the block's header and size, unlinks the block from the physical chain and, when it was free, from the free list.
 * @param arena Arena whose anchor block is followed by the blocks to merge.
 */
void Heap_CoalesceEmptyPhysicalBlocks(HeapArena_Heap *arena)
{
    HeapArenaBlock *block;
    HeapArenaBlock *header;
    HeapArenaBlock *other;
    HeapArenaBlock *scan;
    HeapArenaBlock *next;

    while (arena->anchor->next_phys != 0) {
        header = arena->anchor->next_phys;
        block = header->prev_phys;
        if (block->size == 0) {
            other = header->prev;
            if (other != 0) {
                block->prev = other;
            } else {
                scan = block;
                while (scan != 0) {
                    if (scan->size != 0) {
                        break;
                    }
                    scan = scan->prev_phys;
                }
                if (scan != 0) {
                    block->prev = scan;
                } else {
                    goto insert_head;
                }
                other = scan;
            }
            next = other->next;
            block->next = next;
            if (other->next != 0) {
                next->prev = block;
            }
            other->next = block;
            if (arena->tail == other) {
                arena->tail = block;
            }
            goto merge;
            insert_head:
            block->next = arena->head;
            if (arena->head != 0) {
                arena->head->prev = block;
            } else {
                arena->tail = block;
            }
            arena->head = block;
        }

        merge:
        block->size += header->offset + header->size;
        if (header->next_phys != 0) {
            header->next_phys->prev_phys = header->prev_phys;
        }
        header->prev_phys->next_phys = header->next_phys;

        if (header->size != 0) {
            if (header->prev != 0) {
                header->prev->next = header->next;
            }
            if (header->next != 0) {
                header->next->prev = header->prev;
            }
            if (arena->tail == header) {
                arena->tail = header->prev;
            }
        }
    }
}

/**
 * Initialises a heap over a memory range.
 *
 * @behavior Records the start and the unrounded end of the range, places one free block at the first 16-byte boundary covering the rest rounded down to 16 bytes less a 0x20-byte header, and points the free list at that block when it has room.
 * @param heap Heap record to fill.
 * @param start First byte of the range.
 * @param size Size of the range in bytes.
 */
void Heap_InitializeArena(struct Heap *heap, char *start, s32 size) {
    struct HeapAllocationBlock *block;

    heap->start = start;
    heap->end = start + size;
    block = (struct HeapAllocationBlock *) (((u32) start + 15) & ~15);
    size -= (char *) block - start;
    size &= ~15;
    block->nextFree = 0;
    block->prevFree = 0;
    block->next = 0;
    block->prev = 0;
    block->size = 32;
    block->free = size - 32;
    heap->first = block;
    if (block->free != 0) {
        heap->last = block;
        heap->free = block;
    } else {
        heap->last = 0;
        heap->free = 0;
    }
}

/* Returns the block that starts `skipBytes` after the start of `block`. */
static inline HeapAllocationBlock *Heap_BlockAfter(HeapAllocationBlock *block, s32 skipBytes) {
    return (HeapAllocationBlock *)((char *)block + skipBytes);
}

/**
 * Allocates from the bottom of a heap's free space.
 *
 * @behavior Searches the free list from its head for the first block with enough free space. The request plus the header is rounded up to 16 bytes, and a new block placed after the found block's used part takes that size and inherits the remaining free space in the free list, replacing the found block. The found block leaves the free list and the new block is linked after it in address order.
 * @param heap Heap with a free list.
 * @param request Number of data bytes wanted.
 * @return The data pointer, or 0 when nothing fits.
 */
void *Heap_AllocateFromFront(HeapFreeBlockList *heap, s32 request) {
    HeapAllocationBlock *block;
    HeapAllocationBlock *split;
    u32 size;

    size = (request + 47) & ~0xF;
    for (block = heap->head; block != 0; block = block->nextFree) {
        if (block->free >= size) {
            split = Heap_BlockAfter(block, block->size);
            split->size = size;
            split->free = block->free - size;
            if (split->free != 0) {
                split->prevFree = block;
                split->nextFree = block->nextFree;
                if (block->nextFree != 0) {
                    split->nextFree->prevFree = split;
                }
                block->nextFree = split;
                if (heap->tail == block) {
                    heap->tail = split;
                }
            } else {
                split->prevFree = 0;
                split->nextFree = 0;
            }
            block->free = 0;
            if (block->prevFree != 0) {
                block->prevFree->nextFree = block->nextFree;
            }
            if (block->nextFree != 0) {
                block->nextFree->prevFree = block->prevFree;
            }
            if (heap->head == block) {
                heap->head = block->nextFree;
            }
            if (heap->tail == block) {
                heap->tail = block->nextFree != 0 ? block->nextFree : block->prevFree;
            }
            block->prevFree = 0;
            block->nextFree = 0;
            split->prev = block;
            split->next = block->next;
            if (block->next != 0) {
                split->next->prev = split;
            }
            block->next = split;
            return split->data;
        }
    }
    return 0;
}

/**
 * Allocates from the top of a heap's free space.
 *
 * @behavior Searches the free list from its tail for the first block with enough free space. The request plus the header is rounded up to 16 bytes and carved from the end of that block's free space. The found block leaves the free list once its free space is used up, and the new block is linked after it in address order.
 * @param heap Heap with a free list.
 * @param request Number of data bytes wanted.
 * @return The data pointer, or 0 when nothing fits.
 */
void *Heap_AllocateFromBack(HeapFreeBlockList *heap, s32 request)
{
    HeapAllocationBlock *block;
    HeapAllocationBlock *split;
    u32 size;

    size = (request + 47) & ~0xF;
    for (block = heap->tail; block != 0; block = block->prevFree) {
        if (block->free >= size) {
            { u8 *cursor = (u8 *)block; cursor += block->size; cursor += block->free; cursor -= size; split = (HeapAllocationBlock *)cursor; }
            split->size = size;
            split->free = 0;
            block->free -= size;
            split->nextFree = 0;
            split->prevFree = 0;
            if (block->free == 0) {
                if (block->prevFree != 0) {
                    block->prevFree->nextFree = block->nextFree;
                }
                if (block->nextFree != 0) {
                    block->nextFree->prevFree = block->prevFree;
                }
                if (heap->head == block) {
                    heap->head = block->nextFree;
                }
                if (heap->tail == block) {
                    heap->tail = block->nextFree != 0 ? block->nextFree : block->prevFree;
                }
                block->prevFree = 0;
                block->nextFree = 0;
            }
            split->prev = block;
            split->next = block->next;
            if (block->next != 0) {
                split->next->prev = split;
            }
            block->next = split;
            return split->data;
        }
    }
    return 0;
}

/**
 * Frees an allocation of an arena.
 *
 * @behavior Joins the allocation's block to its physical predecessor. A predecessor with no free space is first put on the free list, after the nearest earlier block that has free space or at the head. The predecessor grows by the block's header and size, the block leaves the physical chain, and a block that had free space leaves the free list too.
 * @param arena Arena that holds the allocation.
 * @param dataToFree Data pointer returned by an allocation.
 * @return The data size of the merged block.
 */
s32 Heap_FreeAllocation(HeapArenaBlockList *arena, char *dataToFree) {
    HeapArenaBlock *block;
    HeapArenaBlock *header;
    HeapArenaBlock *other;
    HeapArenaBlock *scan;
    u32 next;

    header = (HeapArenaBlock *)(dataToFree - sizeof(HeapArenaBlock));
    block = header->prev_phys;
    if (block->size == 0) {
        other = header->prev;
        if (other != 0) {
            block->prev = other;
        } else {
            scan = block;
            while (scan != 0) {
                if (scan->size != 0) {
                    break;
                }
                scan = scan->prev_phys;
            }
            if (scan != 0) {
                block->prev = scan;
            } else {
                goto insert_head;
            }
            other = scan;
        }
        next = (u32)other->next;
        block->next = (HeapArenaBlock *)next;
        if (other->next != 0) {
            *(HeapArenaBlock **)next = block;
        }
        other->next = block;
        if (arena->tail == other) {
            arena->tail = block;
        }
        goto merge;
        insert_head:
        block->next = arena->head;
        if (arena->head != 0) {
            arena->head->prev = block;
        } else {
            arena->tail = block;
        }
        arena->head = block;
    }

    merge:
    block->size += header->offset + header->size;
    if (header->next_phys != 0) {
        header->next_phys->prev_phys = header->prev_phys;
    }
    header->prev_phys->next_phys = header->next_phys;

    if (header->size != 0) {
        if (header->prev != 0) {
            header->prev->next = header->next;
        }
        if (header->next != 0) {
            header->next->prev = header->prev;
        }
        if (arena->tail == header) {
            arena->tail = header->prev;
        }
    }
    return block->size - 32;
}

/**
 * Totals the free list of an arena.
 *
 * @behavior Walks the free list from its head, adds up the size of every block and keeps the largest one.
 * @param arena Arena that holds the free list.
 * @param totalBytesOut Receives the sum of the block sizes.
 * @param largestBlockBytesOut Receives the largest block size.
 */
void Heap_GetFreeByteCounts(HeapArenaBlockList *arena, s32 *totalBytesOut, u32 *largestBlockBytesOut) {
    u32 previousLargestBytes;
    u32 largestBytes;
    void *freeBlockCursor;

    *totalBytesOut = 0;
    *largestBlockBytesOut = 0;
    freeBlockCursor = arena->head;
    if (freeBlockCursor != 0) {
        do {
            *totalBytesOut += (u32)((HeapArenaBlock *)freeBlockCursor)->size;
            largestBytes = (u32)((HeapArenaBlock *)freeBlockCursor)->size;
            previousLargestBytes = *largestBlockBytesOut;
            if (largestBytes < previousLargestBytes) {
                largestBytes = previousLargestBytes;
            }
            *largestBlockBytesOut = largestBytes;
            freeBlockCursor = ((HeapArenaBlock *)freeBlockCursor)->next;
        } while (freeBlockCursor != 0);
    }
}
