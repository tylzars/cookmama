#pragma once

#include "types.h"
#include "code_020740bc.h"
#include "code_020751ac.h"
#include "code_02075720.h"

struct Unk02074e88;
struct Unk020740f4;
struct Unk02074144Y;
struct Unk02074144Z;
struct Unk020741c8Y;
struct Unk020741c8Z;
struct Unk020741f0;
struct Unk020741f0Z;
struct Unk02074254Z;
struct Unk020742b8Z;
struct Unk0207431c;
struct Unk0207431cZ;
struct Unk02074380Z;
struct Unk020743e4Z;
struct Unk02075584;
struct Unk020757f0;
struct Unk02100c04;

struct Unk020740f4 {
    /* 00 */ u8 pad_00[0x8c];
    /* 8c */ s32 mUnk_8c;
};

struct Unk02074144Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ struct Unk02074e88 *mUnk_08;
    /* c */ s32 pad_0c[1];
};

struct Unk02074144Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ u32 mUnk_08;
    /* c */ struct Unk02074144Z mUnk_0c[1];
};

struct Unk020741c8Z {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 pad_04[3];
};

struct Unk020741c8Y {
    /* 00 */ s32 pad_00[2];
    /* 08 */ u32 mUnk_08;
    /* 0c */ s32 pad_0c[1];
    /* 10 */ struct Unk020741c8Z mUnk_10[1];
};

struct Unk02075584 {
    /* 0 */ u8 mUnk_00;
    /* 1 */ u8 mUnk_01;
    /* 2 */ u8 pad_02[0x2];
    /* 4 */ s32 mUnk_04;
};

struct Unk020741f0 {
    /* 0 */ u32 mUnk_00;
    /* 4 */ struct Unk02075584 mUnk_04;
};

struct Unk020741f0Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk02074254Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk020742b8Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk0207431c {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u16 mUnk_04[1];
};

struct Unk0207431cZ {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk02074380Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk020743e4Z {
    /* 0 */ u32 mUnk_00;
    /* 4 */ s32 mUnk_04[1];
};

struct Unk020757f0 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u8 mUnk_06;
    /* 7 */ u8 mUnk_07;
    /* 8 */ u8 mUnk_08;
    /* 9 */ u8 mUnk_09;
};

extern struct Unk02100c04 *sCurrent;

void func_020740f4(s32 a0, s32 a1, struct Unk020740f4 *a2);
void func_02074100(u32 a0, void *a1);
void *func_0207411c(u32 a0);
s32 func_02074144(u32 a0, void *a1, u32 a2, u32 a3);
u32 func_020741c8(u32 a0);
NNSSndArcGroupInfo *func_020741f0(s32 a0);
NNSSndArcPlayerInfo *func_02074254(s32 a0);
NNSSndArcWaveArcInfo *func_020742b8(s32 a0);
NNSSndArcBankInfo *func_0207431c(s32 a0);
NNSSndArcSeqArcInfo *func_02074380(s32 a0);
NNSSndArcSeqInfo *func_020743e4(s32 a0);
NNSSndArc *func_02074448(void);
