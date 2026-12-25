#pragma once

#include "types.h"
#include "sprite_animation_control.h"

struct Unk020780bcB;
struct Unk020781c0;
struct Unk020781c0B;
struct Unk02078834;
struct Unk02078850;
struct Unk02078888;

struct Unk02078834 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08[1];
};

struct Unk02078850 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s32 mUnk_08[1];
};

void func_020781c0(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3);
void func_020783ac(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3);
void func_020785f0(struct Unk020781c0 *a0, s32 a1, s32 a2, struct Unk020781c0B *a3);
s32 func_02078834(struct Unk02078834 *a0, s32 a1);
s32 func_02078850(struct Unk02078850 *a0, s32 a1);
void func_0207885c(struct Unk020780bcB *a0, s32 a1, s32 a2);
void func_02078868(struct Unk020780bcB *a0);
s32 func_02078888(struct Unk02078888 *a0, s32 a1);
s32 func_020788a0(struct Unk02078888 *a0, s32 a1);
void func_020788a8(struct Unk020781c0B *a0, s32 a1, s32 a2);
void func_020788b0(struct Unk020781c0B *a0);
void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl);
