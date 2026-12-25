#include "main/code_0203fac4.h"
#include "code_020084c8.h"
#include "fixed_arctangent.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203e208.h"
#include "main/code_0203f31c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct PictureFiles gTossPanSp00Files;
s32 gCookAmountVariant;

u8 gTossPanBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gTossPanKsp00Files;
struct PictureFiles gTossPanSp10Files;
struct PictureFiles gTossPanMainFontFiles;
struct PictureFiles gTossPanFontFiles;

void CookAmountWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

BOOL CookAmountIsInPan(s32 xPos, s32 yPos) {
    s32 offsetX;
    s32 radiusX;
    s32 radiusY;
    s32 offsetY;

    radiusX = gCookAmountVariant == 0 ? 0x30 : 0x24;
    offsetX = xPos - gCookAmountPictures[18]->mX;
    radiusX = radiusX * FX_CosIdx(FX_Atan2Idx((yPos - 0x3b) * (radiusX / 0x18), offsetX)) / 0x1000;
    offsetY = yPos - 0x3b;
    radiusY = FX_SinIdx(FX_Atan2Idx(offsetY, offsetX)) * 0x18 / 0x1000;
    return offsetX * offsetX + offsetY * offsetY < radiusX * radiusX + radiusY * radiusY;
}

void TossPanInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    TossPanLoadScreen();
    TossPanLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(TossPanStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = TossPanExit;
    SetDisplaysOn(TRUE);
}

void TossPanExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x23; i++) {
        gTossPanPictures.mPictures[i] = NULL;
    }
    TossPanRelease();
}

s32 TossPanLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg02_b00b.NCGR", 0, "data/com/bg/MG_bg02_b00b.NSCR"}, 0, 1, 5},
    };

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    *(volatile s32 *) 0x4000018 = 0x1bf;
    LoadPaletteRange(0, 1, 5, 8, gTossPanBgPaletteName);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = *(vu16 *) 0x4000304 & ~0x8000;
    *(vu16 *) 0x4000304 = power;
    return power;
}

void TossPanLoad(void) {
    s32 variant;
    struct PictureFileNames names[5] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG031_sp00.NCBR", "data/tonaki/obj/MG031_sp00.NCER", "data/tonaki/obj/MG031_sp00.NANR",
          "data/tonaki/obj/MG031_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG031_sp10.NCBR", "data/tonaki/obj/MG031_sp10.NCER", "data/tonaki/obj/MG031_sp10.NANR",
          "data/tonaki/obj/MG031_sp10.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    variant = GetCooking()->mUnk_14;
    if (variant >= 2) {
        variant = 1;
    }
    SetPictureFileNumber(&names[2], 0x18, variant + 0xa);
    LoadPictureFiles(&names[0], &gTossPanKsp00Files);
    LoadPictureFiles(&names[1], &gTossPanSp00Files);
    LoadPictureFiles(&names[2], &gTossPanSp10Files);
    LoadPictureFiles(&names[3], &gTossPanMainFontFiles);
    LoadPictureFiles(&names[4], &gTossPanFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void TossPanRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gTossPanKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void TossPanStart(void) {
    struct TossPanWork *work;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mStateFrames = 0;
    work->mShakeCount = 0;
    work->mNoShakeCount = 0;
    work->mPieceCount = 0;
    TossPanPrintTitle();
    TossPanCreatePictures();
    work->mUpdateCallback = TossPanWaitStart;
}

void TossPanWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x2c);
    *updateCallback = TossPanPlay;
}

s32 TossPanPrintTitle(void) {
    return PrintStepTitle(&gTossPanFontFiles);
}

void TossPanCreatePictures(void) {
    s32 i;
    s32 effect;
    struct Picture *picture0;
    struct Picture *picture1;
    struct Picture *picture2;
    struct Picture *picture3;
    struct Picture *picture4;
    struct Picture *picture5;
    struct Picture *picture6;
    struct Picture *picture7;
    struct Picture *middle;
    struct Picture *middle2;
    struct Picture *pan;
    struct Picture *switchPicture;
    struct Picture *switchBase;
    struct Picture *fading;
    struct Picture *food;
    struct Picture *panView;

    for (i = 0; i < 0xa; i++) {
        effect = i + 0xb;
        gTossPanPictures.mPictures[effect] = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 6, 0);
        PlacePicture(gTossPanPictures.mPictures[effect], -0x32, 0x4c, 1);
    }
    picture0 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 8, PICTURE_FLIP_X);
    gTossPanPictures.mUnk_64 = picture0;
    PlacePicture(picture0, 0xb5, 0x77, 2);
    picture1 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 8, 0);
    gTossPanPictures.mUnk_68 = picture1;
    PlacePicture(picture1, 0xcf, 0x77, 2);
    picture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 0xb, PICTURE_FLIP_X);
    gTossPanPictures.mUnk_6c = picture2;
    PlacePicture(picture2, 0xa1, 0x63, 0x16);
    picture3 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 0xb, 0);
    gTossPanPictures.mUnk_70 = picture3;
    PlacePicture(picture3, 0xe3, 0x63, 0x16);
    picture4 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 8, PICTURE_FLIP_X);
    gTossPanPictures.mUnk_74 = picture4;
    PlacePicture(picture4, 0xb5, 0x54, 0x16);
    picture5 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 0xb, 0);
    gTossPanPictures.mUnk_78 = picture5;
    PlacePicture(picture5, 0xcf, 0x54, 0x16);
    picture6 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 0xd, PICTURE_FLIP_X);
    gTossPanPictures.mUnk_7c = picture6;
    PlacePicture(picture6, 0xb5, 0x6c, 0x16);
    picture7 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanKsp00Files, -1, 0xd, 0);
    gTossPanPictures.mUnk_80 = picture7;
    PlacePicture(picture7, 0xcf, 0x6c, 0x16);
    middle = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 5, -1, 0);
    gTossPanPictures.mUnk_84 = middle;
    PlacePicture(middle, 0x80, 0x60, 0x19);
    middle2 = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 4, -1, 0);
    gTossPanPictures.mUnk_88 = middle2;
    PlacePicture(middle2, 0x80, 0x60, 0x16);
    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 0, -1, PICTURE_ROTATED);
    gTossPanPictures.mPanPicture = pan;
    PlacePicture(pan, 0xc1, 0x4c, 0x14);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 7, -1, 0);
    gTossPanPictures.mSwitchPicture = switchPicture;
    PlacePicture(switchPicture, 0xc1, 0x11, 0x14);
    switchBase = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 6, -1, 0);
    gTossPanPictures.mUnk_5c = switchBase;
    PlacePicture(switchBase, 0xc1, 0x11, 0x12);
    fading = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp00Files, 3, -1, 9);
    gTossPanPictures.mUnk_58 = fading;
    PlacePicture(fading, 0xc1, 0x4c, 0x12);
    gTossPanPictures.mUnk_58->mScaleX = 0;
    gTossPanPictures.mUnk_58->mScaleY = 0;
    food = CreatePicture(PICTURE_KIND_3D_CELL, &gTossPanSp10Files, 1, -1, PICTURE_ROTATED);
    panView = gTossPanPictures.mPanPicture;
    gTossPanPictures.mFoodPicture = food;
    PlacePicture(food, panView->mX, panView->mY, panView->mPriority - 1);
    ShowYajiAnim0(0xc1, 0x14);
}
