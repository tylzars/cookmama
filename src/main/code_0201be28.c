#include "main/code_0201be28.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"

struct PictureFiles gRecipeInfoU00Files;
struct PictureFiles gRecipeCookObjFiles;

void CreateStepSelectPictures(struct StepSelectWork *work) {
    GetCooking();
    work->mUnk_2c = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, -1, 0, 0);
    PlacePicture(work->mUnk_2c, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mUnk_2c, 0);
    work->mUnk_30 = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, -1, 1, 0);
    PlacePicture(work->mUnk_30, 0x80, 0x60, 0x1e);
    SetPictureAnimSpeed(work->mUnk_30, 0);
    work->mUnk_34 = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 1, -1, 0);
    PlacePicture(work->mUnk_34, 0x80, 0x60, 0x3c);
    work->mUnk_38 = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 0, -1, PICTURE_SCALED);
    PlacePicture(work->mUnk_38, 0x80, 0x64, 0x3c);
    work->mUnk_38->mScaleX = 0x1080;
    work->mUnk_38->mScaleY = 0x1200;
    work->mUnk_3c = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 4, -1, 0);
    PlacePicture(work->mUnk_3c, 0x80, 0x60, 0x1d);
    work->mUnk_3c = CreatePicture(PICTURE_KIND_SUB, &gRecipeInfoU00Files, -1, 5, 0);
    PlacePicture(work->mUnk_3c, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mUnk_3c, 0x3000);
    work->mUnk_40 = CreatePicture(PICTURE_KIND_SUB, &gRecipeCookObjFiles, -1, 3, PICTURE_KEEP_LOOK);
    PlacePicture(work->mUnk_40, 0x80, 0x60, 0);
    work->mUnk_44 = CreatePicture(PICTURE_KIND_SUB, &gRecipeInfoU00Files, -1, 1, 0);
    PlacePicture(work->mUnk_44, 0x80, 0x60, 2);
    SetPictureAnimSpeed(work->mUnk_44, 0x3000);
    work->mUnk_48 = CreatePicture(PICTURE_KIND_SUB, &gRecipeInfoU00Files, -1, 2, 0);
    PlacePicture(work->mUnk_48, 0x80, 0x60, 1);
    SetPictureAnimSpeed(work->mUnk_48, 0);
    work->mUnk_48->mAlpha = 0;
}
