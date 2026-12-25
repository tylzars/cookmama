#include "main/code_02053080.h"
#include "code_020084c8.h"
#include "code_020152f8.h"
#include "code_02015344.h"
#include "code_02015358.h"
#include "code_02015424.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02031cc4.h"
#include "main/code_02036f34.h"
#include "main/code_02037b8c.h"
#include "main/code_02052428.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "string_length_count.h"
#include "registers.h"

struct DeepFryPictures gDeepFryPictures;

s32 gDeepFryVariant;
struct MeasureRiceSp00Entry gMeasureRiceSp00Numbers[4] = {
    {0, 10, 4, 41}, {1, 11, 4, 41}, {2, 11, 0, 54}, {3, 11, 6, 46}};
struct DeepFryParams gDeepFryParams[13] = {
    {10, 4, 1, {250, 100}}, {11, 8, 0, {200}},     {12, 5, 1, {250, 100}}, {13, 10, 0, {200}}, {14, 6, 1, {200, 50}},
    {15, 6, 1, {200, 50}},  {16, 6, 0, {200}},     {17, 10, 1, {200, 50}}, {18, 10, 0, {200}}, {12, 5, 1, {200, 50}},
    {20, 8, 1, {200, 50}},  {21, 8, 1, {200, 50}}, {22, 4, 1, {200, 50}},
};
struct PictureFiles gMeasureRiceKsp00Files;
struct PictureFiles gMeasureRiceMainFontFiles;
struct PictureFiles gMeasureRiceFontFiles;

// Keeps the serve effect and fallen pieces animating while it waits for the step to end.
void DeepFryWaitEnd(void) {
    struct DeepFryWork *work;
    struct Picture *effect;
    struct Picture *grownEffect;
    s32 i;
    s32 underImage;
    struct DeepFryPiece *piece;
    s32 underFlags;
    s32 overFlags;
    s32 overImage;
    s32 state;
    struct Picture *falling;
    struct Picture *fallen;
    s32 kind;
    s32 underIndex;
    struct Picture *underPiece;
    s32 overIndex;
    struct Picture *overPiece;
    struct Picture *sinking;

    work = GetCurrentTask();
    GetPressedTouch();
    if ((work->mFlags & DEEP_FRY_SERVE_EFFECT) != 0) {
        effect = gDeepFryPictures.mServeEffectPicture;
        effect->mScaleX = effect->mScaleX + 0x50;
        grownEffect = gDeepFryPictures.mServeEffectPicture;
        grownEffect->mScaleY = grownEffect->mScaleY + 0x28;
        if (gDeepFryPictures.mServeEffectPicture->mScaleX >= 0x1fa0) {
            work->mFlags = work->mFlags & 0xfeff;
        }
    }
    i = 0;
    if (work->mPieceCount > 0) {
        underImage = 0xf;
        piece = gDeepFryPieces;
        underFlags = 0;
        overFlags = 0;
        overImage = 0xe;
        do {
            state = piece->mState;
            if ((state & DEEP_FRY_PIECE_LOST) != 0) {
                if ((state & DEEP_FRY_PIECE_BURNT) != 0) {
                    if ((state & DEEP_FRY_PIECE_GONE) == 0) {
                        sinking = piece->mPicture;
                        sinking->mY = sinking->mY + 1;
                        if (piece->mPicture->mY >= 0x50) {
                            piece->mState = piece->mState | DEEP_FRY_PIECE_GONE;
                        }
                    }
                } else if ((state & DEEP_FRY_PIECE_SPLAT_DONE) == 0) {
                    falling = piece->mPicture;
                    falling->mY = falling->mY + 5;
                    fallen = piece->mPicture;
                    if (fallen->mY >= 0x8c) {
                        kind = piece->mKind;
                        SetPictureAnim(fallen, (kind << 2) + 6 +
                                                   piece->mFryFrames /
                                                       gDeepFryParams[gDeepFryVariant].mDonenessFrameCount[kind]);
                        piece->mPicture->mPriority = 1;
                        underIndex = i + 0x19;
                        gDeepFryPictures.mPictures[underIndex] =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, underImage, underFlags);
                        underPiece = piece->mPicture;
                        PlacePicture(gDeepFryPictures.mPictures[underIndex], underPiece->mX, underPiece->mY,
                                     (s16) (underPiece->mPriority + 1));
                        overIndex = i + 0xf;
                        gDeepFryPictures.mPictures[overIndex] =
                            CreatePicture(PICTURE_KIND_3D_CELL, &gDeepFrySp10Files, -1, overImage, overFlags);
                        overPiece = piece->mPicture;
                        PlacePicture(gDeepFryPictures.mPictures[overIndex], overPiece->mX, overPiece->mY,
                                     (s16) (overPiece->mPriority - 1));
                        piece->mState = piece->mState | DEEP_FRY_PIECE_SPLAT_DONE;
                    }
                } else if ((state & DEEP_FRY_PIECE_GONE) == 0 && IsPictureAnimFinished(piece->mPicture) != 0) {
                    FreePictureAndClearPointer(&piece->mPicture);
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0x19]);
                    FreePictureAndClearPointer(&gDeepFryPictures.mPictures[i + 0xf]);
                    piece->mState = piece->mState | DEEP_FRY_PIECE_GONE;
                }
            }
            piece++;
            i++;
        } while (i < work->mPieceCount);
    }
    if (GetStepStatus() != 3) {
        return;
    }
    RequestNextScene(AdvanceCooking);
    work->mRemoveRequested = TRUE;
}

