#pragma once

#include "types.h"
#include "code_020730bc.h"
#include "code_02076fc8.h"
#include "main/code_020187d8.h"

struct Unk02008cf8B;
struct Unk020194f4Y;
struct Unk020194f4Z;
struct Unk02019544;
struct Unk02019bc8W;
struct Unk02019bc8X;
struct Unk02019bc8Z;
struct Unk02019c34W;
struct Unk02019c34X;
struct Unk0202d4f8;
struct Unk0206eaec;
struct Unk0206eaecB;
struct Unk020780bc;
struct Unk020780bcB;
struct Unk020781c0;
struct Unk020781c0B;
struct Unk0209ff90;
struct Unk020a1608;
struct Unk020a1608B;
struct Unk020a160c;
struct Unk020a160cB;
struct Unk020a1610;
struct Unk020a1610B;
struct Unk020a2940;
struct Unk020a4060;
struct Unk020a5780;
struct Unk020a5790;
struct Unk020a5794;
struct Unk020a7358;
struct Unk020a735c;
struct Unk020a7360;
struct Unk020a7364;
struct Unk020d3320;
struct Unk020d3328;
struct Unk020d34c4;

struct Unk020194f4Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 pad_08[2];
};

struct Unk020194f4Y {
    /* 0 */ struct Unk020194f4Z mUnk_00[1];
};

struct Unk02019544 {
    /* 0 */ u8 pad_00[0xc];
    /* c */ u8 *mUnk_0c;
};

struct Unk02019bc8X {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk02019bc8W {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ u8 pad_18[0x6];
    /* 1e */ u16 mUnk_1e;
    /* 20 */ s16 mUnk_20;
    /* 22 */ u8 pad_22[0x2];
    /* 24 */ struct Unk02019bc8Z *mUnk_24;
    /* 28 */ struct Unk020a5780 *mUnk_28;
    /* 2c */ s32 pad_2c[3];
    /* 38 */ s16 mUnk_38;
    /* 3a */ u8 pad_3a[0x2];
    /* 3c */ struct Unk02019bc8X mUnk_3c[1];
};

struct Unk02019bc8Z {
    /* 00 */ s32 pad_00[6];
    /* 18 */ s32 mUnk_18[1];
};

struct Unk02019c34X {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[1];
};

struct Unk02019c34W {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ s32 mUnk_10;
    /* 14 */ u8 pad_14[0x2];
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1a */ u16 mUnk_1a;
    /* 1c */ s32 pad_1c[1];
    /* 20 */ s16 mUnk_20;
    /* 22 */ u16 mUnk_22;
    /* 24 */ struct Unk020a7358 *mUnk_24;
    /* 28 */ struct Unk02008cf8B *mUnk_28;
    /* 2c */ s32 pad_2c[1];
    /* 30 */ u8 mUnk_30;
    /* 31 */ u8 pad_31[0x3];
    /* 34 */ u16 mUnk_34;
    /* 36 */ u8 pad_36[0x2];
    /* 38 */ s16 mUnk_38;
    /* 3a */ s16 mUnk_3a;
    /* 3c */ struct Unk02019c34X mUnk_3c[1];
};

struct Unk0202d4f8 {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[0x2];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 *mUnk_18;
};

struct Unk0206eaec {
    /* 00 */ struct Unk0206eaec *mUnk_00;
    /* 04 */ struct Unk0206eaecB *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk0206eaecB {
    /* 00 */ struct Unk0206eaec *mUnk_00;
    /* 04 */ struct Unk0206eaecB *mUnk_04;
    /* 08 */ u8 pad_08[0x4];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

struct Unk020780bc {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ void *mUnk_0c;
};

struct Unk020780bcB {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08[1];
};

struct Unk020781c0 {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ void *mUnk_14;
};

struct Unk020781c0B {
    /* 00 */ s32 mUnk_00[3];
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
};

struct Unk0209ff90 {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk020a1608B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x8];
};

struct Unk020a1608 {
    /* 0 */ struct Unk020a1608B mUnk_00[5];
};

struct Unk020a160cB {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x8];
};

struct Unk020a160c {
    /* 0 */ struct Unk020a160cB mUnk_00[5];
};

struct Unk020a1610B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x8];
};

