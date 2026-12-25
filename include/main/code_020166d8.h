#pragma once

#include "types.h"
#include "code_0200ee24.h"

struct Unk02016898;
struct Unk02016978;
struct Unk02016c40;
struct Unk02016ca4;
struct Unk02016cf8;
struct Unk02016ee0;
struct Unk02016f28;
struct Unk02016fa8;
struct Unk020c6320;
struct Unk020c63c0;
struct RandomState;

struct Unk02016898 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016978 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02016c40 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016ca4 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016cf8 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016ee0 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016f28 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
};

struct Unk02016fa8 {
    /* 0 */ u8 pad_00[0x2];
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x4];
    /* 8 */ u16 mUnk_08;
};

struct Unk020c6320 {
    /* 00 */ u8 pad_00[0x20];
    /* 20 */ u8 mUnk_20;
    /* 21 */ u8 mUnk_21;
    /* 22 */ u8 mUnk_22;
    /* 23 */ u8 mUnk_23;
    /* 24 */ u8 mUnk_24;
    /* 25 */ u8 mUnk_25;
    /* 26 */ u8 pad_26[0x2];
};

struct Unk020c63c0 {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u8 mUnk_04[0x6];
    /* 0a */ u8 pad_0a[0x32];
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u8 pad_3e[0x6];
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0x8];
    /* 50 */ u8 mUnk_50[0x70];
};

struct RandomState {
    /* 0 */ u32 mValue;
    /* 4 */ s32 mMultiplier;
    /* 8 */ s32 mIncrement;
};

extern u16 data_020c6264;
extern u16 data_020c626c;
extern u16 data_020c6284[];
extern ScanParam data_020c62c0;
extern struct Unk020c6320 data_020c6320[];
extern struct Unk020c63c0 data_020c63c0;

void func_020166d8(void);
s32 func_02016734(u8 *a0);
s32 func_0201678c(s32 a0);
s32 func_020167a4(s32 a0, s32 a1);
s32 func_02016808(void);
void func_02016898(struct Unk02016898 *a0);
void func_02016978(struct Unk02016978 *a0);
void func_02016bd8(void);
void func_02016c40(struct Unk02016c40 *a0, s32 a1);
void func_02016ca4(struct Unk02016ca4 *a0, s32 a1);
void func_02016cf8(struct Unk02016cf8 *a0);
void func_02016e8c(void);
void func_02016ee0(struct Unk02016ee0 *a0, s32 a1);
void func_02016f28(struct Unk02016f28 *a0, s32 a1);
void func_02016fa8(struct Unk02016fa8 *a0);
