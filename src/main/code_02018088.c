#include "main/code_02018088.h"
#include "code_020082e8.h"
#include "code_020084c8.h"
#include "code_02008ea4.h"
#include "code_020091a8.h"
#include "code_020098f8.h"
#include "code_02009990.h"
#include "code_020100d4.h"
#include "code_02011324.h"
#include "code_02011714.h"
#include "code_02012770.h"
#include "code_02012dc4.h"
#include "code_02012ed8.h"
#include "main/code_020166d8.h"
#include "main/code_02017158.h"
#include "main/code_02017df0.h"
#include "main/code_020187d8.h"
#include "main/code_0202dfd8.h"
#include "multiboot_parent_callback_and_block_info.h"

s32 gMultiBootAutoDownload;
struct MultiBootParentHeader gMultiBootHeader;

const u8 gZeroBytes[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
u8 gMultiBootWork[45312];

static inline void clearChildBit(s32 aidBit) {
    u16 keepMask = ~aidBit;

    SaveAndDisableInterrupts();
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
}

static inline void dropChild(s32 aid, s32 aidBit) {
    clearChildBit(aidBit);
    MB_DisconnectChild(aid);
}

s32 InitMultiBootParentComm(struct OwnerNickName *nickName, s32 nameLength, s32 favoriteColor) {
    s32 tgid;
    MBUserInfo userInfo;

    MI_CpuCopy8(nickName, userInfo.mName, nameLength << 1);
    userInfo.mUnk_00 = (u8) favoriteColor;
    userInfo.mNameLength = nameLength;
    userInfo.mUnk_00b = 0;
    MI_CpuCopy8(gZeroBytes, &gMultiBootHeader, 0xe);
    tgid = GetNextTgid();
    MI_CpuFill8(gMultiBootWork, 0, 0xb100);
    if (MB_Init((u32) gMultiBootWork, &userInfo, 0x218, tgid, 2) != 0) {
        return -1;
    }
    MB_SetParentCommParam(0x100, 4);
    MB_CommSetParentStateCallback((void (*)()) MultiBootParentStateCallback);
    SetWirelessState(1);
    return 0;
}

BOOL RegisterMultiBootFile(u8 *registry) {
    s32 size;
    u8 *buffer;
    FSFile file;

    SetWirelessState(9);
    if (*(s32 *) (registry) == 0) {
        SetWirelessState(4);
        return FALSE;
    }
    FS_InitFile(&file);
    if (FS_OpenFile(&file, *(char **) registry) == 0) {
        SetWirelessState(4);
        return FALSE;
    }
    size = MB_GetSegmentLength(&file);
    if (size == 0) {
        SetWirelessState(4);
        return FALSE;
    }
    buffer = AllocMemory(size, 0, 0x10);
    gMultiBootFileBuffer = buffer;
    if (buffer == NULL) {
        return FALSE;
    }
    if (MB_ReadSegment(&file, buffer, size) == 0) {
        FS_CloseFile(&file);
    }
    if (MB_RegisterFile(registry, (SegmentBuffer *) gMultiBootFileBuffer) == 0) {
        FS_CloseFile(&file);
        SetWirelessState(4);
        return FALSE;
    }
    FS_CloseFile(&file);
    return TRUE;
}

s32 GetLowestSetBit(s32 mask) {
    u16 bit;

    for (bit = 0; bit < 0x10; bit++) {
        if ((mask & (1 << bit)) != 0) {
            return (u16) (s32) bit;
        }
    }
    return 0;
}

void RefuseMultiBootChild(s32 aid) {
    s32 keepMask;

    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_REFUSE) == 0) {
        dropChild(aid, 1 << aid);
        return;
    }
    SaveAndDisableInterrupts();
    keepMask = ~(1 << aid);
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    RestoreSavedInterrupts();
}

s32 StartDownloadWireless(s32 autoDownload) {
    gMultiBootAutoDownload = autoDownload;
    return StartWireless(0xf, 7);
}

void StartMultiBootChildDownload(s32 aid) {
    u16 aidBit;
    s32 keepMask;

    aidBit = 1 << aid;
    if ((gMultiBootHeader.mDownloadPendingMask & aidBit) == 0) {
        return;
    }
    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_SEND) == 0) {
        dropChild(aid, 1 << aid);
        return;
    }
    SaveAndDisableInterrupts();
    keepMask = ~aidBit;
    gMultiBootHeader.mMask &= keepMask;
    gMultiBootHeader.mRequestedMask &= keepMask;
    gMultiBootHeader.mSendCompleteMask &= keepMask;
    gMultiBootHeader.mBootedMask &= keepMask;
    gMultiBootHeader.mDownloadPendingMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask &= keepMask;
    gMultiBootHeader.mDownloadStartedMask |= aidBit;
    RestoreSavedInterrupts();
}

void StartMultiBootDownloads(void) {
    u16 aid;
    s32 started;
    s32 aidBit;
    s32 pending;

    started = 0;
    for (aid = 0; aid < 0x10; aid++) {
        aidBit = 1 << aid;
        pending = gMultiBootHeader.mDownloadPendingMask & aidBit;
        if (pending != 0) {
            if (gMultiBootAutoDownload != FALSE) {
                if (GetMultiBootChildState(aid) == 1) {
                    dropChild(aid, aidBit);
                }
            } else if ((gMultiBootHeader.mRequestedMask & aidBit) == 0) {
                if (pending == 0) {
                    dropChild(aid, aidBit);
                } else {
                    StartMultiBootChildDownload(aid);
                    started = 1;
                }
            }
        }
    }
    if (started == 0) {
        return;
    }
    SetWirelessState(0xa);
}

// Boots the child if its send is complete; dropOthers first disconnects the other children.
void BootMultiBootChild(s32 aid, s32 dropOthers) {
    u16 other;
    s32 otherBit;
    s32 aidBit;

    if (dropOthers != FALSE) {
        for (other = 0; other < 0x10; other++) {
            if (other != aid) {
                otherBit = 1 << other;
                if ((gMultiBootHeader.mMask & otherBit) != 0 || (gMultiBootHeader.mRequestedMask & otherBit) != 0 ||
                    (gMultiBootHeader.mDownloadPendingMask & otherBit) != 0 ||
                    (gMultiBootHeader.mDownloadStartedMask & otherBit) != 0 ||
                    (gMultiBootHeader.mSendCompleteMask & otherBit) != 0) {
                    dropChild(other, otherBit);
                }
            }
        }
    }
    aidBit = 1 << aid;
    if ((gMultiBootHeader.mSendCompleteMask & aidBit) == 0) {
        return;
    }
    if (MB_CommResponseRequest(aid, MULTIBOOT_RESPONSE_BOOT) == 0) {
        dropChild(aid, aidBit);
    }
    if (dropOthers == FALSE) {
        return;
    }
    SetWirelessState(0xb);
}

void StopDownloadWireless(void) {
    FreeMultiBootFileBuffer();
    StopWireless();
}
