#include "main/code_0201c078.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201aac4.h"
#include "main/code_0201b118.h"
#include "main/code_0201b204.h"
#include "main/code_0201be28.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

void AdvanceStepSelect(void) {
    struct StepSelectWork *work;
    struct CookingState *cooking;
    s32 pick;
    struct RecipeChange *recipeChange;
    s32 clearIndex;
    s32 added;
    s32 stepPos;
    s32 stepId;
    struct Recipe *recipe;
    struct Picture *picture;

    GetPressedTouch();
    work = GetCurrentTask();
    cooking = GetCooking();
    switch (work->mState) {
        case 0:
            cooking->mStepStatus = 0;
            CreateStepSelectPictures(work);
            CreateStepCards(0);
            gStepCheerRequest = 1;
            AddTask(AdvanceBackButton, 0x10);
            AddTask(AdvanceCheerBubble, 0x10);
            work->mState++;
            break;
        case 1:
            if (IsFadingIn() != 0) {
                return;
            }
            if (GetPictureAnimFrame(work->mUnk_44) < 9) {
                return;
            }
            SetPictureAnimSpeed(work->mUnk_48, 0x3000);
            work->mUnk_48->mAlpha = 0x1f;
            PrintRecipeName();
            work->mState++;
            break;
        case 2:
            if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] < 0x129) {
                SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
                SetPictureAnimSpeed(work->mUnk_30, 0x2000);
                PlaySoundEffect(5);
            }
            work->mState++;
            break;
        case 3:
            if (cooking->mCookMode == 1) {
                if (cooking->mRecipe->mStepIds[cooking->mRecipeStepIndex] <= 0x129) {
                    work->mState = 4;
                    return;
                }
                AddTask(AdvanceRecipeChangeMenu, 0x10);
                work->mState = 5;
                return;
            }
            work->mState = 4;
            break;
        case 4:
            if (GetPictureAnimFrame(work->mUnk_2c) < 3) {
                return;
            }
            PrintStepInfo();
            if (cooking->mCookMode == 2) {
                CreateStepArrows();
            }
            gStepSelectState = STEP_SELECT_READY;
            work->mState = 0xa;
            break;
        case 5:
            pick = gRecipeChangePick;
            if (pick == -1) {
                return;
            }
            recipeChange = cooking->mRecipeChange;
            if (pick != recipeChange->mCount - 1) {
                cooking->mRecipeId = recipeChange->mOptions[pick].mRecipeId;
                cooking->mRecipe = GetRecipe(cooking->mRecipeId);
                cooking->mRecipeStepIndex = cooking->mRecipeChange->mOptions[gRecipeChangePick].mRecipeStepIndex;
                for (clearIndex = cooking->mStepIndex; clearIndex < 0x28; clearIndex++) {
                    cooking->mSteps[clearIndex].mStepId = 0;
                }
                added = 0;
                cooking->mStepCount = cooking->mStepIndex;
                for (stepPos = cooking->mRecipeStepIndex;
                     (stepId = (recipe = cooking->mRecipe)->mStepIds[stepPos]) != 0; stepPos++) {
                    if (stepId < 0x128) {
                        cooking->mSteps[cooking->mStepIndex + added].mStepId = recipe->mStepIds[stepPos];
                        added++;
                        cooking->mStepCount++;
                    }
                }
                RefreshCurrentStep();
                gRebuildStepCards = TRUE;
                work->mState = 0x58;
                work->mStateFrames = 0;
                gStepCheerRequest = 2;
            } else {
                cooking->mRecipeStepIndex = cooking->mRecipeStepIndex + 1;
                work->mStateFrames = 0xa;
                work->mState = 0x42;
                gStepCheerRequest = 3;
            }
            gRecipeChangePick = 0;
            break;
        case 0x42:
            work->mStateFrames--;
            if (work->mStateFrames >= 0) {
                return;
            }
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            work->mState = 4;
            break;
        case 0xa:
            if (work->mStateFrames == 0) {
                PlaySoundEffect(0x15);
            }
            work->mStateFrames++;
            if (gStepSelectState != STEP_SELECT_PICKED) {
                return;
            }
            RestartPictureAnim(3, work->mUnk_2c);
            RestartPictureAnim(3, work->mUnk_30);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            PlaySoundEffect(0x16);
            gStepCheerRequest = 0;
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 0x58:
            CreateStepCards(cooking->mStepIndex);
            gRebuildStepCards = FALSE;
            RestartPictureAnim(3, work->mUnk_3c);
            SetPictureAnimSpeed(work->mUnk_3c, 0x4000);
            DeleteTextsOfKind(PICTURE_KIND_SUB);
            work->mState--;
            break;
        case 0x57:
            if (IsPictureAnimFinished(work->mUnk_3c) != 1) {
                return;
            }
            picture = work->mUnk_3c;
            SetPictureAnim(picture, picture->mImageIndex);
            SetPictureAnimSpeed(work->mUnk_3c, 0x4000);
            work->mState--;
            break;
        case 0x56:
            if (IsPictureAnimFinished(work->mUnk_3c) != 1) {
                return;
            }
            PrintRecipeName();
            PlaySoundEffect(5);
            SetPictureAnimSpeed(work->mUnk_2c, 0x2000);
            SetPictureAnimSpeed(work->mUnk_30, 0x2000);
            work->mState = 3;
            break;
        case 0x63:
            if (GetPictureAnimFrame(work->mUnk_2c) == 6 && work->mStateFrames == 0) {
                PlaySoundEffect(6);
                work->mStateFrames = 1;
            }
            if (IsPictureAnimFinished(work->mUnk_2c) == 1) {
                gStepSelectState = STEP_SELECT_LEAVING;
                if (work->mNextSceneFunc != NULL) {
                    work->mStateFrames++;
                    if (work->mStateFrames > 0x18) {
                        gStepSelectNextScene = work->mNextSceneFunc;
                        work->mNextSceneFunc = NULL;
                    }
                }
            }
            if (GetPictureAnimFrame(work->mUnk_2c) != 5) {
                return;
            }
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            break;
    }
}
