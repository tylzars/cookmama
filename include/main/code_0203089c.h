#pragma once

#include "types.h"

struct Unk02081b54;

struct Unk02081b54 {
    /* 00 */ u8 *mUnk_00[6];
};

struct Unk020b056c {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk020b056e {
    /* 0 */ s16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

struct Unk020b0570 {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u8 pad_02[0x4];
};

extern struct Unk02081b54 data_02081b54;
extern s16 data_020b022c[];
extern s16 data_020b023c[];
extern struct Unk020b056c data_020b056c[];
extern struct Unk020b056e data_020b056e[];
extern struct Unk020b0570 data_020b0570[];
extern s16 data_0210b1a4[];
extern u8 data_0210b2c0[];
extern u8 data_0210b2d0[];
extern u8 data_0210b340[];
extern u8 data_0210b3a8[];
extern u8 data_0210b410[];

void func_0203089c(void);
