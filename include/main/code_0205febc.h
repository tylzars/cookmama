#pragma once

#include "types.h"
#include "main/code_0201c690.h"
#include "main/code_020194b8.h"

struct Unk0205febcZ;
struct Unk0205fffcX;
struct Unk020600b4X;
struct Unk020600b4Y;
struct Unk020600b4Z;
struct Unk02060390Z;
struct Unk02060778X;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0205febcZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mUnk_1c[4];
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 pad_34[1];
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
};

struct Unk0205fffcX {
    /* 0 */ struct Unk020226d0 mUnk_00[3];
};

struct Unk020600b4Z {
    /* 0 */ s32 pad_00[7];
};

struct Unk020600b4X {
    /* 0 */ struct Unk020600b4Z mUnk_00;
};

struct Unk020600b4Y {
    /* 00 */ struct Unk020600b4Z mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

struct Unk02060390Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ u16 mUnk_24;
    /* 26 */ u16 mUnk_26;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
};

struct Unk02060778X {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk02060390Z *mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
};

extern struct Unk020600b4X data_0208419c;
extern struct Unk0205fffcX data_020841b8;
extern s32 data_020bce10[];
extern struct Unk020d34c4 data_0211238c;
extern void (*data_021123f4)();
extern struct Unk020d34c4 data_021123f8;

void func_0205febc(void);
void func_0205ffc8(void);
void func_0205fffc(void);
s32 func_020600b4(void);
void func_0206013c(void);
void func_02060158(void);
void func_02060194(void);
void func_02060260(void);
void func_020602a8(void);
void func_02060390(void);
void func_020606c8(void);
void func_0206070c(void);
void func_02060778(void);
void func_020608a4(void);
void func_020609a8(void);
