#pragma once

#include "types.h"
#include "multiboot_request_data_pieces.h"

struct Unk020106e0B;
struct Unk020106e0C;
struct Unk020106e0E;
struct Unk020c613cB;

struct Unk020106e0B {
    /* 00 */ u8 pad_00[0x2a];
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 pad_2f[0x5a5];
};

struct Unk020106e0C {
    /* 0 */ u8 pad_00[0x16];
};

struct Unk020106e0E {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x5d2];
};

struct Unk020c613cB {
    /* 0000 */ struct Unk020106e0B mUnk_00[3];
    /* 117c */ u8 pad_117c[0x19a];
    /* 1316 */ u16 mUnk_1316;
    /* 1318 */ s32 mUnk_1318;
    /* 131c */ s32 mUnk_131c;
    /* 1320 */ s32 mUnk_1320;
    /* 1324 */ u8 pad_1324[0x1c];
    /* 1340 */ struct Unk020106e0C mUnk_1340[15];
    /* 148a */ u16 mUnk_148a[15];
    /* 14a8 */ s32 mUnk_14a8[15];
    /* 14e4 */ void (*mUnk_14e4)(s32, s32, s32);
    /* 14e8 */ s32 mUnk_14e8[15];
    /* 1524 */ u8 mUnk_1524;
    /* 1525 */ u8 mUnk_1525;
    /* 1526 */ s8 mUnk_1526[15];
    /* 1535 */ u8 mUnk_1535;
    /* 1536 */ u16 mUnk_1536;
    /* 1538 */ MbRequestPieceBuf mUnk_1538;
    /* 1754 */ u16 mUnk_1754[26];
    /* 1788 */ u8 mUnk_1788[0x5c6];
    /* 1d4e */ struct Unk020106e0E mUnk_1d4e[15];
    /* 74ba */ u8 pad_74ba[0xe];
    /* 74c8 */ s32 mUnk_74c8;
    /* 74cc */ u8 pad_74cc[0x853];
    /* 7d1f */ u8 mUnk_7d1f[0x4];
};

extern u16 data_020c6130;
extern void *data_020c6134;
extern struct Unk020c613cB *mbc;

s32 MBi_StartParentCore(u16 channel);
s32 MBi_StartCommon(void);
