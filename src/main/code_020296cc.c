#include "main/code_020296cc.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201d884.h"
#include "main/code_0201f1a4.h"
#include "main/code_02027b44.h"
#include "main/code_02027fac.h"
#include "main/code_02028818.h"
#include "main/code_02028a64.h"
#include "main/code_0202a2a0.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202ec14.h"
#include "main/code_0202f8e4.h"
#include "main/code_0206e6a4.h"

void AddInfoMenuPageArrows(void) {
    s32 i;

    if (gInfoMenuPick != INFO_MENU_PICK_NONE) {
        return;
    }
    if (gSingleStepPageCount <= 1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        AddTask(AdvanceInfoMenuPageArrow, 0x20)->mUnk_24 = i;
    }
}

void AdvanceInfoMenuPageArrow(void) {
    struct IntroWork *work;
    s32 state;
    struct Picture *flatPicture;
    s32 frames;
    struct Picture *growX;
    struct Picture *growY;
    struct Picture *settleX;
    struct Picture *settleY;
    struct Picture *full;
    s32 outFrames;
    struct Picture *swellX;
    struct Picture *swellY;
    struct Picture *shrinkX;
    struct Picture *shrinkY;
    struct Picture *gone;
    s32 prevPage;
    s32 nextPage;
    s32 lastPage;

    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            gSingleStepPageTurning = FALSE;
            work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, -1, work->mImageIndex + 0xa, PICTURE_SCALED);
            if (work->mImageIndex == 0) {
                PlacePicture(work->mPicture, 0xe, 0x7e, 9);
            } else {
                PlacePicture(work->mPicture, 0xf2, 0x7e, 9);
            }
            work->mPicture->mScaleY = 0;
            flatPicture = work->mPicture;
            flatPicture->mScaleX = flatPicture->mScaleY;
            work->mState = work->mState + 1;
            break;
        case 1:
            work->mStateFrames = work->mStateFrames + 1;
            frames = work->mStateFrames;
            if (frames <= 9) {
                growX = work->mPicture;
                growX->mScaleX = growX->mScaleX + 0x200;
                growY = work->mPicture;
                growY->mScaleY = growY->mScaleX;
                return;
            }
            if (frames <= 0xb) {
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
            outFrames = work->mStateFrames;
            if (outFrames <= 2) {
                swellX = work->mPicture;
                swellX->mScaleX = swellX->mScaleX + 0x100;
                swellY = work->mPicture;
                swellY->mScaleY = swellY->mScaleX;
                return;
            }
            if (outFrames <= 9) {
                shrinkX = work->mPicture;
                shrinkX->mScaleX = shrinkX->mScaleX - 0x200;
                shrinkY = work->mPicture;
                shrinkY->mScaleY = shrinkY->mScaleX;
                return;
            }
            work->mPicture->mScaleY = 0;
            gone = work->mPicture;
            gone->mScaleX = gone->mScaleY;
            if (gInfoMenuCloseRequested == FALSE) {
                gInfoMenuCloseRequested = TRUE;
            }
            work->mStateFrames = 0;
            work->mState = 0x63;
            break;
        case 3:
            if (IsPicturePressed(work->mPicture, gSingleStepPageTurning) == 0 && gInfoMenuCloseRequested != TRUE &&
                gInfoMenuPick == INFO_MENU_PICK_NONE) {
                return;
            }
            if (IsPicturePressed(work->mPicture, 0) != 0) {
                if (work->mImageIndex == 0) {
                    prevPage = gSingleStepPage - 1;
                    gSingleStepPage = prevPage;
                    if (prevPage < 0) {
                        gSingleStepPage = gSingleStepPageCount - 1;
                    }
                } else {
                    nextPage = gSingleStepPage + 1;
                    lastPage = gSingleStepPageCount - 1;
                    gSingleStepPage = nextPage;
                    if (nextPage > lastPage) {
                        gSingleStepPage = 0;
                    }
                }
                PlaySoundEffect(7);
            }
            gSingleStepPageTurning = TRUE;
            work->mState = 2;
            break;
        case 0x63:
            gSingleStepPageTurning = FALSE;
            FreePictureAndClearPointer((&work->mPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceSingleStepDetail(void) {
    struct CookingState *cooking;
    struct SingleStepDetailWork *work;
    s32 state;
    struct TextParams *params;

    cooking = GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            work->mFramePicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuFiles, 0x11, -1, 0);
            PlacePicture(work->mFramePicture, 0x80, 0x6c, 0x28);
            work->mRowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, 0x1e, -1, PICTURE_SCALED);
            PlacePicture(work->mRowPicture, 0x80, 0x26, 0x28);
            work->mSingleStepPicture =
                CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, GetInfoMenuSingleStepIndex(cooking->mStepId) + 2, -1, PICTURE_SCALED);
            PlacePicture(work->mSingleStepPicture, 0x80, 0x26, 0x26);
            work->mState = -1;
            break;
        case -1:
            work->mStateFrames = work->mStateFrames + 1;
            if (work->mStateFrames <= 7) {
                return;
            }
            params = SetupTextParams(0x33);
            params->mString =
                ((struct SingleStep *) GetSingleStep(GetInfoMenuSingleStepIndex(cooking->mStepId)))->mText;
            CreateTextFromTable(0x33, &gInfoMenuFontFiles);
            work->mStateFrames = 0;
            work->mState = 1;
            break;
        case 1:
            if (gInfoMenuState == 3 && gInfoMenuPick == INFO_MENU_PICK_NONE &&
                (work->mStateFrames = work->mStateFrames + 1) > 0x11) {
                DeleteTextsOfKind(PICTURE_KIND_MAIN);
            }
            if (gInfoMenuState != 5) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            FreePictureAndClearPointer((&work->mFramePicture));
            FreePictureAndClearPointer((&work->mRowPicture));
            FreePictureAndClearPointer((&work->mSingleStepPicture));
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceInitializeConfirm(void) {
    struct Picture **slot;
    s32 freeIndex;
    s32 pictureIndex;
    s32 priority;
    s32 i;
    s32 state;
    struct InitializeConfirmWork *work;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                SetupTextParams(0x25);
                CreateTextFromTable(0x25, &gInfoMenuFontFiles);
            } else {
                SetupTextParams(0x26);
                CreateTextFromTable(0x26, &gInfoMenuFontFiles);
            }
            if (gInfoMenuPick == INFO_MENU_PICK_SEND_DEMO) {
                i = 0;
                priority = 0x28;
                do {
                    pictureIndex = i + 1;
                    work->mPictures[pictureIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, -1, pictureIndex, 0);
                    PlacePicture(work->mPictures[pictureIndex], 0x80, 0x58, priority);
                    i++;
                } while (i < 5);
            }
            work->mState = work->mState + 1;
            break;
        case 1:
            if (gInfoMenuState != 5) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = 0x63;
            }
            break;
        case 0x63:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            freeIndex = 0;
            *(volatile s32 *) 0x4000018 = freeIndex;
            slot = work->mPictures;
            do {
                FreePictureAndClearPointer(slot);
                freeIndex++;
                slot++;
            } while (freeIndex < 6);
            work->mRemoveRequested = TRUE;
            break;
    }
}

