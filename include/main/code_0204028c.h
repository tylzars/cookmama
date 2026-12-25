#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0204028cY;
struct Unk0204028cZ;
struct Unk0204054cV;
struct Unk0204054cX;
struct Unk0204054cY;
struct Unk0204054cZ;
struct Unk0204072cW;
struct Unk0204072cX;
struct Unk0204072cY;
struct Unk02040810W;
struct Unk02040810X;
struct Unk02040810Y;
struct Unk020408f4V;
struct Unk020408f4W;
struct Unk020408f4Z;
struct Unk02040c0cX;
struct Unk02040c0cY;
struct Unk02040c0cZ;
struct Unk020d34c4;
struct Unk0210b878B;
struct Unk0210bc6c;

struct Unk0204028cY {
    /* 00 */ u8 *mUnk_00[5];
};

struct Unk0204028cZ {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x26];
    /* 2a */ s16 mUnk_2a[7];
    /* 38 */ s16 mUnk_38;
};

struct Unk0204054cV {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s16 mUnk_28;
};

struct Unk0204054cX {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0204054cY {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk0204054cZ {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk0204072cW {
    /* 00 */ struct Unk0210bc6c *mUnk_00;
    /* 04 */ s32 pad_04[17];
    /* 48 */ struct Unk0204072cX *mUnk_48;
    /* 4c */ s32 pad_4c[7];
    /* 68 */ struct Unk0204072cY *mUnk_68;
};

struct Unk0204072cX {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0204072cY {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

struct Unk02040810W {
    /* 00 */ s32 pad_00[11];
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
    /* 30 */ s32 pad_30[11];
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ s32 pad_60[2];
    /* 68 */ struct Unk02040810X *mUnk_68;
    /* 6c */ s32 pad_6c[4];
    /* 7c */ struct Unk02040810Y *mUnk_7c;
};

struct Unk02040810X {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mUnk_0a;
};

struct Unk02040810Y {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct Unk020408f4V {
    /* 00 */ struct Unk0210bc6c *mUnk_00[23];
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ s32 pad_60[2];
    /* 68 */ struct Unk020408f4W *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
};

struct Unk020408f4W {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk020408f4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u8 pad_2a[0xc];
    /* 36 */ s16 mUnk_36;
};

struct Unk02040c0cX {
    /* 00 */ u8 *mUnk_00[5][5];
};

struct Unk02040c0cY {
    /* 00 */ u8 *mUnk_00[5];
};

struct Unk02040c0cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mUnk_1c;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22[5];
    /* 2c */ s16 mUnk_2c;
};

extern struct Unk0204028cY data_02082908;
extern struct Unk0204028cY data_0208291c;
extern struct Unk02040c0cY data_02082944;
extern struct Unk02040c0cX data_02082990;
extern s32 data_020b7b40[];
extern u8 data_020b7fc4[];
extern u8 data_020b7fcc[];
extern struct Unk0210b878B *data_0210e05c;
extern s16 data_0210e060[];
extern u8 data_0210e094[];
extern u8 data_0210e0e0[];
extern u8 data_0210e110[];
extern struct Unk020d34c4 data_0210e134;
extern struct Unk020d34c4 data_0210e204;
extern struct Unk020d34c4 data_0210e26c;
extern u8 data_0210e2d4[];

void func_0204028c(void);
void func_0204054c(void);
void func_0204072c(void);
void func_02040810(void);
void func_020408f4(void);
void func_02040c0c(void);
