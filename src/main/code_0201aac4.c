#include "main/code_0201aac4.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

struct PictureFiles gStepSelectMainFontFiles;

void AdvanceRecipeChangeMenu(void) {
    s32 count;
    s32 textId;
    struct CookingState *cooking;
    struct RecipeChangeMenuWork *work;
    s32 i;
    s32 state;
    struct Picture *headingPicture;
    struct Picture *optionPicture;
    s32 startFrame;
    s32 frames;
    struct TextParams *params;
    struct TextParams *paramsCopy;
    s32 popFrame;
    struct Picture *settlingPicture;
    struct Picture *settlingPictureCopy;
    struct Picture *restingPicture;
    struct Picture *growingPicture;
    struct Picture *growingPictureCopy;
    s32 leaveStart;
    s32 leaveFrames;
    s32 shrinkFrame;
    struct Picture *shrinkingPicture;
    struct Picture *shrinkingPictureCopy;
    struct Picture *hiddenPicture;
    struct Picture *swellingPicture;
    struct Picture *swellingPictureCopy;

    cooking = GetCooking();
    work = GetCurrentTask();
    cooking->mRecipeChange = GetRecipeChange(cooking->mRecipeChangeIndex);
    state = work->mState;
    count = cooking->mRecipeChange->mCount;
    switch (state) {
        case 0:
            gRecipeChangePick = -1;
            work->mPictures[count] = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, 2, -1, PICTURE_SCALED);
            PlacePicture(work->mPictures[count], 0x80, 0x20, 6);
            work->mPictures[count]->mScaleY = 0;
            headingPicture = work->mPictures[count];
            headingPicture->mScaleX = headingPicture->mScaleY;
            for (i = 0; i < cooking->mRecipeChange->mCount; i++) {
                work->mPictures[i] = CreatePicture(PICTURE_KIND_3D_CELL, &gStepSelectFiles, -1, 2, PICTURE_SCALED);
                PlacePicture(work->mPictures[i], 0x80, (s16) (i * 0x1e + 0x4e), 5);
                RandomizePictureAnimTime(work->mPictures[i]);
                work->mPopStarts[i] = i * 2 + 2;
                work->mPictures[i]->mScaleY = 0;
                optionPicture = work->mPictures[i];
                optionPicture->mScaleX = optionPicture->mScaleY;
            }
            work->mStateFrames = 0;
            SetTextsVisible(PICTURE_KIND_MAIN, 0);
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            for (i = 0; i < cooking->mRecipeChange->mCount + 1; i++) {
                startFrame = work->mPopStarts[i];
                frames = work->mStateFrames;
                if (frames >= startFrame) {
                    if (frames - startFrame == 8) {
                        if (i != count) {
                            textId = 2;
                            if (((struct SaveData *) GetSaveData())
                                    ->mRecipes[cooking->mRecipeChange->mOptions[i].mRecipeId]
                                    .mUnlockOrder != 0) {
                                textId = 1;
                            }
                            params = SetupTextParams(textId + 8);
                            paramsCopy = params;
                            params->mX = 0x80;
                            params->mY = i * 0x1e + 0x4e;
                            StrcpyWrapper(paramsCopy->mString + 1,
                                          cooking->mRecipeChange->mOptions[i].mNames[GetLanguage()]);
                            work->mTextSlots[i] = CreateTextFromTable(textId + 8, &gStepSelectMainFontFiles);
                        } else {
                            PlaySoundEffect(0x15);
                            SetupTextParams(8);
                            work->mTextSlots[i] = CreateTextFromTable(8, &gStepSelectMainFontFiles);
                        }
                    }
                    popFrame = work->mStateFrames - work->mPopStarts[i];
                    if (popFrame <= 9) {
                        growingPicture = work->mPictures[i];
                        growingPicture->mScaleX = growingPicture->mScaleX + 0x200;
                        growingPictureCopy = work->mPictures[i];
                        growingPictureCopy->mScaleY = growingPictureCopy->mScaleX;
                    } else if (popFrame <= 0xb) {
                        settlingPicture = work->mPictures[i];
                        settlingPicture->mScaleX = settlingPicture->mScaleX - 0x100;
                        settlingPictureCopy = work->mPictures[i];
                        settlingPictureCopy->mScaleY = settlingPictureCopy->mScaleX;
                    } else {
                        (work->mPictures[i])->mScaleY = 0x1000;
                        restingPicture = work->mPictures[i];
                        restingPicture->mScaleX = restingPicture->mScaleY;
                        if (i == cooking->mRecipeChange->mCount - 1) {
                            work->mStateFrames = 0;
                            work->mState = 3;
                        }
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < cooking->mRecipeChange->mCount; i++) {
                if (IsPicturePressed(work->mPictures[i], 0) != 0) {
                    work->mPickedIndex = i;
                    FreePictureAnim(work->mPictures[i]);
                    SetPictureCell(work->mPictures[i], 5);
                    work->mStateFrames = 0;
                    work->mState = work->mState + 1;
                    if (i == cooking->mRecipeChange->mCount - 1) {
                        PlaySoundEffect(3);
                    } else {
                        PlaySoundEffect(7);
                    }
                }
            }
            break;
        case 4:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 4) {
                return;
            }
            for (i = cooking->mRecipeChange->mCount; i > 0; i--) {
                work->mPopStarts[i] = i * 2 + 2;
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 5:
            work->mStateFrames = work->mStateFrames + 1;
            for (i = 0; i < cooking->mRecipeChange->mCount + 1; i++) {
                leaveStart = work->mPopStarts[i];
                leaveFrames = work->mStateFrames;
                if (leaveFrames >= leaveStart) {
                    if (leaveFrames - leaveStart == 4) {
                        if (i != count) {
                            DeleteText(SetupTextParams(9)->mPictureKind, work->mTextSlots[i]);
                        } else {
                            DeleteText(SetupTextParams(8)->mPictureKind, work->mTextSlots[i]);
                            gRecipeChangePick = work->mPickedIndex;
                            PlaySoundEffect(0x16);
                        }
                    }
                    shrinkFrame = work->mStateFrames - work->mPopStarts[i];
                    if (shrinkFrame <= 2) {
                        swellingPicture = work->mPictures[i];
                        swellingPicture->mScaleX = swellingPicture->mScaleX + 0x100;
                        swellingPictureCopy = work->mPictures[i];
                        swellingPictureCopy->mScaleY = swellingPictureCopy->mScaleX;
                    } else if (shrinkFrame <= 9) {
                        shrinkingPicture = work->mPictures[i];
                        shrinkingPicture->mScaleX = shrinkingPicture->mScaleX - 0x200;
                        shrinkingPictureCopy = work->mPictures[i];
                        shrinkingPictureCopy->mScaleY = shrinkingPictureCopy->mScaleX;
                    } else {
                        (work->mPictures[i])->mScaleY = 0;
                        hiddenPicture = work->mPictures[i];
                        hiddenPicture->mScaleX = hiddenPicture->mScaleY;
                        if (i == cooking->mRecipeChange->mCount) {
                            work->mStateFrames = 0;
                            work->mState = 0x63;
                        }
                    }
                }
            }
            break;
        case 0x63:
            for (i = 0; i < 5; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            SetTextsVisible(PICTURE_KIND_MAIN, 1);
            work->mState = work->mState + 1;
            work->mRemoveRequested = TRUE;
            break;
    }
}
