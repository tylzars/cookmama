#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02025f2cZ;
struct Unk0202f35c;
struct Unk020552c0Z;
struct Unk02066014X;
struct Unk02066014Z;
struct Unk02066218Z;
struct Unk02066550Z;
struct Unk020666f8W;
struct Unk020666f8Y;
struct Unk020666f8Z;
struct Unk020667c8X;
struct Unk020667c8Y;
struct Unk020667c8Z;
struct Unk020668f4Z;
struct Unk02066974Z;
struct Unk02066a10X;
struct Unk02066c00X;
struct Unk02066c6cX;
struct Unk02066c6cY;
struct Unk02066c6cZ;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk02066014X {
    /* 00 */ s32 pad_00[10];
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
};

struct Unk02066014Z {
    /* 00 */ s32 pad_00[15];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u8 pad_42[0x2];
    /* 44 */ u16 mUnk_44;
    /* 46 */ u16 mUnk_46;
};

struct Unk02066218Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ s32 pad_34[2];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u8 pad_42[0x2];
    /* 44 */ u16 mUnk_44;
    /* 46 */ u16 mUnk_46;
};

struct Unk02066550Z {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
    /* 34 */ struct Unk0210bc6c *mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u16 mUnk_42;
    /* 44 */ u8 pad_44[0x2];
    /* 46 */ u16 mUnk_46;
};

struct Unk020666f8W {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 pad_08[1];
};

struct Unk020666f8Y {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk020666f8Z *mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u8 pad_40[0x6];
    /* 46 */ u16 mUnk_46;
};

struct Unk020666f8Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020667c8X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk020667c8Z *mUnk_1c[5];
    /* 30 */ struct Unk020667c8Y *mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u8 pad_40[0x6];
    /* 46 */ u16 mUnk_46;
};

struct Unk020667c8Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020667c8Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ void *mUnk_1c;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk020668f4Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[9];
    /* 38 */ s32 mUnk_38;
    /* 3c */ u8 pad_3c[0xa];
    /* 46 */ u16 mUnk_46;
};

struct Unk02066974Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[13];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u8 pad_42[0x4];
    /* 46 */ u16 mUnk_46;
};

struct Unk02066a10X {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0202f35c *mUnk_1c[5];
    /* 30 */ struct Unk020552c0Z *mUnk_30;
    /* 34 */ struct Unk020552c0Z *mUnk_34;
};

struct Unk02066c00X {
    /* 0 */ struct Unk020226d0 mUnk_00[2];
};

struct Unk02066c6cZ {
    /* 0 */ s32 pad_00[7];
};

struct Unk02066c6cX {
    /* 0 */ struct Unk02066c6cZ mUnk_00;
};

struct Unk02066c6cY {
    /* 00 */ struct Unk02066c6cZ mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

extern struct Unk02066c6cX data_02084594;
extern struct Unk02066c00X data_020845b0;
extern s32 (*data_020bd970[])();
extern void (*data_02112c0c)();
extern struct Unk020d34c4 data_02112c78;
extern u8 data_02112ce0[];

void func_02066014(void);
void func_02066218(void);
void func_020663b4(void);
void func_02066550(void);
void func_020666f8(void);
void func_020667c8(void);
void func_02066854(void);
void func_02066880(void);
void func_020668f4(void);
void func_02066974(void);
void func_020669e0(void);
void func_02066a10(void);
void func_02066b78(void);
void func_02066bcc(void);
void func_02066c00(void);
s32 func_02066c6c(void);
