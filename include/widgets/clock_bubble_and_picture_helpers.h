#pragma once

#include "types.h"
#include "steps/tenderize.h"
#include "steps/stew.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct PictureFileNames;
struct Picture;
struct PictureSource;
struct PictureFiles;

#define CLOCK_STOPPED 0
#define CLOCK_RUNNING 1
#define CLOCK_TIME_UP 2

struct BubbleWork {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ char *mText;
    /* 20 */ u8 *mFontFiles;
    /* 24 */ s16 mFlags;
};

struct CookUPictures {
    /* 00 */ struct Picture *mClockPlateSprite;
    /* 04 */ struct Picture *mClockSprite;
    /* 08 */ struct Picture *mForkSprite;
    /* 0c */ struct Picture *mKnifeSprite;
    /* 10 */ struct Picture *mEyeSprite;
    /* 14 */ struct Picture *mBubbleSprite;
};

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

void SetPictureFileNumber(struct PictureFileNames *names, s32 numberPos, s32 number);
BOOL IsNearPictureDown(struct Picture *picture, s32 halfWidth, s32 halfHeight);
BOOL IsNearPicturePressed(struct Picture *picture, s32 halfWidth, s32 halfHeight);
void SetPicturePrioritiesByY(struct Picture **pictures, s32 count, s32 first, s32 priority);
void RecordStepResultWrapper(s32 result);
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
