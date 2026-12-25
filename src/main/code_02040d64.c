#include "main/code_02040d64.h"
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
#include "main/code_020312f0.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_0203fac4.h"
#include "main/code_0204028c.h"
#include "main/code_02053788.h"
#include "main/code_0206da04.h"
#include "main/code_0206e510.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

u8 gCookAmountBgPaletteName[32] = "data/com/bg/MG_bg02_b00b.NCLR";
char gCookAmountMamaText[32];
struct PictureFiles gCookAmountSp10Files;
struct PictureFiles gCookAmountSp00Files;
struct PictureFiles gCookAmountSp01Files;
struct PictureFiles gCookAmountMainFontFiles;
struct PictureFiles gCookAmountFontFiles;

static inline s32 CoatFoodsAbs(s32 value) {
    return value < 0 ? -value : value;
}

static inline u16 CoatFoodsSubAngle(u16 angle, s16 amount) {
    return angle - amount >= 0 ? (u16) (angle - amount) : (u16) (0xffff - angle);
}

static inline u16 CoatFoodsAddAngle(s32 angle, s32 amount) {
    return angle + amount <= 0xffff ? (u16) (angle + amount) : (u16) (angle + amount - 0xffff);
}

void CoatFoodsUpdateSpin(void) {
    struct CoatFoodsWork *work;
    s16 index;
    s16 amount;
    struct Picture *picture;
    struct Picture *piece;

    work = GetCurrentTask();
    index = work->mPieceIndex + 6;
    if (work->mSpinSpeed > 0) {
        work->mAngleIncreasing = 0;
    } else {
        work->mAngleIncreasing = 1;
    }
    if (CoatFoodsAbs(work->mSpinSpeed) > 0) {
        amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0x64;
        if (work->mAngleIncreasing == 0) {
            picture = gCoatFoodsPictures[10];
            picture->mAngle = CoatFoodsSubAngle(picture->mAngle, amount);
            amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0xc8;
            piece = gCoatFoodsPictures[index];
            if (piece->mX == 0xbe && piece->mY == 0x87) {
                piece->mAngle = CoatFoodsSubAngle(piece->mAngle, amount);
            }
        } else {
            picture = gCoatFoodsPictures[10];
            picture->mAngle = CoatFoodsAddAngle(picture->mAngle, amount);
            amount = (CoatFoodsAbs(work->mSpinSpeed) + 1) * 0xc8;
            piece = gCoatFoodsPictures[index];
            if (piece->mX == 0xbe && piece->mY == 0x87) {
                piece->mAngle = CoatFoodsAddAngle(amount, piece->mAngle);
            }
        }
    }
    work->mSpinFrames++;
    if (work->mSpinFrames < 0x32) {
        return;
    }
    if (work->mSpinSpeed != 0) {
        work->mSpinSpeed += work->mSpinSpeed > 0 ? -1 : 1;
    }
    work->mSpinFrames = 0;
}

void CoatFoodsGrowPicture(void) {
    struct Unk020327f8Z *work;
    struct Picture *picture;
    struct Picture *second;
    struct Picture *third;

    work = GetCurrentTask();
    picture = gCoatFoodsPictures[work->mStirFrames + 0xb];
    picture->mScaleX = picture->mScaleX + 0xc8;
    second = gCoatFoodsPictures[work->mStirFrames + 0xb];
    second->mScaleY = second->mScaleY + 0xc8;
    third = gCoatFoodsPictures[work->mStirFrames + 0xb];
    if (third->mScaleX < 0x1000) {
        return;
    }
    third->mScaleX = 0x1000;
    gCoatFoodsPictures[work->mStirFrames + 0xb]->mScaleY = 0x1000;
    work->mRemoveRequested = TRUE;
}

void CoatFoodsWaitEnd(void) {
    struct Unk02031a8cZ *task;

    task = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    task->mRemoveRequested = TRUE;
}

