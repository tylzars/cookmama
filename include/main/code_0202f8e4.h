#pragma once

#include "types.h"
#include "code_02011324.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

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
    /* 28 */ struct Picture *mUnk_28;
    /* 2c */ struct Picture *mTurnPicture;
    /* 30 */ struct Picture *mTurnPicture2;
    /* 34 */ struct Picture *mPagePicture;
    /* 38 */ s32 pad_38[4];
    /* 48 */ struct Picture *mUnk_48;
    /* 4c */ struct Picture *mUnk_4c;
    /* 50 */ struct Picture *mUnk_50;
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
extern u8 gInfoU01Oj02NclrName[];
extern u8 gInfoU02Oj00NclrName[];
extern s32 gInfoPagesAdvance;
extern void (*gInfoPagesNextScene)();
extern struct PictureFiles gInfoPagesPictures;
extern struct PictureFiles gInfoPagesCldAndFontFiles[2];
extern struct PictureFiles gInfoPagesU03Files;
extern struct PictureFiles gInfoPagesU01Files;
extern struct PictureFiles gInfoPagesU02AndFontFiles[2];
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
void UpdateLinkLevelIcon(void);
s32 GetDownloadState(void);
void StopDownloadHost(void);
void UpdateDownloadHost(void);
s16 *ResetDownloadState(void);
