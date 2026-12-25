#include "main/code_020243c0.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_020222d8.h"
#include "main/code_020232a0.h"
#include "main/code_02023e84.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_0206e6a4.h"

s32 gRecipePageTurning;
s32 gRecipeSelectState;
s32 gConfirmingMix;
s32 gSelectedRecipe;

u8 gRecipeRankFiles[104];

void AdvanceRecipeIcon(void) {
    struct RecipeIconWork *work;
    s32 ignoreTouch;
    struct Unk020d3328 *cooking;
    s32 recipeIndex;
    s16 posX;
    s16 posY;
    s32 state;
    s32 growStep;
    struct Unk0210bc6c *settleX;
    struct Unk0210bc6c *settleY;
    struct Unk0210bc6c *settledPicture;
    struct Unk0210bc6c *growX;
    struct Unk0210bc6c *growY;
    struct Unk0210bc6c *grownPicture;
    s32 selectState;
    s32 oldSelectState;
    s32 frames;
    s32 startState;
    s32 shrinkStep;
    struct Unk0210bc6c *shrinkX;
    struct Unk0210bc6c *shrinkY;
    struct Unk0210bc6c *shrunkPicture;
    struct Unk0210bc6c *regrowX;
    struct Unk0210bc6c *regrowY;
    struct Unk0210bc6c *regrownPicture;
    struct Unk0210bc6c *picture;
    s32 screenState;
    struct Unk0210bc6c *stretchPicture;
    s32 scaleAxis;
    s32 scaleX;
    s32 scaleY;
    u16 nextScaleX;
    u16 nextScaleY;
    s32 shrinking;
    struct Unk0210bc6c *smallPicture;
    s32 nowGrowing;
    struct Unk0210bc6c *bigPicture;
    s32 nowShrinking;
    struct Unk0210bc6c *restPicture;
    s32 swayFrames;
    s32 backward;
    struct Unk0210bc6c *lowPicture;
    s32 nowForward;
    struct Unk0210bc6c *highPicture;
    s32 nowBackward;
    struct Unk0210bc6c *homePicture;
    struct RecipeMarkerWorkView *marker;

    ignoreTouch = 0;
    GetPressedTouch();
    cooking = func_020197fc();
    work = GetCurrentTask();
    if (gRecipeSelectState == 4) {
        work->mState = 0x63;
    }
    state = work->mState;
    switch (state) {
        case 0:
            recipeIndex = work->mRecipeId - 1;
            work->mPicture = CreatePicture(1, &gRecipeSelectFiles[recipeIndex / 0x10 + 1], recipeIndex % 0x10, -1, 1);
            PlaceRecipeIcon(work);
            if (func_020197fc()->mUnk_16 != 3) {
                work->mRankPicture = CreatePicture(1, gRecipeRankFiles, -1, GetScoreRank(0, work->mRecipeId), 1);
                RandomizePictureAnimTime(work->mRankPicture);
                picture = work->mPicture;
                PlacePicture(work->mRankPicture, picture->mX, (s16) (picture->mY - 0x10), 0x2e);
                RandomizePictureAnimTime(work->mRankPicture);
            }
            work->mState = work->mState + 1;
            break;
        case 1:
            screenState = gRecipeSelectState;
            if (screenState != 0 && screenState != 2) {
                ignoreTouch = 1;
            }
            if (screenState == 2) {
                SetPictureColor(work->mPicture, 0x14, 0x14, 0x14);
            } else if (screenState == 0) {
                SetPictureColor(work->mPicture, 0x1f, 0x1f, 0x1f);
            }
            if (IsPicturePressed(work->mPicture, gRecipePageTurning | (ignoreTouch | gNewRecipeShowing)) != 0) {
                SetPictureColor(work->mPicture, 0x1f, 0x1f, 0x1f);
                gRecipeSelectState = 2;
                gSelectedRecipe = work->mRecipeId;
                work->mState = 0x4d;
            }
            stretchPicture = work->mPicture;
            scaleAxis = work->mScaleAxis;
            scaleX = stretchPicture->mScaleX;
            scaleY = stretchPicture->mScaleY;
            posX = stretchPicture->mX;
            posY = stretchPicture->mY;
            if (scaleAxis != -1) {
                if (work->mShrinking != 0) {
                    nextScaleX = scaleX - 0x80;
                    nextScaleY = scaleY - 0x80;
                } else {
                    nextScaleX = scaleX + 0x80;
                    nextScaleY = scaleY + 0x80;
                }
                if (scaleAxis == 0) {
                    stretchPicture->mScaleX = nextScaleX;
                    work->mPicture->mScaleY = nextScaleY;
                } else if (scaleAxis == 1) {
                    stretchPicture->mScaleX = nextScaleX;
                } else if (scaleAxis == 2) {
                    stretchPicture->mScaleY = nextScaleY;
                }
                shrinking = work->mShrinking;
                if (shrinking != 0) {
                    smallPicture = work->mPicture;
                    if (smallPicture->mScaleX < 0xe00 || smallPicture->mScaleY < 0xe00) {
                        nowGrowing = shrinking == 0;
                        work->mShrinking = nowGrowing;
                        work->mScaleTurnCount = work->mScaleTurnCount + 1;
                    }
                } else {
                    bigPicture = work->mPicture;
                    if (bigPicture->mScaleX > 0x1200 || bigPicture->mScaleY > 0x1200) {
                        nowShrinking = shrinking == 0;
                        work->mShrinking = nowShrinking;
                        work->mScaleTurnCount = work->mScaleTurnCount + 1;
                    }
                }
                if (work->mScaleTurnCount >= 2) {
                    restPicture = work->mPicture;
                    if (restPicture->mScaleX == 0x1000 && restPicture->mScaleY == 0x1000) {
                        SetupRecipeIconWobble(work);
                    }
                }
            }
            if (work->mSwayAxis == -1) {
                return;
            }
            work->mSwayFrames = work->mSwayFrames + 1;
            swayFrames = work->mSwayFrames;
            if (swayFrames % 3 != 0) {
                return;
            }
            if (work->mSwayBackward != 0) {
                posX--;
                posY--;
            } else {
                posX++;
                posY++;
            }
            if (work->mSwayAxis == 0) {
                work->mPicture->mX = posX;
            } else {
                work->mPicture->mY = posY;
            }
            backward = work->mSwayBackward;
            if (backward != 0) {
                lowPicture = work->mPicture;
                if (lowPicture->mX < work->mHomeX - 1 || lowPicture->mY < work->mHomeY - 1) {
                    nowForward = backward == 0;
                    work->mSwayBackward = nowForward;
                    work->mSwayTurnCount = work->mSwayTurnCount + 1;
                }
            } else {
                highPicture = work->mPicture;
                if (highPicture->mX > work->mHomeX + 1 || highPicture->mY > work->mHomeY + 1) {
                    nowBackward = backward == 0;
                    work->mSwayBackward = nowBackward;
                    work->mSwayTurnCount = work->mSwayTurnCount + 1;
                }
            }
            if (work->mSwayTurnCount < 2) {
                return;
            }
            homePicture = work->mPicture;
            if (homePicture->mX != work->mHomeX) {
                return;
            }
            if (homePicture->mY != work->mHomeY) {
                return;
            }
            SetupRecipeIconWobble(work);
            break;
        case 0x4d:
            PlaySoundEffect(1);
            work->mScaleAxis = 0;
            work->mPicture->mX = work->mHomeX;
            work->mPicture->mY = work->mHomeY;
            work->mPicture->mY = work->mHomeY - 8;
            marker = (struct RecipeMarkerWorkView *) AddTask(AdvanceRecipeMarker, 0x21);
            marker->mRecipeId = gSelectedRecipe;
            marker->mX = work->mPicture->mX;
            marker->mY = work->mPicture->mY;
            work->mState = work->mState + 1;
            break;
        case 0x4e:
            growStep = work->mScaleAxis;
            if (growStep == 0) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0, 0x1c00);
                ClampU16(&work->mPicture->mScaleY, 0, 0x1c00);
                grownPicture = work->mPicture;
                if (grownPicture->mScaleX == 0x1c00 && grownPicture->mScaleY == 0x1c00) {
                    work->mScaleAxis = work->mScaleAxis + 1;
                }
            } else if (growStep == 1) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                settledPicture = work->mPicture;
                if (settledPicture->mScaleX == 0x1000 && settledPicture->mScaleY == 0x1000) {
                    work->mScaleAxis = 2;
                }
            }
            if (gConfirmingMix != FALSE) {
                return;
            }
            selectState = gRecipeSelectState;
            if (selectState == 6) {
                return;
            }
            if (selectState == 2 && gSelectedRecipe == work->mRecipeId) {
                return;
            }
            if (IsPicturePressed(work->mPicture, gNewRecipeShowing) != 0) {
                PlaySoundEffect(3);
            }
            if (gSelectedRecipe == work->mRecipeId) {
                oldSelectState = gRecipeSelectState;
                gSelectedRecipe = 0;
                if (oldSelectState == 2) {
                    gRecipeSelectState = 0;
                }
            }
            work->mScaleAxis = 0;
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 0x4f:
            frames = work->mStateFrames;
            work->mStateFrames = frames + 1;
            if (frames == 0 && (startState = gRecipeSelectState) != 0 && startState == 2) {
                SetPictureColor(work->mPicture, 0x14, 0x14, 0x14);
            }
            if (gRecipeSelectState >= 3 && cooking->mUnk_00 != 0) {
                return;
            }
            shrinkStep = work->mScaleAxis;
            if (shrinkStep == 0) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0x400, 0x1000);
                ClampU16(&work->mPicture->mScaleY, 0x400, 0x1000);
                shrunkPicture = work->mPicture;
                if (shrunkPicture->mScaleX != 0x400) {
                    return;
                }
                if (shrunkPicture->mScaleY != 0x400) {
                    return;
                }
                shrunkPicture->mY = work->mHomeY;
                work->mScaleAxis = work->mScaleAxis + 1;
                return;
            }
            if (shrinkStep == 1) {
                regrowX = work->mPicture;
                regrowX->mScaleX = regrowX->mScaleX + 0x100;
                regrowY = work->mPicture;
                regrowY->mScaleY = regrowY->mScaleX;
                ClampU16(&work->mPicture->mScaleX, 0x400, 0x1000);
                ClampU16(&work->mPicture->mScaleY, 0x400, 0x1000);
                regrownPicture = work->mPicture;
                if (regrownPicture->mScaleX != 0x1000) {
                    return;
                }
                if (regrownPicture->mScaleY == 0x1000) {
                    work->mScaleAxis = 2;
                }
                return;
            }
            SetupRecipeIconWobble(work);
            work->mState = 1;
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mPicture));
            FreePictureAndClearPointer((&work->mRankPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}
