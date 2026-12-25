#pragma once

#include "types.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"

struct PictureSource;
struct PanFryRollEggStartWork;
struct Unk02031a8cZ;
struct TenderizeHitWork;
struct PictureFiles;
struct CaptionTask;
struct TenderizePictures;
struct Picture;

struct PanFryRollEggStartWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ u16 mNoteFrames;
    /* 2e */ u8 pad_2e[0x2];
    /* 30 */ s16 mHeatLevel;
    /* 32 */ u16 mTargetHeatLevel;
    /* 34 */ u16 mSpawnedCount;
    /* 36 */ u16 mNoteCount;
    /* 38 */ u16 mFirstNoteIndex;
    /* 3a */ u16 mSpeed;
};

struct Unk02031a8cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
};

struct TenderizeHitWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[5];
    /* 28 */ s32 mHitFrames;
    /* 2c */ s32 *mProgress;
    /* 30 */ s16 mDropIndex;
    /* 32 */ s16 mSpotIndex;
    /* 34 */ s16 *mDropCount;
    /* 38 */ s16 mGoal;
};

struct TenderizePictures {
    /* 00 */ struct Picture *mPictures[56];
    /* e0 */ struct Picture *mMeatPicture;
    /* e4 */ struct Picture *mUnk_e4;
};

struct CaptionTask {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s16 mShownFrames;
    /* 26 */ u8 pad_26[0x2];
    /* 28 */ u8 *mFontFiles;
    /* 2c */ u8 *mText;
    /* 30 */ s16 mStatus;
    /* 32 */ s16 mY;
};

extern u8 gPanFryRollEggBgPaletteName[];
extern struct PictureFiles gPanFryRollEggKspFiles;
extern struct PictureFiles gPanFryRollEggMainFontFiles;
extern struct PictureFiles gPanFryRollEggFontFiles;
extern s32 gTenderizeVariant;
extern s16 gTenderizeTimers[];
extern struct TenderizePictures gTenderizePictures;

void PanFryRollEggCreatePictures(void);
void PanFryRollEggPrintTitleAndPictures(void);
void PanFryRollEggWaitStart(void);
void PanFryRollEggStart(void);
void PanFryRollEggRelease(void);
void PanFryRollEggLoad(void);
s32 PanFryRollEggLoadScreen(void);
void PanFryRollEggExit(void);
void PanFryRollEggInit(void);
void TenderizeWaitEnd(void);
void AdvanceTenderizeHit(void);
