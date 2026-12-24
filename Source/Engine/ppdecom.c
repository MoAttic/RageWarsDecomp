#include "Common/packed_callback_symbols.h"
#include "LIBC.H"
#include "Render/particle_spawninterpolatedtrail.h"
#include "LibgultraInferred/RNC_UNPACKMETHOD2.H"
#include "Libgultra/RNC_UNPACKMETHOD1.H"
#include "Engine/Cache/cache_allocresourceblock.h"
#include "Engine/ppdecom.h"

/* CRESOURCE_UNPACKREQUEST.CPP */


/**
 * Dispatch callback that unpacks a loaded resource request on the load worker.
 *
 * @behavior Passes the request handle to Ppdecom_UnpackResource without retaining an uncompressed source, which may allocate a new block and release the loaded one. The result is discarded.
 * @param argument Dispatch argument, unused.
 * @param request Resource handle of the loaded request, carried as an integer.
 */
void CResource_UnpackRequest(s32 argument, s32 request)
{
    Ppdecom_UnpackResource(request, 0);
}

/* PPDECOM_UNPACKRESOURCE.CPP */

/**
 * Unpacks or copies a loaded resource into a new block and installs it in its handle.
 *
 * @behavior A payload that starts with the RNC magic is decoded with method 1 or 2 into a new block of its decoded byte count. Another payload is copied byte for byte into a new block, or left untouched when retainUncompressed is nonzero. Except in that last case the handle is replaced through Cache_ReplaceResourceBlock, which releases the old node.
 * @param handle Resource handle, pointing at the loaded payload.
 * @param retainUncompressed Nonzero allocates the decoded block pinned and keeps an uncompressed payload as is.
 * @return 1 on success, 0 when no block could be allocated.
 * @hazard When the allocation fails the handle is still replaced, with a null block, so the loaded payload is released and the handle MUST NOT be dereferenced.
 * @note An RNC method other than 1 or 2 decodes nothing, yet the new block is installed and 1 is returned.
 */
s32 Ppdecom_UnpackResource(void **handle, s32 retainUncompressed) {
    s32 succeeded;
    u8 compressionMethod;
    void **block;
    ResourcePayloadSize *sourceBlock;
    RncHeader *packedHeader;
    ResourcePayloadSize *copySourceBlock;
    sourceBlock = *handle;
    packedHeader = sourceBlock->payload;
    if ((packedHeader->magicAndMethod & ~0xFF) == 0x524E4300) {
        if (retainUncompressed != 0) {
            block = Cache_AllocatePinnedResourceBlock(0, (s32) handle, packedHeader->decodedByteCount);
        } else {
            block = Cache_AllocResourceBlock(0, handle, packedHeader->decodedByteCount);
        }
        if (block != NULL) {
            compressionMethod = packedHeader->magicAndMethod; /* the method: low byte of the RNC magic word */
            switch (compressionMethod) {
            case 1:
                Rnc_UnpackMethod1(&packedHeader->payloadStart, *block, packedHeader->packedByteCount, packedHeader->decodedByteCount);
                break;
            case 2:
                Rnc_UnpackMethod2(packedHeader, *block, packedHeader->packedByteCount, packedHeader->decodedByteCount);
                break;
            default:
                break;
            }
            succeeded = 1;
        } else {
            succeeded = 0;
        }
    } else if (retainUncompressed == 0) {
        block = Cache_AllocResourceBlock(0, handle, sourceBlock->byteCount);
        if (block != NULL) {
            copySourceBlock = *handle;
            succeeded = 1;
            Libc_CopyBytes(*block, copySourceBlock->payload, copySourceBlock->byteCount);
        } else {
            succeeded = 0;
        }
    } else {
        succeeded = 1;
        goto done;
    }
    Cache_ReplaceResourceBlock(0, handle, block);
    done:
    return succeeded;
}