struct Unk020a1610 {
    /* 0 */ struct Unk020a1610B mUnk_00[5];
};

struct Unk020a2940 {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk020a4060 {
    /* 0 */ s32 mUnk_00[5];
};

struct Unk020a5790 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x14];
};

struct Unk020a5794 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x14];
};

struct Unk020a7358 {
    /* 00 */ void *mUnk_00;
    /* 04 */ u8 *mUnk_04;
    /* 08 */ u8 *mUnk_08;
    /* 0c */ u8 pad_0c[0x5];
    /* 11 */ s8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s8 mUnk_14;
    /* 15 */ u8 pad_15[0x3];
    /* 18 */ s32 mUnk_18[1];
    /* 1c */ s32 pad_1c[19];
};

struct Unk020a735c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x64];
};

struct Unk020a7360 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x64];
};

struct Unk020a7364 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u8 pad_04[0x64];
};

struct Unk020d3320 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk020d34c4 {
    /* 00 */ NNSFndList *mUnk_00;
    /* 04 */ NNSFndList *mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ NNSG2dBinaryFileHeader *mUnk_0c;
    /* 10 */ NNSG2dBinaryFileHeader *mUnk_10;
    /* 14 */ u8 pad_14[0x4];
    /* 18 */ struct Unk020780bc *mUnk_18;
    /* 1c */ struct Unk020781c0 *mUnk_1c;
    /* 20 */ u8 mUnk_20[0x4];
    /* 24 */ u8 mUnk_24[0x4];
    /* 28 */ struct Unk020781c0B mUnk_28;
    /* 4c */ struct Unk020780bcB mUnk_4c;
    /* 58 */ u8 pad_58[0x8];
    /* 60 */ struct Unk0206eaec *mUnk_60;
    /* 64 */ struct Unk0206eaec *mUnk_64;
};

extern s32 data_0208f338[];
extern s32 data_02094364[];
extern s32 data_0209fac4[];
extern u8 data_0209fb90[];
extern u8 data_0209fb9c[];
extern u8 data_0209fd60[];
extern struct Unk0209ff90 data_0209ff90[];
extern u8 data_020a01c0[];
extern u8 data_020a0b18[];
extern struct Unk020a1608 data_020a1608[];
extern struct Unk020a160c data_020a160c[];
extern struct Unk020a1610 data_020a1610[];
extern struct Unk020a2940 data_020a2940[];
extern struct Unk020a4060 data_020a4060[];
extern struct Unk020a5780 data_020a5780[];
extern struct Unk020a5790 data_020a5790[];
extern struct Unk020a5794 data_020a5794[];
extern struct Unk020a7358 data_020a7358[];
extern struct Unk020a735c data_020a735c[];
extern struct Unk020a7360 data_020a7360[];
extern struct Unk020a7364 data_020a7364[];
extern s32 (*data_020d3318)();
extern s32 data_020d331c;
extern struct Unk020d3320 data_020d3320;
extern struct Unk020d3328 data_020d3328;

s32 func_020194b8(void);
s32 func_020194f4(s32 a0);
struct Unk02019544 *func_02019544(s32 a0);
void *func_0201955c(s32 a0);
void *func_02019598(s32 a0);
struct Unk020a5780 *func_020195ac(s32 a0);
s32 *func_02019674(s32 a0);
struct Unk020a1608 *func_02019684(s32 a0, s32 a1);
struct Unk020a7358 *func_02019758(s32 a0);
struct Unk020d3328 *func_020197fc(void);
s32 func_02019808(void);
void func_02019818(s32 a0);
void func_020199d0(void);
void func_02019a14(void);
s32 func_02019b4c(u8 *a0);
s32 func_02019bc8(void);
void func_02019c34(void);
