#pragma once

#include "types.h"

struct Unk0200cc94W;
struct Unk0200cc94X;
struct Unk0200cc94Y;
struct Unk0200cc94Z;
struct Unk0200cddcY;
struct Unk0200cddcZ;
struct Unk0200ced0X;
struct Unk0200ced0Y;
struct Unk0200ced0Z;
struct Unk0200d0a4Z;
struct Unk0200d250Z;
struct Unk0200d794Z;
struct Unk0200d82c;

struct Unk0200cc94Y {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200cc94X {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200cc94W {
    /* 000 */ struct Unk0200cc94Z *mUnk_00;
    /* 004 */ s32 pad_04[13];
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mUnk_44[0xc0];
    /* 104 */ s32 mUnk_104;
    /* 108 */ s32 pad_108[1];
    /* 10c */ struct Unk0200cc94Y mUnk_10c;
    /* 110 */ s32 pad_110[1];
    /* 114 */ s32 mUnk_114;
    /* 118 */ s32 pad_118[2];
    /* 120 */ struct Unk0200cc94X mUnk_120;
};

struct Unk0200cc94Z {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[2];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ s32 mUnk_14;
};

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

struct Unk0200ced0Y {
    /* 0 */ s32 pad_00[1];
};

struct Unk0200ced0X {
    /* 000 */ struct Unk0200ced0Z *mUnk_00;
    /* 004 */ s32 pad_04[6];
    /* 01c */ void *mUnk_1c;
    /* 020 */ void *mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 pad_28[1];
    /* 02c */ s32 mUnk_2c;
    /* 030 */ s32 mUnk_30;
    /* 034 */ s32 mUnk_34;
    /* 038 */ s32 (*mUnk_38)();
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[1];
    /* 044 */ u8 mUnk_44[0xc8];
    /* 10c */ u8 mUnk_10c[0x8];
    /* 114 */ s32 mUnk_114;
    /* 118 */ s32 pad_118[2];
    /* 120 */ struct Unk0200ced0Y mUnk_120;
};

struct Unk0200ced0Z {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 pad_04[2];
    /* 0c */ void *mUnk_0c;
    /* 10 */ void *mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0200d0a4Z {
    /* 000 */ s32 pad_00[7];
    /* 01c */ s32 mUnk_1c;
    /* 020 */ s32 mUnk_20;
    /* 024 */ s32 mUnk_24;
    /* 028 */ s32 mUnk_28;
    /* 02c */ s32 pad_2c[3];
    /* 038 */ s32 mUnk_38;
    /* 03c */ s32 mUnk_3c;
    /* 040 */ s32 pad_40[53];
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

struct Unk0200d794Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s32 mUnk_08;
};

struct Unk0200d82c {
    /* 000 */ s32 *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ u8 pad_08[0x10c];
    /* 114 */ s32 mUnk_114;
};

extern s32 data_020c5340;
void DC_InvalidateRange(void *, u32);
void DC_WaitWriteBufferEmpty(void);

void func_0200ca98(s32 a0);
s32 func_0200cc88(void);
s32 func_0200cc94(s32 a0);
s32 func_0200cddc(u16 *a0, u16 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void func_0200ced0(struct Unk0200ced0X *a0);
s32 func_0200d08c(void);
void func_0200d098(void);
void CARD_Init(void);
void func_0200d250();
