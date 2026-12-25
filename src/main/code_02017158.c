#include "main/code_02017158.h"
#include "code_0200622c.h"
#include "code_0200e04c.h"
#include "code_0200e64c.h"
#include "code_0200eacc.h"
#include "code_0200ef24.h"
#include "code_0200efa4.h"
#include "code_0200f4ac.h"
#include "main/code_0201662c.h"
#include "main/code_020166d8.h"
#include "main/code_02017df0.h"
#include "main/code_02018088.h"
#include "registers.h"
#include "wireless_beacon_wep_settings.h"
#include "wireless_link_level_and_channels.h"

ScanParam data_020c62c0;
struct Unk020c63c0 data_020c63c0;

u16 data_020c6264;
struct Unk020c6274B *data_020c6274;
struct Unk020c6320 data_020c6320[4];

u16 data_020c6260;
u16 data_020c6268;
u32 data_020c6270;
ParentParameter data_020c62e0;
u8 data_020c6480[512];
u8 data_020c6680[512];
struct Unk020c6880 data_020c6880[5];

s32 func_02017d4c(s32 a0) {
    u32 v1;
    s32 v2;

    v1 = a0;
    v2 = WM_GetAllowedChannel();
    if (v2 == 0x8000) {
        return 3;
    }
    if (v2 == 0) {
        return 0xffff;
    }
    while (((1 << v1 - 1) & v2) == 0) {
        v1 = (u16) (v1 + 1);
        if (v1 > 0x10) {
            return 0xffff;
        }
    }
    return (u16) WM_MeasureChannel((void (*)()) func_0201790c, 3, 0x11, v1, 0x1e);
}

s32 func_02017c70(u16 a0) {
    s16 v3;
    s16 v1;
    u16 v2;
    u16 v6;
    s16 v4;

    v1 = 0;
    v2 = 0;
    for (v3 = 0; v3 < 0x10; v3++) {
        if ((a0 & (1 << v3)) != 0) {
            v1 = v3 + 1;
            v2++;
        }
    }
    if (v2 <= 1) {
        return v1;
    }
    data_020c6270 = data_020c6270 * 0x10dcd + 0x3039;
    v6 = v2 * (data_020c6270 & 0xff) >> 8;
    for (v4 = 0; v4 < 0x10; v4++) {
        if ((a0 & 1) != 0) {
            if (v6 == 0) {
                return (s16) (v4 + 1);
            }
            v6--;
        }
        a0 = a0 >> 1;
    }
    return 0;
}

void func_02017c34(s32 a0) {
    s32 v1;

    data_020c62e0.mBeaconPeriod = WM_GetDispersionBeaconPeriod();
    v1 = data_020c6264;
    data_020c62e0.mGgid = a0;
    data_020c62e0.mChannel = v1;
    data_020c62e0.mTgid = func_02016808();
}

s32 func_02017b34(void) {
    s32 v1;
    s32 v3;
    struct Unk02017b34Z b0;

    OS_GetMacAddress(&b0);
    v1 = *HW_VBLANK_COUNT_BUF;
    v1 = b0.mUnk_00 + v1 + b0.mUnk_02 + b0.mUnk_04;
    data_020c6270 = v1;
    data_020c6270 = data_020c6270 * 0x10dcd + 0x3039;
    data_020c6264 = 0;
    data_020c6260 = 0x65;
    data_020c6274->mUnk_00 = 5;
    v3 = func_02017d4c(1);
    if (v3 == 0xffff) {
        data_020c6274->mUnk_00 = 4;
        WM_Reset((WirelessMessageCallback) func_02016c40);
        return 0;
    }
    if (v3 == 2) {
        return 1;
    }
    data_020c6274->mUnk_00 = 4;
    WM_Reset((WirelessMessageCallback) func_02016c40);
    return 0;
}

void func_02017b00(struct Unk02017b00 *a0) {
    s32 v1;

    v1 = a0->mUnk_02;
    if (v1 == 0) {
        return;
    }
    if (v1 != 8) {
        return;
    }
    data_020c6274->mUnk_04 = 4;
    data_020c6274->mUnk_00 = 4;
}

