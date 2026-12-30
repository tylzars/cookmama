#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "power_management_commands.h"

#define YAJI_STATE_START_BLINK 1
#define YAJI_STATE_HIDE2 2
#define YAJI_STATE_SHOW 3
#define YAJI_STATE_HIDE4 4
#define YAJI_STATE_RESTART 5
#define YAJI_STATE_HIDE6 6
#define YAJI_STATE_BLINKING 7
#define YAJI_STATE_SHOWN 8
#define YAJI_STATE_HIDDEN 9
#define YAJI_STATE_BLINK_LATER (-1)
#define YAJI_STATE_RESTART_LATER (-5)

struct PictureFiles;
struct Picture;

struct YajiWork {
    /* 00 */ s32 pad_00[5];
    /* 14 */ void (*mExitCallback)();
    /* 18 */ s32 pad_18[1];
    /* 1c */ void *mFiles;
    /* 20 */ struct Picture *mPicture;
    /* 24 */ s32 mState;
    /* 28 */ s32 mStateFrames;
    /* 2c */ s32 mSlot;
};

extern struct YajiWork *gYajiTasks[0xa];
extern struct PictureFiles gYajiFiles[];

void YajiExit(struct YajiWork *work);
void FirstYajiExit(struct YajiWork *work);
void UpdateYaji(void);
void SetYajiStateEx(s32 state, s32 slot);
void SetYajiState(s32 state);
void ShowYajiAnimEx(s32 x, s32 y, s32 anim, s32 slot);
void ShowYajiAnim8Ex(s32 x, s32 y, s32 slot);
void ShowYajiAnim8(s32 x, s32 y);
void ShowYajiAnim0Ex(s32 x, s32 y, s32 slot);
void ShowYajiAnim0(s32 x, s32 y);
void ShowYajiEx(s32 x, s32 y, s32 cell, s32 anim, s32 slot);
void ShowYaji(s32 x, s32 y, s32 cell, s32 anim);
void CreateYaji(void *files, s32 slot);
void CreateSharedYaji(s32 slot);
void CreateFirstYaji(void *files);
void LoadYaji(void);
