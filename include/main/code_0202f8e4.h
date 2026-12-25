#pragma once

#include "types.h"
#include "code_02011324.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct ResultEffectWork;
struct Unk0202fb94Z;
struct Unk02030368Z;
struct PictureFiles;
struct Picture;

struct Unk0202fb94Z {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mUnk_24;
    /* 28 */ struct Picture *mUnk_28;
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ s32 pad_38[4];
    /* 48 */ struct Picture *mUnk_48;
    /* 4c */ struct Picture *mUnk_4c;
    /* 50 */ struct Picture *mUnk_50;
};

struct Unk02030368Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Picture *mUnk_30;
};

extern const MBGameRegistry gDownloadRegistry;
extern u8 gInfoU01Oj02NclrName[];
extern u8 gInfoU02Oj00NclrName[];
extern s32 gInfoPagesAdvance;
extern void (*gInfoPagesNextScene)();
extern struct PictureFiles gInfoPagesPictures;
extern struct PictureFiles data_0210af28[2];
extern struct PictureFiles data_0210aff8;
extern struct PictureFiles data_0210b060;
extern struct PictureFiles data_0210b0c8[2];
extern s16 gDownloadState;
extern s32 data_0210b19c;

s32 GetColumnSpriteX(struct ResultEffectWork *a0);
void UpdateColumnSprite(void);
void AddColumnSpriteTasks();
void CreateInfoPagesSprites(struct Unk0202fb94Z *a0);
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