void MemcpyWrapper(void *dest, void *src, s32 size) {
    memcpy(dest, src, size);
}

s32 MemcmpWrapper(u16 *first, u8 *second, s32 size) {
    return memcmp(first, second, size);
}

void *MemsetWrapper(void *dest, s32 value, s32 size) {
    return memset(dest, value, size);
}

char *StrcatWrapper(char *dest, char *src) {
    return strcat(dest, src);
}

void StrcpyWrapper(char *dest, char *src) {
    strcpy(dest, src);
}

s32 StrlenWrapper(char *string) {
    return strlen(string);
}

void StrncpyWrapper(char *dest, char *src, s32 size) {
    strncpy(dest, src, size);
}

char *StrstrWrapper(char *string, char *substring) {
    return strstr(string, substring);
}

void MeasureRiceInit(void) {
    struct Unk02008cf8B *task;
    s32 variant;

    task = GetCurrentTask();
    variant = GetCooking()->mUnk_14;
    if (variant >= 4) {
        variant = 3;
    }
    gMeasureRiceVariant = variant;
    gMeasureRiceHintX = variant == 0 ? 0xc9 : 0xd3;
    variant = variant == 0 ? 0x52 : 0x50;
    gMeasureRiceHintY = variant;
    MeasureRiceLoadScreen();
    MeasureRiceLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    RequestNextScene(NULL);
    AddTask(MeasureRiceStart, 0x10);
    task->mUnk_00 = UpdateSceneRequest;
    task->mUnk_14 = MeasureRiceExit;
    SetDisplaysOn(1);
}

void MeasureRiceExit(void) {
    s32 i;

    DeleteAllTexts();
    FreeAllPictures();
    for (i = 0; i < 0xe; i++) {
        ((s32 *) &gMeasureRicePictures)[i] = 0;
    }
    MeasureRiceRelease();
}

s32 MeasureRiceLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/tonaki/bg/MG_bg13_c00a.NCGR", "data/tonaki/bg/MG_bg13_c00a.NCLR", "data/tonaki/bg/MG_bg13_c00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void MeasureRiceLoad(void) {
    struct PictureFileNames fileNames[5] = {
        {{0, 0, "data/tonaki/obj/MG013_sp00.NCBR", "data/tonaki/obj/MG013_sp00.NCER", "data/tonaki/obj/MG013_sp00.NANR",
          "data/tonaki/obj/MG013_sp00.NCLR"}},
        {{0, 0, "data/tonaki/obj/MG013_sp10.NCBR", "data/tonaki/obj/MG013_sp10.NCER", "data/tonaki/obj/MG013_sp10.NANR",
          "data/tonaki/obj/MG013_sp10.NCLR"}},
        {{0, 0, "data/com/obj/MG_c_ksp00.NCBR", "data/com/obj/MG_c_ksp00.NCER", 0, "data/com/obj/MG_c_ksp00.NCLR"}},
        {{1, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 0, 512}},
        {{2, "data/font/obj/font_base00.NCGR", 0, "data/font/obj/font_base00.NCER", 0, 0, {0}, 20992, 1024}},
    };

    SetPictureFileNumber(&fileNames[0], 0x18, gMeasureRiceSp00Numbers[gMeasureRiceVariant].mNumber);
    SetPictureFileNumber(&fileNames[1], 0x18, gMeasureRiceSp00Numbers[gMeasureRiceVariant].mUnk_02);
    LoadPictureFiles(&fileNames[0], &gMeasureRiceSp00Files);
    LoadPictureFiles(&fileNames[1], &gMeasureRiceSp10Files);
    LoadPictureFiles(&fileNames[2], &gMeasureRiceKsp00Files);
    LoadPictureFiles(&fileNames[3], &gMeasureRiceMainFontFiles);
    LoadPictureFiles(&fileNames[4], &gMeasureRiceFontFiles);
    CreateCookUPictures(0);
    LoadFontPalette(3);
}

void MeasureRiceRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gMeasureRiceSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 5);
}

