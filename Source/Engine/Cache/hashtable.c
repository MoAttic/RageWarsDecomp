#include "Common/packed_callback_symbols.h"
#include "Audio/hashtable.h"
#include "Engine/Cache/heap.h"

/* HASHTABLE.CPP */

/**
 * Creates the address hash table.
 *
 * @behavior Rounds the requested capacity up to a power of two, allocates twice that many 16-byte slots from the runtime heap, keeps the half size, slot count and both index masks in globals, and clears every slot, numbering each with its index.
 * @param capacity Requested number of home buckets.
 */
void HashTable_InitializeResourceTable(s32 capacity)
{
    s32 bits = 0;
    s32 top = 0;
    s32 i;
    s32 half;
    u32 n;

    for (i = 0; i < 32; i++) {
        s32 bit = 1 << i;
        if (capacity & bit) {
            bits++;
            top = i;
        }
    }
    if (bits != 1) {
        top++;
    }
    half = 1 << top;
    g_resourceHashSlotCount = half * 2;
    g_resourceHashBucketCount = half;
    g_resourceHashEvenIndexMask = g_resourceHashSlotCount - 2;
    g_resourceHashIndexMask = g_resourceHashSlotCount - 1;
    g_resourceHashBuckets = Heap_AllocateFromFront(&g_runtimeHeap, half << 5);
    for (n = 0; n < g_resourceHashSlotCount; n++) {
        g_resourceHashBuckets[n].value = 0;
        g_resourceHashBuckets[n].key = 0;
        g_resourceHashBuckets[n].next = 0;
        g_resourceHashBuckets[n].index = n;
    }
}

typedef struct Shared_HashLink Shared_HashLink;

struct Shared_HashLink {
    u32 key[3];
    Shared_HashLink *next;
};

/**
 * Stores a resource request under its key.
 *
 * @behavior The key hashes to a home bucket. An empty home bucket takes the entry. Otherwise the chain from that bucket is walked and either replaces the value of a matching key or appends a node taken from the next free odd-indexed bucket.
 * @param key Resource key.
 * @param value Resource request stored under the key.
 */
void HashTable_SetResourceByKey(u32 key, struct ResourceLoadRequest *value) {
 CacheHashEntry *entry = g_resourceHashBuckets + (((key<<5)^(key>>1)^(key>>9)^(key>>17)) & g_resourceHashEvenIndexMask);
 CacheHashEntry *tail;
 CacheHashEntry *slot;
 s32 index;
 if (entry->value == 0) {entry->key=key;entry->value=value;return;}
 tail=entry;
 for (;;) {
  if (entry->key==key) {entry->value=value;return;}
  entry=tail->next;
  if (!entry) break;
  tail=entry;
 }
 index=tail->index|1;
 while (g_resourceHashBuckets[index].value != 0) {index+=2; index &= g_resourceHashIndexMask;}
 slot=(CacheHashEntry *)((index << 4) + (u32)g_resourceHashBuckets);
 slot->key=key;slot->value=value;tail->next=slot;
}

/**
 * Removes a resource request from the address hash table.
 *
 * @behavior Finds the entry for the key along the chain of its home bucket. When a successor exists the successor's contents move into the entry and the successor slot is the one cleared, and the previous entry's link is set to the surviving entry. The cleared slot has its value, key and next link zeroed. A missing key changes nothing.
 * @param resourceKey Key to remove.
 */
void HashTable_RemoveResourceByKey(s32 resourceKey) {
    s32 key;
    CacheHashEntry *preservedEntry;
    CacheHashEntry *successorEntry;
    CacheHashEntry *previousEntry;
    CacheHashEntry *entryToClear;

    key = resourceKey;
    entryToClear = g_resourceHashBuckets + (((key << 5) ^ ((u32)key >> 1) ^
        ((u32)key >> 9) ^ ((u32)key >> 17)) &
        g_resourceHashEvenIndexMask);
    previousEntry = 0;
    if (entryToClear->key != key) {
        loop:
        previousEntry = entryToClear;
        entryToClear = entryToClear->next;
        if (entryToClear != 0) {
            if (entryToClear->key == key) {
                goto found;
            }
            goto loop;
        }
    } else {
        found:
        if (entryToClear != 0) {
            successorEntry = entryToClear->next;
            if (successorEntry != 0) {
                entryToClear->value = successorEntry->value;
                entryToClear->key = successorEntry->key;
                entryToClear->next = successorEntry->next;
                preservedEntry = entryToClear;
                entryToClear = successorEntry;
                successorEntry = preservedEntry;
            }
            if (previousEntry != 0) {
                previousEntry->next = successorEntry;
            }
            entryToClear->value = 0;
            entryToClear->key = 0;
            entryToClear->next = 0;
        }
    }
}

/**
 * Rounds a value up to a power of two.
 *
 * @behavior Locates the highest set bit and returns that bit's value, or the next bit up unless exactly one bit is set.
 * @param mask Value to round.
 * @return The power of two.
 */
s32 HashTable_RoundCapacityToPowerOfTwo(s32 mask) {
    s32 bitCount;
    s32 highestBit;
    s32 bit;

    bitCount = 0;
    highestBit = 0;
    bit = 0;
    do {
        if (mask & (u32)(1 << bit)) {
            bitCount += 1;
            highestBit = bit;
        }
        bit += 1;
    } while (bit < 32);
    if (bitCount != 1) {
        highestBit += 1;
    }
    return 1 << highestBit;
}

/**
 * Measures the longest collision chain of the resource hash table.
 *
 * @behavior Walks the chain of each home bucket and keeps the longest length, which the function does not return. It then clears the table initialized flag when it was set.
 */
void HashTable_GetMaximumResourceChainLength(void) {
    s32 maximumChainLength;
    s32 scanCount;
    u32 i;
    u32 j;
    u32 limit;
    Shared_HashLink *chainEntry;
    Shared_HashLink *buckets;

    maximumChainLength = 0;
    i = maximumChainLength;
    limit = g_resourceHashBucketCount;
    if (limit != 0) {
        scanCount = limit;
        do {
            i += 1;
        } while (i < (u32)scanCount);
    }
    j = 0;
    if (g_resourceHashBucketCount != 0) {
        buckets = (Shared_HashLink *)g_resourceHashBuckets;
        do {
            chainEntry = &buckets[j];
            scanCount = 0;
            if (chainEntry != 0) {
                do {
                    chainEntry = chainEntry->next;
                    scanCount += 1;
                } while (chainEntry != 0);
            }
            if (scanCount < maximumChainLength) {
                scanCount = maximumChainLength;
            }
            j += 1;
            maximumChainLength = scanCount;
        } while (j < g_resourceHashBucketCount);
    }
    if (g_resourceHashInitialized != 0) {
        g_resourceHashInitialized = 0;
    }
}
