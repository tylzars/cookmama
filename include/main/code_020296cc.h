#pragma once

#include "types.h"

struct Unk02029790Z;
struct Unk02029b50Z;
struct Unk02029d08W;
struct Unk02029d08Y;
struct Unk0210bc6c;

struct Unk02029790Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Unk0210bc6c *mUnk_28[2];
    /* 30 */ struct Unk0210bc6c *mUnk_30;
};

struct Unk02029b50Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Unk0210bc6c *mUnk_58[1];
};

struct Unk02029d08W {
    /* 0 */ s32 pad_00[3];
    /* c */ char *mUnk_0c;
};

struct Unk02029d08Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Unk0210bc6c *mUnk_58;
    /* 5c */ struct Unk0210bc6c *mUnk_5c;
    /* 60 */ struct Unk0210bc6c *mUnk_60;
};

void func_020296cc(s32 a0);
void func_02029790(void);
void func_02029b50(void);
void func_02029d08(void);
void func_02029f20(void);
void func_0202a244(void);
