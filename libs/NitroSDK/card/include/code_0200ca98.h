#pragma once

#include "types.h"
#include "code_0200c754.h"

struct Unk0200d794Z;

struct Unk0200d794Z {
    /* 00 */ void (*mUnk_00)(struct Unk0200d794Z *a0);
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 pad_0c[5];
    /* 20 */ u32 mUnk_20[128];
};

struct Unk0200cddcZ;
struct Unk0200cddcY;
struct Unk0200d250Z;

struct Unk0200cddcZ {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200cddcY {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[6];
    /* 01c */ u16 *mUnk_1c;
    /* 020 */ u16 *mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 pad_28[1];
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 mUnk_34;
    /* 038 */ s32 mUnk_38;
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[49];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[1];
    /* 10c */ struct Unk0200cddcZ mUnk_10c;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mUnk_114;
};

struct Unk0200d250Z {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 pad_04[13];
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mUnk_44[0xc8];
    /* 10c */ u8 mUnk_10c[0x8];
    /* 114 */ s32 mUnk_114;
};

extern struct Unk0200d794Z data_020c5340;
void DC_InvalidateRange(void *, u32);
void DC_WaitWriteBufferEmpty(void);

void func_0200ca98(s32 a0);
s32 func_0200cc88(void);
s32 func_0200cc94(s32 a0);
s32 func_0200cddc(u16 *a0, u16 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void func_0200ced0(CARDiCommon *a0);
s32 func_0200d08c(void);
void func_0200d098(void);
void CARD_Init(void);
void func_0200d128(u32 a0, u32 a1, u8 *a2, u32 a3, void (*a4)(void *), void *a5, s32 a6);
void func_0200d250(CARDiCommon *a0);
