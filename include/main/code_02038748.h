#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct Unk02038748W;
struct SliceWork;
struct Unk02038e60Z;
struct SliceUpWork;
struct Unk02039284Z;
struct SliceUpGuideOffset;
struct Unk020812e8B;
struct SliceLayout;
struct SliceUpItem;
struct SliceUpPattern;
struct PictureFiles;
struct Unk0210bc6c;
struct Unk0210cc2c;

struct Unk02038748W {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

struct SliceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ s32 mFlags;
    /* 20 */ s32 pad_20[1];
    /* 24 */ s32 mCutCount;
};

struct Unk02038e60Z {
    /* 00 */ s32 pad_00[10];
    /* 28 */ s32 mCutCount;
};

struct SliceUpWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mPatternIndex;
    /* 34 */ s16 mPieceIndex;
    /* 36 */ u8 pad_36[0x4];
    /* 3a */ s16 mChoiceIndex;
    /* 3c */ s16 mDoneCount;
};

struct Unk02039284Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[9];
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 mPatternIndex;
};

struct SliceUpGuideOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct SliceLayout {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
    /* 4 */ s16 mSpacing;
    /* 6 */ s16 mCutCount;
};

struct SliceUpItem {
    /* 00 */ s16 mClockFrameCount;
    /* 02 */ s16 mPatternCount;
    /* 04 */ s16 mPatterns[2];
    /* 08 */ s16 mCells[2];
    /* 0c */ s16 mPieceCounts[2];
    /* 10 */ s16 mHalfSpacing;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mSoundEffect;
};

struct SliceUpPattern {
    /* 00 */ s32 mCutCount;
    /* 04 */ s32 mGuideKinds[1];
    /* 08 */ u8 pad_08[0x24];
    /* 2c */ struct SliceUpGuideOffset mGuideOffsets[1];
    /* 30 */ u8 pad_30[0x24];
};

struct Unk0210cc2c {
    /* 0 */ s16 mCount;
    /* 2 */ s16 mItemIndices[3];
};

extern struct SliceLayout gSliceLayouts[];
extern u8 gSliceBgPaletteName[];
extern s32 gSliceVariant;
extern struct Unk02038748W gSliceBox;
extern struct PictureFiles gSliceSp00Files;
extern struct PictureFiles gSliceMainFontFiles;
extern struct PictureFiles gSliceFontFiles;
extern struct SliceUpItem *gSliceUpItem;
extern struct SliceUpPattern *gSliceUpPattern;
extern s32 gSliceUpVariant;
extern struct Unk0210cc2c gSliceUpChoices;
extern struct Unk02038748W gSliceUpBox;
extern struct Unk0210bc6c *gSliceUpSprites[0x1b];
extern struct PictureFiles gSliceUpSp12Files;

void SlicePlay(void);
void SliceCreatePictures(void);
s32 SlicePrintTitle(void);
void SliceWaitStart(void);
void SliceStart(void);
void SliceRelease(void);
void SliceLoad(void);
s32 SliceLoadScreen(void);
void SliceExit(void);
void SliceInit(void);
void SliceUpShowGuideAndSetBox(s32 guideKind);
void SliceUpTimeUp(void);
void SliceUpWaitEnd(void);
void SliceUpFreeSprites(void);
void SliceUpAdvancePiece(void);
void SliceUpWaitTouch(void);
