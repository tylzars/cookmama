#pragma once

#include "types.h"
#include "main/code_020194b8.h"
#include "main/code_0201c690.h"
#include "main/code_02031cc4.h"

struct CutShapePictures;
struct CutShapeWork;
struct AddToppingsPalettePath;
struct PictureFiles;
struct Picture;
#define CUT_SHAPE_FLAG_CUT_STARTED 1
#define CUT_SHAPE_FLAG_BUBBLE_HIDDEN 2

struct CutShapePictures {
    /* 000 */ struct Picture *mPictures[202];
    /* 328 */ struct Picture *mCutterPicture;
};

struct CutShapeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[8];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mCutCount;
    /* 2e */ s16 mCleanCount;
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
BOOL CutShapeIsOverlapping(struct Picture *first, struct Picture *second, s32 firstRadius, s32 secondRadius);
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
