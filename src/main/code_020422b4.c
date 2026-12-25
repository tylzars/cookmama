#include "main/code_020422b4.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020c84.h"
#include "main/code_0202a2a0.h"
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
#include "main/code_02040d64.h"
#include "main/code_020418e0.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

struct Unk0210bc6c *gCoatFoodsPictures[0x1c];
struct PictureFiles gCoatFoodsSp00Files;
struct PictureFiles gCoatFoodsSp10Files;
s16 gRollDoughVariant;
struct RollDoughPictures gRollDoughPictures;

u8 gCoatFoodsBgPaletteName[32] = "data/com/bg/MG_bg00_a01b.NCLR";
struct RollDoughLayout gRollDoughLayouts[3] = {{80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                               {80, 40, 818, 2048, 5, 3, 80, 40, 104, 56},
                                               {56, 56, 2048, 2048, 3, 5, 56, 56, 80, 80}};
s32 gCoatFoodsVariant;
struct PictureFiles gCoatFoodsAKsp01Files;
struct PictureFiles gCoatFoodsAKsp02Files;
struct PictureFiles gCoatFoodsMainFontFiles;
struct PictureFiles gCoatFoodsFontFiles;

// Rates how close the rolled dough came to its frame.
void RollDoughSetResult(void) {
    struct Unk020429d8Y *work;
    s16 frameHalfHeight;
    u16 halfWidth;
    u16 halfHeight;
    s32 excessWidth;
    s32 excessHeight;
    s32 levelCount;
    s32 level;
    s32 result;

    work = GetCurrentTask();
    frameHalfHeight = gRollDoughLayouts[gRollDoughVariant].mFrameHalfHeight;
    halfWidth = gRollDoughPictures.mDoughPicture->mScaleX * gRollDoughLayouts[gRollDoughVariant].mHalfWidth / 0x1000;
    halfHeight = gRollDoughPictures.mDoughPicture->mScaleY * gRollDoughLayouts[gRollDoughVariant].mHalfHeight / 0x1000;
    excessWidth = halfWidth >= gRollDoughLayouts[gRollDoughVariant].mFrameHalfWidth
                      ? (u16) (halfWidth - gRollDoughLayouts[gRollDoughVariant].mFrameHalfWidth)
                      : 0;
    excessHeight = halfHeight >= frameHalfHeight ? (u16) (halfHeight - frameHalfHeight) : 0;
    levelCount = (u16) gRollDoughLayouts[gRollDoughVariant].mWidthLevelCount +
                 (u16) gRollDoughLayouts[gRollDoughVariant].mHeightLevelCount;
    level = work->mUnk_30[0] + work->mUnk_30[1];
    if (level >= levelCount && excessWidth + excessHeight == 0) {
        result = 0;
    } else if (level >= levelCount / 2) {
        result = 1;
    } else {
        result = 2;
    }
    RecordStepResultWrapper(result);
    SetClockState(0);
    work->mUpdateCallback = RollDoughWaitEnd;
}

void RollDoughWaitEnd(void) {
    struct Unk02031a8cZ *work;

    work = GetCurrentTask();
    GetPressedTouch();
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mUnk_10 = TRUE;
}

void CoatFoodsInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 7) {
        variant = 6;
    }
    gCoatFoodsVariant = variant;
    if (variant == 5) {
        gCoatFoodsVariant = 6;
    }
    CoatFoodsLoadScreen();
    CoatFoodsLoad();
    LoadYaji();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(CoatFoodsStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = CoatFoodsExit;
    SetDisplaysOn(1);
}

void CoatFoodsExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0x1c; i++) {
        gCoatFoodsPictures[i] = NULL;
    }
    CoatFoodsRelease();
}

