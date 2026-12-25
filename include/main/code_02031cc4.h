#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"

struct Unk02031cc4Y;
struct TenderizeWork;
struct Unk02032068Z;
struct Unk02032464Z;
struct Unk02032598;
struct Unk02032598V;
struct Unk02032598W;
struct Unk02032598Y;
struct Unk02032598Z;
struct Unk0203270cW;
struct Unk0203270cY;
struct Unk0203270cZ;
struct Unk020327f8Z;
struct Unk0204072c;
struct Unk0204072cB;
struct Unk02040810;
struct Unk02081d30;
struct Unk02081d30B;
struct TenderizeGoal;
struct TenderizeVariantInfo;
struct StewRecipe;
struct CookingState;
struct PictureFiles;
struct Unk0210b8ac;
struct Unk0210bc6c;

#define STEW_FLAG_SWIPED 2
#define STEW_FLAG_STARTED 8
#define STEW_FLAG_STIR_HELD 0x20
#define STEW_FLAG_MISTAKE 0x80
#define STEW_FLAG_STIRRING 0x100
#define STEW_FLAG_BLOWN 0x200
#define STEW_FLAG_SOUP_CHANGED 0x800
#define STEW_FLAG_ADD_TAPPED 0x1000
#define STEW_FLAG_ADD_DUE 0x2000
struct Unk02031cc4Y {
    /* 0 */ s16 mX;
    /* 2 */ u16 mY;
};

struct TenderizeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mProgress;
    /* 30 */ s16 mDropIndex;
    /* 32 */ s16 mDropCount;
    /* 34 */ s16 mGoal;
};

struct Unk02032068Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s32 mProgress;
    /* 30 */ u16 mDropIndex;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ s16 mGoal;
};

struct Unk02032464Z {
    /* 00 */ u8 pad_00[0x32];
    /* 32 */ s16 mHeatLevel;
};

struct Unk02032598 {
    /* 0 */ u8 pad_00[0x8];
    /* 8 */ s16 mY;
};

struct Unk02032598V {
    /* 000 */ struct Unk02032598W *mPictures[81];
    /* 144 */ struct Unk02032598Y *mAddedPicture;
};

struct Unk02032598W {
    /* 0 */ u8 pad_00[0xa];
    /* a */ u16 mPriority;
};

struct Unk02032598Y {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mY;
};

struct Unk02032598Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[8];
    /* 34 */ s16 *mShownSetCount;
};

struct Unk0203270cW {
    /* 000 */ struct Unk0210bc6c *mPictures[78];
    /* 138 */ struct Unk0210bc6c *mSurfacePicture;
    /* 13c */ s32 pad_13c[2];
    /* 144 */ struct Unk0203270cY *mAddedPicture;
};

struct Unk0203270cY {
    /* 0 */ s32 pad_00[2];
    /* 8 */ s16 mY;
};

struct Unk0203270cZ {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 *mFlags;
    /* 28 */ s32 pad_28[3];
    /* 34 */ s16 *mShownSetCount;
};

struct Unk020327f8Z {
    /* 00 */ s32 pad_00[4];
    /* 10 */ s32 mRemoveRequested;
    /* 14 */ s32 pad_14[2];
    /* 1c */ s16 mStirFrames;
};

struct Unk02081d30B {
    /* 0 */ s32 mUnk_00;
    /* 4 */ s32 mUnk_04;
    /* 8 */ s32 mUnk_08;
    /* c */ s32 mUnk_0c;
};

struct Unk0204072c {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
};

struct Unk0204072cB {
    /* 0 */ u8 pad_00[0x6];
    /* 6 */ s16 mUnk_06;
    /* 8 */ s16 mUnk_08;
    /* a */ u16 mUnk_0a;
};

struct Unk02040810 {
    /* 0 */ u8 pad_00[0xa];
    /* a */ s16 mUnk_0a;
};

struct SpotOffset {
    /* 0 */ s16 mX;
    /* 2 */ s16 mY;
};

struct Unk02081d30 {
    /* 00 */ struct PictureFileNames mUnk_00[5];
};

struct TenderizeGoal {
    /* 0 */ s16 mClockFrameCount;
    /* 2 */ s16 mGoal;
};

