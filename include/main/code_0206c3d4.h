#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk0202f35c;
struct Unk020553c0Y;
struct Unk0206c3d4Y;
struct Unk0206c3d4Z;
struct Unk0206c454Z;
struct Unk0206c5e8Y;
struct Unk0206c8d4Z;
struct Unk0206c970X;
struct Unk0206c9f8X;
struct Unk0206c9f8Y;
struct Unk0206c9f8Z;
struct Unk0206cd90X;
struct Unk0206cd90Y;
struct Unk0206cd90Z;
struct Unk020d34c4;
struct Unk0211372cB;

struct Unk0206c3d4Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ void *mUnk_1c;
    /* 20 */ struct Unk0206c3d4Z *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0206c3d4Z {
    /* 00 */ s32 pad_00[18];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
};

struct Unk0206c454Z {
    /* 0 */ s32 mUnk_00[3];
};

struct Unk0206c5e8Y {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u8 pad_0c[0xe];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206c8d4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0202f35c *mUnk_1c;
};

struct Unk0206c970X {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk0206c9f8Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk0206c9f8X {
    /* 0 */ struct Unk0206c9f8Z mUnk_00;
};

struct Unk0206c9f8Y {
    /* 00 */ struct Unk0206c9f8Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0206cd90Z {
    /* 0 */ s32 pad_00[10];
};

struct Unk0206cd90X {
    /* 0 */ struct Unk0206cd90Z mUnk_00;
};

struct Unk0206cd90Y {
    /* 00 */ struct Unk0206cd90Z mUnk_00;
    /* 28 */ s32 pad_28[1];
};

struct Unk0211372cB {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk020553c0Y *mUnk_1c[3];
    /* 28 */ s32 *mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

extern u8 data_0208490c[];
extern struct Unk0206c9f8X data_02084918;
extern struct Unk0206c970X data_02084934;
extern struct Unk0206cd90X data_020849d4;
extern u8 data_020bed98[];
extern struct Unk020d34c4 data_02113524;
extern struct Unk020d34c4 data_0211358c;
extern struct Unk020d34c4 data_0211365c;
extern u8 data_021136c4[];
extern struct Unk0211372cB *data_0211372c;
extern struct Unk020d34c4 data_02113730;

void func_0206c3d4(void);
void func_0206c454(void);
void func_0206c5e8(void);
void func_0206c8d4(void);
void func_0206c93c(void);
void func_0206c970(void);
s32 func_0206c9f8(void);
void func_0206ca80(void);
void func_0206ca9c(void);
void func_0206cad8(void);
s32 func_0206cb6c(void);
void func_0206cba8(void);
struct Unk020553c0Y *func_0206cc54(void);
void func_0206cd50(void);
void func_0206cd7c(void);
void func_0206cd90(void);
void func_0206cdf8(void);
void func_0206ce20(s32 (**a0)(), s32 a1, s32 a2);
void func_0206ce78(void *a0, s32 a1);
