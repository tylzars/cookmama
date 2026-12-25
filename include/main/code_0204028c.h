#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0204028cY;
struct Unk020408f4Z;
struct Unk02040c0cX;
struct Unk02040c0cY;
struct Unk02040c0cZ;
struct Unk020d34c4;
struct Unk0210b878B;
struct Unk0210bc6c;

struct Unk0204028cY {
    /* 00 */ char *mUnk_00[5];
};

struct Unk020408f4Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s16 mUnk_28;
    /* 2a */ s16 mUnk_2a[6];
    /* 36 */ s16 mUnk_36;
    /* 38 */ s16 mUnk_38;
};

struct Unk02040c0cX {
    /* 00 */ char *mUnk_00[5][5];
};

struct Unk02040c0cY {
    /* 00 */ char *mUnk_00[5];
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
extern char data_020b7fc4[];
extern char data_020b7fcc[];
extern struct Unk0210b878B *data_0210e05c;
extern s16 data_0210e060[];
extern char data_0210e094[];
extern struct Unk020d34c4 data_0210e134;
extern struct Unk020d34c4 data_0210e204;
extern struct Unk020d34c4 data_0210e26c;
extern struct Unk020d34c4 data_0210e2d4;

void func_0204028c(void);
void func_0204054c(void);
void func_0204072c(void);
void func_02040810(void);
void func_020408f4(void);
void func_02040c0c(void);
