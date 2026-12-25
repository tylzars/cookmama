#pragma once

#include "types.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"

struct IntroWork;
struct Unk0202274c;
struct BackgroundSource;
struct Unk020812e8B;
struct Unk0210bc6c;

struct IntroWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mImageIndex;
    /* 28 */ struct Unk0210bc6c *mPicture;
};

struct Unk0202274c {
    /* 00 */ struct Unk020812e8B mUnk_00;
    /* 1c */ s32 pad_1c[1];
};

extern u8 gInfoU01Oj000NclrName[];
extern void (*gResultNextScene)();
extern u8 gResultInfoD02Files[];
extern u8 gResultSteamFiles[];
extern s32 gIntroPlaying;

void AdvanceResult(void);
void ResultLoadFood(void);
void ResultLoad(void);
void ResultLoadBg(void);
s32 ResultInitDisplay(void);
void ResultExit(void);
void ResultUpdate(void);
void ResultInit(void);
void SetIntroPlaying(s32 playing);
BOOL IsIntroPlaying(void);
void AdvanceIntro(void);
void AdvanceIntroWait(void);
