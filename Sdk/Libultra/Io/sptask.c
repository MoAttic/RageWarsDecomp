#include "../../Include/LIBC.H"
#include "Common/runtime_declarations.h"
#include <Pr/os_internal_rsp.h>
#include "../../Include/libgultra.h"
#include <Pr/rcp.h>

/* _VirtualToPhysicalTask, drafted from ultralib src/io/sptask.c; this library's bcopy is the
   destination-first copy Libc_CopyBytes. */




/* The yielded task records its ucode pointer in the last word of its 0xC00-byte yield buffer. */



OSTask *_VirtualToPhysicalTask(OSTask *intp);

/**
 * Copies a task and turns its buffer pointers into physical addresses.
 * @param intp the task with virtual addresses
 * @return the translated copy the signal processor loads
 */
OSTask *_VirtualToPhysicalTask(OSTask *intp)
{
    OSTask *tp;
    OSTask *task = &g_signalProcessorTaskCopy;
    tp = task;
    Libc_CopyBytes(task, intp, sizeof(OSTask));
    if (task->t.ucode != 0) { task->t.ucode = (void *)osVirtualToPhysical(task->t.ucode); } (void)0;
    if (task->t.ucode_data != 0) { task->t.ucode_data = (void *)osVirtualToPhysical(task->t.ucode_data); } (void)0;
    if (task->t.dram_stack != 0) { task->t.dram_stack = (void *)osVirtualToPhysical(task->t.dram_stack); } (void)0;
    if (task->t.output_buff != 0) { task->t.output_buff = (void *)osVirtualToPhysical(task->t.output_buff); } (void)0;
    if (task->t.output_buff_size != 0) { task->t.output_buff_size = (void *)osVirtualToPhysical(task->t.output_buff_size); } (void)0;
    if (task->t.data_ptr != 0) { task->t.data_ptr = (void *)osVirtualToPhysical(task->t.data_ptr); } (void)0;
    if (task->t.yield_data_ptr != 0) { task->t.yield_data_ptr = (void *)osVirtualToPhysical(task->t.yield_data_ptr); } (void)0;
    return tp;
}

/**
 * Loads a task header and its boot microcode into the signal processor.
 * @param intp the task to load
 * @note A yielded loadable task takes its microcode address from the last word of its yield buffer.
 */
void osSpTaskLoad(OSTask *intp) {
    OSTask *block;
    s32 result;

    block = _VirtualToPhysicalTask(intp);
    if (block->t.flags & OS_TASK_YIELDED) {
        block->t.ucode_data = block->t.yield_data_ptr;
        block->t.ucode_data_size = block->t.yield_data_size;
        intp->t.flags &= ~OS_TASK_YIELDED;
        if (block->t.flags & OS_TASK_LOADABLE) {
            block->t.ucode = (u64 *)IO_READ((u32)intp->t.yield_data_ptr + OS_YIELD_DATA_SIZE - 4);
        }
    }
    osWritebackDCache(block, 0x40);
    __osSpSetStatus(SP_CLR_YIELD | SP_CLR_YIELDED | SP_CLR_TASKDONE | SP_SET_INTR_BREAK);
    do {
        result = __osSpSetPc(SP_IMEM_START);
    } while (result == -1);
    do {
        result = __osSpRawStartDma(1, SP_IMEM_START - sizeof(OSTask), (s32)block, 0x40);
    } while (result == -1);
    while (__osSpDeviceBusy() != 0) {
    }
    do {
        result = __osSpRawStartDma(1, SP_IMEM_START, (s32)block->t.ucode_boot, block->t.ucode_boot_size);
    } while (result == -1);
}

/**
 * Starts the signal processor on the loaded task.
 * @param tp the loaded task, unused
 */
void osSpTaskStartGo(OSTask *tp) {
    do {
    } while (__osSpDeviceBusy() != 0);
    __osSpSetStatus(SP_SET_INTR_BREAK | SP_CLR_SSTEP | SP_CLR_BROKE | SP_CLR_HALT);
}
