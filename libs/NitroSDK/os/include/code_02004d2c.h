#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

struct Unk0201447c;
struct Unk0201447cB;
struct Unk0201478c;
struct Unk020c6160;

struct Unk0201447cB {
    /* 0 */ u32 mUnk_00;
    /* 4 */ u32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ u32 mUnk_0c;
};

struct Unk0201447c {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0x2c];
    /* 30 */ struct Unk0201447cB mUnk_30;
    /* 40 */ u8 pad_40[0x30];
    /* 70 */ struct Unk0201447cB mUnk_70;
};

struct Unk0201478c {
    /* 00 */ struct Unk0201478c *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ s32 (*mUnk_08)();
    /* 0c */ s32 (*mUnk_0c)();
    /* 10 */ struct Unk0201447cB *mUnk_10;
    /* 14 */ struct Unk0201447c *mUnk_14;
};

struct Unk020c6160 {
    /* 00 */ u8 pad_00[0x70];
    /* 70 */ s32 mUnk_70;
    /* 74 */ u8 pad_74[0x4c];
    /* c0 */ struct Unk0201478c *volatile mUnk_c0;
    /* c4 */ struct Unk0201478c mUnk_c4;
};

extern char SDK_IRQ_STACKSIZE[];
extern char SDK_SYS_STACKSIZE[];
extern OSThread OSi_IdleThread;
extern u8 OSi_Initialized[];
extern s32 data_020c2c10;
extern u8 data_020c2c18[];
extern OSThread data_020c2ce4;
void ThreadInitContext(OSThread *, void (*)(u32), u8 *);

void func_02004d2c(void *a0, void (*a1)(), struct Unk020c6160 *a2, s32 a3, s32 a4, s32 a5);
void func_02004e34(void);
