#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct Unk020448a8Z;
struct Unk02044ca0Z;
struct Unk02044db0Z;
struct CutShapePictures;
struct Unk02044df4Z;
struct CutShapeWork;
struct AddToppingsPalettePath;
struct PictureFiles;
struct Unk0210bc6c;
#define CUT_SHAPE_FLAG_CUT_STARTED 1
#define CUT_SHAPE_FLAG_BUBBLE_HIDDEN 2

struct Unk020448a8Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mToggleTimer;
    /* 2c */ s32 mButtonTimer;
    /* 30 */ u16 mPlacedCount;
};

struct Unk02044ca0Z {
    /* 00 */ s32 pad_00[11];
    /* 2c */ s16 mCutCount;
};

struct Unk02044db0Z {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ u8 pad_04[0x2a];
    /* 2e */ s16 mCleanCount;
};

struct CutShapePictures {
    /* 000 */ struct Unk0210bc6c *mPictures[202];
    /* 328 */ struct Unk0210bc6c *mCutterPicture;
};

struct Unk02044df4Z {
    /* 00 */ s32 pad_00[9];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 pad_28[1];
    /* 2c */ s16 mCutCount;
    /* 2e */ s16 mCleanCount;
};

struct CutShapeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ u16 mCutCount;
    /* 2e */ u16 mCleanCount;
};

struct AddToppingsPalettePath {
    /* 00 */ u8 pad_00[0x19];
    /* 19 */ u8 mSuffix[0x4];
};

extern struct AddToppingsPalettePath gAddToppingsBgPalettePath;
extern u8 gAddToppingsNcgrFormat[];
extern u8 gAddToppingsNscrFormat[];
extern u8 gAddToppingsNclrFormat[];
extern u8 gAddToppingsBgPaletteName[];
extern u8 gCutShapeBgPaletteName[];
extern struct PictureFiles gAddToppingsMainFontFiles;
extern struct PictureFiles gCutShapeSp10Files;
extern struct PictureFiles gCutShapeOj00Files;
extern struct PictureFiles gCutShapeFontFiles;
extern struct CutShapePictures gCutShapePictures;
extern struct PictureFiles gArrangePlateSp10Files;

void AddToppingsWaitStart(void);
void AddToppingsStart(void);
void AddToppingsLoad(void);
s32 AddToppingsLoadScreen(void);
void AddToppingsExit(void);
void AddToppingsInit(void);
BOOL CutShapeIsOverlapping(struct Unk0210bc6c *first, struct Unk0210bc6c *second, s32 firstRadius, s32 secondRadius);
BOOL CutShapeFits(s32 radius);
void CutShapeWaitEnd(void);
void CutShapeSetResult(void);
void CutShapePlay(void);
void CutShapeCreatePictures(void);
s32 CutShapePrintTitle(void);
void CutShapeWaitStart(void);
void CutShapeStart(void);
void CutShapeRelease(void);
void CutShapeLoad(void);
s32 CutShapeLoadScreen(void);
void CutShapeExit(void);
void CutShapeInit(void);
void ArrangePlateReleaseFood(void);
