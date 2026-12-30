#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "menu/result.h"
#include "menu/title_menu_and_step_intro.h"
#include "menu/step_select.h"
#include "cell_data_lookup.h"

struct TitlePictureWork;
struct PictureFiles;
struct Picture;

s32 GetEntrySingleStepIndex(struct TitlePictureWork *work);
s32 GetInfoMenuSingleStepIndex(s32 stepId);
s32 BuildSingleStepTable(void);
void *GetLevelIconFiles(void);

extern s32 gSingleStepPageCount;
extern s32 gSingleStepTableCount;
extern s32 gInfoMenuMode;
extern s32 gSingleStepPage;
extern s16 gSingleStepTable[];
extern void (*gInfoMenuNextScene)();
extern s32 gInfoMenuPick;
extern s32 gInfoMenuState;
extern s32 gInfoMenuSelectedRecipe;
extern s32 gInfoMenuCloseRequested;
extern s32 gInfoMenuFirstMixRecipe;
extern struct PictureFiles gInfoMenuFiles[7];

#define INFO_MENU_PICK_NONE 0
#define INFO_MENU_PICK_SEND_DEMO 1
#define INFO_MENU_PICK_INITIALIZE 2
#define INFO_MENU_PICK_SINGLE_STEP 3
// The list screen's state, shared by its tasks.
#define INFO_SCREEN_LIST 0
#define INFO_SCREEN_OPENING 1
#define INFO_SCREEN_RECIPE 2
#define INFO_SCREEN_CLOSING 3
#define INFO_SCREEN_SWITCHING 4
#define INFO_SCREEN_REOPENING 5
#define INFO_SCREEN_LEAVING 6

// Which button a button task is.
#define INFO_BUTTON_NO 0
#define INFO_BUTTON_PRACTICE 1
#define INFO_BUTTON_YES 2
#define INFO_BUTTON_BACK 3

void AdvanceInfoMenuButton(void);

void PrintInfoMenuPrompt(void);

struct NoSingleStepsWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
};

extern void (*gInfoMenuSceneFuncs[])();
extern s32 gSingleStepPageTurning;

void AdvanceInfoMenuPrompt(void);
void SetupInfoMenuWobble(struct TitlePictureWork *work, s32 centered);
void PlaceInfoMenuEntry(struct TitlePictureWork *work, s32 centered);
void AdvanceInfoMenuEntry(void);
void AdvanceNoSingleStepsMessage(void);

struct SendDemoWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ struct Picture *mPictures[0x10];
};

struct InitializeConfirmWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[3];
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Picture *mPictures[1];
};

struct SingleStepDetailWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[13];
    /* 58 */ struct Picture *mFramePicture;
    /* 5c */ struct Picture *mRowPicture;
    /* 60 */ struct Picture *mSingleStepPicture;
};

void AddInfoMenuEntries(s32 page);
void AdvanceSendDemo(void);
void AdvanceInitializeConfirm(void);
void AdvanceSingleStepDetail(void);
void AdvanceInfoMenuPageArrow(void);
void AddInfoMenuPageArrows(void);

struct InfoMenuWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ struct Picture *mValancePicture;
    /* 28 */ struct Picture *mOpenClosePicture;
    /* 2c */ struct Picture *mLeftOpenClosePicture;
    /* 30 */ s32 pad_30[5];
    /* 44 */ struct Picture *mModePicture;
    /* 48 */ struct Picture *mEyePicture;
    /* 4c */ struct Picture *mKitchenPicture;
};

struct Rect {
    /* 00 */ s16 mLeft;
    /* 02 */ s16 mTop;
    /* 04 */ s16 mRight;
    /* 06 */ s16 mBottom;
};

void CreateInfoMenuPictures(struct InfoMenuWork *task);
void AdvanceInfoMenu(void);
void AdvanceInfoMenuScroll(void);
void LoadInfoMenuPictures(void);
void LoadInfoMenuBackgrounds(void);
s32 InitInfoMenuDisplay(void);
void ExitInfoMenu(void);
void CheckInfoMenuExit(void);
void InitInfoMenu(void);
void InitOptionsMenu(void);
void InitSingleStepMenu(void);
BOOL IsPicturePressed(void *picture, s32 blocked);
BOOL IsPictureDown(void *picture, s32 blocked);
void ClampU8(u8 *value, u32 low, u32 high);
void ClampS8(s8 *value, s32 low, s32 high);
void ClampU16(u16 *value, u32 low, u32 high);
void ClampS16(s16 *value, s32 low, s32 high);
void ClampS32(s32 *value, s32 low, s32 high);
BOOL DoRectsOverlap(struct Rect *first, struct Rect *second);
