#include "Engine/Cache/heap.h"

/* HEAP.CPP */

/**
 * Claims an allocation whose data starts at a caller-chosen address inside the arena's free space.
 *
 * @behavior Walks the address-ordered free list to the block whose free span should hold the address. When the 0x20-byte header and rounded data fit that span, writes a new block there, gives it the trailing space, leaves the leading space with the old block, removes the old block from the free list if it keeps none, and links the new block into the physical chain.
 * @param arena Heap record holding the free-list head at 0x8 and tail at 0xC.
 * @param requestedAddress Wanted data address; SHOULD be 16-byte aligned.
 * @param requestedBytes Wanted data size in bytes; with the header it is rounded up to 16.
 * @return requestedAddress, or 0 when the list is empty or the span cannot hold the block.
 * @hazard The address alignment is not checked, so a misaligned address yields a misaligned block chain.
 * @note The search stops at the first free block whose successor is at or above the address, so it relies on the free list being in address order.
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
        freeSpanStart = containingBlock + ((HeapArenaBlock *)(containingBlock))->offset;
        freeSpanEnd = freeSpanStart + ((HeapArenaBlock *)(containingBlock))->size;
        allocationHeader = requestedAddress - sizeof(HeapArenaBlock);
        allocationEnd = allocationHeader + alignedBlockBytes;
        if ((u32) allocationHeader >= (u32) freeSpanStart) {
            if ((u32) freeSpanEnd >= (u32) allocationEnd) {
                s32 trailingFreeBytes = freeSpanEnd - allocationEnd;
                ((HeapArenaBlock *)(allocationHeader))->offset = alignedBlockBytes;
                ((HeapArenaBlock *)(allocationHeader))->size = trailingFreeBytes;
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
                leadingFreeBytes = allocationHeader - (containingBlock + ((HeapArenaBlock *)(containingBlock))->offset);
                ((HeapArenaBlock *)(containingBlock))->size = leadingFreeBytes;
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
 * Releases every block above an arena's anchor block, merging all their space into the anchor.
 *
 * @behavior Until the anchor has no physical successor, absorbs that successor whether or not it is allocated. An anchor with no free space is first put on the free list; its free size then grows by the successor's used and free bytes, the successor leaves the physical chain, and a successor that had free space leaves the free list.
 * @param arena Heap record whose anchor (first physical block) MUST be valid.
 * @hazard Every pointer into an absorbed block becomes invalid.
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
 * Initializes a first-fit heap over a memory range.
 *
 * @behavior Records the start and the unrounded end of the range. It writes one block at the first 16-byte boundary, marked as using only its 0x20-byte header, with the rest of the range rounded down to 16 bytes as free space, and makes it the first block and, if it has free space, the whole free list.
 * @param heap Heap record to fill.
 * @param start First byte of the range.
 * @param size Size of the range in bytes; MUST leave at least 0x20 bytes after alignment.
 * @hazard A smaller range underflows the unsigned free size and writes a header past the range.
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

/**
 * Gets the block header at a byte offset from another block header.
 *
 * @behavior Computes the address only; it neither reads nor writes memory.
 * @param block Block to measure from.
 * @param skipBytes Distance in bytes.
 * @return The header pointer at block plus skipBytes.
 */
static inline HeapAllocationBlock *Heap_BlockAfter(HeapAllocationBlock *block, s32 skipBytes) {
    return (HeapAllocationBlock *)((char *)block + skipBytes);
}

/**
 * Allocates from the first free block that fits, placing the data at the bottom of its free space.
 *
 * @behavior Walks the free list from its head. In the first block with enough free bytes it writes a new block right after the used part, gives it the remaining free space and the old block's place in the free list, removes the old block from that list and links the new block after it in address order.
 * @param heap Heap whose free-list head and tail are walked and updated.
 * @param request Data bytes wanted; with the 0x20-byte header it is rounded up to 16.
 * @return The new block's data pointer, or 0 when no free span is large enough.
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
 * Allocates from the last free block that fits, placing the data at the top of its free space.
 *
 * @behavior Walks the free list from its tail. In the first block with enough free bytes it carves the new block off the end of the free span, shrinks that span, removes the old block from the free list when the span is used up, and links the new block after it in address order.
 * @param heap Heap whose free-list head and tail are walked and updated.
 * @param request Data bytes wanted; with the 0x20-byte header it is rounded up to 16.
 * @return The new block's data pointer, or 0 when no free span is large enough.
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
 * Frees a heap allocation by merging its block into the physical predecessor.
 *
 * @behavior A predecessor with no free space is first put on the free list: after the freed block's free-list predecessor, else after the nearest earlier block with free space, else at the head. Its free size grows by the freed block's used and free bytes, the freed block leaves the physical chain, and a freed block that had free space leaves the free list.
 * @param arena Heap record holding the free-list head and tail.
 * @param dataToFree Data pointer returned by an allocation from this heap; MUST NOT be null or already freed.
 * @return The predecessor's free bytes after the merge, less 0x20: the largest data size it can now hold.
 * @hazard The pointer is not validated; a stale or foreign pointer corrupts both block lists.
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
 * Reports the total and the largest free space of a heap.
 *
 * @behavior Zeroes both outputs, then walks the free list from its head, adding each block's free bytes to the total and keeping the maximum.
 * @param arena Heap record holding the free-list head.
 * @param totalBytesOut Receives the sum of the free spans in bytes.
 * @param largestBlockBytesOut Receives the largest free span in bytes.
 * @note Each span still has to hold the 0x20-byte header of an allocation.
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
