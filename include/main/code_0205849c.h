#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct KneadWork;
struct TearLeafFadeView;
struct PictureFiles;
struct Unk0210bc6c;

struct KneadWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Unk0210bc6c *mPictures[19];
    /* 68 */ s32 mStrokeCount;
    /* 6c */ u16 mDragState;
    /* 6e */ u16 mPrevAngle;
    /* 70 */ s32 pad_70[4];
    /* 80 */ s32 mStateFrames;
    /* 84 */ s32 mStrokeIndex;
};

struct TearLeafFadeView {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mPicture;
    /* 20 */ s32 pad_20[3];
    /* 2c */ s32 mStateFrames;
};

extern s32 (*gKneadStrokes[])();
extern void (*gKneadNextScene)();
extern struct PictureFiles gKneadKsp01Files;
extern struct PictureFiles gKneadSp00Files;
extern struct PictureFiles gKneadSp10Files;
extern struct PictureFiles gKneadFontFiles;

BOOL AdvanceKneadStrokeUnder(void);
void KneadWaitEnd(void);
void KneadPlay(void);
void KneadWaitStart(void);
void KneadCreatePictures(void);
void KneadStart(void);
void KneadRelease(void);
void KneadLoad(void);
s32 KneadLoadScreen(void);
void KneadExit(void);
void KneadUpdate(void);
void KneadInit(void);
void AdvanceTearLeafPieceFadeOut(void);