void MeasureRiceStart(void) {
    struct MeasureRiceWork *work;
    s32 variant;
    struct RandomState *random;
    struct RandomState *otherRandom;

    work = GetCurrentTask();
    work->mFlags = 0;
    work->mCupLevel = 0;
    work->mPouredAmount = 0;
    variant = gMeasureRiceVariant;
    if (variant == 0 || variant == 3) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        work->mGoalAmount = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10) + 7;
    } else {
        otherRandom = GetRandomState();
        otherRandom->mValue = otherRandom->mMultiplier * otherRandom->mValue + otherRandom->mIncrement;
        work->mGoalAmount = (u16) ((u32) ((otherRandom->mValue >> 0x10) * 0xe) >> 0x10) + 0xa;
    }
    MeasureRicePrintTitle();
    MeasureRiceCreatePictures();
    AddTask(InitClock, 0x15);
    SetClockState(CLOCK_STOPPED);
    SetClockFrameCount(0x3e8);
    work->mUpdateCallback = MeasureRiceWaitStart;
}

void MeasureRiceWaitStart(void) {
    void (**update)();

    update = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *update = MeasureRicePlay;
}

s32 MeasureRicePrintTitle(void) {
    GetCurrentTask();
    return PrintStepTitle(&gMeasureRiceFontFiles);
}

void MeasureRiceCreatePictures(void) {
    struct MeasureRiceWork *work;
    struct Picture *container;
    struct Picture *switchBase;
    struct Picture *containerFront;
    struct Picture *containerBack;
    struct Picture *goalLine;
    void *contents;
    struct Picture *switchPicture;
    s32 variant;
    struct Picture *hint;
    s32 hintX;
    s32 hintY;
    void *cup;
    void *splash;
    void *cupTop;

    work = GetCurrentTask();
    container = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceKsp00Files,
                              gMeasureRiceSp00Numbers[gMeasureRiceVariant].mUnk_04, -1, 0);
    gMeasureRicePictures.mContainerPicture = (struct Picture *) container;
    PlacePicture(container, 0x50, 0x7c, 0x14);
    if (gMeasureRiceVariant == 0) {
        switchBase = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 0, -1, 0);
        (*(struct Unk02053080X *) &gMeasureRicePictures).mSwitchBasePicture = switchBase;
        PlacePicture(switchBase, 0xe2, 0x5c, 0x14);
    }
    containerFront = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 6, -1, 0);
    (*(struct Unk02053080X *) &gMeasureRicePictures).mContainerFrontPicture = containerFront;
    PlacePicture(containerFront, 0x50, 0x7c, 0xd);
    containerBack = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 9, -1, 0);
    (*(struct Unk02053080X *) &gMeasureRicePictures).mContainerBackPicture = containerBack;
    PlacePicture(containerBack, 0x50, 0x7c, 0x11);
    goalLine = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 7, -1, 0);
    (*(struct Unk02053080X *) &gMeasureRicePictures).mGoalLinePicture = goalLine;
    PlacePicture(goalLine, 0x50, (s16) (0x9d - (work->mGoalAmount << 1)), 0xa);
    contents = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 8, -1, 0);
    gMeasureRicePictures.mContentsPicture = contents;
    PlacePicture(contents, 0x50, 0x9d, 0xe);
    switchPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, 0xd, -1, PICTURE_CELL_BOUNDS);
    variant = gMeasureRiceVariant;
    gMeasureRicePictures.mSwitchPicture = switchPicture;
    if (variant == 0) {
        PlacePicture(switchPicture, 0xe2, 0x5c, 0x12);
    } else {
        PlacePicture(switchPicture, 0xec, 0x4c, 0x12);
    }
    hint = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp00Files, -1, 0, 0);
    hintX = gMeasureRiceHintX;
    hintY = gMeasureRiceHintY;
    gMeasureRicePictures.mHintPicture = hint;
    PlacePicture(hint, hintX, hintY, 0xc);
    cup = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 0, -1, 0);
    gMeasureRicePictures.mCupPicture = cup;
    PlacePicture(cup, 0xe2, 0x89, 0xb);
    if (gMeasureRiceVariant != 0) {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, 7, -1, 0);
    } else {
        gMeasureRicePictures.mStreamPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, -1, 9, 0);
    }
    PlacePicture(gMeasureRicePictures.mStreamPicture, -0x14, 0, 0xf);
    splash = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, -1, 3, 0);
    gMeasureRicePictures.mSplashPicture = splash;
    PlacePicture(splash, -0x14, 0x68, 0xb);
    cupTop = CreatePicture(PICTURE_KIND_3D_CELL, &gMeasureRiceSp10Files, -1, 4, 0);
    gMeasureRicePictures.mCupTopPicture = cupTop;
    PlacePicture(cupTop, -0x32, 0x68, 0xb);
}