void func_0201790c(struct Unk0201790c *a0) {
    s32 v4;
    s32 v3;
    u32 v2;
    u32 v1;
    struct Unk0201790cZ b0;
    struct Unk0201790cY b4;

    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_00 = 4;
        WM_Reset((WirelessMessageCallback) func_02016c40);
        return;
    }
    v1 = a0->mUnk_0a;
    v2 = data_020c6260;
    v3 = a0->mUnk_08;
    if (v2 > v1) {
        data_020c6260 = v1;
        data_020c6268 = 1 << v3 - 1;
    } else if (v2 == v1) {
        data_020c6268 = data_020c6268 | (1 << v3 - 1);
    }
    v4 = func_02017d4c((u16) (v3 + 1));
    if (v4 == 0xffff) {
        data_020c6274->mUnk_00 = 2;
        data_020c6264 = func_02017c70(data_020c6268);
        switch (data_020c6274->mUnk_04) {
            case 0xf:
                data_020c6274->mUnk_00 = 3;
                OS_GetOwnerInfo((OwnerInfo *) (&b0));
                func_02018708(&b4, b4.mUnk_14 & 0xff, b0.mUnk_01);
                break;
            case 0xd:
                if (WM_SetIndCallback((void (*)(void *)) func_02017b00) != 0) {
                    data_020c6274->mUnk_00 = 4;
                    WM_Reset((WirelessMessageCallback) func_02016c40);
                    return;
                }
                func_02017c34(0x218);
                if (WM_SetParentParameter((WirelessMessageCallback) func_02017360, &data_020c62e0) == 2) {
                    return;
                }
                data_020c6274->mUnk_04 = 1;
                data_020c6274->mUnk_00 = 5;
                if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                    data_020c6274->mUnk_00 = 4;
                }
                break;
        }
    } else {
        if (v4 == 2) {
            return;
        }
        data_020c6274->mUnk_00 = 4;
        WM_Reset((WirelessMessageCallback) func_02016c40);
    }
}

void func_020177bc(struct Unk020177bc *a0) {
    switch (a0->mUnk_02) {
        case 9:
            break;
        case 0xd:
            break;
        case 0xf:
            break;
        case 0:
            switch (a0->mUnk_04) {
                case 0xa:
                    switch (data_020c6274->mUnk_04) {
                        case 1:
                            data_020c6274->mUnk_00 = 5;
                            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                                data_020c6274->mUnk_00 = 4;
                            }
                            break;
                        case 0xd:
                        case 0xe:
                        case 0xf:
                        case 0x10:
                            data_020c6274->mUnk_0c = 1;
                            data_020c6274->mUnk_00 = data_020c6274->mUnk_04;
                            break;
                    }
                    break;
                case 0xb:
                    break;
                case 0xc:
                    break;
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

void func_02017648(u32 a0, s32 a1, s32 a2) {
    u16 v10;
    struct Unk020c6274B *v9;
    s32 v6;
    struct Unk020c6274B *v5;
    s32 v4;
    struct Unk020c6274B *v3;
    struct Unk020c6274B *v2;
    u16 *v1;

    v1 = (u16 *) a1;
    if (a0 > 4) {
        return;
    }
    if (a2 % 4 != 0) {
        return;
    }
    if (!v1) {
        func_0201801c();
        v2 = data_020c6274;
        v2->mUnk_0a = v2->mUnk_0a & ~(1 << a0);
        func_0201665c(a0);
        func_02018004();
        v3 = data_020c6274;
        if (v3->mUnk_0a != 0) {
            return;
        }
        v4 = v3->mUnk_04;
        if (v4 != 0xe && v4 != 0x10) {
            return;
        }
        v3->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    func_0201801c();
    v5 = data_020c6274;
    v5->mUnk_0a = v5->mUnk_0a | (1 << a0);
    if (a2 == 0) {
        func_02018004();
        return;
    }
    v6 = data_020c6294[a0] / 2;
    v9 = data_020c6274;
    for (v10 = 0; v10 < (u16) ((u32) a2 >> 1) && v6 < v9->mUnk_14 / 2; v10++) {
        data_020c6880[a0].mUnk_00[v6] = *v1;
        v1++;
        v6++;
    }
    data_020c6294[a0] = v6 << 1;
    func_02018004();
}

void func_020175e4(struct Unk020175e4 *a0) {
    s32 v1;
    s32 v2;
    s32 v3;

    v1 = a0->mUnk_12;
    v2 = a0->mUnk_0c;
    if (a0->mUnk_02 != 0) {
        return;
    }
    v3 = a0->mUnk_04;
    switch (v3) {
        case 0x15:
            break;
        default:
            return;
        case 7:
            v2 = 1;
            break;
        case 9:
            v2 = 0;
            break;
    }
    func_02017648(v1, v2, a0->mUnk_10);
}

void func_02017434(struct Unk02017434 *a0) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    switch (a0->mUnk_08) {
        case 0:
            data_020c6274->mUnk_08 = 0;
            if (data_020c6274->mUnk_04 != 0xd && data_020c6274->mUnk_04 != 0xf) {
                return;
            }
            if (WM_SetPortCallback(0xc, (void (*)()) func_020175e4, 0) != 0) {
                data_020c6274->mUnk_04 = 1;
                if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                    data_020c6274->mUnk_00 = 4;
                }
                return;
            }
            if (StartMpWithDefaultOptions((WirelessMessageCallback) func_020177bc, data_020c6680,
                                          data_020c6274->mUnk_14, (u32) data_020c6480, data_020c6274->mUnk_10,
                                          1) == 2) {
                return;
            }
            data_020c6274->mUnk_04 = 1;
            if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
                data_020c6274->mUnk_00 = 4;
            }
            break;
        case 2:
            break;
        case 7:
            break;
        case 9:
            break;
    }
}

