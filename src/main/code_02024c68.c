#include "main/code_02024c68.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c690.h"
#include "main/code_020222d8.h"
#include "main/code_02022cdc.h"
#include "main/code_020232a0.h"
#include "main/code_02023e84.h"
#include "main/code_020243c0.h"
#include "main/code_02025e9c.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

struct PictureFiles gRecipeFoodFiles[2];

s32 gRecipeCloseRequested;
s32 gRecipePageCount;
s32 gRecipeCount;
s16 gRecipeTable[82];

struct PictureFiles gRecipeSteamFiles;
struct PictureFiles gFillerIconFiles;

void AdvanceMixPicture(void) {
    struct MixPictureWork *work;
    s32 state;
    s32 frames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            LoadRecipeFoodFiles();
            if (GetRecipe(gSelectedRecipe)->mUnk_14 != 5) {
                StartSteam(&gRecipeSteamFiles);
            }
            work->mRecipePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 0, -1, 0);
            PlacePicture(work->mRecipePicture, 0x80, 0x60, 0x32);
            work->mUnk_2c = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 1, -1, 0);
            PlacePicture(work->mUnk_2c, 0x80, 0x60, 0x33);
            work->mUnk_30 = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeFoodFiles, 2, -1, 0);
            PlacePicture(work->mUnk_30, 0x80, 0x60, 0x34);
            SetPictureAlpha(work->mUnk_30, 0xf);
            work->mState = work->mState + 1;
            work->mState = 3;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 2;
            SetPictureAlpha(work->mRecipePicture, work->mStateFrames);
            if (work->mStateFrames < 0x1f) {
                return;
            }
            SetPictureAlpha(work->mRecipePicture, 0x1f);
            SetPictureAlpha(work->mUnk_2c, 0x1f);
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 2) {
                swellX = work->mRecipePicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mRecipePicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (frames <= 9) {
                shrinkX = work->mRecipePicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mRecipePicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                if (work->mStateFrames != 4) {
                    return;
                }
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
                return;
            }
            work->mRecipePicture->mScaleY = 0;
            gone = work->mRecipePicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (gRecipeCloseRequested == TRUE) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            if (gRecipeSelectState != 5) {
                return;
            }
            FreePictureAndClearPointer((&work->mRecipePicture));
            FreePictureAndClearPointer((&work->mUnk_2c));
            FreePictureAndClearPointer((&work->mUnk_30));
            StopSteamGrowPuffs();
            ReleaseRecipeFoodFiles();
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AddRecipeIcons(s32 page) {
    s32 slot;
    s32 remainder;
    s32 cookMode;
    s32 count;
    s32 total;
    s32 recipeIndex;
    struct Task *iconTask;
    struct CookingState *cooking;

    cooking = GetCooking();
    count = 0xa;
    if (page == gRecipePageCount - 1) {
        total = gRecipeCount;
        remainder = total % 0xa;
        cookMode = cooking->mCookMode;
        if (remainder != 0) {
            count = remainder;
        }
        if ((cookMode == 1 || (cookMode == 3 && gFirstMixRecipe == 0)) && GetUnlockedRecipeCount() == 0x4c) {
            AddTask(AdvanceFillerIcons, 0x21);
        }
    }
    slot = 0;
    if (count <= 0) {
        return;
    }
    recipeIndex = page * 0xa;
    do {
        iconTask = AddTask(AdvanceRecipeIcon, 0x21);
        iconTask->mUnk_24 = slot;
        slot++;
        iconTask->mUnk_28 = gRecipeTable[recipeIndex];
        recipeIndex++;
    } while (slot < count);
}

void AdvanceFillerIcons(void) {
    struct CookingState *cooking;
    s32 placed;
    s32 usedMask;
    s32 state;
    struct FillerIconWork *work;
    struct RandomState *random;
    u16 pick;
    s32 bit;
    struct Picture *first;
    s32 i;

    cooking = GetCooking();
    work = GetCurrentTask();
    if (gRecipeSelectState == 4) {
        work->mState = 0x63;
    }
    state = work->mState;
    switch (state) {
        case 0:
            usedMask = 0;
            placed = 0;
            while (TRUE) {
                random = GetRandomState();
                random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                pick = (u16) ((u32) ((random->mValue >> 0x10) * 4) >> 0x10);
                bit = 1 << pick;
                if ((usedMask & bit) != 0) {
                    continue;
                }
                usedMask |= bit;
                work->mPictures[placed] = CreatePicture(PICTURE_KIND_3D_CELL, &gFillerIconFiles, -1, pick, 0);
                RandomizePictureAnimTime(work->mPictures[placed]);
                work->mSlot = placed + 6;
                if (placed == 0) {
                    PlaceRecipeIcon((struct RecipeIconWork *) work);
                } else {
                    work->mPictures[placed]->mX = work->mPictures[0]->mX + placed * 0x28;
                    work->mPictures[placed]->mY = work->mPictures[0]->mY;
                    work->mPictures[placed]->mPriority = work->mPictures[0]->mPriority;
                }
                placed++;
                if (placed < 4) {
                    continue;
                }
                break;
            }
            if (cooking->mCookMode == 3) {
                work->mPictures[0]->mScaleY = 0;
                first = work->mPictures[0];
                first->mScaleX = first->mScaleY;
            }
            work->mState = work->mState + 1;
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                if (IsPicturePressed(work->mPictures[i], 0) != 0 && work->mPictures[i]->mScaleX != 0) {
                    PlaySoundEffect(0x73);
                }
            }
            break;
        case 0x63:
            FreePictureAndClearPointer(&work->mPictures[0]);
            FreePictureAndClearPointer(&work->mPictures[1]);
            FreePictureAndClearPointer(&work->mPictures[2]);
            FreePictureAndClearPointer(&work->mPictures[3]);
            work->mRemoveRequested = TRUE;
            break;
    }
}
