#pragma once

#include "types.h"
#include "cooking/recipes_and_cooking_progress.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02031a8c.h"
#include "main/code_020323fc.h"

struct Picture;
struct CutShapePictures;
struct CutShapeWork;
struct PictureFiles;

#define CUT_SHAPE_FLAG_CUT_STARTED 1
#define CUT_SHAPE_FLAG_BUBBLE_HIDDEN 2

struct CutShapePictures {
    /* 000 */ struct Picture *mPictures[202];
    /* 328 */ struct Picture *mCutterPicture;
};

struct CutShapeWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[3];
    /* 10 */ BOOL mRemoveRequested;
    /* 14 */ s32 pad_14[4];
    /* 24 */ s32 mFlags;
    /* 28 */ s32 mUnk_28;
    /* 2c */ s16 mCutCount;
    /* 2e */ s16 mCleanCount;
};

extern struct PictureFiles gCutShapeFiles[3];
extern struct CutShapePictures gCutShapePictures;

void CutShapeInit(void);
void CutShapeExit(void);
s32 CutShapeLoadScreen(void);
void CutShapeLoad(void);
void CutShapeRelease(void);
void CutShapeStart(void);
void CutShapeWaitStart(void);
s32 CutShapePrintTitle(void);
void CutShapeCreatePictures(void);
void CutShapePlay(void);
void CutShapeSetResult(void);
void CutShapeWaitEnd(void);
BOOL CutShapeFits(s32 radius);
BOOL CutShapeIsOverlapping(struct Picture *first, struct Picture *second, s32 firstRadius, s32 secondRadius);
