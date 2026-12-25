#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct PictureFileNames;
struct Task;
struct Unk02062f34Z;
struct Unk02063010X;
struct Unk02063010Y;
struct Unk02063010Z;
struct Unk0206313cX;
struct Unk0206335cY;
struct Unk0206365cT;
struct Unk0206365cW;
struct Unk0206365cX;
struct Unk020637b4X;
struct Unk020637b4Y;
struct FoldDumplingArcWork;
struct Unk020639b0W;
struct Unk020639b0X;
struct Unk020639b0Z;
struct Unk02063b84Y;
struct PictureFiles;
struct Picture;

struct Unk02062f34Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[19];
    /* 60 */ s32 mPeeledCount;
    /* 64 */ s32 pad_64[2];
    /* 6c */ s32 mStateFrames;
};

struct Unk02063010X {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Unk02063010Z *mPictures[2];
    /* 24 */ struct Unk02063010Y *mPotatoPicture;
    /* 28 */ s32 pad_28[14];
    /* 60 */ s32 mPeeledCount;
    /* 64 */ s32 mBurnedCount;
    /* 68 */ s32 mState;
    /* 6c */ s32 mStateFrames;
};

struct Unk02063010Y {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk02063010Z {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk0206313cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPictures[11];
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
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0206365cX *mPicture;
};

struct Unk0206365cX {
    /* 00 */ u8 pad_00[0x6];
    /* 06 */ s16 mX;
    /* 08 */ u8 pad_08[0x12];
    /* 1a */ u16 mAlpha;
};

struct Unk020637b4X {
    /* 00 */ s32 pad_00[13];
    /* 34 */ struct Unk020637b4Y *mArcTasks[12];
    /* 64 */ s32 mState;
    /* 68 */ u16 mArcIndex;
};

struct Unk020637b4Y {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ s32 mIndex;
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
    /* 30 */ struct Unk020639b0Z *mGuideTask;
    /* 34 */ struct Task *mArcTasks[8];
    /* 54 */ struct Picture *mWrapPicture;
    /* 58 */ struct Unk020639b0X *mFillingPicture;
    /* 5c */ s32 pad_5c[2];
    /* 64 */ s32 mState;
    /* 68 */ u16 mStep;
    /* 6a */ u8 pad_6a[0x4];
    /* 6e */ u16 mPrevTouchY;
};

struct Unk020639b0X {
    /* 00 */ u8 pad_00[0x1a];
    /* 1a */ u16 mUnk_1a;
};

struct Unk020639b0Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
};

struct Unk02063b84Y {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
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
