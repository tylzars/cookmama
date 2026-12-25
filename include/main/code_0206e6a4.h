#pragma once

#include "types.h"
#include "touch_panel_calibration_and_sampling.h"
#include "main/code_020166d8.h"
#include "main/code_02018efc.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"

#define NUMBER_PAD_NONE 0
#define NUMBER_PAD_ZERO 1
#define NUMBER_PAD_SPACE 2

#define FONT_SCREEN_MAIN 1
#define FONT_SCREEN_SUB 2

struct PictureSource;
struct NumberChars;
struct VramBlock;
struct CutParams;
struct PictureFiles;
struct Picture;
struct TouchState;
struct TouchPoint;
struct RandomState;
struct VramPoolTable;

struct NumberChars {
    /* 00 */ char *mDigits[10];
    /* 28 */ char *mSpace;
};

struct CutParams {
    /* 00 */ s16 mClockFrameCount;
    /* 02 */ s16 mX;
    /* 04 */ s16 mY;
    /* 06 */ u16 mWidth;
    /* 08 */ u16 mHeight;
    /* 0a */ s16 mSecondX;
    /* 0c */ s16 mSecondY;
    /* 0e */ u16 mSecondWidth;
    /* 10 */ u16 mSecondHeight;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u16 mSliceWidth;
    /* 16 */ u8 pad_16[0x2];
    /* 18 */ u16 mDistancePerCut;
    /* 1a */ u16 mUseRandomDistance;
    /* 1c */ u16 mCutLimit;
    /* 1e */ u16 mPieceOffsetY;
};

struct VramPoolTable {
    /* 0 */ struct VramBlock *mPools[4];
};

extern struct NumberChars gNumberChars;
extern u8 gTouchSampling;
extern u8 gTouchMoveBits;
extern struct TouchState gTouch;
extern TPData gTouchSampleBuffer[];
extern struct RandomState gRandomState;
extern char gPaddedNumberText[];
extern s32 gVramPoolBlockCounts[];
extern struct VramPoolTable gVramPools;
extern void (*gCutNextScene)();
extern s32 gCutKind;
extern struct CutParams *gCutParams;
extern struct PictureFiles gCutSp10Files;

void UpdateTouchMoveBits(void);
struct TouchPoint *GetPressedTouch(void);
struct TouchState *GetTouch(void);
void UpdateTouch(void);
u8 *StartTouchSampling(void);
u8 *InitTouchPanel(void);
void *FormatPaddedNumber(s32 number, s32 padding);
void LoadFontFiles(s32 screens, struct PictureFiles *files);
struct RandomState *GetRandomState(void);
s32 SeedRandom(s32 seed);
void FreeVramBlock(struct VramBlock *block);
struct VramBlock *FindUnusedVramBlock(s32 pool);
struct VramBlock *AllocVramBlock(s32 pool, u32 size);
void FreeAllVramPools(void);
void FreeVramPool(s32 pool);
void InitVramPool(s32 pool, s32 count, s32 size);
void CutSlice(void);
void CutWaitEnd(void);
