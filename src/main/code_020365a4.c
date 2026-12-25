#include "fixed_arctangent.h"
#include "main/code_020365a4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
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
#include "main/code_0203058c.h"
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02033f08.h"
#include "main/code_02034b08.h"
#include "main/code_020352f4.h"
#include "main/code_0203611c.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

struct PanFryRecipe gPanFryRecipes[12] = {
    {1, 15, 0, 10, 0, 1},
    {0, 6, 3, 11, 0, 0, {0}, "\x83\x5e\x83\x7d\x83\x53", "\x82\xdd\x82\xb8"},
    {1, 18, 0, 10, 0, 1, {0}, "\x82\xdf\x82\xbe\x82\xdc\x82\xe2\x82\xab"},
    {1, 11, 0, 10, 0, 1},
    {1, 17, 0, 12, 2, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 19, 0, 13, 0, 2, {0}, "\x83\x8f\x83\x43\x83\x93"},
    {1, 15, 0, 15, 0, 1},
    {1, 17, 0, 14, 0, 3},
    {0, 9, 2, 16, 0, 4, {0}, "\x83\x4a\x83\x6a\x83\x5e\x83\x7d"},
    {1, 11, 0, 10, 0, 1},
    {0, 10, 1, 17, 0, 5, {0}, "\x82\xbd\x82\xcb"},
    {1, 14, 0, 10, 0, 3, {0}, "\x83\x67\x83\x7d\x83\x67\x83\x73\x83\x85\x81\x5b\x83\x8c"},
};
struct PanFryNoteList gPanFryNotes[12] = {
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{8, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {9, {0xc8, 0}, 0x1000}, {0, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {5, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000},   {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000},
      {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000},   {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {0xa, {0xc8, 0}, 0x1000},
      {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x1000}, {0xa, {0xc8, 0}, 0x1000},
      {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0}}},
    {{{3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {2, {0xc8, 0}, 0x2000},
      {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x800}, {2, {0xc8, 0}, 0x800},
      {0, {0xc8, 0}, 0x1000},   {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800}, {3, {0xc8, 0}, 0x800},
      {4, {0xc8, 0}, 0x2000},   {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},        {0, {0, 0}, 0}}},
    {{{4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x1000},
      {0, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{0xb, {0xc8, 0}, 0x1000}, {1, {0xc8, 0}, 0x1000}, {2, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {1, {0xc8, 0}, 0x1000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},    {4, {0xc8, 0}, 0x2000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},           {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}},
    {{{2, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {0, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},
      {3, {0xc8, 0}, 0x800},  {2, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {0, {0xc8, 0}, 0x2000},
      {4, {0xc8, 0}, 0x2000}, {4, {0xc8, 0}, 0x2000}, {3, {0xc8, 0}, 0x800},  {6, {0xc8, 0}, 0x1000},
      {2, {0xc8, 0}, 0x2000}, {7, {0xc8, 0}, 0x1000}, {0, {0, 0}, 0},         {0, {0, 0}, 0},
      {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0},         {0, {0, 0}, 0}}}};
u8 gPanFryBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
struct PictureFiles gPanFryMainFontFiles;
struct PictureFiles gPanFryFontFiles;

void MeltButterWaitEnd(void) {
    struct MeltButterWork *work;
    struct Picture *picture;
    u32 scale;
    struct Picture *shrunk;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & MELT_BUTTER_USED_UP) != 0) {
        picture = gMeltButterSprites.mButterSprite;
        scale = picture->mScaleX;
        if (scale != 0) {
            if (scale >= 0x14) {
                picture->mScaleX = scale - 0x14;
            } else {
                picture->mScaleX = 0;
            }
            shrunk = gMeltButterSprites.mButterSprite;
            shrunk->mScaleY = shrunk->mScaleX;
        }
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void MeltButterAddTrailSprite(void) {
    s16 ringY;
    s16 ringX;
    s16 xFactor;
    s16 yFactor;
    s32 ring;
    s32 radius;
    s32 i;
    s32 isFree;
    s16 x;
    s16 y;
    struct Unk02036b74X *work;

    work = GetCurrentTask();
    x = work->mTrailX - 0xc;
    y = work->mTrailY - 0xc;
    isFree = 1;
    if (work->mMeltCount >= 0x168) {
        return;
    }
    for (i = 0; i < work->mTrailCount; i++) {
        if (gMeltButterTrailSprites[i]->mX - 2 < x + 2 && x - 2 <= gMeltButterTrailSprites[i]->mX + 2 &&
            gMeltButterTrailSprites[i]->mY - 2 < y + 2 && y - 2 <= gMeltButterTrailSprites[i]->mY + 2) {
            isFree = 0;
        }
    }
    if (isFree == 1) {
        gMeltButterTrailSprites[work->mTrailCount] =
            CreatePicture(PICTURE_KIND_3D_IMAGE, &gMeltButterFiles[1], 3, -1, PICTURE_SUB_OBJ_MODE);
        gMeltButterTrailSprites[work->mTrailCount]->mX = x;
        gMeltButterTrailSprites[work->mTrailCount]->mY = y;
        gMeltButterTrailSprites[work->mTrailCount]->mPriority = 9;
        gMeltButterTrailSprites[work->mTrailCount]->mAlpha = 0x10;
        SetImagePictureRect(gMeltButterTrailSprites[work->mTrailCount], 0, 0, 0x18, 0x18);
        gMeltButterTrailSprites[work->mTrailCount]->mQuad->mPaletteNumber = 0;
        work->mTrailCount = work->mTrailCount + 1;
    }
    work->mMeltCount = work->mMeltCount + 1;
    if (work->mMeltCount % 0x14 == 0) {
        gMeltButterMarkSprites[work->mMarkCount] = CreatePicture(PICTURE_KIND_3D_CELL, &gMeltButterFiles[1], -1, 1, 0);
        gMeltButterMarkSprites[work->mMarkCount]->mX = work->mTrailX;
        gMeltButterMarkSprites[work->mMarkCount]->mY = work->mTrailY;
        gMeltButterMarkSprites[work->mMarkCount]->mPriority = 4;
        work->mMarkCount = work->mMarkCount + 1;
    }
    for (i = 0; i < 0x10; i++) {
        xFactor = FX_CosIdx(i * 0xffff / 16);
        yFactor = FX_SinIdx(i * 0xffff / 16);
        for (ring = 0; ring < 5; ring++) {
            radius = ring * 0x3c / 5;
            ringX = radius * xFactor / 0x1000 + 0x80;
            ringY = radius * yFactor / 0x1000 + 0x58;
            if (work->mTrailX - 0xc <= ringX && ringX <= work->mTrailX + 0xc && work->mTrailY - 0xc <= ringY &&
                ringY <= work->mTrailY + 0xc && gMeltButterCells[i + ring * 0x10] == FALSE) {
                gMeltButterCells[i + ring * 0x10] = TRUE;
            }
        }
    }
}

void PanFryInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;
    s32 variant;
    struct RandomState *random;
    u16 index;
    s32 recipeIndex;

    task = GetCurrentTask();
    cooking = GetCooking();
    gPanFryStage = &cooking->mStage;
    if (cooking->mCookMode != 4) {
        variant = cooking->mUnk_14;
        if (variant >= 0xc) {
            variant = 0xb;
        }
        gPanFryRecipeIndex = variant;
    } else {
        do {
            random = GetRandomState();
            random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
            index = ((random->mValue >> 0x10) * 0xc) >> 0x10;
            gPanFryRecipeIndex = index;
        } while (index == 3 || index == 9 || (gPanFryStage->mStageIndex != 0 && gPanFryRecipes[index].mNoteCount <= 8));
    }
    cooking->mStage.mStageCount = 3;
    recipeIndex = gPanFryRecipeIndex;
    gPanFryRecipe = &gPanFryRecipes[recipeIndex];
    gPanFryNoteList = &gPanFryNotes[recipeIndex];
    PanFryLoadScreen();
    PanFryLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(PanFryStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = PanFryExit;
    SetDisplaysOn(1);
}

void PanFryExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x48; i++) {
        ((s32 *) &gPanFryPictures)[i] = 0;
    }
    ReleaseCaption();
    PanFryRelease();
}

s32 PanFryLoadScreen(void) {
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
    LoadPaletteRange(0, 1, 5, 8, gPanFryBgPaletteName);
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void PanFryLoad(void) {
    struct PictureFileNames names[7] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG001_sp10.NCBR", "data/tonaki/obj/MG001_sp10.NCER", "data/tonaki/obj/MG001_sp10.NANR",
          "data/tonaki/obj/MG001_sp10.NCLR", 0, 97280}},
        {{0, 0, "data/tonaki/obj/MG001_sp00.NCBR", "data/tonaki/obj/MG001_sp00.NCER", "data/tonaki/obj/MG001_sp00.NANR",
          "data/tonaki/obj/MG001_sp00.NCLR", 0, 20992, 512}},
        {{0, 0, "data/tonaki/obj/MG001_ic01.NCBR", "data/tonaki/obj/MG001_ic01.NCER", "data/tonaki/obj/MG001_ic01.NANR",
          "data/tonaki/obj/MG001_ic01.NCLR", 0, 20992, 512}},
        {{2, "data/tonaki/obj/MG001_up00*.NCGR", 0, "data/tonaki/obj/MG001_up00.NCER",
          "data/tonaki/obj/MG001_up00.NANR", "data/tonaki/obj/MG001_up00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gPanFryRecipe->mSp10Number);
    SetPictureFileNumber(&names[2], 0x18, gPanFryRecipe->mSp00Number);
    SetPictureFileNumber(&names[3], 0x18, gPanFryRecipe->mIc01Number);
    LoadPictureFiles(&names[0], &gPanFryKsp00Files);
    LoadPictureFiles(&names[1], &gPanFrySp10Files);
    LoadPictureFiles(&names[2], &gPanFrySp00Files);
    LoadPictureFiles(&names[3], &gPanFryIc01Files);
    LoadPictureFiles(&names[5], &gPanFryMainFontFiles);
    LoadPictureFiles(&names[6], &gPanFryFontFiles);
    LoadPictureFiles(&names[4], &gPanFryUp00Files);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void PanFryRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gPanFryKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 7);
}

void PanFryStart(void) {
    struct PanFryWork *work;
    s32 i;

    work = GetCurrentTask();
    PanFryCreateNotePictures();
    PanFryCreatePictures();
    CreateCaption(&gPanFryKsp00Files, &gPanFryFontFiles);
    if (gPanFryRecipe->mStartsWithFood == 0) {
        work->mFlags = 0;
    } else {
        work->mFlags = PANFRY_FLAG_HAS_FOOD;
    }
    work->mNoteFrames = 0;
    work->mCookFrames = 0;
    work->mHeatLevel = 2;
    work->mTargetHeatLevel = work->mHeatLevel;
    work->mSpawnedCount = 0;
    work->mNoteCount = gPanFryRecipe->mNoteCount;
    work->mTossCount = 0;
    work->mCookStage = 0;
    work->mFirstNoteIndex = 0;
    work->mButtonCount = 0;
    work->mIngredientIndex = 0;
    work->mPressTimer = 0;
    work->mSpeed = gPanFryStage->mStageIndex + 1;
    for (i = 0; i < 0x14; i++) {
        gPanFryNoteStates[i] = 0;
    }
    work->mUpdateCallback = PanFryWaitStart;
}

void PanFryWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    if (gPanFryRecipe->mStartsWithFood == 1) {
        PlaySoundEffect(0x28);
    }
    *updateCallback = PanFryPlay;
}

void PanFryCreateNotePictures(void) {
    void *files;
    struct Picture *back;
    struct Picture *front;
    struct Picture *target;
    struct Picture *judge;

    files = GetCookUFiles();
    PrintStepTitle(&gPanFryFontFiles);
    back = CreatePicture(PICTURE_KIND_SUB, &gPanFryUp00Files, 0, -1, 0);
    gPanFryPictures.mUnk_b8 = back;
    PlacePicture(back, 0x80, 0x60, 2);
    front = CreatePicture(PICTURE_KIND_SUB, &gPanFryUp00Files, 1, -1, 0);
    gPanFryPictures.mUnk_bc = front;
    PlacePicture(front, 0x80, 0x60, 0);
    target = CreatePicture(PICTURE_KIND_SUB, &gPanFryUp00Files, -1, 0, 0);
    gPanFryPictures.mTargetPicture = target;
    PlacePicture(target, 0x28, 0x91, 0);
    judge = CreatePicture(PICTURE_KIND_SUB, files, 0x11, -1, 0);
    gPanFryPictures.mJudgePicture = judge;
    PlacePicture(judge, 0x14, 0xa8, 0);
}
