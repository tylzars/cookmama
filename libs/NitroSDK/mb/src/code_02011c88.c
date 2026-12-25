#include "code_02011c88.h"
#include "code_020066a0.h"
#include "code_02011c04.h"
#include "multiboot_beacon_and_game_info.h"
#include "wireless_beacon_wep_settings.h"

// non-matching: size, frame: 12 bytes larger (0x2b0 vs 0x2a4); 84 words differ (first +0x34)
void MBi_SendVolatBeacon(u32 a0, u16 a1, u32 a2) {
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    u32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    u16 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;

    v1 = a0;
    v2 = a1;
    v3 = a2;
    if (*(u8 *) ((u8 *) &mbss + 0xe) != *(u8 *) ((u8 *) *(s32 *) ((u8 *) &mbss + 4) + 0x4b4)) {
        MBi_InitSendVolatBeacon();
    }
    v4 = *(s32 *) ((u8 *) &mbss + 4);
    v5 = *(u8 *) ((u8 *) &mbss + 0x11);
    *(u8 *) ((u8 *) gGameInfoBlock + 4) = (*(u8 *) ((u8 *) gGameInfoBlock + 4) & ~3) | 2;
    v6 = *(u8 *) ((u8 *) &mbss + 0xe);
    v7 = *(u8 *) ((u8 *) gGameInfoBlock + 4);
    *(u8 *) ((u8 *) gGameInfoBlock + 5) = *(u8 *) ((u8 *) v4 + 0x4b3);
    *(u8 *) ((u8 *) gGameInfoBlock + 6) = v6;
    *(s32 *) ((u8 *) gGameInfoBlock) = *(s32 *) ((u8 *) v4 + 0x4b8);
    *(u8 *) ((u8 *) gGameInfoBlock + 4) = (v7 & ~0xfc) | (*(u8 *) ((u8 *) v4 + 0x4b5) & 0x3f) << 2;
    *(u8 *) ((u8 *) &mbss + 0x11) = v5 + 1;
    *(u8 *) ((u8 *) gGameInfoBlock + 7) = v5;
    v8 = *(s32 *) ((u8 *) data_020c6088);
    *(u8 *) ((u8 *) gGameInfoBlock + 0xa) = *(u8 *) ((u8 *) v4 + 0x358);
    *(u16 *) ((u8 *) gGameInfoBlock + 0xc) = *(u16 *) ((u8 *) v4 + 0x35a);
    *(u16 *) ((u8 *) gGameInfoBlock + 0xe) = *(u16 *) ((u8 *) v4 + 0x35c);
    if (v8 == 0 && (v9 = *(s32 *) ((u8 *) &data_020c608c)) != 0) {
        ((s32(*)()) v9)(*(s32 *) ((u8 *) v4 + 0x4b8));
    }
    v10 = (s32) gGameInfoBlock;
    v11 = *(s32 *) ((u8 *) &mbss + 4);
    v12 = 0;
    do {
        v12++;
        *(u8 *) ((u8 *) v10 + 0x68) = *(u8 *) ((u8 *) v11 + 0x4a8);
        v11++;
        v10++;
    } while (v12 < 8);
    MIi_CpuClear16(0, (void *) ((s32) data_020c60d0), 0x58);
    v13 = 0;
    v14 = *(s32 *) ((u8 *) &mbss + 4);
    v15 = (s32) data_020c60d0;
    v16 = 0;
    v17 = *(u16 *) ((u8 *) v14 + 0x4b0) ^ *(u16 *) ((u8 *) v14 + 0x35a);
    do {
        v18 = 2 << v16;
        if ((v17 & v18) != 0) {
            MIi_CpuCopy16((void *) (*(s32 *) ((u8 *) &mbss + 4) + 0x35e + v16 * 0x16), (void *) v15, 0x16);
            v13++;
            v15 += 0x16;
            v19 = *(s32 *) ((u8 *) &mbss + 4);
            *(u16 *) ((u8 *) v19 + 0x4b0) |= v18;
            if (v13 == 4) {
                break;
            }
        }
        v16++;
    } while (v16 < 0xf);
    if (v13 < 4) {
        *(u8 *) ((u8 *) data_020c60d0 + v13 * 0x16) &= ~0xf0;
    }
    *(u16 *) ((u8 *) gGameInfoBlock + 8) = 0;
    v20 = *(s32 *) ((u8 *) &mbss + 4);
    *(u16 *) ((u8 *) gGameInfoBlock + 8) = MBi_calc_cksum((u16 *) ((s32) data_020c60c8), 0x68);
    if (*(u16 *) ((u8 *) v20 + 0x4b0) == *(u16 *) ((u8 *) v20 + 0x35a)) {
        *(u8 *) ((u8 *) &mbss + 0xc) = 1;
    }
    WM_SetGameInfo(0, (void *) ((s32) gGameInfoBlock), 0x70, v1, v2, (v3 | 3) & 0xff);
    if (*(s32 *) ((u8 *) data_020c6088) != 1) {
        return;
    }
    v21 = *(s32 *) ((u8 *) &data_020c608c);
    if (v21 == 0) {
        return;
    }
    ((s32(*)()) v21)(*(s32 *) ((u8 *) *(s32 *) ((u8 *) &mbss + 4) + 0x4b8));
}
