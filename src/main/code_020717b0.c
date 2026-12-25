#include "main/code_020717b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020590d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206fccc.h"
#include "main/code_02070850.h"
#include "main/code_0207150c.h"
#include "main/code_02071790.h"
#include "main/code_02072074.h"

struct SauteRecipe gSauteRecipes[24] = {
    {1, 0, 19, {2, 0, 3, 1}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {0, 1, 10, {0, -1, -1, -1}, {3, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 2, 11, {3, 0, 2, 32}, {1, 2, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {0, 3, 16, {1, 3, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 4, 20, {0, 1, 3, 32}, {1, 3, 3, 2, 0}, {"", "", "", "\x82\xbd\x82\xea"}},
    {1, 5, 21, {0, 1, 2, 3}, {0, 0, 0, 0, 0}, {"", "", "", ""}},
    {1, 6, 12, {4, 0, 2, -1}, {0, 0, 0, 2, 0}, {"", "", "", ""}},
    {1, 7, 12, {0, 1, 2, 3}, {0, 0, 0, 1, 0}, {"", "", "", ""}},
    {1, 8, 15, {1, 3, 2, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 9, 18, {0, 2, -1, -1}, {0, 2, 2, 2, 0}, {"", "", "", ""}},
    {0,
     10,
     13,
     {0, 31, 30, -1},
     {1, 2, 2, 2, 0},
     {"", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93", ""}},
    {0, 11, 16, {4, 2, 0, -1}, {1, 2, 2, 2, 0}, {"", "", "", ""}},
    {0, 12, 14, {1, 3, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 15, 23, {1, 0, 2, 31}, {0, 3, 3, 2, 0}, {"", "", "", "\x82\xb5\x82\xa8"}},
    {0, 16, 14, {1, 4, -1, -1}, {3, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 17, 14, {2, 1, -1, -1}, {2, 3, 2, 2, 0}, {"", "", "", ""}},
    {0, 19, 25, {0, 1, 2, -1}, {1, 3, 3, 2, 0}, {"", "", "", ""}},
    {0, 20, 17, {2, 3, 0, -1}, {2, 2, 3, 2, 0}, {"", "", "", ""}},
    {0,
     23,
     22,
     {0, 1, 31, 30},
     {2, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", "\x83\x8f\x83\x43\x83\x93"}},
    {0,
     24,
     24,
     {1, 0, 31, -1},
     {0, 2, 2, 2, 0},
     {"", "", "\x82\xb5\x82\xa8\x81\x41\x82\xb1\x82\xb5\x82\xe5\x82\xa4", ""}},
    {0, 25, 18, {2, -1, -1, -1}, {2, 2, 2, 2, 0}, {"", "", "", ""}},
    {1, 26, 26, {0, 1, 2, 3}, {0, 0, 0, 3, 0}, {"", "", "", ""}},
    {0, 27, 12, {2, 5, -1, -1}, {0, 1, 2, 2, 0}, {"", "", "", ""}},
    {0, 28, 25, {0, 1, -1, -1}, {1, 3, 2, 2, 0}, {"", "", "", ""}},
};
s32 gAddIngredientsCount;
struct AddIngredientsEntry *gAddIngredientsTable;
struct AddIngredientsRecipe *gAddIngredientsRecipe;
struct PictureFiles gAddIngredientsSp10Files[1];
struct PictureFiles gAddIngredientsUp10Files[1];
struct PictureFiles gAddIngredientsBKsp00Files[1];
struct PictureFiles gAddIngredientsMainFontFiles[1];

char *gAddIngredientsBowlNames[16][5] = {
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Minced meat", "Minced meat", "Minced meat", "Minced meat", "Minced meat"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg", "Beaten egg"},
    {"Rice", "Rice", "Rice", "Rice", "Rice"},
    {"Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp ", "Minced shrimp "},
    {"Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise", "Mayonnaise"},
    {"Chicken", "Chicken", "Chicken", "Chicken", "Chicken"},
    {"Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato", "Boiled potato"},
    {"Flour", "Flour", "Flour", "Flour", "Flour"},
    {"Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour", "Buckwheat flour"},
    {"Seeds", "Seeds", "Seeds", "Seeds", "Seeds"},
    {"Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce", "Oyster sauce"},
    {"Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream", "Whipped cream"},
    {"Ketchup", "Ketchup", "Ketchup", "Ketchup", "Ketchup"},
    {"Broth", "Broth", "Broth", "Broth", "Broth"},
};

void AddIngredientsItemFadeOut(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    s32 alpha;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0x10) {
        return;
    }
    work->mStateFrames = frames + 1;
    alpha = work->mStateFrames * 0x1f;
    work->mOverlayPicture->mAlpha = 0x1f - alpha / 0x10;
}

void AddIngredientsItemAnimate(void) {
    struct AddIngredientsItemWork *work;
    s32 frames;
    struct Picture *picture;
    struct Picture *done;
    const struct Unk0207c53c *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;

    work = GetCurrentTask();
    frames = work->mStateFrames;
    if (frames == 0) {
        picture = work->mPicture;
        if (picture->mX < 0x80) {
            picture->mFlags = picture->mFlags | PICTURE_FLIP_X;
        }
        if (gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mKind == INGREDIENT_KIND_SALT) {
            SetPictureAnim(work->mPicture, 0);
        } else {
            SetPictureAnim(work->mPicture, 1);
        }
        work->mStateFrames = work->mStateFrames + 1;
        return;
    }
    if (frames != 1) {
        return;
    }
    if (IsPictureAnimFinished(work->mPicture) == 0) {
        return;
    }
    FreePictureAnim(work->mPicture);
    done = work->mPicture;
    done->mFlags = done->mFlags & ~PICTURE_FLIP_X;
    SetPictureCell(work->mPicture, gAddIngredientsTable[gAddIngredientsRecipe->mOrder[work->mIndex]].mCellIndex);
    sinTable = data_0207c53c;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    cosX = -sinTable->mUnk_00[sinIndex + 1] * 0x60;
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = -sinTable->mUnk_00[sinIndex] * 0x60;
    work->mPicture->mY = sinY / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mStateFrames = work->mStateFrames + 1;
}

void AddIngredientsItemRefuse(void) {
    struct AddIngredientsItemWork *work;
    struct Picture *tilted;
    struct Picture *overlay;
    struct Picture *raised;
    s32 frames;
    struct Picture *drop;
    s32 sinIndex;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        tilted = work->mPicture;
        tilted->mAngle = tilted->mX < 0x80 ? 0x6000 : 0xa000;
        overlay = work->mOverlayPicture;
        overlay->mX = overlay->mX + (work->mPicture->mX < 0x80 ? 8 : -8);
        raised = work->mOverlayPicture;
        raised->mY = raised->mY + 0x10;
    }
    frames = work->mStateFrames;
    if (frames < 0x20) {
        work->mStateFrames = frames + 1;
        drop = CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsSp10Files, 1, -1, PICTURE_FREE);
        drop->mX = work->mPicture->mX;
        drop->mY = work->mPicture->mY;
        return;
    }
    work->mStateFrames = 0;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    work->mPicture->mX = -((s16 *) data_0207c53c)[sinIndex + 1] * 0x60 / 0x1000 + 0x80;
    work->mPicture->mY = -((s16 *) data_0207c53c)[sinIndex] * 0x60 / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mPicture->mAngle = 0;
    work->mOverlayPicture->mX = work->mPicture->mX;
    work->mOverlayPicture->mY = work->mPicture->mY;
    work->mOverlayPicture->mPriority = 0xc;
    work->mOverlayPicture->mScaleX = 0x1000;
    work->mDropped = FALSE;
    work->mUpdateCallback = AddIngredientsItemDrag;
}

void AddIngredientsItemReturn(void) {
    struct AddIngredientsItemWork *work;
    const struct Unk0207c53c *sinTable;
    s32 sinIndex;
    s32 cosX;
    s32 sinY;

    work = GetCurrentTask();
    work->mStateFrames = 0;
    sinTable = data_0207c53c;
    sinIndex = (u16) (0xc000 / (gAddIngredientsCount + 1) * (work->mIndex + 1) - 0x2000) >> 4 << 1;
    cosX = -sinTable->mUnk_00[sinIndex + 1] * 0x60;
    work->mPicture->mX = cosX / 0x1000 + 0x80;
    sinY = -sinTable->mUnk_00[sinIndex] * 0x60;
    work->mPicture->mY = sinY / 0x1000 + 0x88;
    work->mPicture->mPriority = 0xd;
    work->mPicture->mAngle = 0;
    work->mOverlayPicture->mX = work->mPicture->mX;
    work->mOverlayPicture->mY = work->mPicture->mY;
    work->mOverlayPicture->mPriority = 0xc;
    work->mOverlayPicture->mScaleX = 0x1000;
    work->mDropped = FALSE;
    work->mUpdateCallback = AddIngredientsItemDrag;
}

void AddIngredientsPromptInit(void) {
    struct AddIngredientsPromptWork *work;
    struct AddIngredientsWork *parent;

    work = GetCurrentTask();
    parent = work->mAddIngredientsWork;
    work->mPicture = CreatePicture(
        PICTURE_KIND_SUB, gAddIngredientsUp10Files,
        gAddIngredientsTable[gAddIngredientsRecipe->mOrder[parent->mOrder[parent->mAddedCount]]].mCellIndex, -1, 0);
    work->mPicture->mX = 0x48;
    work->mPicture->mY = 0x88;
    work->mPicture->mPriority = 1;
    SetPictureMosaic(work->mPicture, 0xf, 0xf);
    work->mUpdateCallback = AddIngredientsPromptUpdate;
}

void AddIngredientsPromptUpdate(void) {
    struct AddIngredientsPromptWork *work;
    struct AddIngredientsWork *parent;
    s32 frames;
    struct Picture *mark;
    s32 added;
    s32 scaled;
    s32 level;

    work = GetCurrentTask();
    parent = work->mAddIngredientsWork;
    if (parent->mPromptRequested == TRUE) {
        frames = work->mChangeFrames;
        if (frames < 0x3c) {
            work->mChangeFrames = frames + 1;
            if (work->mChangeFrames > 0x14) {
                mark = CreatePicture(PICTURE_KIND_SUB, gAddIngredientsUp10Files, 0, -1, PICTURE_FREE);
                mark->mX = work->mPicture->mX;
                mark->mY = work->mPicture->mY;
            }
            SetPictureMosaic(work->mPicture, 0, 0);
            return;
        }
        added = parent->mAddedCount;
        if (added == gAddIngredientsCount) {
            work->mRemoveRequested = TRUE;
        } else {
            SetPictureCell(work->mPicture,
                           gAddIngredientsTable[gAddIngredientsRecipe->mOrder[parent->mOrder[added]]].mCellIndex);
        }
        work->mAddIngredientsWork->mPromptRequested = FALSE;
        work->mRevealFrames = 0;
        work->mChangeFrames = 0;
        return;
    }
    if (work->mRevealFrames >= 0xb4) {
        return;
    }
    if (GetClockState() == CLOCK_STOPPED) {
        return;
    }
    work->mRevealFrames = work->mRevealFrames + 1;
    scaled = work->mRevealFrames * 0xf;
    level = 0xf - scaled / 0xb4;
    SetPictureMosaic(work->mPicture, level, level);
}

void *AddIngredientsShowBowlName(void) {
    struct Picture *label;

    CreateText(PICTURE_KIND_MAIN, 0x80, 0xb0, 0, gAddIngredientsMainFontFiles,
               (u8 *) gAddIngredientsBowlNames[gAddIngredientsRecipe->mFileNumber - 0xa][GetLanguage()], -1, 0x10, 1);
    label = CreatePicture(PICTURE_KIND_3D_CELL, gAddIngredientsBKsp00Files, 8, -1, 0);
    label->mX = 0x80;
    label->mY = 0xb0;
    return label;
}

void SauteInit(void) {
    struct Unk0202f834Z *task;
    struct CookingState *scene;
    s32 row;

    task = GetCurrentTask();
    scene = GetCooking();
    row = 0;
    gSauteRecipeIndex = 1;
    gSauteNextScene = NULL;
    for (; row < 0x18; row++) {
        if (scene->mUnk_14 == gSauteRecipes[row].mVariant) {
            gSauteRecipeIndex = row;
        }
    }
    gSauteRecipe = &gSauteRecipes[gSauteRecipeIndex];
    SauteLoadScreen();
    SauteLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(1);
    AddTask(SauteStart, 0x10);
    task->mUpdateCallback = SauteUpdate;
    task->mExitCallback = SauteExit;
    SetDisplaysOn(1);
}

void SauteUpdate(void) {
    struct Unk0202f834Z *task;
    void (*next)();

    task = GetCurrentTask();
    next = gSauteNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gSauteNextScene = NULL;
    }
}
