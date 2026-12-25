#include "Engine/Cache/heap.h"

/* HEAP.CPP */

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
 * Claims an allocation whose data starts at a caller-chosen address inside the heap's free space.
 *
 * @behavior Walks the address-ordered free list to the block whose free span should hold the address. When the 0x20-byte header and rounded data fit that span, writes a new block there, gives it the trailing space, leaves the leading space with the old block, removes the old block from the free list if it keeps none, and links the new block into the physical chain.
 * @param arena The struct Heap to claim from, typed as bytes by its callers' header.
 * @param requestedAddress Wanted data address; SHOULD be 16-byte aligned.
 * @param requestedBytes Wanted data size in bytes; with the header it is rounded up to 16.
 * @return requestedAddress, or 0 when the list is empty or the span cannot hold the block.
 * @hazard The address alignment is not checked, so a misaligned address yields a misaligned block chain.
 * @note The search stops at the first free block whose successor is at or above the address, so it relies on the free list being in address order.
 */
s32 Heap_AllocateAtAddress(s8 *arena, void *requestedAddress, s32 requestedBytes) {
    struct Heap *heap = (struct Heap *)arena;
    s32 alignedBlockBytes;
    s32 leadingFreeBytes;
    HeapAllocationBlock *followingFree;
    HeapAllocationBlock *unlinkSuccessor;
    HeapAllocationBlock *candidateNext;
    HeapAllocationBlock *replacementTail;
    HeapAllocationBlock *nextPhysicalBlock;
    HeapAllocationBlock *previousFreeBlock;
    char *allocationEnd;
    char *freeSpanEnd;
    char *freeSpanStart;
    HeapAllocationBlock *firstFreeBlock;
    HeapAllocationBlock *allocation;
    HeapAllocationBlock *containingBlock;

    alignedBlockBytes = (requestedBytes + 47) & ~0xF;
    firstFreeBlock = heap->head;
    if (firstFreeBlock != NULL) {
        containingBlock = firstFreeBlock;
        while (containingBlock->nextFree != 0) {
            candidateNext = containingBlock->nextFree;
            if ((u32) candidateNext >= (u32) requestedAddress) {
                break;
            }
            containingBlock = candidateNext;
        }
        freeSpanStart = (char *) Heap_BlockAfter(containingBlock, containingBlock->size);
        freeSpanEnd = freeSpanStart + containingBlock->free;
        allocation = (HeapAllocationBlock *) requestedAddress - 1;
        allocationEnd = (char *) allocation + alignedBlockBytes;
        if ((u32) allocation >= (u32) freeSpanStart) {
            if ((u32) freeSpanEnd >= (u32) allocationEnd) {
                s32 trailingFreeBytes = freeSpanEnd - allocationEnd;
                allocation->size = alignedBlockBytes;
                allocation->free = trailingFreeBytes;
                if (trailingFreeBytes != 0) {
                    ((HeapAllocationBlock *) requestedAddress)[-1].prevFree = containingBlock;
                    followingFree = containingBlock->nextFree;
                    allocation->nextFree = followingFree;
                    if (containingBlock->nextFree != 0) {
                        followingFree->prevFree = allocation;
                    }
                    containingBlock->nextFree = allocation;
                    if (heap->tail == containingBlock) {
                        heap->tail = allocation;
                    }
                } else {
                    ((HeapAllocationBlock *) requestedAddress)[-1].prevFree = NULL;
                    allocation->nextFree = NULL;
                }
                leadingFreeBytes = (char *) allocation - (char *) Heap_BlockAfter(containingBlock, containingBlock->size);
                containingBlock->free = leadingFreeBytes;
                if (leadingFreeBytes == 0) {
                    previousFreeBlock = containingBlock->prevFree;
                    if (previousFreeBlock != NULL) {
                        previousFreeBlock->nextFree = containingBlock->nextFree;
                    }
                    unlinkSuccessor = containingBlock->nextFree;
                    if (unlinkSuccessor != 0) {
                        unlinkSuccessor->prevFree = containingBlock->prevFree;
                    }
                    if (heap->head == containingBlock) {
                        heap->head = containingBlock->nextFree;
                    }
                    if (heap->tail == containingBlock) {
                        replacementTail = containingBlock->nextFree;
                        if (replacementTail == 0) {
                            replacementTail = containingBlock->prevFree;
                        }
                        heap->tail = replacementTail;
                    }
                    containingBlock->prevFree = NULL;
                    containingBlock->nextFree = NULL;
                }
                allocation->prev = containingBlock;
                nextPhysicalBlock = containingBlock->next;
                allocation->next = nextPhysicalBlock;
                if (containingBlock->next != NULL) {
                    nextPhysicalBlock->prev = allocation;
                }
                containingBlock->next = allocation;
                return (s32) requestedAddress;
            }
        }
    }
    return 0;
}

/**
 * Releases every block above a heap's first block, merging all their space into it.
 *
 * @behavior Until the first block has no physical successor, absorbs that successor whether or not it is allocated. A first block with no free space is first put on the free list; its free size then grows by the successor's used and free bytes, the successor leaves the physical chain, and a successor that had free space leaves the free list.
 * @param heap Heap whose first physical block MUST be valid.
 * @hazard Every pointer into an absorbed block becomes invalid.
 */
