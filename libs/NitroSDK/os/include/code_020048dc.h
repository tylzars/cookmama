#pragma once

#include "types.h"
#include "thread_scheduler_2.h"

typedef struct OSThreadInfo {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ OSThread *mUnk_04;
    /* 08 */ OSThread *mUnk_08;
    /* 0c */ void (*mUnk_0c)(OSThread *, OSThread *);
} OSThreadInfo;

void *OS_SetSwitchThreadCallback(void *callback);
