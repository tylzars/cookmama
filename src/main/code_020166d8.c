#include "main/code_020166d8.h"
#include "code_02008ea4.h"
#include "wireless_library_init_and_messaging.h"
#include "code_0200e64c.h"
#include "code_0200ebf8.h"
#include "code_0200efa4.h"
#include "code_0200ca98.h"
#include "multiboot_communication.h"
#include "code_0200eacc.h"
#include "code_0200eddc.h"
#include "code_0200ee24.h"
#include "code_0200f4ac.h"
#include "main/code_0201662c.h"
#include "main/code_02017158.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

u16 gNextTgid;

void StartScanCallback(struct Unk02016fa8 *message) {
    s32 slot;

    if (message->mUnk_02 != 0) {
        gWireless->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    if (gWireless->mMode != 0xe) {
        return;
    }
    switch (message->mUnk_08) {
        case 5:
            DC_InvalidateRange(&gScanBssDesc, 0xc0);
            if (IsOwnGameParent() != FALSE) {
                slot = FindOrAddScannedParent();
                if (gWireless->mChosenParentIndex == slot) {
                    gWireless->mChosenParentIndex = 0xffff;
                    if (WM_EndScan((WirelessMessageCallback) EndScanCallback) == 2) {
                        return;
                    }
                    gWireless->mMode = 1;
                    if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                        gWireless->mState = 4;
                    }
                    return;
                }
            }
        case 4:
            AdvanceScanChannel();
            if (WM_StartScan((WirelessMessageCallback) StartScanCallback, (ScanParam *) (&gScanParam)) == 2) {
                return;
            }
            gWireless->mMode = 1;
            gWireless->mState = 5;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
        default:
            gWireless->mState = 5;
            gWireless->mMode = 1;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
    }
}

void EnableCallback(struct Unk02016f28 *message, s32 unused) {
    s32 modeOffset;

    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        return;
    }
    modeOffset = gWireless->mMode - 0xd;
    switch (modeOffset) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (WM_PowerOn((WirelessMessageCallback) PowerOnCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
    }
}

void DisableCallback(struct Unk02016ee0 *message, s32 unused) {
    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        return;
    }
    gWireless->mState = 1;
    FinishWireless();
}

void InitScanParam(void) {
    gScanParam.mScanBuf = (u8 *) &gScanBssDesc;
    gScanParam.mChannel = 1;
    gScanParam.mMaxChannelTime = WM_GetDispersionScanPeriod();
    gScanParam.mUnk_08 = 0xff;
    gScanParam.mUnk_09 = 0xff;
    gScanParam.mUnk_0a = 0xff;
    gScanParam.mUnk_0b = 0xff;
    gScanParam.mUnk_0c = 0xff;
    gScanParam.mUnk_0d = 0xff;
}

void PowerOnCallback(struct Unk02016cf8 *message) {
    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        return;
    }
    switch (gWireless->mMode) {
        case 0xd:
        case 0xf:
            TryStartChannelMeasure();
            break;
        case 0xe:
            if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                gWireless->mState = 4;
                return;
            }
            InitScanParam();
            if (WM_StartScan((WirelessMessageCallback) StartScanCallback, (ScanParam *) (&gScanParam)) == 2) {
                gWireless->mState = 6;
                return;
            }
            gWireless->mMode = 1;
            gWireless->mState = 5;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
        case 0x10:
            if (WM_SetIndCallback((void (*)(void *)) IndicationCallback) != 0) {
                gWireless->mState = 4;
                return;
            }
            if (WM_StartConnectEx(StartConnectCallback, (u16 *) (&gScanBssDesc), NULL, 1, 0) == 2) {
                return;
            }
            gWireless->mMode = 1;
            gWireless->mState = 5;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
    }
}

void PowerOffCallback(struct Unk02016ca4 *message, s32 unused) {
    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        return;
    }
    if (WM_Disable((WirelessMessageCallback) DisableCallback) != 2) {
        gWireless->mState = 4;
    }
}

void WirelessResetCallback(struct Unk02016c40 *message, s32 unused) {
    if (message->mUnk_02 != 0) {
        gWireless->mState = 4;
        return;
    }
    gWireless->mUnk_08 = 0;
    if (WM_PowerOff((WirelessMessageCallback) PowerOffCallback) != 2) {
        gWireless->mState = 4;
    }
}

