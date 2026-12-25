#include "main/code_02027fac.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201f1a4.h"
#include "main/code_020232a0.h"
#include "main/code_02027b44.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202ec14.h"
#include "main/code_02053080.h"

void (*gInfoMenuNextScene)();
s32 gInfoMenuPick;
s32 gInfoMenuState;
s32 gInfoMenuSelectedRecipe;
s32 gInfoMenuCloseRequested;
s32 gInfoMenuFirstMixRecipe;
struct PictureFiles gInfoMenuFiles;

void AdvanceInfoMenuButton(void) {
    struct CookingState *cooking;
    struct MenuButtonWork *work;
    s32 state;
    s32 kind;
    struct Picture *flatPicture;
    s32 show;
    s32 menuState;
    s32 menuPick;
    s32 confirmKind;
    s32 pickedKind;
    s32 delay;
    s32 frames;
    s32 elapsed;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outDelay;
    s32 outFrames;
    s32 outElapsed;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 goneKind;
    struct Picture *backButton;
    struct Picture *rightButton;
    s32 pressedKind;
    s32 firstMix;
    s32 oldPick;
    s32 cellKind;
    s32 actionKind;
    s32 confirmedPick;

    cooking = GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            kind = work->mKind;
            switch (kind) {
                case 2:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, -1, 5, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0xd0, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0xa;
                    break;
                case 1:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, -1, 8, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x80, 0xb4, 0x1f);
                    work->mDelayFrameCount = 0;
                    break;
                case 3:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, -1, 4, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
                case 0:
                    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, -1, 7, PICTURE_SCALED);
                    PlacePicture(work->mPicture, 0x30, 0xb4, 0x1f);
                    work->mDelayFrameCount = 5;
                    break;
            }
            RandomizePictureAnimTime(work->mPicture);
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = -1;
            break;
        case -1:
            show = 0;
            menuState = gInfoMenuState;
            switch (menuState) {
                case 0:
                    menuPick = gInfoMenuPick;
                    switch (menuPick) {
                        case INFO_MENU_PICK_NONE:
                        case INFO_MENU_PICK_SEND_DEMO:
                            if (work->mKind == 3) {
                                show = 1;
                            }
                            break;
                        case INFO_MENU_PICK_INITIALIZE:
                        case INFO_MENU_PICK_SINGLE_STEP:
                            confirmKind = work->mKind;
                            if (confirmKind == 2) {
                                show = 1;
                            }
                            if (confirmKind == 0) {
                                show = 1;
                            }
                            break;
                    }
                    break;
                case 2:
                    pickedKind = work->mKind;
                    if (pickedKind == 0 || pickedKind == 2) {
                        show = 1;
                    } else if (pickedKind == 1 && cooking->mCookMode != 3) {
                        show = 1;
                    }
                    break;
            }
            if (show != 0) {
                work->mStateFrames = 0;
                work->mState = 1;
            }
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            delay = work->mDelayFrameCount;
            frames = work->mStateFrames;
            if (frames < delay) {
                return;
            }
            elapsed = frames - delay;
            if (elapsed <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (elapsed <= 0xb) {
                settleX = work->mPicture;
                settleX->mScaleX = settleX->mScaleX - 0x100;
                settleY = work->mPicture;
                settleY->mScaleY = settleY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0x1000;
            full = work->mPicture;
            full->mScaleX = full->mScaleY;
            work->mStateFrames = 0;
            work->mState = 3;
            break;
        case 2:
            work->mStateFrames = work->mStateFrames + 1;
            outDelay = work->mDelayFrameCount;
            outFrames = work->mStateFrames;
            if (outFrames < outDelay) {
                return;
            }
            outElapsed = outFrames - outDelay;
            if (outElapsed <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outElapsed <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            work->mStateFrames = 0;
            goneKind = work->mKind;
            if (goneKind == 0) {
                SetPictureAnim(work->mPicture, 7);
            } else if (goneKind == 2) {
                rightButton = work->mPicture;
                if (rightButton->mCellAnim == 0) {
                    SetPictureAnim(rightButton, 9);
                }
            } else if (goneKind == 3) {
                backButton = work->mPicture;
                if (backButton->mCellAnim == 0) {
                    SetPictureAnim(backButton, 4);
                }
            }
            work->mState = -1;
            if (work->mNextSceneFunc != NULL) {
                work->mState = 0x63;
            }
            break;
        case 3:
            pressedKind = work->mKind;
            switch (pressedKind) {
                case 0:
                case 1:
                case 2:
                    if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                        if (gInfoMenuState != 2) {
                            work->mState = 2;
                            return;
                        }
                    } else if (gInfoMenuCloseRequested != FALSE) {
                        work->mState = 2;
                        return;
                    }
                    if (IsPicturePressed(work->mPicture, 0) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    cellKind = work->mKind;
                    if (cellKind == 2) {
                        SetPictureCell(work->mPicture, 7);
                    } else {
                        SetPictureCell(work->mPicture, cellKind + 9);
                    }
                    actionKind = work->mKind;
                    if (actionKind == 0) {
                        gInfoMenuState = 0;
                        PlaySoundEffect(3);
                        if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                            return;
                        }
                        gInfoMenuPick = INFO_MENU_PICK_NONE;
                        gInfoMenuCloseRequested = TRUE;
                        return;
                    }
                    if (actionKind == 2) {
                        gInfoMenuState = 0;
                        PlaySoundEffect(3);
                        confirmedPick = gInfoMenuPick;
                        if (confirmedPick == INFO_MENU_PICK_INITIALIZE) {
                            work->mNextSceneFunc = TitleMenuInit;
                            ResetSaveData();
                        } else if (confirmedPick == INFO_MENU_PICK_SINGLE_STEP) {
                            work->mNextSceneFunc = AdvanceCooking;
                        }
                        gInfoMenuPick = INFO_MENU_PICK_NONE;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = 2;
                        return;
                    }
                    if (cooking->mCookMode != 3) {
                        MemsetWrapper(cooking, 0, 0x180);
                        cooking->mCookMode = 1;
                        cooking->mRecipeId = gInfoMenuSelectedRecipe;
                        cooking->mCookMode = 1;
                        if (work->mKind == 1) {
                            cooking->mCookMode = 2;
                        }
                        work->mNextSceneFunc = AdvanceCooking;
                        gInfoMenuCloseRequested = TRUE;
                        work->mState = 2;
                    } else if (gInfoMenuFirstMixRecipe != 0) {
                        if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
                            MemsetWrapper(cooking, 0, 0x180);
                            cooking->mCookMode = 3;
                            cooking->mRecipeId = gInfoMenuSelectedRecipe;
                            cooking->mMixRecipeId = gInfoMenuFirstMixRecipe;
                            work->mNextSceneFunc = AdvanceCooking;
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = 2;
                        } else {
                            gInfoMenuPick = INFO_MENU_PICK_SEND_DEMO;
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = 2;
                        }
                    } else {
                        gInfoMenuFirstMixRecipe = gInfoMenuSelectedRecipe;
                        gInfoMenuCloseRequested = TRUE;
                    }
                    PlaySoundEffect(2);
                    break;
                case 3:
                    if (gInfoMenuState != 0) {
                        work->mState = 2;
                        return;
                    }
                    if (IsPicturePressed(work->mPicture, 0) == 0) {
                        return;
                    }
                    FreePictureAnim(work->mPicture);
                    SetPictureCell(work->mPicture, 6);
                    if (GetCooking()->mCookMode == 3 && (firstMix = gInfoMenuFirstMixRecipe) != 0) {
                        if (firstMix == 0) {
                            return;
                        }
                        gInfoMenuFirstMixRecipe = 0;
                        gInfoMenuSelectedRecipe = 0;
                        gInfoMenuCloseRequested = TRUE;
                        PlaySoundEffect(3);
                        work->mState = 2;
                        return;
                    }
                    oldPick = gInfoMenuPick;
                    gInfoMenuFirstMixRecipe = 0;
                    gInfoMenuSelectedRecipe = 0;
                    gInfoMenuCloseRequested = FALSE;
                    gSingleStepPageCount = 0;
                    gSingleStepTableCount = 0;
                    gSingleStepPage = 0;
                    gInfoMenuState = 0;
                    switch (oldPick) {
                        default:
                            return;
                        case INFO_MENU_PICK_NONE:
                            work->mNextSceneFunc = TitleMenuInit;
                            PlaySoundEffect(3);
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = 2;
                            return;
                        case INFO_MENU_PICK_SEND_DEMO:
                            gInfoMenuPick = INFO_MENU_PICK_NONE;
                            PlaySoundEffect(3);
                            gInfoMenuCloseRequested = TRUE;
                            work->mState = 2;
                            return;
                    }
                    break;
            }
            break;
        case 0x63:
            if (work->mNextSceneFunc == NULL) {
                return;
            }
            gInfoMenuState = 6;
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames > 0xa) {
                gInfoMenuNextScene = work->mNextSceneFunc;
                work->mNextSceneFunc = NULL;
            }
            break;
    }
}
