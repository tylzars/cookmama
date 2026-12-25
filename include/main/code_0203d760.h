#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk020226d0;
struct Unk0203d760Y;
struct Unk0203d760Z;
struct Unk0203d810Y;
struct Unk0203d810Z;
struct Unk0203dc18X;
struct Unk0203dcd0Z;
struct Unk0203ddb4W;
struct Unk0203e074U;
struct Unk0203e074V;
struct Unk0203e074W;
struct Unk0203e074X;
struct Unk0203e074Z;
struct Unk0203e42cS;
struct Unk0203e42cT;
struct Unk0203e42cV;
struct Unk0203e42c_109;
struct Unk020d34c4;
struct Unk0210bc6c;

struct Unk0203d760Y {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ u8 pad_04[0x26];
    /* 2a */ s16 mUnk_2a;
};

struct Unk0203d760Z {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u16 mUnk_08;
};

struct Unk0203d810Z {
    /* 0 */ s16 mUnk_00[4];
};

struct Unk0203d810Y {
    /* 00 */ u8 pad_00[0x2a];
    /* 2a */ s16 mUnk_2a;
    /* 2c */ u8 pad_2c[0x6];
    /* 32 */ struct Unk0203d810Z mUnk_32[1];
};

struct Unk0203dc18X {
    /* 0 */ struct Unk020226d0 mUnk_00[4];
};

struct Unk0203dcd0Z {
    /* 0 */ s32 mUnk_00[14];
};

struct Unk0203ddb4W {
    /* 00 */ s32 pad_00[26];
    /* 68 */ u16 mUnk_68;
    /* 6a */ u16 mUnk_6a;
};

struct Unk0203e074U {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

struct Unk0203e074V {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

struct Unk0203e074W {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0203e074X {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ s32 pad_04[2];
};

struct Unk0203e074Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s16 mUnk_24;
    /* 26 */ s16 mUnk_26;
    /* 28 */ s32 mUnk_28;
};

struct Unk0203e42cS {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

struct Unk0203e42cT {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk0203e42cV {
    /* 0 */ struct Unk0210bc6c *mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 pad_06[0x2];
    /* 8 */ s16 mUnk_08;
    /* a */ u8 pad_0a[0x2];
};

struct Unk0203e42c_109 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
};

extern u8 data_02082630[];
extern struct Unk0203dc18X data_02082668;
extern u8 data_020b74f0[];
extern struct Unk0203e42cT data_020b77b0[];
extern s16 data_0210d514;
extern struct Unk020d34c4 data_0210d720;
extern u8 data_0210d788[];
extern s32 data_0210db50;
extern struct Unk0203e42cV data_0210db54[];
extern struct Unk0203e42cS data_0210db58[];
extern struct Unk0203e42c_109 data_0210db5c[];
extern struct Unk020d34c4 data_0210dc10;

void func_0203d760(void);
void func_0203d810(void);
void func_0203d9f0(void);
void func_0203da04(void);
void func_0203da40(void);
void func_0203dbe4(void);
void func_0203dc18(void);
s32 func_0203dcd0(void);
void func_0203dd78(void);
void func_0203ddb4(void);
void func_0203e040(void);
void func_0203e074(void);
