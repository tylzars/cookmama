#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

struct Unk02005040;
struct Unk02005070;
struct Unk020050c4;
struct Unk020054b8;
struct Unk0200563c;

struct Unk02005040 {
    /* 0 */ struct Unk020054b8 *mUnk_00;
    /* 4 */ struct Unk020054b8 *mUnk_04;
};

struct Unk02005070 {
    /* 0 */ struct Unk0200563c *mUnk_00;
    /* 4 */ struct Unk0200563c *mUnk_04;
};

struct Unk020050c4 {
    /* 00 */ s32 pad_00[25];
    /* 64 */ s32 mUnk_64;
    /* 68 */ s32 pad_68[4];
    /* 78 */ s32 mUnk_78;
    /* 7c */ struct Unk020050c4 *mUnk_7c;
    /* 80 */ struct Unk020050c4 *mUnk_80;
};

struct Unk020054b8 {
    /* 00 */ struct Unk020050c4 *mUnk_00;
    /* 04 */ struct Unk020050c4 *mUnk_04;
    /* 08 */ struct Unk0200563c *mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ struct Unk020054b8 *mUnk_10;
    /* 14 */ struct Unk020054b8 *mUnk_14;
    /* 18 */ s32 (*mUnk_18)();
    /* 1c */ s32 (*mUnk_1c)();
};

struct Unk0200563c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mUnk_2c;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 (*mUnk_3c)();
    /* 40 */ s32 mUnk_40;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u8 pad_48[0x1c];
    /* 64 */ s32 mUnk_64;
    /* 68 */ struct Unk0200563c *mUnk_68;
    /* 6c */ s32 mUnk_6c;
    /* 70 */ s32 *mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ struct Unk02005070 *mUnk_78;
    /* 7c */ struct Unk0200563c *mUnk_7c;
    /* 80 */ struct Unk0200563c *mUnk_80;
    /* 84 */ struct Unk020054b8 *mUnk_84;
    /* 88 */ struct Unk02005040 mUnk_88;
    /* 90 */ s32 *mUnk_90;
    /* 94 */ s32 *mUnk_94;
    /* 98 */ s32 mUnk_98;
    /* 9c */ struct Unk020054b8 mUnk_9c;
};

void func_02004850(OSThread *a0, void (*a1)(void *));