void ClearScannedParents(void) {
    s32 index;
    struct ScannedParent *parent;

    parent = gScannedParents;
    index = 0;
    do {
        if (gScannedParentUsed[index] != FALSE) {
            MI_CpuFill8(parent, 0, 0x28);
            gScannedParentUsed[index] = FALSE;
        }
        index++;
        parent++;
    } while (index < 4);
}

void StartConnectCallback(struct Unk02016978 *message) {
    struct WirelessWork *work;
    s32 state;

    if (message->mUnk_02 != 0) {
        gWireless->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    work = gWireless;
    if (work->mMode != 0xe && work->mMode != 0x10) {
        return;
    }
    switch (message->mUnk_08) {
        case 7:
            work->mUnk_08 = message->mUnk_0a;
            state = gWireless->mState;
            if (state == 0xe) {
                return;
            }
            if (state == 0x10) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) PortReceiveCallback, 0) != 0) {
                gWireless->mMode = 1;
                gWireless->mState = 5;
                if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                    gWireless->mState = 4;
                }
                return;
            }
            if (StartMpWithDefaultOptions((WirelessMessageCallback) StartMpCallback, gMpReceiveBuffer,
                                          gWireless->mReceiveBufferSize, (u32) gMpSendBuffer,
                                          gWireless->mSendBufferSize, 1) == 2) {
                ClearScannedParents();
                return;
            }
            gWireless->mMode = 1;
            gWireless->mState = 5;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
        case 9:
            work->mMode = 1;
            if (gWireless->mState == 5) {
                return;
            }
            gWireless->mState = 5;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
        case 6:
        case 8:
            break;
        default:
            gWireless->mState = 5;
            gWireless->mMode = 1;
            if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
                gWireless->mState = 4;
            }
            break;
    }
}

void EndScanCallback(struct Unk02016898 *message) {
    if (message->mUnk_02 != 0) {
        gWireless->mMode = 1;
        gWireless->mState = 5;
        if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
            gWireless->mState = 4;
        }
        return;
    }
    if (gWireless->mMode != 0xe) {
        return;
    }
    if (WM_StartConnectEx(StartConnectCallback, (u16 *) (&gScanBssDesc), NULL, 1, 0) == 2) {
        return;
    }
    gWireless->mMode = 1;
    gWireless->mState = 5;
    if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
        gWireless->mState = 4;
    }
}

s32 GetNextTgid(void) {
    s32 vcount;
    struct RandomState *random;
    u16 limit;
    u16 seed;

    if (gNextTgid == 0) {
        vcount = *HW_VBLANK_COUNT_BUF;
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        limit = vcount;
        if (limit == 0) {
            seed = random->mValue >> 0x10;
        } else {
            seed = (u32) ((random->mValue >> 0x10) * limit) >> 0x10;
        }
        gNextTgid = seed;
    }
    gNextTgid = gNextTgid + 1;
    return gNextTgid;
}

s32 StartWireless(s32 mode, s32 state) {
    InitWirelessWork();
    gWireless->mState = state;
    gWireless->mMode = mode;
    if (WM_Enable((WirelessMessageCallback) EnableCallback) != 2) {
        gWireless->mState = 4;
        return 1;
    }
    return 0;
}

s32 SetWirelessState(s32 state) {
    struct WirelessWork *work;

    work = gWireless;
    if (work) {
        work->mState = state;
    }
    return state;
}

s32 StartMultiBootParent(u8 *registry) {
    s32 failed;

    if (MB_StartParentFromIdle(gDecidedChannel) != 0) {
        gWireless->mState = 4;
        return -1;
    }
    failed = RegisterMultiBootFile(registry) == FALSE;
    return -failed;
}

void StopWireless(void) {
    struct WirelessWork *v1;

    v1 = gWireless;
    if (!v1) {
        return;
    }
    v1->mState = 5;
    gWireless->mMode = 1;
    if (WM_Reset((WirelessMessageCallback) WirelessResetCallback) != 2) {
        gWireless->mState = 4;
    }
}
