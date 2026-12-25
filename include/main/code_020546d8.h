#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02054cf0Z;
struct Unk02054f18Z;
struct Unk020550dcZ;
struct Unk02055238Z;
struct Unk020552c0Y;
struct Unk0206dd7c;
struct Unk02083ae8;
struct Unk020bb706;
struct Unk020d34c4;

struct Unk02054cf0Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ s16 mUnk_2a;
    /* 2c */ u16 mUnk_2c;
    /* 2e */ u16 mUnk_2e;
    /* 30 */ u8 pad_30[0x2];
    /* 32 */ u16 mUnk_32;
    /* 34 */ s32 mUnk_34;
    /* 38 */ u16 mUnk_38;
    /* 3a */ u8 pad_3a[0x2];
    /* 3c */ u16 mUnk_3c;
};

struct Unk02054f18Z {
    /* 0 */ s32 mUnk_00[2][7];
};

struct Unk020550dcZ {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk020552c0Y *mUnk_1c[16];
    /* 5c */ s32 mUnk_5c;
    /* 60 */ s32 mUnk_60;
};

struct Unk02055238Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[22];
    /* 5c */ s32 mUnk_5c;
};

struct Unk02083ae8 {
    /* 000 */ struct Unk020226d0 mUnk_00[7];
};

struct Unk020bb706 {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

extern struct Unk02054f18Z data_02083ab0;
extern struct Unk02083ae8 data_02083ae8;
extern struct Unk020bb706 data_020bb706[];
extern u8 data_020bb7a0[];
extern struct Unk0206dd7c *data_0211109c;
extern struct Unk0206dd7c *data_021110ac;
extern struct Unk020d34c4 data_021111ac;
extern struct Unk020d34c4 data_0211127c;
extern struct Unk020d34c4 data_0211134c;
extern struct Unk020d34c4 data_021113b4;
extern struct Unk020d34c4 data_0211141c;
extern void (*data_02111484)();

void func_020546d8(void);
s32 func_02054cac(void);
void func_02054cc0(void);
void func_02054cf0(void);
void func_02054e00(void);
void func_02054e34(void);
s32 func_02054f18(void);
void func_02054fd4(void);
void func_02055010(void);
void func_020550dc(void);
void func_020551b8(void);
void func_02055238(void);
void func_02055278(void);
void func_020552b4(void);
