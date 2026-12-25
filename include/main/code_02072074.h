#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk02072074W;
struct Unk02072074X;
struct Unk02072074Y;
struct Unk02072074Z;
struct Unk0207225cY;
struct Unk0207225cZ;
struct Unk020722b8W;
struct Unk020722b8X;
struct Unk020722b8Y;
struct Unk020722b8Z;
struct Unk0207259cY;
struct Unk0207259cZ;
struct Unk02072848Z;
struct Unk02072944Z;
struct Unk02072ac8Z;
struct Unk020d34c4;

struct Unk02072074W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02072074Z *mUnk_1c;
    /* 20 */ struct Unk02072074Y *mUnk_20;
    /* 24 */ struct Unk02072074X *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
};

struct Unk02072074X {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ u16 mUnk_06;
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02072074Y {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ u16 mUnk_10;
};

struct Unk02072074Z {
    /* 00 */ s32 pad_00[17];
    /* 44 */ s32 mUnk_44;
};

struct Unk0207225cY {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0207225cZ *mUnk_1c;
};

struct Unk0207225cZ {
    /* 00 */ s32 pad_00[18];
    /* 48 */ s32 mUnk_48;
};

struct Unk020722b8W {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk020722b8Z *mUnk_1c;
    /* 20 */ struct Unk020722b8Y *mUnk_20;
    /* 24 */ struct Unk020722b8X *mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
};

struct Unk020722b8X {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk020722b8Y {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk020722b8Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mUnk_24[8];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[1];
    /* 54 */ s32 mUnk_54;
};

struct Unk0207259cY {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[7];
    /* 20 */ struct Unk0207259cZ *mUnk_20;
    /* 24 */ struct Unk0207259cZ *mUnk_24;
    /* 28 */ s32 mUnk_28;
};

struct Unk0207259cZ {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u8 pad_0c[0xe];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02072848Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[12];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[1];
    /* 50 */ s32 mUnk_50;
};

struct Unk02072944Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[16];
    /* 44 */ s32 mUnk_44;
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ s32 mUnk_54;
};

struct Unk02072ac8Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24[1];
};

extern s32 (*data_02113de0)();
extern struct Unk020d34c4 data_02113dec;
extern u8 data_02113f8c[];

void func_02072074(void);
void func_0207225c(void);
void func_020722b8(void);
void func_02072578(void);
void func_0207259c(void);
void func_02072848(void);
void func_02072944(void);
void func_020729a4(void);
void func_020729e8(void);
void func_02072ac8(void);
void func_02072c7c(void);