s32 CoatFoodsLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_b00a.NCGR", "data/com/bg/MG_bg02_b00a.NCLR", "data/com/bg/MG_bg02_b01a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&background, 0);
    LoadPaletteRange(0, 1, 5, 8, gCoatFoodsBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CoatFoodsLoad(void) {
    struct PictureFileNames pictureNames[6] = {
        {{0, 0, "data/tonaki/obj/MG046_sp00.NCBR", "data/tonaki/obj/MG046_sp00.NCER", "data/tonaki/obj/MG046_sp00.NANR",
          "data/tonaki/obj/MG046_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG046_sp10.NCBR", "data/tonaki/obj/MG046_sp10.NCER", "data/tonaki/obj/MG046_sp10.NANR",
          "data/tonaki/obj/MG046_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp01.NCBR", "data/com/obj/MG_a_ksp01.NCER", "data/com/obj/MG_a_ksp01.NANR",
          "data/com/obj/MG_a_ksp01.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", "data/com/obj/MG_a_ksp02.NANR",
          "data/com/obj/MG_a_ksp02.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, 0, 20992, 1024}},
    };

    SetPictureFileNumber(&pictureNames[1], 0x18, gCoatFoodsVariant + 0xa);
    LoadPictureFiles(&pictureNames[0], &gCoatFoodsSp00Files);
    LoadPictureFiles(&pictureNames[1], &gCoatFoodsSp10Files);
    LoadPictureFiles(&pictureNames[2], &gCoatFoodsAKsp01Files);
    LoadPictureFiles(&pictureNames[3], &gCoatFoodsAKsp02Files);
    LoadPictureFiles(&pictureNames[4], &gCoatFoodsMainFontFiles);
    LoadPictureFiles(&pictureNames[5], &gCoatFoodsFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void CoatFoodsRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gCoatFoodsSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 6);
}

void CoatFoodsStart(void) {
    struct Unk020429d8Y *work;
    s32 i;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mDoneCount = 0;
    work->mSpinFrames = 0;
    work->mState = COAT_FOODS_STATE_PICK;
    for (i = 0; i < 4; i++) {
        work->mUnk_30[i] = FALSE;
    }
    CoatFoodsPrintTitle();
    CoatFoodsCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(0);
    SetClockFrameCount(0x708);
    func_0206d550(0x2e, 4);
    work->mUpdateCallback = CoatFoodsWaitStart;
}

void CoatFoodsWaitStart(void) {
    void (**work)();

    work = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(1);
    *work = CoatFoodsPlay;
}

s32 CoatFoodsPrintTitle(void) {
    return PrintStepTitle(&gCoatFoodsFontFiles);
}

void CoatFoodsCreatePictures(void) {
    struct Unk0210bc6c *picture1;
    s32 i;
    s32 x;
    s32 slot;
    struct Unk0210bc6c *picture2;
    struct Unk0210bc6c *picture3;
    struct Unk0210bc6c *picture4;
    struct Unk0210bc6c *picture5;
    struct Unk0210bc6c *circlePicture;
    struct Unk0210bc6c *picture6;
    struct Unk0210bc6c *guidePicture;

    picture1 = CreatePicture(1, &gCoatFoodsSp00Files, 0, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mPictures[0] = picture1;
    PlacePicture(picture1, 0x46, 0x37, 0x13);
    i = 0;
    x = 0x28;
    do {
        slot = i + 6;
        (*(struct Unk0204270cZ *) gCoatFoodsPictures).mPictures[slot] =
            CreatePicture(1, &gCoatFoodsSp10Files, 1, -1, 0x82);
        PlacePicture((*(struct Unk0204270cZ *) gCoatFoodsPictures).mPictures[slot], (s16) x, 0x96, (s16) (0xe - i));
        i++;
        x += 0x14;
    } while (i < 4);
    picture2 = CreatePicture(1, &gCoatFoodsAKsp02Files, 1, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mUnk_08 = picture2;
    PlacePicture(picture2, 0x3c, 0x96, 0x14);
    picture3 = CreatePicture(1, &gCoatFoodsAKsp02Files, 0, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mUnk_0c = picture3;
    PlacePicture(picture3, 0x46, 0x37, 0x14);
    picture4 = CreatePicture(1, &gCoatFoodsAKsp02Files, 1, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mUnk_10 = picture4;
    PlacePicture(picture4, 0xbe, 0x2a, 0x14);
    picture5 = CreatePicture(1, &gCoatFoodsAKsp01Files, 1, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mUnk_04 = picture5;
    PlacePicture(picture5, 0xbe, 0x87, 0x14);
    circlePicture = CreatePicture(1, &gCoatFoodsSp00Files, 1, -1, 2);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mCirclePicture = circlePicture;
    PlacePicture(circlePicture, 0xbe, 0x87, 0x13);
    picture6 = CreatePicture(1, &gCoatFoodsSp00Files, 4, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mUnk_14 = picture6;
    PlacePicture(picture6, 0x3c, 0x96, 0x13);
    guidePicture = CreatePicture(1, &gCoatFoodsSp00Files, 6, -1, 0);
    (*(struct Unk0204270cZ *) gCoatFoodsPictures).mGuidePicture = guidePicture;
    PlacePicture(guidePicture, 0x3c, 0x5f, 0xb);
    for (i = 0; i < 3; i++) {
        (*(struct Unk0204270cZ *) gCoatFoodsPictures).mPictures[i + 0xf] =
            CreatePicture(1, &gCoatFoodsSp00Files, -1, 0, 0);
        PlacePicture((*(struct Unk0204270cZ *) gCoatFoodsPictures).mPictures[i + 0xf], -0x32, 0x5f, 0xb);
    }
}

void CoatFoodsPlay(void) {
    struct Unk020422b4Z *work;
    s32 doneCount;
    s32 result;
    s32 state;
    s16 piece;
    s32 unusedSound;
    s32 blocked;
    s32 hiddenX;
    s32 slot;
    s32 moveX;
    s32 moveY;
    s32 toCircleX;
    s32 toCircleY;
    s32 toDoneX;
    s32 toDoneY;
    s32 angle;
    s32 restAngle;

    work = GetCurrentTask();
    GetTouch();
    if (work->mDoneCount == 4 || GetClockState() == 2) {
        doneCount = work->mDoneCount;
        result = doneCount == 4 ? 0 : doneCount > 1 ? 1 : 2;
        RecordStepResultWrapper(result);
        SetClockState(0);
        work->mUpdateCallback = CoatFoodsWaitEnd;
        return;
    }
    state = work->mState;
    switch (state) {
        case COAT_FOODS_STATE_PICK:
            piece = 0;
            unusedSound = 0xb;
            blocked = 0;
            hiddenX = -0x32;
            do {
                if (work->mPieceDone[piece] == 0) {
                    slot = piece + 6;
                    if (IsPicturePressed((*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[slot], blocked) !=
                        0) {
                        work->mPieceIndex = piece;
                        work->mRollCount = 0;
                        work->mStateFrames = 0;
                        moveX = 0x3c - (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[slot]->mUnk_06;
                        work->mXPerFrame = moveX / 0xf;
                        moveY = 0x37 - (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[slot]->mUnk_08;
                        work->mYPerFrame = moveY / 0xf;
                        work->mTargetX = 0x3c;
                        work->mTargetY = 0x37;
                        work->mAnglePerFrame = 0;
                        work->mRollDirection = 0;
                        work->mFlags = 0;
                        work->mRollCount = 0;
                        PlaySoundEffect(0xb);
                        work->mState = COAT_FOODS_STATE_SHOW_SWIPE;
                        (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mGuidePicture->mX = hiddenX;
                        work->mUpdateCallback = CoatFoodsMovePiece;
                    }
                }
                piece++;
            } while (piece < 4);
            break;
        case COAT_FOODS_STATE_SHOW_SWIPE:
            ShowYaji(0x46, 0x23, 6, -1);
            work->mState = COAT_FOODS_STATE_SWIPE;
        case COAT_FOODS_STATE_SWIPE:
            CoatFoodsPlaySwipe();
            break;
        case COAT_FOODS_STATE_PICK_SWIPED:
            if (IsPicturePressed((*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6],
                                 FALSE) != FALSE) {
                work->mStateFrames = 0;
                work->mRollCount = 0;
                toCircleX =
                    0xbe - (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_06;
                work->mXPerFrame = toCircleX / 0xf;
                toCircleY =
                    0x87 - (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_08;
                work->mYPerFrame = toCircleY / 0xf;
                work->mTargetX = 0xbe;
                work->mTargetY = 0x87;
                work->mAnglePerFrame = 0;
                work->mUpdateCallback = CoatFoodsMovePiece;
                PlaySoundEffect(0xb);
                work->mState = COAT_FOODS_STATE_SHOW_CIRCLE;
                (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mGuidePicture->mX = -0x32;
            }
            break;
        case COAT_FOODS_STATE_SHOW_CIRCLE:
            ShowYaji(0xbe, 0x87, 4, -1);
            work->mState = COAT_FOODS_STATE_CIRCLE;
        case COAT_FOODS_STATE_CIRCLE:
            CoatFoodsPlayCircle();
            break;
        case COAT_FOODS_STATE_PICK_CIRCLED:
            if (IsPicturePressed((*(struct CoatFoodsPictures *) gCoatFoodsPictures).mCirclePicture, FALSE) != FALSE) {
                work->mStateFrames = 0;
                toDoneX = work->mDoneCount * 0x14 + 0xaa -
                          (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_06;
                work->mXPerFrame = toDoneX / 0xf;
                toDoneY =
                    0x2a - (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_08;
                work->mYPerFrame = toDoneY / 0xf;
                angle = (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_10;
                if ((u32) angle < 0x7fff) {
                    work->mAnglePerFrame = -(angle / 0xf);
                } else {
                    restAngle = 0xffff - angle;
                    work->mAnglePerFrame = restAngle / 0xf;
                }
                (*(struct CoatFoodsPictures *) gCoatFoodsPictures).mPictures[work->mPieceIndex + 6]->mUnk_0a =
                    9 - work->mDoneCount;
                work->mTargetX = work->mDoneCount * 0x14 + 0xaa;
                work->mTargetY = 0x2a;
                work->mState = COAT_FOODS_STATE_PICK;
                func_0206ce88();
                work->mDoneCount = work->mDoneCount + 1;
                work->mPieceDone[work->mPieceIndex] = TRUE;
                if (work->mDoneCount < 4) {
                    SetPictureCell((*(struct CoatFoodsPictures *) gCoatFoodsPictures).mGuidePicture, 6);
                    PlacePicture((*(struct CoatFoodsPictures *) gCoatFoodsPictures).mGuidePicture, 0x3c, 0x5f, 1);
                }
                PlaySoundEffect(0xb);
                work->mUpdateCallback = CoatFoodsMovePiece;
            }
            break;
    }
    CoatFoodsUpdateSpin();
}
