#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

struct Unk020054b8;
struct Unk0200563c;
struct Unk020057c8;

struct Unk020057c8 {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

void func_0200563c(struct Unk0200563c *a0, struct Unk020054b8 *a1);
void func_02005660(struct Unk0200563c *a0, struct Unk020054b8 *a1);
void func_02005684(struct Unk0200563c *a0);
void func_020056cc(struct Unk020054b8 *a0);
void func_0200573c(struct Unk020054b8 *a0);
void func_020057c8(OSMutex *a0);
