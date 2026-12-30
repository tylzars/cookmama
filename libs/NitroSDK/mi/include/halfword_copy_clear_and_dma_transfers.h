#pragma once

#include "registers.h"

void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg);
void MI_DmaFill32Async(u32 dmaNo, void *dest, u32 data, u32 size, void (*callback)(u32), u32 arg);
void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MIi_CpuClear16(u16 data, void *destp, s32 size);
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size);
