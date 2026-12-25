#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02048c94.h"
#include "main/code_0204a7e4.h"

struct SliceOnionCutBox;
struct SliceOnionLineOffset;
struct SliceOnionWork;
struct PanFryEggNoteList;
struct SliceOnionLayout;
struct PictureFiles;
struct Unk0210bc6c;
struct SliceOnionPictures;

struct SliceOnionCutBox {
    /* 0 */ s16 mLeft;
    /* 2 */ s16 mTop;
    /* 4 */ s16 mRight;
    /* 6 */ s16 mBottom;
};

struct SliceOnionLineOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct SliceOnionWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mCutCount;
    /* 2c */ s32 mStateFrames;
    /* 30 */ s32 pad_30[1];
    /* 34 */ u16 mPieceIndex;
};

struct SliceOnionLayout {
    /* 00 */ s32 mLineCount;
    /* 04 */ s32 mLineKinds[10];
    /* 2c */ struct SliceOnionLineOffset mLineOffsets[10];
};

struct SliceOnionPictures {
    /* 00 */ struct Unk0210bc6c *mPictures[4];
    /* 10 */ s32 mUnk_10;
};

extern struct PanFryEggNoteList gPanFryEggNotes[];
extern u8 gPanFryEggBgPaletteName[];
extern struct SliceOnionLayout *gSliceOnionLayout;
extern s32 gSliceOnionTextIndex;
extern struct SliceOnionCutBox gSliceOnionCutBox;
extern struct Unk0210bc6c *gSliceOnionPictures[];
extern struct Unk0210bc6c *gSliceOnionLinePictures[15];
extern struct PictureFiles gSliceOnionSp00Files;
extern struct PictureFiles gSliceOnionSp11Files;

s32 PanFryEggLoadScreen(void);
void PanFryEggExit(void);
void PanFryEggInit(void);
void SliceOnionSetCutBox(s32 kind);
void SliceOnionSetResult(void);
void SliceOnionWaitEnd(void);
void SliceOnionPlayShowCut(void);
void AdvanceSliceOnionCutMark(void);
void SliceOnionPlayCut(void);
void SliceOnionCreatePictures(void);
s32 NopSliceOnion();
void SliceOnionPlayShowLines(void);
void SliceOnionWaitStart(void);
void SliceOnionStart(void);
