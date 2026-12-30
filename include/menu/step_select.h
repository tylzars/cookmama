#pragma once

#include "cooking/cooking_state_and_save_data.h"
#include "types.h"
#include "animation_sequence_lookup.h"
#include "cell_data_lookup.h"
#include "animation_controller_bind.h"
#include "cooking/recipes_and_cooking_progress.h"

#define PICTURE_SCALED 1
#define PICTURE_ROTATED 2
#define PICTURE_FREE 4
#define PICTURE_SUB_OBJ_MODE 8
#define PICTURE_FLIP_X 0x10
#define PICTURE_FLIP_Y 0x20
#define PICTURE_FREE_AT_END 0x40
#define PICTURE_CELL_BOUNDS 0x80
#define PICTURE_ANIM_PAUSED 0x100
#define PICTURE_HIDDEN 0x200
#define PICTURE_KEEP_LOOK 0x800

#define PICTURE_KIND_3D_CELL 1
#define PICTURE_KIND_3D_IMAGE 2
#define PICTURE_KIND_MAIN 3
#define PICTURE_KIND_SUB 4

struct StepPickEffectWork;
struct CheerBubbleWork;
struct BackButtonWork;
struct ImageQuad;
struct PictureFiles;
struct Picture;

struct StepPickEffectWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[3];
    /* 30 */ struct Picture *mFrontPicture;
    /* 34 */ struct Picture *mMiddlePicture;
    /* 38 */ struct Picture *mBackPicture;
};

struct CheerBubbleWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mTextSlot;
    /* 28 */ s32 mShownCheerRequest;
    /* 2c */ s32 pad_2c[5];
    /* 40 */ struct Picture *mPicture;
};

struct BackButtonWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 pad_24[1];
    /* 28 */ s32 mPopDelay;
    /* 2c */ void (*mNextSceneFunc)();
    /* 30 */ struct Picture *mPicture;
};

struct Picture {
    /* 00 */ s32 mKind;
    /* 04 */ u16 mFlags;
    /* 06 */ s16 mX;
    /* 08 */ s16 mY;
    /* 0a */ s16 mPriority;
    /* 0c */ u16 mScaleX;
    /* 0e */ u16 mScaleY;
    /* 10 */ u16 mAngle;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u16 mWidth;
    /* 16 */ u16 mHeight;
    /* 18 */ u16 mImageIndex;
    /* 1a */ u16 mAlpha;
    /* 1c */ u16 mColor;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ struct PictureFiles *mFiles;
    /* 24 */ struct ImageQuad *mQuad;
    /* 28 */ NNSG2dCellAnimation *mCellAnim;
};

extern s32 gRecipeChangePick;
extern s32 gStepCheerRequest;
// Values of gStepSelectState.
#define STEP_SELECT_LOADING -1
#define STEP_SELECT_READY 0
#define STEP_SELECT_LEAVING 2
#define STEP_SELECT_PICKED 1
extern s32 gStepSelectState;
extern void (*gStepSelectNextScene)();
extern struct PictureFiles gStepSelectFiles[7];

void AdvanceStepPickEffect(void);
void PrintStepCheer(struct CheerBubbleWork *work);
void AdvanceCheerBubble(void);
void AdvanceBackButton(void);

struct RecipeChangeMenuWork;
struct Picture;

struct RecipeChangeMenuWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mPickedIndex;
    /* 28 */ s32 mPopStarts[5];
    /* 3c */ s32 mTextSlots[5];
    /* 50 */ struct Picture *mPictures[5];
};

void AdvanceRecipeChangeMenu(void);

void PrintStepInfo(void);
void PrintRecipeName(void);

struct StepCardWork;
struct StepArrowWork;
struct CookingState;
struct Picture;

