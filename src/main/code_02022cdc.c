#include "main/code_02022cdc.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_020222d8.h"
#include "main/code_02023ab0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"
#include "main/code_0206e6a4.h"

void BuildRecipeTable(s32 filter) {
    s32 unlockedCount;
    struct Recipe *recipes;
    s32 i;

    unlockedCount = GetUnlockedRecipeCount();
    recipes = GetRecipe(0);
    GetSaveData();
    MemsetWrapper(gRecipeTable, 0, 0xa2);
    switch (filter) {
        case RECIPE_TABLE_ALL:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                gRecipeCount++;
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            break;
        case RECIPE_TABLE_MIX_BASE:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                if (recipes[GetRecipeIdByOrder(i + 1)].mMixGroup == 1) {
                    gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                    gRecipeCount++;
                }
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            gRecipePage = 0;
            break;
        case RECIPE_TABLE_MIX_WITH:
            gRecipeCount = 0;
            for (i = 0; i < unlockedCount; i++) {
                if (recipes[GetRecipeIdByOrder(i + 1)].mMixGroup == 2) {
                    gRecipeTable[gRecipeCount] = GetRecipeIdByOrder(i + 1);
                    gRecipeCount++;
                }
            }
            gRecipePageCount = gRecipeCount / 0xa;
            if (gRecipeCount % 0xa != 0) {
                gRecipePageCount++;
            }
            break;
    }
}

void AdvanceNewRecipePopup(void) {
    struct TouchPoint *touch;
    struct NewRecipeWork *work;
    s32 recipeIndex;

    touch = GetPressedTouch();
    work = GetCurrentTask();
    switch (work->mState) {
        case 0:
            work->mFramePicture = CreatePicture(PICTURE_KIND_3D_CELL, gRecipeSelectFiles, 0, -1, PICTURE_SCALED);
            PlacePicture(work->mFramePicture, 0x80, 0x6e, 9);
            work->mFramePicture->mScaleX = 0x340;
            work->mFramePicture->mScaleY = 0x100;
            recipeIndex = GetNewRecipeId();
            recipeIndex--;
            work->mRecipePicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gRecipeSelectFiles[recipeIndex / 0x10 + 1], recipeIndex % 0x10, -1, PICTURE_SCALED);
            PlacePicture(work->mRecipePicture, 0x80, 0x5c, 8);
            work->mRecipePicture->mScaleX = work->mFramePicture->mScaleY = 0;
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 9) {
                work->mFramePicture->mScaleX += 0x200;
                work->mFramePicture->mScaleY += 0x200;
                if (work->mStateFrames == 6) {
                    PrintNewRecipeText();
                    PlaySoundEffect(0x15);
                }
            } else if (work->mStateFrames <= 0xb) {
                work->mFramePicture->mScaleX -= 0x100;
                work->mFramePicture->mScaleY -= 0x100;
            } else {
                work->mFramePicture->mScaleX = 0x1340;
                work->mFramePicture->mScaleY = 0x1100;
                work->mStateFrames = 0;
                work->mState = 3;
            }
            work->mRecipePicture->mScaleY = work->mFramePicture->mScaleX - 0x340;
            work->mRecipePicture->mScaleX = work->mRecipePicture->mScaleY;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 2) {
                work->mFramePicture->mScaleX += 0x100;
                work->mFramePicture->mScaleY = work->mFramePicture->mScaleX;
            } else if (work->mStateFrames <= 9) {
                work->mFramePicture->mScaleX -= 0x200;
                work->mFramePicture->mScaleY = work->mFramePicture->mScaleX;
                if (work->mStateFrames == 4) {
                    DeleteTextsOfKind(PICTURE_KIND_MAIN);
                    PlaySoundEffect(0x16);
                }
            } else {
                work->mFramePicture->mScaleY = 0;
                work->mFramePicture->mScaleX = work->mFramePicture->mScaleY;
                work->mStateFrames = 0;
                work->mState = 0x63;
            }
            SetPictureAlpha(work->mRecipePicture, 0x1f - (work->mStateFrames << 1));
            work->mRecipePicture->mScaleY = work->mFramePicture->mScaleX;
            work->mRecipePicture->mScaleX = work->mRecipePicture->mScaleY;
            break;
        case 3:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xf0) {
                work->mStateFrames = 0;
                work->mState = 2;
            } else if (work->mStateFrames > 0x78 && touch->mPressed == 1) {
                work->mStateFrames = 0;
                work->mState = 2;
            }
            break;
        case 0x63:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xc) {
                gRecipeSelectState = 3;
                FreePictureAndClearPointer((&work->mFramePicture));
                FreePictureAndClearPointer((&work->mRecipePicture));
                work->mRemoveRequested = TRUE;
            }
            break;
    }
}
