#pragma once

#include "types.h"

struct Unk02034c84Z;
struct Unk02035084W;
struct Unk02035084Z;
struct Unk0210b878B;

struct Unk02034c84Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
};

struct Unk02035084W {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 *mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2a */ u16 mUnk_2a;
};

struct Unk02035084Z {
    /* 00 */ s32 (*mUnk_00)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 pad_28[4];
    /* 38 */ s16 mUnk_38;
};

extern struct Unk0210b878B *data_0210bc78;
extern s32 data_0210bc7c;
extern s32 data_0210bc80;
extern u8 data_0210bcc0[];

void func_02034b08(void);
void func_02034c84(void);
void func_02034d88(void);
void func_02035084(void);
