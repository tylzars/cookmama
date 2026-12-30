#pragma once

#include "types.h"
#include "multiboot_file_register_and_segment_copy.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/step_select.h"
#include "menu/result.h"

struct ResultEffectWork;
struct InfoPagesWork;
struct LinkLevelIconWork;
struct PictureFiles;
struct Picture;
// InfoPagesWork.mPageIndex: the last page, and the mark that a touch ends the pages.
#define INFO_PAGES_LAST_PAGE 0x15
#define INFO_PAGES_SKIPPED 0x3e7

struct InfoPagesWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mPageIndex;
    /* 28 */ struct Picture *mValancePicture;
    /* 2c */ struct Picture *mTurnPicture;
    /* 30 */ struct Picture *mTurnPicture2;
    /* 34 */ struct Picture *mPagePicture;
    /* 38 */ s32 pad_38[4];
    /* 48 */ struct Picture *mBannerPicture;
    /* 4c */ struct Picture *mMamaPicture;
    /* 50 */ struct Picture *mKitchenPicture;
};

struct LinkLevelIconWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Picture *mPicture;
};

extern const MBGameRegistry gDownloadRegistry;
extern s32 gInfoPagesAdvance;
extern void (*gInfoPagesNextScene)();
extern struct PictureFiles gInfoPagesPictures[7];
extern s16 gDownloadState;
extern s32 data_0210b19c;

s32 GetColumnSpriteX(struct ResultEffectWork *work);
void UpdateColumnSprite(void);
void AddColumnSpriteTasks();
void CreateInfoPagesSprites(struct InfoPagesWork *work);
void UpdateInfoPagesSequence(void);
void ScrollInfoPagesBg(void);
void LoadInfoPagesSprites(void);
s32 LoadInfoPagesBackgrounds(void);
s32 InitInfoPagesDisplay(void);
void ExitInfoPages(void);
void UpdateInfoPages(void);
void InitInfoPages(void);
