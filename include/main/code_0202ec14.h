#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"
#include "main/code_02000b44.h"

struct NNSSndHeap;
struct NNSSndSeqPlayer;
struct Unk02019480Y;
struct Unk0202f208Z;
struct Unk0202f35c;
struct Unk0202f7f8Z;
struct Unk0202f834Z;
struct Unk02074144Y;
struct Unk020741f0B;
struct Unk02074e88;
struct Unk02074e88B;
struct Unk02075e58;
struct Unk020afad8;
struct Unk020afd50B;
struct Unk020e8fdcB;
struct Unk02100c04;

struct Unk0202f208Z {
    /* 0000 */ s32 pad_00[4094];
    /* 3ff8 */ s32 mUnk_3ff8;
};

struct Unk0202f7f8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ void (*mUnk_20)();
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0202f834Z {
    /* 00 */ void (*mUnk_00)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mUnk_14)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void (*mUnk_1c)();
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk020741f0B {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
};

struct Unk02074e88B {
    /* 0 */ u8 pad_00[0x4];
};

struct Unk02074e88 {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 mUnk_14[0x24];
    /* 38 */ s32 mUnk_38;
    /* 3c */ struct Unk02074e88B mUnk_3c;
};

struct Unk02075e58 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk020afad8 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ u8 mUnk_02;
    /* 3 */ u8 mUnk_03;
    /* 4 */ u8 mUnk_04;
};

struct Unk020afd50B {
    /* 0 */ struct Unk0202f35c *mUnk_00;
};

struct Unk02100c04 {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[2];
    /* 30 */ s32 mUnk_30;
    /* 34 */ FSFile mUnk_34;
    /* 7c */ FSFileID mUnk_7c;
    /* 84 */ struct Unk02074144Y *mUnk_84;
    /* 88 */ void *mUnk_88;
    /* 8c */ struct Unk020741f0B *mUnk_8c;
};

s32 GetCRC16();
extern u16 data_020afab4;
extern u8 *data_020afab8;
extern struct Unk020afad8 data_020afad8[126];
extern struct Unk020afd50B *data_020afd50;
extern struct NNSSndSeqPlayer *data_02100ba4;
extern struct NNSSndHeap *data_02100ba8;
extern struct Unk02100c04 data_02100c04;
extern u16 data_02100c94;
extern struct Unk0202f35c *data_02100c98;
extern struct Unk0202f35c *data_02100c9c[256];
extern struct Unk0202f35c data_0210109c[256];
extern u8 data_0210ac9c;

void func_0202ec14(s32 a0);
void func_0202ed18(void);
void func_0202ed30(s32 a0);
u16 *func_0202ed64(void);
void func_0202ed98(s32 a0);
void func_0202edb0(u32 a0);
void func_0202ee28(void);
void func_0202ee70(void);
void func_0202ef24(void);
void func_0202f000(void);
s32 func_0202f040(void);
void func_0202f07c(void);
s32 func_0202f0c4(void);
s32 func_0202f144(void);
void func_0202f1c8(s32 a0);
void func_0202f208(void);
void func_0202f224(s32 a0);
void func_0202f318(s32 a0);
void func_0202f358(void);
struct Unk0202f35c *func_0202f35c(void);
void *func_0202f368(void);
void func_0202f378(void);
void func_0202f3a8(void);
void func_0202f430(void);
struct Unk0202f35c *func_0202f488(void (*a0)(), u32 a1, struct Unk020e8fdcB *a2);
struct Unk0202f35c *func_0202f564(void (*a0)(), u32 a1);
struct Unk0202f35c **func_0202f638(void);
s32 func_0202f6d0(void);
s32 func_0202f6e8(void);
void func_0202f74c(struct Unk02019480Y *a0, u8 *a1);
s32 func_0202f768(void);
s32 func_0202f770(void);
void func_0202f7c4(void);
struct Unk02019480Y *func_0202f7e0(void);
u16 *func_0202f7ec(void);
void func_0202f7f8(void);
void func_0202f834(void);
void func_0202f8b4(void);
