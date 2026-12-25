#include "main/code_020166d8.h"
#include "code_02008ea4.h"
#include "code_0200e04c.h"
#include "code_0200e64c.h"
#include "code_0200ebf8.h"
#include "code_0200efa4.h"
#include "code_0200ca98.h"
#include "code_02012a8c.h"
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

u16 data_020c626c;

void func_02016fa8(struct Unk02016fa8 *a0) {
    s32 v1;

    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    if (data_020c6274->mUnk_04 != 0xe) {
        return;
    }
    switch (a0->mUnk_08) {
        case 5:
            DC_InvalidateRange(&data_020c63c0, 0xc0);
            if (func_02017334() != 0) {
                v1 = func_02017158();
                if (data_020c6274->mUnk_18 == v1) {
                    data_020c6274->mUnk_18 = 0xffff;
                    if (WM_EndScan((WirelessMessageCallback) func_02016898) == 2) {
                        return;
                    }
                    data_020c6274->mUnk_04 = 1;
                    if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                        data_020c6274->mUnk_00 = 4;
                    }
                    return;
                }
            }
        case 4:
            func_02017294();
            if (WM_StartScan((WirelessMessageCallback) func_02016fa8, (ScanParam *) (&data_020c62c0)) == 2) {
                return;
            }
            data_020c6274->mUnk_04 = 1;
            data_020c6274->mUnk_00 = 5;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
        default:
            data_020c6274->mUnk_00 = 5;
            data_020c6274->mUnk_04 = 1;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
    }
}

void func_02016f28(struct Unk02016f28 *a0, s32 a1) {
    s32 v1;

    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        return;
    }
    v1 = data_020c6274->mUnk_04 - 0xd;
    switch (v1) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (WM_PowerOn((WirelessMessageCallback) func_02016cf8) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
    }
}

void func_02016ee0(struct Unk02016ee0 *a0, s32 a1) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        return;
    }
    data_020c6274->mUnk_00 = 1;
    func_02017df0();
}

void func_02016e8c(void) {
    data_020c62c0.mScanBuf = (u8 *) &data_020c63c0;
    data_020c62c0.mChannel = 1;
    data_020c62c0.mMaxChannelTime = WM_GetDispersionScanPeriod();
    data_020c62c0.mUnk_08 = 0xff;
    data_020c62c0.mUnk_09 = 0xff;
    data_020c62c0.mUnk_0a = 0xff;
    data_020c62c0.mUnk_0b = 0xff;
    data_020c62c0.mUnk_0c = 0xff;
    data_020c62c0.mUnk_0d = 0xff;
}

void func_02016cf8(struct Unk02016cf8 *a0) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        return;
    }
    switch (data_020c6274->mUnk_04) {
        case 0xd:
        case 0xf:
            func_02017b34();
            break;
        case 0xe:
            if (WM_SetIndCallback((void (*)(void *)) func_02017b00) != 0) {
                data_020c6274->mUnk_00 = 4;
                return;
            }
            func_02016e8c();
            if (WM_StartScan((WirelessMessageCallback) func_02016fa8, (ScanParam *) (&data_020c62c0)) == 2) {
                data_020c6274->mUnk_00 = 6;
                return;
            }
            data_020c6274->mUnk_04 = 1;
            data_020c6274->mUnk_00 = 5;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
        case 0x10:
            if (WM_SetIndCallback((void (*)(void *)) func_02017b00) != 0) {
                data_020c6274->mUnk_00 = 4;
                return;
            }
            if (WM_StartConnectEx(func_02016978, (u16 *) (&data_020c63c0), 0, 1, 0) == 2) {
                return;
            }
            data_020c6274->mUnk_04 = 1;
            data_020c6274->mUnk_00 = 5;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
    }
}

void func_02016ca4(struct Unk02016ca4 *a0, s32 a1) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        return;
    }
    if (WM_Disable((WirelessMessageCallback) func_02016ee0) != 2) {
        data_020c6274->mUnk_00 = 4;
    }
}

void func_02016c40(struct Unk02016c40 *a0, s32 a1) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        return;
    }
    data_020c6274->mUnk_08 = 0;
    if (WM_PowerOff((WirelessMessageCallback) func_02016ca4) != 2) {
        data_020c6274->mUnk_00 = 4;
    }
}

