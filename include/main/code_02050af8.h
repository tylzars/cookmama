#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02050af8U;
struct Unk02050af8V;
struct Unk02050af8Z;
struct Unk02050d6cU;
struct Unk02050d6cV;
struct Unk02050d6cZ;
struct Unk020510d8Z;
struct Unk020511f4Z;
struct Unk02051374Y;
struct Unk02051374Z;
struct Unk02051450Z;
struct Unk02051618Z;
struct Unk020bac26;
struct Unk020d3328;
struct Unk020d34c4;
struct Unk0210bc6c;
struct Unk02110b7c;

struct Unk02050af8U {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[4];
};

struct Unk02050af8V {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[4];
};

struct Unk02050af8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

struct Unk02050d6cU {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ struct Unk0210bc6c *mUnk_04;
};

struct Unk02050d6cV {
    /* 0 */ s16 mUnk_00;
    /* 2 */ s16 mUnk_02;
};

struct Unk02050d6cZ {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[1];
    /* 34 */ s16 mUnk_34[1];
};

struct Unk020510d8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 pad_30[5];
    /* 44 */ s16 mUnk_44;
};

struct Unk020511f4Z {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk02051374Y {
    /* 0 */ s32 mUnk_00[2];
};

struct Unk02051374Z {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk02051450Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk02051618Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mUnk_2c;
};

struct Unk020bac26 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk02110b7c {
    /* 00 */ struct Unk0210bc6c *mUnk_00[4];
    /* 10 */ struct Unk0210bc6c *mUnk_10;
    /* 14 */ struct Unk0210bc6c *mUnk_14;
    /* 18 */ struct Unk0210bc6c *mUnk_18;
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
};

extern u8 data_020837d4[];
extern u8 data_020837e8[];
extern u8 data_02083820[];
extern u8 data_020bac24[];
extern struct Unk020bac26 data_020bac26[];
extern u8 data_020bac28[];
extern struct Unk02050d6cV data_020baeb8[];
extern u8 data_020baed8[];
extern struct Unk02050d6cU data_021108bc;
extern struct Unk02050af8U data_021108d4[];
extern struct Unk020d34c4 data_02110964;
extern u8 data_02110a34[];
extern u8 data_02110a9c[];
extern u8 data_02110b04[];
extern s32 data_02110b6c;
extern struct Unk020d3328 *data_02110b70;
extern struct Unk02110b7c data_02110b7c;
extern u8 data_02110b8c[];
extern u8 data_02110b94[];
extern struct Unk020d34c4 data_02110b9c;
extern u8 data_02110c04[];

void func_02050af8(void);
void func_02050d6c(void);
s32 func_02051090(void);
void func_020510a4(void);
void func_020510d8(void);
void func_020511f4(void);
void func_02051340(void);
void func_02051374(void);
s32 func_02051450(void);
void func_020514f8(void);
void func_02051534(void);
void func_020515d4(void);
void func_02051618(void);
void func_0205168c(void);
