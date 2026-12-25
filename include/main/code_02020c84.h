#pragma once

#include "types.h"
#include "main/code_0201c690.h"
#include "main/code_020194b8.h"

struct SeparateSproutsItemWork;
struct SeparateSproutsHintWork;
struct PictureFiles;
struct Unk0210bc6c;
struct Unk0211399c;

struct SeparateSproutsItemWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mIndex;
    /* 28 */ s32 mCount;
    /* 2c */ s32 mPivotX;
    /* 30 */ s32 mPivotY;
    /* 34 */ s32 mPrevTouchX;
    /* 38 */ s32 mPrevTouchY;
    /* 3c */ s32 mProgressFrames;
    /* 40 */ s32 mHardPullCount;
    /* 44 */ struct Unk0210bc6c *mRootPicture;
    /* 48 */ struct Unk0210bc6c *mSproutPicture;
    /* 4c */ struct Unk0210bc6c *mOutcomePicture;
};

struct SeparateSproutsHintWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mFadeAlpha;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[2];
    /* 2c */ s32 mSwingingForward;
    /* 30 */ s32 mSwing;
    /* 34 */ s32 mFading;
    /* 38 */ s32 pad_38[1];
    /* 3c */ s32 mBlinkRising;
    /* 40 */ s32 mBlinkAlpha;
    /* 44 */ s32 pad_44[1];
    /* 48 */ s32 mSwingAngle;
    /* 4c */ s32 pad_4c[2];
    /* 54 */ struct Unk0210bc6c *mSwingPicture;
    /* 58 */ struct Unk0210bc6c *mBlinkPicture;
};

struct Unk0211399c {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mUnk_14;
    /* 16 */ u16 mUnk_16;
};

extern s32 gSeparateSproutsCounts[];
extern u8 gSeparateSproutsPalettePath[];
extern s32 gPourPotRemaining;
extern s32 gPourPotScore;
extern s32 gSeparateSproutsDoneCount;
extern s32 gSeparateSproutsRemaining;
extern s32 gSeparateSproutsCount;
extern void (*gSeparateSproutsNextScene)();
extern struct PictureFiles gSeparateSproutsFiles;
extern u8 gSeparateSproutsSp10Files[];
extern u8 gSeparateSproutsFontFiles[];

void PourPotInit(void);
s32 GetSeparateSproutsItemX(struct SeparateSproutsItemWork *work);
void AdvanceSeparateSproutsItem(void);
void AdvanceSeparateSproutsHint(void);
void AddSeparateSproutsTasks(void);
void NopSeparateSprouts();
void AdvanceSeparateSprouts(void);
void SeparateSproutsLoad(void);
void SeparateSproutsLoadBg(void);
s32 SeparateSproutsInitDisplay(void);
void SeparateSproutsExit(void);
void SeparateSproutsUpdate(void);
void SeparateSproutsInit(void);