void CookAmountInit(void) {
    struct Unk02008cf8B *task;
    struct CookingState *cooking;
    s32 variant;

    task = GetCurrentTask();
    cooking = GetCooking();
    gCookAmountStage = &cooking->mStage;
    if (cooking->mCookMode != 4) {
        variant = cooking->mUnk_14;
        if (variant >= 2) {
            variant = 1;
        }
        gCookAmountVariant = variant;
    } else {
        gCookAmountVariant = 0;
    }
    CookAmountLoadScreen();
    CookAmountLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    LoadYaji();
    RequestNextScene(NULL);
    AddTask(CookAmountStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = CookAmountExit;
    SetDisplaysOn(TRUE);
}

void CookAmountExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x20; i++) {
        ((s32 *) gCookAmountPictures)[i] = 0;
    }
    CookAmountRelease();
}

s32 CookAmountLoadScreen(void) {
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
    *(volatile s32 *) 0x4000018 = 0x28;
    LoadPaletteRange(0, 1, 5, 8, (void *) ((s32) gCookAmountBgPaletteName));
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CookAmountLoad(void) {
    struct PictureFileNames names[6] = {
        {{0, 0, "data/com/obj/MG_b_ksp00.NCBR", "data/com/obj/MG_b_ksp00.NCER", "data/com/obj/MG_b_ksp00.NANR",
          "data/com/obj/MG_b_ksp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG039_sp10.NCBR", "data/tonaki/obj/MG039_sp10.NCER", 0,
          "data/tonaki/obj/MG039_sp10.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp00.NCBR", "data/tonaki/obj/MG039_sp00.NCER", "data/tonaki/obj/MG039_sp00.NANR",
          "data/tonaki/obj/MG039_sp00.NCLR", 0, 0, 512}},
        {{0, 0, "data/tonaki/obj/MG039_sp01.NCBR", "data/tonaki/obj/MG039_sp01.NCER", "data/tonaki/obj/MG039_sp01.NANR",
          "data/tonaki/obj/MG039_sp01.NCLR", 0, 0, 512}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&names[1], 0x18, gCookAmountVariant + 0xa);
    LoadPictureFiles(&names[0], &gCookAmountKsp00Files);
    LoadPictureFiles(&names[1], &gCookAmountSp10Files);
    LoadPictureFiles(&names[2], &gCookAmountSp00Files);
    LoadPictureFiles(&names[3], &gCookAmountSp01Files);
    LoadPictureFiles(&names[4], &gCookAmountMainFontFiles);
    LoadPictureFiles(&names[5], &gCookAmountFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void CookAmountRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCookAmountKsp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

static inline u16 CookAmountRandom(u16 range) {
    struct RandomState *random;

    random = GetRandomState();
    random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
    if (range == 0) {
        return random->mValue >> 0x10;
    }
    return ((random->mValue >> 0x10) * range) >> 0x10;
}

void CookAmountStart(void) {
    struct CookAmountWork *work;
    s32 i;
    s32 total;
    s32 sum;

    work = GetCurrentTask();
    GetCooking();
    gCookAmountStage->mStageCount = 3;
    work->mAmountCount = 3;
    if (gCookAmountVariant == 0) {
        total = (s16) (work->mAmountCount + CookAmountRandom(0xa - work->mAmountCount));
    } else {
        total = (s16) (work->mAmountCount + CookAmountRandom(5 - work->mAmountCount));
    }
    do {
        sum = 0;
        for (i = 0; i < 5; i++) {
            if (i >= work->mAmountCount) {
                work->mAmounts[i] = 0;
            } else {
                work->mAmounts[i] = CookAmountRandom(8) + 1;
            }
            sum += work->mAmounts[i];
        }
    } while (sum != total);
    for (i = 0; i < 0xa; i++) {
        gCookAmountPieceInPan[i] = 0;
    }
    CookAmountPrintTitle();
    CookAmountCreatePictures();
    InitBubble(&gCookAmountFontFiles);
    work->mUpdateCallback = CookAmountWaitStart;
}

void CookAmountWaitStart(void) {
    struct CookAmountWork *work = GetCurrentTask();
    struct CookAmountTextWork *textWork;
    s32 i;
    char *texts[5] = {"%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama", "%n #for Mama"};

    MemsetWrapper(gCookAmountMamaText, 0x20, 0x20);
    StrcpyWrapper(gCookAmountMamaText, texts[GetLanguage()]);
    if (IsIntroPlaying() != 0) {
        return;
    }
    PlaySoundEffect(0x26);
    InsertNumber((char *) gCookAmountMamaText, work->mAmounts[0]);
    ShowBubble(gCookAmountMamaText);
    textWork = (struct CookAmountTextWork *) AddTask(CookAmountShowAmounts, 0x15);
    textWork->mFlagsPtr = &work->mFlags;
    textWork->mTextFrames = 0;
    textWork->mAmountCount = work->mAmountCount;
    for (i = 0; i < 5; i++) {
        textWork->mAmounts[i] = work->mAmounts[i];
    }
    work->mUpdateCallback = CookAmountPlay;
}

s32 CookAmountPrintTitle(void) {
    GetCurrentTask();
    return PrintStepTitle(&gCookAmountFontFiles);
}

void CookAmountCreatePictures(void) {
    struct Picture *pan;
    struct Picture *under;
    struct Picture *picture0;
    struct Picture *picture1;
    struct Picture *picture2;
    struct Picture *picture3;
    s32 i;
    struct Picture *lid;
    struct Picture *switchPicture;
    struct Picture *other;

    pan = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, 2, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mPanPicture = pan;
    PlacePicture(pan, 0x59, 0x47, 0x1f);
    under = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, 5, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_7c = under;
    PlacePicture(under, 0x59, 0x47, 0x1e);
    picture0 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, -1, 8, PICTURE_FLIP_X);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_4c = picture0;
    PlacePicture(picture0, 0x4c, 0x77, 2);
    picture1 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, -1, 8, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_50 = picture1;
    PlacePicture(picture1, 0x66, 0x77, 2);
    picture2 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, -1, 0xb, PICTURE_FLIP_X);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_54 = picture2;
    PlacePicture(picture2, 0x38, 0x63, 0x20);
    picture3 = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountKsp00Files, -1, 0xb, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_58 = picture3;
    PlacePicture(picture3, 0x7a, 0x63, 0x20);
    for (i = 0; i < gCookAmountPieceCounts[gCookAmountVariant]; i++) {
        (*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1] =
            CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountSp10Files, 0, -1, 0);
        if (gCookAmountVariant == 0) {
            PlacePicture((*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1],
                         (s16) (0xe1 + i / 5 * 0x10 - i % 5 * 2), (s16) (0x84 - i % 5 * 0x10), 1);
        } else {
            PlacePicture((*(struct CookAmountPictures *) gCookAmountPictures).mPictures[i + 1],
                         (s16) (0xeb - i % 5 * 2), (s16) (0x84 - i % 5 * 0x10), 1);
        }
    }
    SetPicturePrioritiesByY(gCookAmountPictures, gCookAmountPieceCounts[gCookAmountVariant], 1, 5);
    lid = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountSp00Files, 0x12, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mLidPicture = lid;
    PlacePicture(lid, 0xc8, 1, 5);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountSp00Files, 0x13, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mSwitchPicture = switchPicture;
    PlacePicture(switchPicture, 0x14, 0xaa, 5);
    other = CreatePicture(PICTURE_KIND_3D_CELL, &gCookAmountSp01Files, 0, -1, 0);
    (*(struct CookAmountPictures *) gCookAmountPictures).mUnk_70 = other;
    PlacePicture(other, 0xe6, 0x63, 0x28);
}
