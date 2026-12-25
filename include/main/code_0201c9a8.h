#pragma once

#include "types.h"

struct PictureFiles;
struct SteamPuffWork;
void *StartSteam(struct PictureFiles *files);
void AdvanceSteamPuff(void);
void AdvanceSteamGrowPuff(void);
struct SteamPuffWork *StopSteamGrowPuffs(void);

#include "main/code_02018efc.h"

struct ResultEffectWork;
struct ResultWork;
struct PictureFiles;
struct Picture;

struct ResultEffectWork {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mState;
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mCount;
    /* 2c */ s32 mTimer;
    /* 30 */ s32 pad_30[1];
    /* 34 */ struct Picture *mPictures[1];
};

struct ResultWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mScore;
    /* 28 */ void (*mNextSceneFunc)();
    /* 2c */ struct Picture *mPictures[1];
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ struct Picture *mUnk_38;
    /* 3c */ struct Picture *mUnk_3c;
    /* 40 */ struct Picture *mUnk_40;
    /* 44 */ struct Picture *mUnk_44;
    /* 48 */ s32 pad_48[2];
    /* 50 */ struct Picture *mUnk_50;
    /* 54 */ struct Picture *mUnk_54;
    /* 58 */ struct Picture *mUnk_58;
    /* 5c */ struct Picture *mOnesDigitPicture;
};

extern struct PictureFiles gResultFoodFiles;
extern struct PictureFiles gResultFiles[7];

void AdvanceResultRank(void);
s32 ComputeResultEffectX(struct ResultEffectWork *work);
void AdvanceResultEffect(void);
void StartResultEffects(s32 score);
s32 PrintResultRecipeName(void);
void CreateResultPictures(struct ResultWork *work);

#include "main/code_0201803c.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"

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

extern void (*gResultNextScene)();
extern s32 gIntroPlaying;

void AdvanceResult(void);
void ResultLoadFood(void);
void ResultLoad(void);
void ResultLoadBg(void);
s32 ResultInitDisplay(void);
void ResultExit(void);
void ResultUpdate(void);
void ResultInit(void);
