#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "steps/coat_foods.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureFiles;
struct StageProgress;
struct Picture;

struct CookAmountWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s16 mStateFrames;
    /* 2a */ s16 mAmounts[6];
    /* 36 */ s16 mDraggedIndex;
    /* 38 */ s16 mAmountCount;
};

struct CookAmountTextWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 *mFlagsPtr;
    /* 20 */ s16 mTextFrames;
    /* 22 */ s16 mAmounts[5];
    /* 2c */ s16 mAmountCount;
};

struct CookAmountPictures {
    /* 00 */ struct Picture *mPictures[18];
    /* 48 */ struct Picture *mPanPicture;
    /* 4c */ struct Picture *mHeatLowerLeft;
    /* 50 */ struct Picture *mHeatLowerRight;
    /* 54 */ struct Picture *mHeatOuterLeft;
    /* 58 */ struct Picture *mHeatOuterRight;
    /* 5c */ s32 pad_5c[3];
    /* 68 */ struct Picture *mLidPicture;
    /* 6c */ struct Picture *mSwitchPicture;
    /* 70 */ struct Picture *mTrayPicture;
    /* 74 */ s32 pad_74[2];
    /* 7c */ struct Picture *mPanBottomPicture;
};

extern s32 gCookAmountPieceCounts[];
extern struct StageProgress *gCookAmountStage;
extern s16 gCookAmountPieceInPan[];
extern char gCookAmountNextText[];
extern struct PictureFiles gCookAmountFiles[6];
extern s32 gCookAmountVariant;
extern struct Picture *gCookAmountPictures[0x20];
extern char gCookAmountMamaText[];

void CookAmountWaitEnd(void);
BOOL CookAmountIsInPan(s32 xPos, s32 yPos);
void CookAmountShowResult(void);
void CookAmountFry(void);
void CookAmountCloseLid(void);
void CookAmountWaitSwitchAnims(void);
void CookAmountPlay(void);
void CookAmountShowAmounts(void);
void CookAmountCreatePictures(void);
s32 CookAmountPrintTitle(void);
void CookAmountWaitStart(void);
void CookAmountStart(void);
void CookAmountRelease(void);
void CookAmountLoad(void);
s32 CookAmountLoadScreen(void);
void CookAmountExit(void);
void CookAmountInit(void);