void func_02017360(struct Unk02017360 *a0) {
    if (a0->mUnk_02 != 0) {
        data_020c6274->mUnk_04 = 1;
        data_020c6274->mUnk_00 = 5;
        if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
            data_020c6274->mUnk_00 = 4;
        }
        return;
    }
    if (data_020c6274->mUnk_04 != 0xd && data_020c6274->mUnk_04 != 0xf) {
        return;
    }
    if (WM_StartParent((WirelessMessageCallback) func_02017434) == 2) {
        return;
    }
    data_020c6274->mUnk_04 = 1;
    data_020c6274->mUnk_00 = 5;
    if (WM_Reset((WirelessMessageCallback) func_02016c40) != 2) {
        data_020c6274->mUnk_00 = 4;
    }
}

s32 func_02017334(void) {
    if (data_020c63c0.mUnk_3c >= 8 && data_020c63c0.mUnk_44 == 0x218) {
        return 1;
    }
    return 0;
}

void func_02017294(void) {
    s32 v1;
    s32 v2;
    s32 v3;
    u16 v4;

    v1 = WM_GetAllowedChannel();
    if (v1 == 0x8000) {
        data_020c62c0.mChannel = 1;
        return;
    }
    if (v1 == 0) {
        data_020c62c0.mChannel = 1;
        return;
    }
    v2 = 0;
    v3 = data_020c62c0.mChannel;
    do {
        v4 = v3 % 0x10;
        if ((v1 & (1 << v4)) != 0) {
            data_020c62c0.mChannel = v4 + 1;
            return;
        }
        v2++;
        v3++;
    } while (v2 < 0x10);
    data_020c62c0.mChannel = 1;
}

s32 func_02017158(void) {
    struct Unk020c6320 *v4;
    u16 v3;
    struct Unk020c6320 *v2;
    u16 v1;

    for (v1 = 0; v1 < 4; v1++) {
        v2 = &data_020c6320[v1];
        if (func_02017fa4(&v2->mUnk_20, data_020c63c0.mUnk_04, 6) == 0) {
            data_020c6284[v1] = 1;
            func_02017fec(v2, data_020c63c0.mUnk_50, 0x20);
            return v1;
        }
    }
    for (v3 = 0; v3 < 4; v3++) {
        v4 = &data_020c6320[v3];
        if (v4->mUnk_20 == 0 && v4->mUnk_21 == 0 && v4->mUnk_22 == 0 && v4->mUnk_23 == 0 && v4->mUnk_24 == 0 &&
            v4->mUnk_25 == 0) {
            func_02017fec(&v4->mUnk_20, data_020c63c0.mUnk_04, 6);
            func_02017fec(v4, data_020c63c0.mUnk_50, 0x20);
            data_020c6284[v3] = 1;
            return v3;
        }
    }
    return 4;
}
