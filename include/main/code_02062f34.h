#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk02062f34Z;
struct Unk02063010X;
struct Unk02063010Y;
struct Unk02063010Z;
struct Unk0206313cX;
struct Unk0206335cY;
struct Unk0206335cZ;
struct Unk0206343cX;
struct Unk020634c8X;
struct Unk020634c8Y;
struct Unk020634c8Z;
struct Unk0206365cT;
struct Unk0206365cW;
struct Unk0206365cX;
struct Unk020637b4X;
struct Unk020637b4Y;
struct Unk020638bcY;
struct Unk020639b0W;
struct Unk020639b0X;
struct Unk020639b0Z;
struct Unk02063b84Y;
struct Unk0206dd7c;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02062f34Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[19];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 pad_64[2];
    /* 6c */ s32 mUnk_6c;
};

struct Unk02063010X {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02063010Z *mUnk_1c[2];
    /* 24 */ struct Unk02063010Y *mUnk_24;
    /* 28 */ s32 pad_28[14];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c;
};

struct Unk02063010Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02063010Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206313cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[11];
};

struct Unk0206335cY {
    /* 0 */ s32 (*mUnk_00)();
};

struct Unk0206335cZ {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk0206343cX {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk020634c8Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk020634c8X {
    /* 0 */ struct Unk020634c8Z mUnk_00;
};

struct Unk020634c8Y {
    /* 00 */ struct Unk020634c8Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk0206365cT {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk0206365cW *mUnk_34[8];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ s32 pad_58[2];
    /* 60 */ s32 mUnk_60;
    /* 64 */ s32 mUnk_64;
    /* 68 */ u16 mUnk_68;
    /* 6a */ u8 pad_6a[0x6];
    /* 70 */ u16 mUnk_70;
};

struct Unk0206365cW {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206365cX *mUnk_1c;
};

struct Unk0206365cX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020637b4X {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk020637b4Y *mUnk_34[12];
    /* 64 */ s32 mUnk_64;
    /* 68 */ u16 mUnk_68;
};

struct Unk020637b4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk020638bcY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ s32 (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk020552c0Z *mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk020639b0W {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk020639b0Z *mUnk_30;
    /* 34 */ struct Unk0202f35c *mUnk_34[8];
    /* 54 */ struct Unk0210bc6c *mUnk_54;
    /* 58 */ struct Unk020639b0X *mUnk_58;
    /* 5c */ s32 pad_5c[2];
    /* 64 */ s32 mUnk_64;
    /* 68 */ u16 mUnk_68;
    /* 6a */ u8 pad_6a[0x4];
    /* 6e */ u16 mUnk_6e;
};

struct Unk020639b0X {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020639b0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
};

struct Unk02063b84Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206dd7c *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

extern struct Unk0206335cZ data_020843c0;
extern struct Unk020634c8X data_020843d4;
extern struct Unk0206343cX data_020843f0;
extern s32 (*data_020bd2c8[])();
extern s32 (*data_02112780)();
extern struct Unk020d34c4 data_02112784;
extern struct Unk020d34c4 data_021128bc;
extern u8 data_02112924[];
extern s32 data_02112990;
extern struct Unk020d34c4 data_02112994;

void func_02062f34(void);
void func_02063010(void);
void func_020630f8(void);
void func_0206313c(void);
void func_0206335c(void);
void func_02063408(void);
void func_0206343c(void);
s32 func_020634c8(void);
void func_02063550(void);
void func_0206356c(void);
void func_020635a8(void);
void func_02063650(void);
void func_0206365c(void);
void func_020637b4(void);
void func_020638a0(s32 a0);
void func_020638b0(void);
void func_020638bc(void);
void func_020639b0(void);
void func_02063b84(void);
