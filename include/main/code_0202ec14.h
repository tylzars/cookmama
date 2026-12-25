#pragma once

#include "types.h"
#include "code_02008ea4.h"
#include "code_02009990.h"

struct Unk020098f8;
struct Unk0202f208Z;
struct Unk0202f35c;
struct Unk0202f430Z;
struct Unk0202f770Z;
struct Unk0202f7c4Z;
struct Unk0202f7f8Z;
struct Unk0202f834Z;
struct Unk020732f8;
struct Unk02073770;
struct Unk020739e0B;
struct Unk0207411c;
struct Unk0207411cB;
struct Unk020741f0B;
struct Unk02074254;
struct Unk0207468c;
struct Unk02074e88;
struct Unk02074e88B;
struct Unk02075e58;
struct Unk020afad8;
struct Unk020afadc;
struct Unk020afd50B;
struct Unk020e8fdcB;
struct Unk02100ba8B;
struct Unk02100c04;
struct Unk021140a4;

struct Unk0202f208Z {
    /* 0000 */ s32 pad_00[4094];
    /* 3ff8 */ s32 mUnk_3ff8;
};

struct Unk0202f430Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[1];
    /* 08 */ void *mUnk_08;
    /* 0c */ u8 pad_0c[0xe];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0202f770Z {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 mUnk_02[0x2];
    /* 4 */ s32 mUnk_04;
};

struct Unk0202f7c4Z {
    /* 0 */ s32 pad_00[1];
    /* 4 */ s32 mUnk_04;
};

struct Unk0202f7f8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 (*mUnk_20)();
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mUnk_28;
};

struct Unk0202f834Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 (*mUnk_1c)();
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mUnk_24;
};

struct Unk020732f8 {
    /* 0 */ u8 pad_00[0xc];
    /* c */ s32 mUnk_0c;
};

struct Unk02073770 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20;
};

struct Unk020739e0B {
    /* 00 */ u8 pad_00[0x3c];
    /* 3c */ u8 mUnk_3c;
};

struct Unk0207411cB {
    /* 0 */ struct Unk02074e88 *mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk0207411c {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ s32 pad_0c[2];
    /* 14 */ struct Unk0207411cB mUnk_14[1];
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

struct Unk02074254 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x1];
    /* 2 */ u16 mUnk_02;
    /* 4 */ s32 mUnk_04;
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
    /* 1 */ u8 pad_01[0x4];
};

struct Unk020afadc {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 pad_01[0x4];
};

struct Unk020afd50B {
    /* 0 */ struct Unk0202f35c *mUnk_00;
    /* 4 */ u8 mUnk_04[0x4];
};

struct Unk02100ba8B {
    /* 0 */ void *mUnk_00;
    /* 4 */ u8 pad_04[0x8];
    /* c */ u16 mUnk_0c;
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
    /* 34 */ struct Unk020098f8 mUnk_34;
    /* 70 */ s32 pad_70[3];
    /* 7c */ struct Unk0207468c mUnk_7c;
    /* 84 */ struct Unk0207411c *mUnk_84;
    /* 88 */ void *mUnk_88;
    /* 8c */ struct Unk020741f0B *mUnk_8c;
};

struct Unk021140a4 {
    /* 00 */ struct Unk021140a4 **mUnk_00;
    /* 04 */ struct Unk02073770 *mUnk_04;
    /* 08 */ struct Unk020732f8 *mUnk_08;
    /* 0c */ u8 pad_0c[0x10];
    /* 1c */ struct Unk02075e58 mUnk_1c;
    /* 2c */ u8 mUnk_2c;
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 pad_2e[0x1];
    /* 2f */ u8 mUnk_2f;
    /* 30 */ s32 mUnk_30;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u8 pad_36[0x2];
    /* 38 */ u16 mUnk_38;
    /* 3a */ u16 mUnk_3a;
    /* 3c */ u8 mUnk_3c;
    /* 3d */ u8 mUnk_3d;
    /* 3e */ s16 mUnk_3e;
    /* 40 */ u8 mUnk_40;
    /* 41 */ u8 mUnk_41;
    /* 42 */ u8 pad_42[0x2];
};

s32 GetCRC16();
extern u16 data_020afab4;
extern u8 *data_020afab8;
extern struct Unk020afad8 data_020afad8[];
extern struct Unk020afadc data_020afadc[];
extern struct Unk020afd50B *data_020afd50;
extern u8 data_02100ba4[];
extern struct Unk02100ba8B *data_02100ba8;
extern struct Unk02100c04 data_02100c04;
extern u16 data_02100c94;
extern struct Unk0202f430Z *data_02100c98;
extern u8 data_02100c9c[];
extern struct Unk020afd50B data_02101098;
extern u8 data_0210109c[];
extern u8 data_02101138[];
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
void *func_0202f35c(void);
void *func_0202f368(void);
void func_0202f378(void);
void func_0202f3a8(void);
void func_0202f430(void);
struct Unk0202f35c *func_0202f488(void (*a0)(), u32 a1, struct Unk020e8fdcB *a2);
struct Unk0202f35c *func_0202f564(s32 (*a0)(), u32 a1);
s32 func_0202f638(void);
s32 func_0202f6d0(void);
s32 func_0202f6e8(void);
void func_0202f74c(u16 *a0, u8 *a1);
s32 func_0202f768(void);
s32 func_0202f770(void);
void func_0202f7c4(void);
u16 *func_0202f7e0(void);
u16 *func_0202f7ec(void);
void func_0202f7f8(void);
void func_0202f834(void);
void func_0202f8b4(void);