struct StepCardWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mWaitFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mStepIndex;
    /* 28 */ s32 mShrinking;
    /* 2c */ s32 mStretchAxis;
    /* 30 */ s32 mStretchTurnCount;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mMoveBack;
    /* 3c */ s32 mMoveAxis;
    /* 40 */ s32 mMoveTurnCount;
    /* 44 */ s32 mMoveFrames;
    /* 48 */ s32 mBaseX;
    /* 4c */ s32 mBaseY;
    /* 50 */ void (*mNextSceneFunc)();
    /* 54 */ struct Picture *mPicture;
};

struct StepArrowWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mArrowIndex;
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Picture *mPicture;
};

extern s32 gStepArrowBusy;
extern s32 gRebuildStepCards;
extern s32 gStepArrowMovedBits;

void PlaceStepCard(struct StepCardWork *work);
void AdvanceStepCard(void);
void CreateStepCards(s32 first);
BOOL CanStepArrowMove(struct StepArrowWork *work, struct CookingState *cooking);
void AdvanceStepArrow(void);
void CreateStepArrows(void);

struct StepSelectWork;
struct Picture;

struct StepSelectWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ void (*mNextSceneFunc)();
    /* 28 */ s32 pad_28[1];
    /* 2c */ struct Picture *mOpenClosePicture;
    /* 30 */ struct Picture *mLeftOpenClosePicture;
    /* 34 */ struct Picture *mCounterPicture;
    /* 38 */ struct Picture *mBoardPicture;
    /* 3c */ struct Picture *mRecipeChangePicture;
    /* 40 */ struct Picture *mEyePicture;
    /* 44 */ struct Picture *mIntroPicture;
    /* 48 */ struct Picture *mAfterIntroPicture;
};

void CreateStepSelectPictures(struct StepSelectWork *work);

struct TouchPoint;

struct TouchPoint {
    /* 0 */ u16 mX;
    /* 2 */ u16 mY;
    /* 4 */ u16 mPressed;
    /* 6 */ u8 pad_06[0x2];
};

void AdvanceStepSelect(void);

#define PICTURE_TARGET_3D 0
#define PICTURE_TARGET_MAIN 1
#define PICTURE_TARGET_SUB 2

struct StepSelectScrollWork;
struct SteamArea;
struct PictureFiles;
struct SteamPuffWork;
struct PictureFileNames;
struct PictureSource;
struct Recipe;
struct Picture;

struct StepSelectScrollWork {
    /* 00 */ s32 pad_00[7];
    /* 1c */ s32 mScrollFrames;
};

struct SteamArea {
    /* 0 */ s32 mX;
    /* 4 */ s32 mWidth;
    /* 8 */ s32 mY;
    /* c */ s32 mPuffPairCount;
};

struct SteamPuffWork {
    /* 00 */ s32 pad_00[4];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s32 mStateFrames;
    /* 20 */ s32 mState;
    /* 24 */ s32 mAreaIndex;
    /* 28 */ s32 mWaitFrameCount;
    /* 2c */ struct PictureFiles *mFiles;
    /* 30 */ struct Picture *mPicture;
};

struct PictureSource {
    /* 00 */ s32 mTarget;
    /* 04 */ char *mCharsName;
    /* 08 */ char *mNcbrName;
    /* 0c */ char *mCellsName;
    /* 10 */ char *mCellAnimsName;
    /* 14 */ char *mPaletteName;
    /* 18 */ s32 mCharBase;
    /* 1c */ s32 mCharsAddress;
    /* 20 */ s32 mPaletteAddress;
    /* 24 */ s32 pad_24[1];
};

struct PictureFileNames {
    /* 0 */ struct PictureSource mSource;
};

// Recipe steam area index of a dish without steam.
#define STEAM_AREA_NONE 5
extern struct SteamArea gSteamAreas[];
extern s32 gSteamGrowPuffsEnabled;

void StepSelectLoad(void);
void ScrollStepSelectBg(void);
void StepSelectLoadBg(void);
s32 StepSelectInitDisplay(void);
void StepSelectExit(void);
void StepSelectUpdate(void);
void StepSelectInit(void);
