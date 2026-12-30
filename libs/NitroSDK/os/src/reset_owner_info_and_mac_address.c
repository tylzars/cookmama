#include "reset_owner_info_and_mac_address.h"
#include "terminate_by_endless_halt.h"
#include "halfword_copy_clear_and_dma_transfers.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "file_path_and_open_close_commands.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"

vu16 OSi_IsResetOccurred;
u16 OSi_IsInitReset;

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
    PXI_Init();
    while (PXI_IsCallbackReady(12, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(12, OSi_CommonCallback);
}

void OSi_CommonCallback(u32 tag, u32 data) {
    if (((data & 0x7f00) << 8 >> 16) == 16) {
        OSi_IsResetOccurred = 1;
        return;
    }
    OS_Terminate();
}
