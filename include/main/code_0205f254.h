#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk020553c0Y;
struct Unk0205f254X;
struct Unk0205f254Y;
struct Unk0205f254Z;
struct Unk0205f3fcY;
struct Unk0205f59cV;
struct Unk0205f59cW;
struct Unk0205f59cY;
struct Unk0205f59cZ;
struct Unk0205f774Y;
struct Unk0205f774Z;
struct Unk0205f8dcX;
struct Unk0205f8dcZ;
struct Unk0205fa38X;
struct Unk0205fa38Z;
struct Unk0205fba4X;
struct Unk0205fba4Z;
struct Unk0205fc00X;
struct Unk0205fc00Z;
struct Unk0205fd40Y;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205f254X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0205f254Y *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205f254Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c[10];
    /* 44 */ s32 mUnk_44;
};

struct Unk0205f254Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk0205f3fcY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk020553c0Y *mUnk_20;
    /* 24 */ struct Unk020553c0Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205f59cV {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x2];
};

struct Unk0205f59cW {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0205f59cZ *mUnk_1c;
    /* 20 */ struct Unk0205f59cY *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk0205f59cY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk0205f59cZ {
    /* 00 */ s32 pad_00[12];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
};

struct Unk0205f774Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ struct Unk0205f774Z *mUnk_24;
};

struct Unk0205f774Z {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u8 pad_0a[0xa];
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

struct Unk0205f8dcX {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205f8dcZ *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk0205f8dcZ {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c[1];
};

struct Unk0205fa38X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205fa38Z *mUnk_1c;
    /* 20 */ struct Unk020553c0Y *mUnk_20;
    /* 24 */ struct Unk020553c0Y *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0205fa38Z {
    /* 00 */ s32 pad_00[14];
    /* 38 */ s32 mUnk_38;
};

struct Unk0205fba4X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205fba4Z *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0205fba4Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0205fc00X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205fc00Z *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0205fc00Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mUnk_1c[4];
    /* 2c */ s32 mUnk_2c;
};

struct Unk0205fd40Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk020552c0Z *mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

extern struct Unk0205f254Z data_0208418c;
extern s32 data_020bcdf0[];
extern s32 data_020bce00[];
extern s32 data_0211224c;
extern struct Unk020d34c4 data_02112254;
extern u8 data_021122bc[];
extern u8 data_02112324[];

void func_0205f254(void);
void func_0205f3fc(void);
struct Unk020553c0Y *func_0205f4f0(s32 a0);
void func_0205f59c(void);
void func_0205f774(s32 a0);
void func_0205f8dc(void);
void func_0205fa38(void);
void func_0205fba4(void);
void func_0205fc00(void);
void func_0205fd40(void);
struct Unk0202f35c *func_0205fde8(void);
