#pragma once

#include "types.h"

struct Unk0207a688;
struct Unk0207a688B;
struct Unk0207a688C;
struct Unk0207a8f4;
struct Unk0207a9cc;
struct Unk0207aab4;
struct Unk0207aba8B;
struct Unk0207ae64;
struct Unk0207ae64B;
struct Unk0207af10B;
struct Unk0207b398;
struct Unk0207b398B;
struct Unk0207bd88_112;
struct Unk0207bd88_113;
struct Unk02084cf4;
struct Unk02084d0c;
struct Unk02084d4c;
struct Unk02084d7c;

struct Unk0207a688 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
};

struct Unk0207a688B {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0207a688C {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
};

struct Unk0207aab4 {
    /* 0 */ u8 pad_00[0x2];
};

struct Unk0207a8f4 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u8 pad_04[0x2];
    /* 6 */ u16 mUnk_06;
    /* 8 */ s32 mUnk_08;
    /* c */ struct Unk0207aab4 mUnk_0c[1];
};

struct Unk0207aba8B {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0xa];
    /* c */ u16 mUnk_0c;
};

struct Unk0207af10B {
    /* 0 */ u8 pad_00[0x4];
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
};

struct Unk0207bd88_112 {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk0207bd88_113 {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk02084cf4 {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk02084d0c {
    /* 0 */ u16 mUnk_00[4];
};

struct Unk02084d4c {
    /* 0 */ s32 mUnk_00[4];
};

struct Unk02084d7c {
    /* 0 */ s32 mUnk_00[4];
};

extern const struct Unk0207bd88_112 data_02084cf4[];
extern const struct Unk0207bd88_113 data_02084d0c[];
extern const s32 data_02084d24[];
extern const s32 data_02084d2c[];
extern const struct Unk02084d4c data_02084d4c[];
extern const struct Unk02084d7c data_02084d7c[];
extern s32 data_020c2b30;
extern s32 data_021174e0;
extern void (*data_021174e4)();
extern s32 data_021174e8;

void func_0207a3a8(s32 a0, s32 a1, s32 a2, void *a3, struct Unk0207a688B *a4, s32 a5, s32 a6);
s32 func_0207a644(void);
s32 func_0207a654(s32 a0);
void func_0207a664(void);
void func_0207a678(s32 a0);
void func_0207a688(struct Unk0207a688 *a0, struct Unk0207a688B *a1, u32 a2, s32 a3, struct Unk0207a688C *a4);
void func_0207a8f4(u16 *a0, struct Unk0207a8f4 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void func_0207a9cc(s32 a0, struct Unk0207a9cc *a1, struct Unk0207ae64 *a2, struct Unk0207b398 *a3,
                   struct Unk0207ae64B *a4, struct Unk0207b398B *a5, s32 a6, s32 a7);
void func_0207aa4c(s32 a0, void *a1, struct Unk0207ae64 *a2, struct Unk0207b398 *a3, struct Unk0207ae64B *a4,
                   struct Unk0207b398B *a5);
void func_0207aab4(s32 a0, struct Unk0207a8f4 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void func_0207ab34(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
