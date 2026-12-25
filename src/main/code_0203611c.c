#include "main/code_0203611c.h"
#include "main/code_020166d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_02033f08.h"
#include "main/code_020352f4.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gPanFryKsp00Files;
struct PictureFiles gPanFrySp10Files;
struct PictureFiles gPanFrySp00Files;

void PanFryCreatePictures(void) {
    s32 i;
    s32 slot;
    struct RandomState *random;
    struct Unk0210bc6c *guide;

    gPanFryPictures.mFoodPicture = CreatePicture(1, &gPanFrySp10Files, 1, -1, 0);
    PlacePicture(gPanFryPictures.mFoodPicture, 0x81, 0x3d, 0xd);
    if (gPanFryRecipe->mStartsWithFood == 0) {
        gPanFryPictures.mFoodPicture->mX = -0x64;
    }
    gPanFryPictures.mUnk_0c = CreatePicture(1, &gPanFrySp00Files, -1, 2, 0);
    PlacePicture(gPanFryPictures.mUnk_0c, 0x81, 0x3d, 0x10);
    gPanFryPictures.mWrongHeatPicture = CreatePicture(1, &gPanFryKsp00Files, 9, -1, 0);
    PlacePicture(gPanFryPictures.mWrongHeatPicture, -0x32, 0x9f, 9);
    if (gPanFryRecipe->mStartsWithFood == 0) {
        gPanFryPictures.mUnk_0c->mX = -0x64;
    }
    gPanFryPictures.mPanPicture = CreatePicture(1, &gPanFryKsp00Files, 2, -1, 0);
    PlacePicture(gPanFryPictures.mPanPicture, 0x81, 0x47, 0x14);
    gPanFryPictures.mUnk_08 = CreatePicture(1, &gPanFryKsp00Files, 5, -1, 0);
    PlacePicture(gPanFryPictures.mUnk_08, 0x80, 0x47, 0x13);
    for (i = 0; i < 6; i++) {
        slot = i + 0x30;
        ((struct Unk0210bc6c **) &gPanFryPictures)[slot] = CreatePicture(1, &gPanFryKsp00Files, -1, 6, 0);
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        PlacePicture(((struct Unk0210bc6c **) &gPanFryPictures)[slot],
                     (u16) (((random->mValue >> 0x10) * 0x50) >> 0x10) + 0x59, 0x47, 0xb);
    }
    gPanFryPictures.mUnk_04 = CreatePicture(1, &gPanFrySp10Files, -1, 9, 0);
    PlacePicture(gPanFryPictures.mUnk_04, 0x81, 0x3d, 0xc);
    if (gPanFryRecipe->mStartsWithFood == 0) {
        gPanFryPictures.mUnk_04->mX = -0x64;
    }
    gPanFryPictures.mHeatTrackPicture = CreatePicture(1, &gPanFryKsp00Files, 1, -1, 0);
    PlacePicture(gPanFryPictures.mHeatTrackPicture, 0xb4, 0xb3, 0xd);
    gPanFryPictures.mHeatKnobPicture = CreatePicture(1, &gPanFryKsp00Files, 0, -1, 0);
    PlacePicture(gPanFryPictures.mHeatKnobPicture, 0x98, 0xb4, 0xc);
    gPanFryPictures.mHeatLowerLeft = CreatePicture(1, &gPanFryKsp00Files, -1, 8, 0x10);
    PlacePicture(gPanFryPictures.mHeatLowerLeft, 0x74, 0x77, 2);
    gPanFryPictures.mHeatLowerRight = CreatePicture(1, &gPanFryKsp00Files, -1, 8, 0);
    PlacePicture(gPanFryPictures.mHeatLowerRight, 0x8e, 0x77, 2);
    gPanFryPictures.mHeatOuterLeft = CreatePicture(1, &gPanFryKsp00Files, -1, 0xb, 0x10);
    PlacePicture(gPanFryPictures.mHeatOuterLeft, 0x60, 0x63, 0x16);
    gPanFryPictures.mHeatOuterRight = CreatePicture(1, &gPanFryKsp00Files, -1, 0xb, 0);
    PlacePicture(gPanFryPictures.mHeatOuterRight, 0xa2, 0x63, 0x16);
    gPanFryPictures.mHeatUpperLeft = CreatePicture(1, &gPanFryKsp00Files, -1, 8, 0x10);
    PlacePicture(gPanFryPictures.mHeatUpperLeft, 0x74, 0x54, 0x16);
    gPanFryPictures.mHeatUpperRight = CreatePicture(1, &gPanFryKsp00Files, -1, 0xb, 0);
    PlacePicture(gPanFryPictures.mHeatUpperRight, 0x8e, 0x54, 0x16);
    gPanFryPictures.mHeatMiddleLeft = CreatePicture(1, &gPanFryKsp00Files, -1, 0xd, 0x10);
    PlacePicture(gPanFryPictures.mHeatMiddleLeft, 0x74, 0x6c, 0x16);
    gPanFryPictures.mHeatMiddleRight = CreatePicture(1, &gPanFryKsp00Files, -1, 0xd, 0);
    PlacePicture(gPanFryPictures.mHeatMiddleRight, 0x8e, 0x6c, 0x16);
    guide = CreatePicture(1, &gPanFrySp00Files, 0, 0, 0);
    gPanFryPictures.mTossGuidePicture = guide;
    guide->mX = -0x32;
}
