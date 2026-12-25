#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

#define CLOCK_STOPPED 0
#define CLOCK_RUNNING 1
#define CLOCK_TIME_UP 2

struct PictureSource;
struct Task;
struct Unk02037fd8V;
struct Unk020383bcT;
struct Unk020383bcU;
struct Unk02038698Z;
struct PictureFiles;
struct Picture;
struct BubbleWork;
struct CookUPictures;

struct Unk02037fd8V {
    /* 0 */ struct PictureSource mUnk_00;
};

struct Unk020383bcT {
    /* 0 */ struct PictureSource mUnk_00;
};

struct Unk020383bcU {
    /* 0 */ struct PictureSource mUnk_00;
};

struct Unk02038698Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mStateFrames;
    /* 24 */ s32 mGuideIndex;
};

struct BubbleWork {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ char *mText;
    /* 20 */ u8 *mFontFiles;
    /* 24 */ s16 mFlags;
};

struct CookUPictures {
    /* 00 */ struct Picture *mUnk_00;
    /* 04 */ struct Picture *mClockSprite;
    /* 08 */ struct Picture *mUnk_08;
    /* 0c */ struct Picture *mUnk_0c;
    /* 10 */ struct Picture *mUnk_10;
    /* 14 */ struct Picture *mBubbleSprite;
};

extern char gBubblePaletteName[];
extern char gCookUPaletteName[];
extern s16 gClockFrameCount;
extern s16 gClockFrames;
extern s32 gBubbleTextIndex;
extern struct BubbleWork *gBubbleWork;
extern s32 gClockState;
extern void (*gNextSceneFunc)();
extern s32 gCookUFlags;
extern struct CookUPictures gCookUPictures;
extern struct PictureFiles gMess02Files;
extern struct PictureFiles gBubbleFiles;
extern struct PictureFiles gCookUFiles;
extern struct Picture *gSliceSprites[9];
extern struct PictureFiles gSliceSp10Files;

void FreeCookUPictures(void);
void ExitCookUTask(void);
void NopCookUTask(void);
void ExitBubble(void);
void SetBubbleText(char *text);
void UpdateBubble(void);
void HideBubble(void);
void ShowBubble(char *text);
void InitBubble(void *fontFiles);
void RequestNextScene(void (*nextScene)());
void UpdateSceneRequest(void);
void UpdateClock(void);
void InitClock(void);
void SetClockFrames(s32 frames);
s32 GetClockFrames(void);
void AddClockFrames(s32 frames);
s32 GetClockState(void);
s32 SetClockState(s32 state);
s32 SetClockFrameCount(s32 frameCount);
void *GetMess02Files(void);
void *GetCookUFiles(void);
void CreateCookUPictures(s32 flags);
void LoadCookUBackgrounds(void);
void SliceWaitEnd(void);
void SliceRecreateGuide(void);
