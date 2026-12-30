#include "card_rom_read_by_dma_or_cpu.h"
#include "card_backup_identify_and_requests.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "thread_scheduler.h"
#include "memory_interface_init_and_card_dma.h"
#include "card_enable_and_async_wait.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "card_rom_operation_register.h"
#include "card_rom_read_from_cache.h"
#include "card_pulled_out_check.h"
#include "dma_and_halfword_copy_and_fill.h"

void CARDi_SetCardDma(void) {
    CARDiCommon *const common = &gAccessState;
    u32 src;

    MIi_CardDmaCopy32(common->mDma, (void *) 0x4100010, common->mDst, 0x200);
    src = common->mSrc;
    CARDi_SetRomOp((src >> 8) | 0xb7000000, src << 0x18);
    *(volatile s32 *) 0x40001a4 = rom_stat.mCtrl;
}

static inline void card_end_request(void) {
    CARDiCommon *const common = &gAccessState;
    void (*callback)(void *);
    void *callbackArg;
    s32 enabled;

    CARDi_CheckPulledOutCore(CARDi_ReadRomIDCore());
    common->mCmd->mResult = ACCESS_RESULT_OK;
    callback = common->mCallback;
    callbackArg = common->mCallbackArg;
    enabled = OS_DisableInterrupts();
    common->mFlag &= ~ACCESS_FLAG_TRANSFER_MASK;
    OS_WakeupThread(&common->mBusyQ);
    if ((common->mFlag & ACCESS_FLAG_WAKE_WORKER) != 0) {
        OS_WakeupThreadDirect(&common->mThread);
    }
    OS_RestoreInterrupts(enabled);
    if (callback != NULL) {
        callback(callbackArg);
    }
}

void CARDi_OnReadCard(void) {
    MI_StopDma(gAccessState.mDma);
    gAccessState.mSrc += 0x200;
    gAccessState.mDst += 0x200;
    gAccessState.mLen -= 0x200;
    if (gAccessState.mLen == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        card_end_request();
        return;
    }
    CARDi_SetCardDma();
}

s32 CARDi_TryReadCardDma(struct CARDRomStat *romStat) {
    CARDiCommon *const common = &gAccessState;
    u32 dst = (u32) common->mDst;
    u32 len = common->mLen;
    s32 isAsync = 0;
    s32 dmaAligned = 0;
    s32 dmaUsable = 0;
    u32 dtcm;
    s32 inTcm;
    u32 inItcmOrSaved;

    if ((dst & 3) == 0 && common->mDma <= ROM_CARD_LAST_DMA_CHANNEL) {
        dtcm = OS_GetDTCMAddress();
        inTcm = 1;
        inItcmOrSaved = isAsync;
        if (dst + len > (u32) OS_IrqHandler) {
            if (dst < 0x2000000) {
                inItcmOrSaved = 1;
            }
        }
        if (inItcmOrSaved == 0) {
            if (dtcm >= dst + len || dtcm + 0x4000 <= dst) {
                inTcm = 0;
            }
        }
        if (inTcm == 0) {
            dmaUsable = 1;
        }
    }
    if (dmaUsable != 0) {
        if (((common->mSrc | len) & 0x1ff) == 0) {
            dmaAligned = 1;
        }
    }
    if (dmaAligned != 0 && len != 0) {
        isAsync = 1;
    }
    romStat->mCtrl = (*(volatile s32 *) 0x27ffe60 & ~0x7000000) | 0xa1000000;
    if (isAsync != 0) {
        inItcmOrSaved = OS_DisableInterrupts();
        IC_InvalidateRange(dst, len);
        if ((dst & 0x1f) != 0) {
            dst -= dst & 0x1f;
            DC_StoreRange((void *) dst, 0x20);
            DC_StoreRange((void *) (dst + len), 0x20);
            len += 0x20;
        }
        DC_InvalidateRange((void *) dst, len);
        DC_WaitWriteBufferEmpty();
        OS_SetIrqFunction(0x80000, (void (*)(u32)) CARDi_OnReadCard);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(inItcmOrSaved);
        CARDi_SetCardDma();
    }
    return isAsync;
}

void CARDi_ReadCard(struct CARDRomStat *romStat) {
    u32 pos;
    u32 ctrl;
    u32 pageOrData;
    u32 src;
    CARDiCommon *const common = &gAccessState;
    u32 *dst;
    u32 *cacheBuf = romStat->mCacheBuf;

    while (TRUE) {
        src = common->mSrc;
        pageOrData = src & ~0x1ff;
        if (pageOrData != src || ((u32) (dst = (u32 *) common->mDst) & 3) != 0 || common->mLen < 0x200) {
            dst = cacheBuf;
            romStat->mCachePage = pageOrData;
        }
        CARDi_SetRomOp((pageOrData >> 8) | 0xb7000000, pageOrData << 0x18);
        pos = 0;
        *(volatile u32 *) 0x40001a4 = romStat->mCtrl;
        for (;;) {
            ctrl = *(volatile u32 *) 0x40001a4;
            if (ctrl & 0x800000) {
                pageOrData = *(volatile u32 *) 0x4100010;
                if (0x200 > pos) {
                    dst[pos] = pageOrData;
                    pos++;
                }
            }
            if ((ctrl & 0x80000000) == 0) {
                break;
            }
        }
        if (dst == (u32 *) common->mDst) {
            gAccessState.mSrc += 0x200;
            gAccessState.mDst += 0x200;
            gAccessState.mLen -= 0x200;
            if (gAccessState.mLen == 0) {
                return;
            }
        } else if (CARDi_ReadFromCache(romStat) == 0) {
            return;
        }
    }
}
