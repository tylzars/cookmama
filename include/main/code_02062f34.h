#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct GuideWork;
struct PictureFileNames;
struct Task;
struct Unk02062f34Z;
struct Unk02063010X;
struct Unk0206335cY;
struct Unk0206365cT;
struct Unk0206365cW;
struct Unk020637b4X;
struct FoldDumplingArcWork;
struct Unk020639b0W;
struct Unk02063b84Y;
struct PictureFiles;
struct Picture;

struct Unk02062f34Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[19];
    /* 60 */ s32 mPeeledCount;
    /* 64 */ s32 pad_64[2];
    /* 6c */ s32 mStateFrames;
};

struct Unk02063010X {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPictures[2];
    /* 24 */ struct Picture *mPotatoPicture;
    /* 28 */ s32 pad_28[14];
    /* 60 */ s32 mPeeledCount;
    /* 64 */ s32 mBurnedCount;
    /* 68 */ s32 mState;
    /* 6c */ s32 mStateFrames;
};

struct Unk0206335cY {
    /* 0 */ void (*mUpdateCallback)();
};

struct Unk0206365cT {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk0206365cW *mArcTasks[8];
    /* 54 */ struct Picture *mWrapPicture;
    /* 58 */ s32 pad_58[2];
    /* 60 */ s32 mDoneCount;
    /* 64 */ s32 mState;
    /* 68 */ u16 mStep;
    /* 6a */ u8 pad_6a[0x6];
    /* 70 */ u16 mStateFrames;
};

struct Unk0206365cW {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
};

struct Unk020637b4X {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct FoldDumplingArcWork *mArcTasks[12];
    /* 64 */ s32 mState;
    /* 68 */ u16 mArcIndex;
};

struct FoldDumplingArcWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[4];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
};

struct Unk020639b0W {
    /* 00 */ s32 pad_00[12];
    /* 30 */ struct GuideWork *mGuideTask;
    /* 34 */ struct Task *mArcTasks[8];
    /* 54 */ struct Picture *mWrapPicture;
    /* 58 */ struct Picture *mFillingPicture;
    /* 5c */ s32 pad_5c[2];
    /* 64 */ s32 mState;
    /* 68 */ u16 mStep;
    /* 6a */ u8 pad_6a[0x4];
    /* 6e */ u16 mPrevTouchY;
};

struct Unk02063b84Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mStateFrames;
};

extern void (*gPeelPotatoStateFuncs[])(void);
extern void (*gPeelPotatoNextScene)();
extern struct PictureFiles gPeelPotatoKsp03Files;
extern struct PictureFiles gPeelPotatoSp10Files;
extern struct PictureFiles gPeelPotatoFontFiles;
extern s32 gFoldDumplingVariant;
extern struct PictureFiles gFoldDumplingSp01Files;

void PeelPotatoWaitEnd(void);
void PeelPotatoPlay(void);
void PeelPotatoWaitStart(void);
void PeelPotatoCreatePictures(void);
void PeelPotatoStart(void);
void PeelPotatoRelease(void);
void PeelPotatoLoad(void);
s32 PeelPotatoLoadScreen(void);
void PeelPotatoExit(void);
void PeelPotatoUpdate(void);
void PeelPotatoInit(void);
void NopFoldDumplingState(void);
void AdvanceFoldDumplingSlideOut(void);
void AdvanceFoldDumplingPressArc(void);
void FoldDumplingArcExit(struct FoldDumplingArcWork *work);
void NopFoldDumplingArc(void);
void FoldDumplingArcInit(void);
void AdvanceFoldDumplingDragUp(void);
void AdvanceFoldDumplingTrail(void);
