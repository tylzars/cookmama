#pragma once

#include "types.h"
#include "power_management_commands.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct StageMessageWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ struct Picture *mCell0Picture;
    /* 20 */ struct Picture *mRemainingPicture;
    /* 24 */ struct Picture *mCell1Picture;
    /* 28 */ s32 mStateFrames;
};

extern void (*gStageMessageNextScene)();
extern struct PictureFiles gStageMessageFiles;

void StageMessageInit(void);
void StageMessageUpdate(void);
void StageMessageExit(void);
s32 StageMessageInitDisplay(void);
void StageMessageLoad(void);
void StageMessageRelease(void);
void StageMessageStart(void);
void StageMessageCreatePictures(void);
void StageMessageWaitFadeIn(void);
void StageMessagePopIn(void);