void func_02016bd8(void) {
    s32 v2;
    struct Unk020c6320 *v1;

    v1 = data_020c6320;
    v2 = 0;
    do {
        if (data_020c6284[v2] != 0) {
            MI_CpuFill8(v1, 0, 0x28);
            data_020c6284[v2] = 0;
        }
        v2++;
        v1++;
    } while (v2 < 4);
}

void func_02016978(struct Unk02016978 *a0) {
    struct Unk020c6274B *v1;
    s32 v2;

    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    v1 = data_020c6274;
    if (v1->mUnk_04 != 0xe && v1->mUnk_04 != 0x10) {
        return;
    }
    switch (a0->mUnk_08) {
        case 7:
            v1->mUnk_08 = a0->mUnk_0a;
            v2 = data_020c6274->mUnk_00;
            if (v2 == 0xe) {
                return;
            }
            if (v2 == 0x10) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) func_020175e4, 0) != 0) {
                data_020c6274->mUnk_04 = 1;
                data_020c6274->mUnk_00 = 5;
                if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                    data_020c6274->mUnk_00 = 4;
                }
                return;
            }
            if (StartMpWithDefaultOptions((WirelessMessageCallback) func_020177bc, data_020c6680,
                                          data_020c6274->mUnk_14, (u32) data_020c6480, data_020c6274->mUnk_10,
                                          1) == 2) {
                func_02016bd8();
                return;
            }
            data_020c6274->mUnk_04 = 1;
            data_020c6274->mUnk_00 = 5;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
        case 9:
            v1->mUnk_04 = 1;
            if (data_020c6274->mUnk_00 == 5) {
                return;
            }
            data_020c6274->mUnk_00 = 5;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
        case 6:
        case 8:
            break;
        default:
            data_020c6274->mUnk_00 = 5;
            data_020c6274->mUnk_04 = 1;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
    }
}

void func_02016898(struct Unk02016898 *a0) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    if (data_020c6274->mUnk_04 != 0xe) {
        return;
    }
    if (WM_StartConnectEx(func_02016978, (u16 *) (&data_020c63c0), 0, 1, 0) == 2) {
        return;
    }
    data_020c6274->mUnk_04 = 1;
    data_020c6274->mUnk_00 = 5;
    if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
        data_020c6274->mUnk_00 = 4;
    }
}

s32 func_02016808(void) {
    s32 v1;
    struct RandomState *v2;
    u16 v3;
    u16 v4;

    if (data_020c626c == 0) {
        v1 = *HW_VBLANK_COUNT_BUF;
        v2 = GetRandomState();
        v2->mValue = v2->mMultiplier * v2->mValue + v2->mIncrement;
        v3 = v1;
        if (v3 == 0) {
            v4 = v2->mValue >> 0x10;
        } else {
            v4 = (u32) ((v2->mValue >> 0x10) * v3) >> 0x10;
        }
        data_020c626c = v4;
    }
    data_020c626c = data_020c626c + 1;
    return data_020c626c;
}

s32 func_020167a4(s32 a0, s32 a1) {
    func_02017e64();
    data_020c6274->mUnk_00 = a1;
    data_020c6274->mUnk_04 = a0;
    if (WM_Enable((WirelessMessageCallback) func_02016f28) != 2) {
        data_020c6274->mUnk_00 = 4;
        return 1;
    }
    return 0;
}

s32 func_0201678c(s32 a0) {
    struct Unk020c6274B *v1;

    v1 = data_020c6274;
    if (v1) {
        v1->mUnk_00 = a0;
    }
    return a0;
}

s32 func_02016734(u8 *a0) {
    s32 v1;

    if (MB_StartParentFromIdle(data_020c6264) != 0) {
        data_020c6274->mUnk_00 = 4;
        return -1;
    }
    v1 = func_020185f4(a0) == 0;
    return -v1;
}

void func_020166d8(void) {
    struct Unk020c6274B *v1;

    v1 = data_020c6274;
    if (!v1) {
        return;
    }
    v1->mUnk_00 = 5;
    data_020c6274->mUnk_04 = 1;
    if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
        data_020c6274->mUnk_00 = 4;
    }
}
