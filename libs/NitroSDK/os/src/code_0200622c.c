#include "code_0200622c.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

void MI_CpuCopy8(const void *srcp, void *dstp, u32 c);
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size);
void func_02007f64(void);
extern u16 OSi_IsInitReset;
void PXI_SetFifoRecvCallback(s32 fifotag, PXIFifoCallback callback);
BOOL PXI_IsCallbackReady(s32 fifotag, s32 proc);
extern vu16 OSi_IsResetOccurred;
void func_02006440(void);

// Copies the 6-byte MAC address from the fixed system block into macAddress.
void OS_GetMacAddress(void *macAddress) {
    MI_CpuCopy8(SYSTEM_WORK_PTR->mNvramUserInfo.mMacAddress, macAddress, 6);
}

// Fills info from the owner data block in the system area.
void OS_GetOwnerInfo(OwnerInfo *info) {
    NvramUserInfo *source;

    source = &SYSTEM_WORK_PTR->mNvramUserInfo;
    info->mLanguage = (u32) (source->mOption << 29) >> 29;
    info->mFavoriteColor = (u32) (source->mFavoriteColor << 28) >> 28;
    info->mBirthdayMonth = source->mBirthdayMonth;
    info->mBirthdayDay = source->mBirthdayDay;
    info->mNickNameLength = source->mNickNameLength;
    info->mCommentLength = source->mCommentLength;
    MIi_CpuCopy16(source->mNickName, info->mNickName, 0x14);
    MIi_CpuCopy16(source->mComment, info->mComment, 0x34);
}

void OS_InitReset(void) {
    if (OSi_IsInitReset != 0) {
        return;
    }
    OSi_IsInitReset = 1;
    func_02007f64();
    while (PXI_IsCallbackReady(12, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(12, OSi_CommonCallback);
}

void OSi_CommonCallback(u32 tag, u32 data) {
    if (((data & 0x7f00) << 8 >> 16) == 16) {
        OSi_IsResetOccurred = 1;
        return;
    }
    func_02006440();
}
