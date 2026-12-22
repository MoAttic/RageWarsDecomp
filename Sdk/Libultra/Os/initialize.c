#include "Common/alfxparam.h"
#include "Common/packed_callback_symbols.h"
#include "../../Include/Libultra/Io/pirawread.H"
#include "../../Include/Libultra/Io/si.h"
#include "Engine/Virtual/virtual_region_and_pager_operations.h"
#include "Ui/XFiles/x_plus.h"
#include "../../Include/Libultra/Debug/assert.h"

/* Drafted from ultralib src/os/initialize.c (before 2.0J, _FINALROM): the clock
   rate comes from the ROM header through osPiRawReadIo. */






void osInitialize(void)
{
    u32 pifdata;
    u32 clock = 0;
    u64 *rate;

    __osFinalrom = 1;
    __osSetSR(__osGetSR() | 0x20000000);
    __osSetFpcCsr(0x01000800);
    while (__osSiRawReadIo(0x1FC007FC, &pifdata)) {
        ;
    }
    while (__osSiRawWriteIo(0x1FC007FC, pifdata | 8)) {
        ;
    }
    *(QuadN64EngDrawNumericWidgetChildren *)0x80000000 = *g_osExceptionPreamble;
    *(QuadN64EngDrawNumericWidgetChildren *)0x80000080 = *g_osExceptionPreamble;
    *(QuadN64EngDrawNumericWidgetChildren *)0x80000100 = *g_osExceptionPreamble;
    *(QuadN64EngDrawNumericWidgetChildren *)0x80000180 = *g_osExceptionPreamble;
    osWritebackDCache((void *)0x80000000, 0x80000180 - 0x80000000 + sizeof(QuadN64EngDrawNumericWidgetChildren));
    osInvalICache((void *)0x80000000, 0x80000180 - 0x80000000 + sizeof(QuadN64EngDrawNumericWidgetChildren));
    Vhandler_MapBootstrapAddressRange();
    osPiRawReadIo(4, &clock);
    clock &= ~0xf;
    if (clock != 0) {
        g_systemClockFrequency = clock;
    } else {
        g_systemClockFrequency = 62500000;
    }
    rate = &g_systemClockFrequency;
    *rate = *rate * 3 / 4;
    if (osResetType == 0) {
        XPlus_FillMemory(osAppNMIBuffer, 0, 0x40);
    }
    if (g_consoleTvType == 0) {
        g_audioClockRate = 0x2F5B2D2;
    } else if (g_consoleTvType == 2) {
        g_audioClockRate = 0x2E6025C;
    } else {
        g_audioClockRate = 0x2E6D354;
    }
}


int __osSiRawReadIo(u32 deviceAddress, u32 *data) {
    if (deviceAddress & 3) {
        __assert(g_serialDmaAssertionCondition, &s_sirawreadText, 0x33);
    }
    if (data == 0) {
        __assert(g_serialDmaAssertionCondition, &s_sirawreadText, 0x34);
    }
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    *data = *(u32 *)(deviceAddress | 0xA0000000);
    return 0;
}

int __osSiRawWriteIo(u32 deviceAddress, u32 data) {
    if (deviceAddress & 3) {
        __assert(&g_audioAssertionConditionText, &g_audioAssertionSourceText, 0x34);
    }
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    *(u32 *)(deviceAddress | 0xA0000000) = data;
    return 0;
}


const char s_siRawWriteSourcePath[16] = "io/sirawwrite.c";
