#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02059c34.h"

struct GuideWork;
struct ChopParams;
struct PictureFiles;
struct Picture;

struct GuideWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ struct Picture *mPicture;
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
