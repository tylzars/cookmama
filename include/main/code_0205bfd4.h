#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk0205ba0cY;
struct Unk0205bfd4W;
struct Unk0205cba8Z;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205bfd4W {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c[11];
    /* 48 */ struct Unk0205ba0cY *mUnk_48;
    /* 4c */ s32 mUnk_4c;
    /* 50 */ s32 pad_50[1];
    /* 54 */ u16 mUnk_54;
    /* 56 */ u16 mUnk_56;
    /* 58 */ u16 mUnk_58;
    /* 5a */ u16 mUnk_5a;
    /* 5c */ u16 mUnk_5c;
    /* 5e */ u8 pad_5e[0x6];
    /* 64 */ s32 mUnk_64;
};

struct Unk0205cba8Z {
    /* 0 */ s32 mUnk_00[11];
};

extern struct Unk0205cba8Z data_02083fbc;
extern void (*data_020bc7c8[])();
extern void (*data_02111e2c)();
extern struct Unk020d34c4 data_02111e30;

void func_0205bfd4(void);
void func_0205c310(void);
void func_0205c61c(void);
void func_0205c938(void);
void func_0205ca88(void);
void func_0205cb08(void);
void func_0205cb64(void);
void func_0205cba8(void);
