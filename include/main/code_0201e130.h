#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "wireless/multiboot.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

void AdvanceIntroWait(void);
void AdvanceIntro(void);
BOOL IsIntroPlaying(void);
void SetIntroPlaying(s32 playing);

struct TitlePictureWork;
struct TitleTopWork;
struct TitleMenuWork;
struct PictureFiles;
struct Picture;

struct TitlePictureWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mRow;
    /* 28 */ s32 mSide;
    /* 2c */ s32 mShrinking;
    /* 30 */ s32 mScaleAxis;
    /* 34 */ s32 mScaleTurnCount;
    /* 38 */ s32 mUnk_38;
    /* 3c */ s32 mSwayBackward;
    /* 40 */ s32 mSwayAxis;
    /* 44 */ s32 mSwayTurnCount;
    /* 48 */ s32 mSwayFrames;
    /* 4c */ s32 mSwayExtent;
    /* 50 */ s32 mHomeX;
    /* 54 */ s32 mHomeY;
    /* 58 */ struct Picture *mPicture;
    /* 5c */ struct Picture *mLabelPicture;
    /* 60 */ struct Picture *mRecordPicture;
    /* 64 */ s32 pad_64[1];
    /* 68 */ s32 mDelayFrameCount;
    /* 6c */ s32 pad_6c[5];
    /* 80 */ void (*mNextSceneFunc)();
};

struct TitleButton {
    /* 0 */ s8 mEnabled;
    /* 1 */ u8 pad_01[0x1];
    /* 2 */ s16 mCookMode;
    /* 4 */ void (*mNextSceneFunc)(void);
};

struct TitleTopWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mTopD00Picture;
    /* 28 */ s32 pad_28[4];
    /* 38 */ struct Picture *mTopU01Picture;
};

struct TitleMenuWork {
    /* 00 */ s32 pad_00[8];
    /* 20 */ s32 mState;
};

extern struct TitleButton gTitleButtons[][4];
extern s32 data_020d3ae8;
extern void (*gTitleMenuNextScene)();
extern s32 gTitleButtonSet;
extern struct PictureFiles gTitleFiles[10];

void UpdateTitleWobble(struct TitlePictureWork *work);
void SetupTitleWobble(struct TitlePictureWork *work);
void PlaceTitlePicture(struct TitlePictureWork *work, s32 side);
void AdvanceTitleSidePicture(void);
void AdvanceTitleButton(void);
void StartTitleButtons(s32 buttonSet);
void AdvanceTitleTopPictures(void);
void AdvanceTitleMenu(void);

#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureFileNames;
struct TextParams;

extern char *gTextStrings[][5];
extern struct TextParams gTextParams[];

void TitleMenuLoad(void);
s32 TitleMenuLoadBg(void);
s32 TitleMenuInitDisplay(void);
void TitleMenuExit(void);
void TitleMenuUpdate(void);
void TitleMenuInit(void);