void Heap_CoalesceEmptyPhysicalBlocks(struct Heap *heap)
{
    HeapAllocationBlock *block;
    HeapAllocationBlock *header;
    HeapAllocationBlock *other;
    HeapAllocationBlock *scan;
    HeapAllocationBlock *next;

    while (heap->first->next != 0) {
        header = heap->first->next;
        block = header->prev;
        if (block->free == 0) {
            other = header->prevFree;
            if (other != 0) {
                block->prevFree = other;
            } else {
                scan = block;
                while (scan != 0) {
                    if (scan->free != 0) {
                        break;
                    }
                    scan = scan->prev;
                }
                if (scan != 0) {
                    block->prevFree = scan;
                } else {
                    goto insert_head;
                }
                other = scan;
            }
            next = other->nextFree;
            block->nextFree = next;
            if (other->nextFree != 0) {
                next->prevFree = block;
            }
            other->nextFree = block;
            if (heap->tail == other) {
                heap->tail = block;
            }
            goto merge;
            insert_head:
            block->nextFree = heap->head;
            if (heap->head != 0) {
                heap->head->prevFree = block;
            } else {
                heap->tail = block;
            }
            heap->head = block;
        }

        merge:
        block->free += header->size + header->free;
        if (header->next != 0) {
            header->next->prev = header->prev;
        }
        header->prev->next = header->next;

        if (header->free != 0) {
            if (header->prevFree != 0) {
                header->prevFree->nextFree = header->nextFree;
            }
            if (header->nextFree != 0) {
                header->nextFree->prevFree = header->prevFree;
            }
            if (heap->tail == header) {
                heap->tail = header->prevFree;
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
        heap->tail = block;
        heap->head = block;
    } else {
        heap->tail = 0;
        heap->head = 0;
    }
}

/**
 * Allocates from the first free block that fits, placing the data at the bottom of its free space.
 *
 * @behavior Walks the free list from its head. In the first block with enough free bytes it writes a new block right after the used part, gives it the remaining free space and the old block's place in the free list, removes the old block from that list and links the new block after it in address order.
 * @param heap Heap whose free-list head and tail are walked and updated.
 * @param request Data bytes wanted; with the 0x20-byte header it is rounded up to 16.
 * @return The new block's data pointer, or 0 when no free span is large enough.
 */
void *Heap_AllocateFromFront(struct Heap *heap, s32 request) {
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
void *Heap_AllocateFromBack(struct Heap *heap, s32 request)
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
 * @param heap Heap whose free-list head and tail are updated.
 * @param dataToFree Data pointer returned by an allocation from this heap; MUST NOT be null or already freed.
 * @return The predecessor's free bytes after the merge, less 0x20: the largest data size it can now hold.
 * @hazard The pointer is not validated; a stale or foreign pointer corrupts both block lists.
 */
s32 Heap_FreeAllocation(struct Heap *heap, char *dataToFree) {
    HeapAllocationBlock *block;
    HeapAllocationBlock *header;
    HeapAllocationBlock *other;
    HeapAllocationBlock *scan;
    HeapAllocationBlock *next;

    header = (HeapAllocationBlock *)dataToFree - 1;
    block = header->prev;
    if (block->free == 0) {
        other = header->prevFree;
        if (other != 0) {
            block->prevFree = other;
        } else {
            scan = block;
            while (scan != 0) {
                if (scan->free != 0) {
                    break;
                }
                scan = scan->prev;
            }
            if (scan != 0) {
                block->prevFree = scan;
            } else {
                goto insert_head;
            }
            other = scan;
        }
        next = other->nextFree;
        block->nextFree = next;
        if (other->nextFree != 0) {
            next->prevFree = block;
        }
        other->nextFree = block;
        if (heap->tail == other) {
            heap->tail = block;
        }
        goto merge;
        insert_head:
        block->nextFree = heap->head;
        if (heap->head != 0) {
            heap->head->prevFree = block;
        } else {
            heap->tail = block;
        }
        heap->head = block;
    }

    merge:
    block->free += header->size + header->free;
    if (header->next != 0) {
        header->next->prev = header->prev;
    }
    header->prev->next = header->next;

    if (header->free != 0) {
        if (header->prevFree != 0) {
            header->prevFree->nextFree = header->nextFree;
        }
        if (header->nextFree != 0) {
            header->nextFree->prevFree = header->prevFree;
        }
        if (heap->tail == header) {
            heap->tail = header->prevFree;
        }
    }
    return block->free - 32;
}

/**
 * Reports the total and the largest free space of a heap.
 *
 * @behavior Zeroes both outputs, then walks the free list from its head, adding each block's free bytes to the total and keeping the maximum.
 * @param heap Heap whose free list is walked.
 * @param totalBytesOut Receives the sum of the free spans in bytes.
 * @param largestBlockBytesOut Receives the largest free span in bytes.
 * @note Each span still has to hold the 0x20-byte header of an allocation.
 */
void Heap_GetFreeByteCounts(struct Heap *heap, s32 *totalBytesOut, u32 *largestBlockBytesOut) {
    u32 previousLargestBytes;
    u32 largestBytes;
    HeapAllocationBlock *freeBlockCursor;

    *totalBytesOut = 0;
    *largestBlockBytesOut = 0;
    freeBlockCursor = heap->head;
    if (freeBlockCursor != 0) {
        do {
            *totalBytesOut += (u32)freeBlockCursor->free;
            largestBytes = (u32)freeBlockCursor->free;
            previousLargestBytes = *largestBlockBytesOut;
            if (largestBytes < previousLargestBytes) {
                largestBytes = previousLargestBytes;
            }
            *largestBlockBytesOut = largestBytes;
            freeBlockCursor = freeBlockCursor->nextFree;
        } while (freeBlockCursor != 0);
    }
}
