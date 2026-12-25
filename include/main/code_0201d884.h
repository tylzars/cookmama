#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_020187d8.h"
#include "main/code_0201c690.h"

struct IntroWork;
struct BackgroundSource;
struct Picture;

struct IntroWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mImageIndex;
    /* 28 */ struct Picture *mPicture;
};

extern u8 gInfoU01Oj000NclrName[];
extern void (*gResultNextScene)();
extern struct PictureFiles gResultInfoD02Files;
extern struct PictureFiles gResultSteamFiles[2];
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
