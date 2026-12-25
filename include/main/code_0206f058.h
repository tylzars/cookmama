#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk0206f058U;
struct Unk0206f058V;
struct Unk0206f058W;
struct Unk0206f058X;
struct Unk0206f058Z;
struct Unk0206f56cW;
struct Unk0206f56cX;
struct Unk0206f56cY;
struct Unk0206f56cZ;
struct Unk0206fb00S;
struct Unk0206fbb0Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0206f058U {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0206f058Z *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0206f058X *mUnk_24;
    /* 28 */ struct Unk0206f058W *mUnk_28;
    /* 2c */ struct Unk0206f058V *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[1];
    /* 50 */ s32 mUnk_50;
};

struct Unk0206f058V {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0206f058W {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0206f058X {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0206f058Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk0206f56cW {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ struct Unk0206f56cZ *mUnk_24;
    /* 28 */ struct Unk0206f56cY *mUnk_28;
    /* 2c */ struct Unk0206f56cX *mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[5];
    /* 4c */ s32 mUnk_4c;
};

struct Unk0206f56cX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206f56cY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0206f56cZ {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk0206fb00S {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk0206fbb0Z {
    /* 0 */ s32 mUnk_00[14];
};

extern u8 data_02084ac4[];
extern struct Unk0206fb00S data_02084afc;
extern u8 data_020bf374[];
extern struct Unk020d34c4 data_02113a24;
extern u8 data_02113af4[];

void func_0206f058(void);
void func_0206f56c(void);
void func_0206f7c4(void);
void func_0206fa5c(void);
void func_0206facc(void);
void func_0206fb00(void);
s32 func_0206fbb0(void);
void func_0206fc74(void);
void func_0206fc90(void);
