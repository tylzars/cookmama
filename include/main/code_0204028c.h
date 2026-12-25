#pragma once

#include "types.h"
#include "main/code_020194b8.h"

struct Unk020408f4Z;
struct CookAmountTextWork;
struct PictureFiles;
struct StageProgress;
struct Unk0210bc6c;

struct Unk020408f4Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mStateFrames;
    /* 2a */ s16 mAmounts[6];
    /* 36 */ s16 mDraggedIndex;
    /* 38 */ s16 mAmountCount;
};

struct CookAmountTextWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mFlagsPtr;
    /* 20 */ s16 mTextFrames;
    /* 22 */ s16 mAmounts[5];
    /* 2c */ s16 mAmountCount;
};

extern s32 gCookAmountPieceCounts[];
extern char gCookAmountFriedFormat[];
extern char gCookAmountAnswerFormat[];
extern struct StageProgress *gCookAmountStage;
extern s16 gCookAmountPieceInPan[];
extern char gCookAmountNextText[];
extern struct PictureFiles gCookAmountKsp00Files;
extern struct PictureFiles gCookAmountSp00Files;
extern struct PictureFiles gCookAmountSp01Files;
extern struct PictureFiles gCookAmountMainFontFiles;

void CookAmountShowResult(void);
void CookAmountFry(void);
void CookAmountCloseLid(void);
void CookAmountWaitSwitchAnims(void);
void CookAmountPlay(void);
void CookAmountShowAmounts(void);
