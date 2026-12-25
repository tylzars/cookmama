#pragma once

#include "types.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_02020c84.h"

struct Unk02025f2cZ;
struct Unk0206e77cZ;
struct Unk0206e94cZ;
struct Unk0206eaec;
struct Unk0206eb90;
struct Unk0206eb90B;
struct Unk0206ed08Z;
struct Unk0206ed6cZ;
struct Unk0206ef28Z;
struct Unk02084a9c;
struct Unk020bf1b4;
struct Unk020d34c4;
struct Unk0210c0bc;
struct Unk0211399c;
struct Unk021139ac;
struct Unk021139dc;
struct Unk02113a08B;

struct Unk0206e77cZ {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 pad_08[1];
};

struct Unk0206e94cZ {
    /* 00 */ u8 *mUnk_00[10];
    /* 28 */ u8 *mUnk_28;
};

struct Unk0206eb90 {
    /* 0 */ u8 pad_00[0x14];
};

struct Unk0206eb90B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x10];
};

struct Unk0206ed08Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0206ed6cZ {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210c0bc *mUnk_1c;
    /* 20 */ struct Unk0210c0bc *mUnk_20;
    /* 24 */ s32 pad_24[9];
    /* 48 */ s32 mUnk_48;
};

struct Unk0206ef28Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[13];
    /* 48 */ s32 mUnk_48;
    /* 4c */ s32 mUnk_4c;
};

struct Unk02084a9c {
    /* 0 */ struct Unk02025f2cZ mUnk_00;
};

struct Unk020bf1b4 {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ u16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ u16 mUnk_1c;
    /* 1e */ u16 mUnk_1e;
};

struct Unk02113a08B {
    /* 00 */ struct Unk0206eb90 mUnk_00[1];
    /* 14 */ struct Unk0206eb90B mUnk_14;
};

extern struct Unk02084a9c data_02084a9c;
extern struct Unk0206e94cZ data_020befd4;
extern u8 data_02113994;
extern u8 data_02113998;
extern struct Unk0211399c data_0211399c;
extern struct Unk021139ac data_021139ac;
extern u8 data_021139b4[];
extern struct Unk021139dc data_021139dc;
extern u8 data_021139e8[];
extern s32 data_021139f8[];
extern struct Unk0206ed08Z *data_02113a08[];
extern s32 (*data_02113a18)();
extern s32 data_02113a1c;
extern struct Unk020bf1b4 *data_02113a20;
extern struct Unk020d34c4 data_02113a8c;

void func_0206e6a4(void);
struct Unk021139ac *func_0206e764(void);
struct Unk0211399c *func_0206e770(void);
void func_0206e77c(void);
u8 *func_0206e8b4(void);
u8 *func_0206e908(void);
void *func_0206e94c(s32 a0, s32 a1);
void func_0206ea34(s32 a0, struct Unk020d34c4 *a1);
struct Unk021139dc *func_0206eab8(void);
s32 func_0206eac4(s32 a0);
void func_0206eaec(struct Unk0206eaec *a0);
struct Unk0206eb90 *func_0206eb90(s32 a0);
struct Unk0206eaec *func_0206ebf8(s32 a0, s32 a1);
void func_0206ecb8(void);
void func_0206ecd8(s32 a0);
void func_0206ed08(s32 a0, s32 a1, s32 a2);
void func_0206ed6c(void);
void func_0206ef28(void);
