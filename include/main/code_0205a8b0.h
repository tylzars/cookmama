#pragma once

#include "types.h"

struct Unk0205a8b0Y;
struct Unk0205a8b0Z;
struct Unk0205adb8Y;
struct Unk0205adb8Z;
struct Unk0205aed8Z;
struct Unk0205b010V;
struct Unk0205b010W;
struct Unk0205b010Y;
struct Unk0205b010Z;
struct Unk0205b1c4W;
struct Unk0205b1c4X;
struct Unk0205b1c4Y;
struct Unk0205b1c4Z;
struct Unk0210bc6c;
struct Unk0210c0bc;

struct Unk0205a8b0Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk0205a8b0Z *mUnk_1c;
    /* 20 */ struct Unk0205a8b0Z *mUnk_20;
    /* 24 */ s16 mUnk_24;
    /* 26 */ u8 pad_26[0xa];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk0205a8b0Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
    /* c */ u16 mUnk_0c;
    /* e */ u16 mUnk_0e;
};

struct Unk0205adb8Y {
    /* 00 */ s32 pad_00[9];
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x2];
    /* 2e */ u16 mUnk_2e;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
};

struct Unk0205adb8Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ s32 pad_20[4];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk0205aed8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[7];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mUnk_3c;
};

struct Unk0205b010V {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk0205b010Z *mUnk_20;
    /* 24 */ struct Unk0205b010Y *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0205b010W *mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk0205b010W {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205b010Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
};

struct Unk0205b010Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0205b1c4W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk0205b1c4Z *mUnk_20;
    /* 24 */ struct Unk0205b1c4Y *mUnk_24;
    /* 28 */ struct Unk0205b1c4X *mUnk_28;
    /* 2c */ s32 pad_2c[2];
    /* 34 */ s32 mUnk_34;
};

struct Unk0205b1c4X {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0205b1c4Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
};

struct Unk0205b1c4Z {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
};

extern s32 (*data_02111ce8)();

void func_0205a8b0(void);
void func_0205adb8(void);
void func_0205aed8(void);
void func_0205b010(void);
void func_0205b1c4(void);