void AdvanceSendDemo(void) {
    s32 i;
    struct SendDemoWork *work;
    s32 state;
    s32 firstFlags;
    s32 secondFlags;
    s32 pictureIndex;
    s32 j;
    s32 firstIndex;
    s32 secondIndex;
    s32 waited;

    GetPressedTouch();
    GetCooking();
    work = GetCurrentTask();
    state = work->mState;
    switch (state) {
        case 0:
            AddTask(UpdateLinkLevelIcon, 0x10);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1d00;
            *(volatile s32 *) 0x4000018 = 0x1f00000;
            SetupTextParams(0x25);
            CreateTextFromTable(0x25, &gInfoMenuFontFiles);
            i = 0;
            firstFlags = 0;
            secondFlags = PICTURE_FLIP_X;
            do {
                pictureIndex = i + 1;
                work->mPictures[pictureIndex] = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, -1, pictureIndex, firstFlags);
                PlacePicture(work->mPictures[pictureIndex], 0x80, 0x58, 0x28);
                work->mPictures[i + 4] = CreatePicture(PICTURE_KIND_3D_CELL, &gInfoMenuEntryFiles, -1, i + 1, secondFlags);
                PlacePicture(work->mPictures[i + 4], 0x80, 0x58, 0x28);
                i++;
            } while (i < 3);
            ReleaseSound();
            SetupSoundSmallHeap();
            ResetDownloadState();
            UpdateDownloadHost();
            work->mState = work->mState + 1;
            work->mStateFrames = 0;
            break;
        case 1:
            if (gInfoMenuState == 5 && gInfoMenuPick == INFO_MENU_PICK_NONE) {
                StopDownloadHost();
                work->mState = 0x63;
            } else if (GetDownloadState() == 3) {
                work->mState = 0xc7;
            }
            if (GetPictureAnimFrame(work->mUnk_30) == 2 && work->mStateFrames > 0xa) {
                work->mStateFrames = 0;
                if (gInfoMenuCloseRequested == FALSE) {
                    PlaySoundEffect(0x73);
                }
            }
            if (work->mState == 1) {
                UpdateDownloadHost();
            }
            work->mStateFrames = work->mStateFrames + 1;
            break;
        case 0x63:
            DeleteTextsOfKind(PICTURE_KIND_MAIN);
            *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
            *(volatile s32 *) 0x4000018 = 0;
            for (i = 0; i < 0x10; i++) {
                FreePictureAndClearPointer(&work->mPictures[i]);
            }
            work->mRemoveRequested = TRUE;
            ReleaseSound();
            InitSound();
            PlayMusic(1);
            break;
        case 0xc7:
            DeleteAllTexts();
            for (j = 0; j < 3; j++) {
                firstIndex = j + 1;
                FreePictureAnim(work->mPictures[firstIndex]);
                SetPictureAnim(work->mPictures[firstIndex], firstIndex);
                SetPictureAnimSpeed(work->mPictures[firstIndex], 0);
                secondIndex = j + 4;
                FreePictureAnim(work->mPictures[secondIndex]);
                SetPictureAnim(work->mPictures[secondIndex], j + 1);
                SetPictureAnimSpeed(work->mPictures[secondIndex], 0);
            }
            work->mStateFrames = 0;
            work->mState = work->mState + 1;
            break;
        case 0xc8:
            waited = work->mStateFrames;
            work->mStateFrames = waited + 1;
            if (waited == 0) {
                SetupTextParams(0x2a);
                CreateTextFromTable(0x2a, &gInfoMenuFontFiles);
                SetupTextParams(0x2b);
                CreateTextFromTable(0x2b, &gInfoMenuPromptFontFiles);
            }
            if (gInfoMenuState != 5) {
                return;
            }
            if (gInfoMenuPick == INFO_MENU_PICK_NONE) {
                work->mState = 0x63;
            }
            break;
    }
}

void AddInfoMenuEntries(s32 page) {
    s32 count;
    s32 total;
    s32 remainder;
    s32 i;

    GetCooking();
    count = 4;
    if (gInfoMenuMode == 0 && gSingleStepPageCount == 0) {
        AddTask(AdvanceNoSingleStepsMessage, 0x20);
        return;
    }
    if (page == gSingleStepPageCount - 1) {
        total = gSingleStepTableCount;
        remainder = total % 4;
        if (remainder != 0) {
            count = remainder;
        }
    }
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        AddTask(AdvanceInfoMenuEntry, 0x20)->mUnk_24 = i;
        i++;
    } while (i < count);
}
