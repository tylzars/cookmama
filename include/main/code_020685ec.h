#pragma once

#include "types.h"
#include "main/code_0201c690.h"
#include "main/code_020194b8.h"
#include "main/code_02067940.h"

struct StuffPieceWork;
struct SauteTossRecipe;
struct PictureFiles;
struct Picture;

// mAngleSum: the turn summed round the piece, not wrapped.
struct StuffPieceWork {
    /* 00 */ void (*mUpdateCallback)();
    /* 04 */ s32 pad_04[6];
    /* 1c */ struct Picture *mPicture;
    /* 20 */ struct Picture *mSecondPicture;
    /* 24 */ struct Unk020693dcZ *mWork;
    /* 28 */ s32 mIndex;
    /* 2c */ s32 mAngleSum;
    /* 30 */ s32 mPrevAngle;
    /* 34 */ s32 mHasPrevAngle;
    /* 38 */ s32 mStateFrames;
};

extern struct SauteTossRecipe gSauteTossRecipes[];
extern u8 gSauteTossBgPaletteName[];
extern struct PictureFiles gSauteTossFontFiles[];
extern struct PictureFiles gSauteTossMainFontFiles[];
extern s32 data_02113104;
extern struct PictureFiles data_02113170;

void SauteTossStart(void);
void SauteTossRelease(void);
void SauteTossLoad(void);
s32 SauteTossLoadScreen(void);
void SauteTossExit(void);
void SauteTossUpdate(void);
void SauteTossInit(void);
void NopStuffPiece(void);
void AdvanceStuffPieceLift(void);
void AdvanceStuffPieceWaitLift(void);
void AdvanceStuffPieceWaitCircle(void);
void StuffPieceInit(void);
void StuffCreateTrailPicture(void);
void AdvanceStuffSlideOut(void);
void AdvanceStuffAddGarnish(void);
void AdvanceStuffShapeWrap(void);
void AdvanceStuffPushDown(void);
