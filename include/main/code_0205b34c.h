#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02059c34.h"

struct Unk0205b34cX;
struct GuideWork;
struct ChopParams;
struct PictureFiles;
struct Unk0210bc6c;

struct Unk0205b34cX {
    /* 00 */ s32 pad_00[7];
    /* 1c */ struct Unk0210bc6c *mUnk_1c;
    /* 20 */ struct Unk0210bc6c *mUnk_20;
    /* 24 */ struct Unk0210bc6c *mUnk_24;
    /* 28 */ struct Unk0210bc6c *mUnk_28;
    /* 2c */ struct Unk0210bc6c *mUnk_2c;
};

struct GuideWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Unk0210bc6c *mPicture;
    /* 20 */ s32 mState;
    /* 24 */ s32 mBlinkFrames;
};

extern s32 gChopRoundKinds[];
extern struct ChopParams gChopRoundParams[];
extern struct ChopParams gChopKindParams[];
extern char gChopSpNcbrFormat[];
extern char gChopSpNcerFormat[];
extern char gChopSpNanrFormat[];
extern char gChopSpNclrFormat[];
extern u8 gChopBgPaletteName[];
extern struct PictureFiles gChopSp00Files;
extern struct PictureFiles gChopFontFiles;
extern struct PictureFiles gCutSquidSp00Files;

void ChopCreatePictures(void);
void ChopStart(void);
void ChopRelease(void);
void ChopLoad(void);
s32 ChopLoadScreen(void);
void ChopExit(void);
void ChopUpdate(void);
void ChopInit(void);
void CutSquidGuideExit(struct GuideWork *guide);
void AdvanceCutSquidGuide(void);
void CutSquidGuideInit(void);
void CutSquidShowStrokeMark(s32 anim);
void AdvanceCutSquidStrokeVertical(void);