struct TenderizeVariantInfo {
    /* 0 */ s16 mSp10Number;
    /* 2 */ s16 mSp00Number;
    /* 4 */ s32 mSquashes;
};

struct StewRecipe {
    /* 0 */ s16 mNoteCount;
    /* 2 */ s16 mFileNumber;
    /* 4 */ s16 mKind;
    /* 6 */ s16 mFirstIngredient;
    /* 8 */ s16 mSurfaceOffsetY;
    /* a */ s16 mSetCount;
    /* c */ s16 mStartSetCount;
    /* e */ s16 mUnk_0e;
    /* 10 */ const char *mUnk_10[5];
};

struct Unk0210b8ac {
    /* 000 */ struct Unk0210bc6c *mUnk_00;
    /* 004 */ s32 mUnk_04;
    /* 008 */ u8 pad_08[0x24];
    /* 02c */ struct Unk0210bc6c *mUnk_2c;
    /* 030 */ u8 pad_30[0x18];
    /* 048 */ struct Unk0204072c *mUnk_48;
    /* 04c */ s32 mUnk_4c;
    /* 050 */ s32 mUnk_50;
    /* 054 */ s32 mUnk_54;
    /* 058 */ s32 mUnk_58;
    /* 05c */ struct Unk0210bc6c *mUnk_5c;
    /* 060 */ u8 pad_60[0x8];
    /* 068 */ struct Unk0204072cB *mUnk_68;
    /* 06c */ struct Unk0210bc6c *mUnk_6c;
    /* 070 */ s32 mUnk_70;
    /* 074 */ u8 pad_74[0x8];
    /* 07c */ struct Unk02040810 *mUnk_7c;
    /* 080 */ u8 pad_80[0x28];
    /* 0a8 */ s32 mUnk_a8;
    /* 0ac */ s32 mUnk_ac;
    /* 0b0 */ struct Unk0210bc6c *mUnk_b0;
    /* 0b4 */ struct Unk0210bc6c *mUnk_b4;
    /* 0b8 */ struct Unk0210bc6c *mUnk_b8;
    /* 0bc */ struct Unk0210bc6c *mUnk_bc;
    /* 0c0 */ struct Unk0210bc6c *mUnk_c0;
    /* 0c4 */ struct Unk0210bc6c *mUnk_c4;
    /* 0c8 */ struct Unk0210bc6c *mUnk_c8;
    /* 0cc */ struct Unk0210bc6c *mUnk_cc;
    /* 0d0 */ u8 pad_d0[0x8];
    /* 0d8 */ struct Unk0210bc6c *mUnk_d8;
    /* 0dc */ struct Unk0210bc6c *mUnk_dc;
    /* 0e0 */ struct Unk0210bc6c *mStirPicture;
    /* 0e4 */ u8 pad_e4[0x54];
    /* 138 */ struct Unk0210bc6c *mUnk_138;
    /* 13c */ s32 mUnk_13c;
    /* 140 */ s32 mUnk_140;
    /* 144 */ struct Unk02032598 *mAddedPicture;
    /* 148 */ struct Unk0210bc6c *mUnk_148;
};

extern struct TenderizeGoal gTenderizeGoals[5];
extern struct TenderizeVariantInfo gTenderizeVariants[3];
extern struct CookingState *gTenderizeCooking;
extern struct PictureFiles gTenderizeFiles[5];
extern s16 gStewRecipeIndex;
extern struct StewRecipe *gStewRecipe;
extern struct Unk0210bc6c *gStewPictures[0x53];
extern struct PictureFiles gStewSp10Files;

void TenderizePlay(void);
void TenderizeCreatePictures(void);
s32 TenderizePrintTitle(void);
void TenderizeWaitStart(void);
void TenderizeStart(void);
void TenderizeRelease(void);
void TenderizeLoad(void);
s32 TenderizeLoadScreen(void);
void TenderizeExit(void);
void TenderizeInit(void);
BOOL IsStewAddNote(s32 kind);
void StewSortPieces(s32 count);
void StewWaitEnd(void);
void StewStopHeatSound(void);
void StewScatterPiece(s32 slot);
void AdvanceStewDropPieces(void);
void AdvanceStewDrop(void);
void AdvanceStewDropSoup(void);
void AdvanceStewStir(void);
