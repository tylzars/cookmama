#pragma once

#include "types.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_02018efc.h"
#include "main/code_02067940.h"

#define STUFF_VARIANT_PLAIN 0
#define STUFF_VARIANT_PUSH_DOWN 1
#define STUFF_VARIANT_GARNISH 2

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
    /* 24 */ struct StuffWork *mWork;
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
extern s32 gStuffVariant;
extern struct PictureFiles gStuffSp10Files;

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
