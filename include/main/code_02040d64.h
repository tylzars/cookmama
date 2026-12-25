#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk02040d64Z;
struct Unk020410b4Z;
struct Unk02041190Z;
struct Unk02041398X;
struct Unk02041454Z;
struct Unk02041654Y;
struct Unk020416dcW;
struct Unk020416dcX;
struct Unk020416dcY;
struct Unk020416dcZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02040d64Z {
    /* 00 */ struct Unk0210bc6c *mUnk_00[18];
    /* 48 */ struct Unk0210bc6c *mUnk_48;
    /* 4c */ struct Unk0210bc6c *mUnk_4c;
    /* 50 */ struct Unk0210bc6c *mUnk_50;
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ s32 pad_5c[3];
    /* 68 */ struct Unk0210bc6c *mUnk_68;
    /* 6c */ struct Unk0210bc6c *mUnk_6c;
    /* 70 */ struct Unk0210bc6c *mUnk_70;
    /* 74 */ s32 pad_74[2];
    /* 7c */ struct Unk0210bc6c *mUnk_7c;
};

struct Unk020410b4Z {
    /* 00 */ char *mUnk_00[5];
};

struct Unk02041190Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u8 pad_28[0x2];
    /* 2a */ s16 mUnk_2a[7];
    /* 38 */ s16 mUnk_38;
};

struct Unk02041398X {
    /* 0 */ struct Unk020226d0 mUnk_00[6];
};

struct Unk02041454Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02041654Y {
    /* 0 */ s32 pad_00[3];
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk020416dcW {
    /* 00 */ struct Unk020416dcZ *mUnk_00[10];
    /* 28 */ struct Unk020416dcY *mUnk_28;
};

struct Unk020416dcX {
    /* 00 */ u8 pad_00[0x2a];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x1a];
    /* 46 */ s16 mUnk_46;
    /* 48 */ s16 mUnk_48;
    /* 4a */ u8 pad_4a[0x2];
    /* 4c */ s16 mUnk_4c;
};

struct Unk020416dcY {
    /* 00 */ s32 pad_00[4];
    /* 10 */ u16 mUnk_10;
};

struct Unk020416dcZ {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0x6];
    /* 10 */ u16 mUnk_10;
};

extern struct Unk020410b4Z data_02082930;
extern u8 data_02082958[];
extern struct Unk02041398X data_020829f4;
extern u8 data_020b7fd4[];
extern char data_0210e074[];
extern struct Unk020d34c4 data_0210e19c;
extern u8 data_0210e33c[];
extern struct Unk0210bc6c *data_0210e3a8[0x1c];

void func_02040d64(void);
s32 func_02041094(void);
void func_020410b4(void);
void func_02041190(void);
void func_02041364(void);
void func_02041398(void);
s32 func_02041454(void);
void func_0204150c(void);
void func_02041548(void);
void func_02041620(void);
void func_02041654(void);
void func_020416dc(void);
