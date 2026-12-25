#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_02031cc4.h"

#define DEEP_FRY_PIECE_WAITING 0
#define DEEP_FRY_PIECE_SINKING 1
#define DEEP_FRY_PIECE_RISING 2
#define DEEP_FRY_PIECE_SERVED 4
#define DEEP_FRY_PIECE_LOST 8
#define DEEP_FRY_PIECE_FRYING 0x10
#define DEEP_FRY_PIECE_SPLAT_DONE 0x20
#define DEEP_FRY_PIECE_GONE 0x40
#define DEEP_FRY_PIECE_BURNT 0x80
#define DEEP_FRY_PIECE_LET_GO 0x200

#define DEEP_FRY_SERVE_EFFECT 0x100

struct Unk02053080X;
struct DeepFryParams;
struct DeepFryWork;
struct DeepFryPictures;
struct Unk02081d30B;
struct MeasureRiceSp00Entry;
struct PictureFiles;
struct Picture;
struct DeepFryPiece;

struct Unk02053080X {
    /* 00 */ s32 mContainerPicture;
    /* 04 */ s32 pad_04[1];
    /* 08 */ struct Picture *mContainerFrontPicture;
    /* 0c */ s32 mContentsPicture;
    /* 10 */ s32 mStreamPicture;
    /* 14 */ s32 mCupPicture;
    /* 18 */ s32 mSplashPicture;
    /* 1c */ struct Picture *mGoalLinePicture;
    /* 20 */ s32 mSwitchPicture;
    /* 24 */ s32 mHintPicture;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s32 mCupTopPicture;
    /* 30 */ struct Picture *mSwitchBasePicture;
    /* 34 */ struct Picture *mContainerBackPicture;
};

struct DeepFryParams {
    /* 0 */ s16 mSp10Number;
    /* 2 */ s16 mPieceCount;
    /* 4 */ s32 mHasTwoKinds;
    /* 8 */ s16 mDonenessFrameCount[2];
};

struct DeepFryWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mHeldPieceIndex;
    /* 28 */ s16 mFloatedCount;
    /* 2a */ s16 mPieceCount;
    /* 2c */ s16 mDoneCount;
    /* 2e */ s16 mServedCount;
    /* 30 */ s16 mFryingCount;
    /* 32 */ s16 mInOilCount;
    /* 34 */ BOOL mDragging;
    /* 38 */ s16 mFrySlotMask;
    /* 3a */ s16 mSuppliedCount;
    /* 3c */ s16 mFlags;
};

struct DeepFryPictures {
    /* 00 */ struct Picture *mPictures[10];
    /* 28 */ struct Picture *mUnk_28;
    /* 2c */ struct Picture *mUnk_2c;
    /* 30 */ struct Picture *mUnk_30;
    /* 34 */ struct Picture *mUnk_34;
    /* 38 */ struct Picture *mUnk_38;
    /* 3c */ s32 pad_3c[20];
    /* 8c */ struct Picture *mPanPicture;
    /* 90 */ struct Picture *mUnk_90;
    /* 94 */ struct Picture *mUnk_94;
    /* 98 */ struct Picture *mUnk_98;
    /* 9c */ struct Picture *mSplashPicture;
    /* a0 */ struct Picture *mUnk_a0[2];
    /* a8 */ struct Picture *mServeEffectPicture;
    /* ac */ s32 pad_ac[1];
    /* b0 */ struct Picture *mSupplyPicture;
    /* b4 */ struct Picture *mServePicture;
    /* b8 */ struct Picture *mUnk_b8;
    /* bc */ struct Picture *mSupplyCountPicture;
};

struct MeasureRiceSp00Entry {
    /* 0 */ s16 mNumber;
    /* 2 */ s16 mUnk_02;
    /* 4 */ s16 mUnk_04;
    /* 6 */ s16 mUnk_06;
};

struct DeepFryPiece {
    /* 00 */ struct Picture *mPicture;
    /* 04 */ s32 mFryFrames;
    /* 08 */ s32 mState;
    /* 0c */ s16 mKind;
    /* 0e */ s16 mDoneness;
    /* 10 */ BOOL mSplashed;
    /* 14 */ s16 mSlotBit;
    /* 16 */ u8 pad_16[0x2];
};

extern struct MeasureRiceSp00Entry gMeasureRiceSp00Numbers[];
extern struct DeepFryParams gDeepFryParams[];
extern struct PictureFiles gMeasureRiceKsp00Files;
extern struct PictureFiles gMeasureRiceMainFontFiles;
extern struct PictureFiles gMeasureRiceFontFiles;
extern s32 gDeepFryVariant;
extern struct DeepFryPictures gDeepFryPictures;
extern struct DeepFryPiece gDeepFryPieces[];
extern struct PictureFiles gDeepFrySp10Files;

void MeasureRiceCreatePictures(void);
s32 MeasureRicePrintTitle(void);
void MeasureRiceWaitStart(void);
void MeasureRiceStart(void);
void MeasureRiceRelease(void);
void MeasureRiceLoad(void);
s32 MeasureRiceLoadScreen(void);
void MeasureRiceExit(void);
void MeasureRiceInit(void);
char *StrstrWrapper(char *string, char *substring);
void StrncpyWrapper(char *dest, char *src, s32 size);
s32 StrlenWrapper(char *string);
void StrcpyWrapper(char *dest, char *src);
char *StrcatWrapper(char *dest, char *src);
void *MemsetWrapper(void *dest, s32 value, s32 size);
s32 MemcmpWrapper(u16 *first, u8 *second, s32 size);
void MemcpyWrapper(void *dest, void *src, s32 size);
void DeepFryWaitEnd(void);
