#include "main/code_0206f058.h"
#include "code_020015b0.h"
#include "code_020084c8.h"
#include "main/code_02000b44.h"
#include "main/code_020166d8.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202d308.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0205b34c.h"
#include "main/code_0206c3d4.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"
#include "main/code_0205a8b0.h"

#define CUT_SOUND_DOWN 1
#define CUT_SOUND_UP 2

#define CUT_DRAG_IDLE 0
#define CUT_DRAG_ACTIVE 1
#define CUT_DRAG_DONE 2

struct PictureFiles gCutSp10Files;

u8 gCutBgPaletteName[32] = "data/com/bg/MG_bg01_b00b.NCLR";
struct PictureFiles gCutSp00Files;
struct PictureFiles gCutFontFiles[1];

void CutUpdate(void) {
    struct Unk0202f834Z *task;
    void (*next)();

    task = GetCurrentTask();
    next = gCutNextScene;
    if (next != NULL) {
        task->mNextSceneFunc = next;
        task->mUpdateCallback = FadeOutToNextScene;
        gCutNextScene = NULL;
    }
}

void CutExit(void) {
    DeleteAllTexts();
    FreeAllPictures();
    CutRelease();
}

s32 CutLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames backgrounds[2] = {
        {{3, "data/com/bg/MG_bg01_b00a.NCGR", "data/com/bg/MG_bg01_b00a.NCLR", "data/com/bg/MG_bg01_b00a.NSCR"},
         0,
         0,
         1},
        {{2, "data/com/bg/MG_bg01_b00b.NCGR", 0, "data/com/bg/MG_bg01_b00b.NSCR"}, 0, 1, 3}};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadCookUBackgrounds();
    LoadBackground(&backgrounds[0], NULL);
    LoadBackground(&backgrounds[1], NULL);
    LoadPaletteRange(0, 1, 5, 5, gCutBgPaletteName);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x1d00;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0xc, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void CutLoad(void) {
    struct PictureFileNames names[2] = {{{0, 0, "data/yama/sp/MG000_sp00.NCBR", "data/yama/sp/MG000_sp00.NCER",
                                          "data/yama/sp/MG000_sp00.NANR", "data/yama/sp/MG000_sp00.NCLR"}},
                                        {{0, 0, "data/yama/sp/MG000_sp10.NCBR", "data/yama/sp/MG000_sp10.NCER",
                                          "data/yama/sp/MG000_sp10.NANR", "data/yama/sp/MG000_sp10.NCLR", 0, 97280}}};

    names[1].mSource.mNcbrName[0x16] = gCutKind + 0x30;
    names[1].mSource.mCellsName[0x16] = gCutKind + 0x30;
    names[1].mSource.mCellAnimsName[0x16] = gCutKind + 0x30;
    names[1].mSource.mPaletteName[0x16] = gCutKind + 0x30;
    LoadPictureFiles(&names[0], &gCutSp00Files);
    LoadPictureFiles(&names[1], &gCutSp10Files);
    CreateCookUPictures(0);
    LoadFontFiles(FONT_SCREEN_SUB, gCutFontFiles);
}

void CutRelease(void) {
    s32 index;
    struct PictureFiles *files;

    files = &gCutSp00Files;
    index = 0;
    do {
        ReleasePictureFiles(files);
        index++;
        files++;
    } while (index < 3);
}

void CutStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    PrintStepTitle(gCutFontFiles);
    ShowMeter(handler + 18, gCutParams->mCutLimit);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(gCutParams->mClockFrameCount);
    CreateFirstYaji(&gCutSp00Files);
    CutCreatePictures();
    *handler = CutWaitStart;
}

void CutCreatePictures(void) {
    struct CutWork *work;
    struct CutParams *first;
    s32 kind;
    struct CutParams *second;
    struct CutParams *cutter;
    struct CutParams *grip;

    work = GetCurrentTask();
    work->mFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gCutSp10Files, 0, -1, 0);
    work->mFoodPicture->mX = 0x68 - gCutParams->mWidth / 2;
    work->mFoodPicture->mY = 0x54 - gCutParams->mHeight / 2;
    work->mFoodPicture->mPriority = 0x14;
    first = gCutParams;
    SetImagePictureRect(work->mFoodPicture, first->mX, first->mY, first->mWidth, first->mHeight);
    work->mFoodPicture->mQuad->mPaletteNumber = gCutParams->mUnk_12;
    if (gCutParams->mSecondWidth != 0) {
        work->mSecondFoodPicture = CreatePicture(PICTURE_KIND_3D_IMAGE, &gCutSp10Files, 0, -1, 0);
        work->mSecondFoodPicture->mX = work->mFoodPicture->mX;
        kind = gCutKind;
        if (kind == 1 || kind == 8) {
            work->mSecondFoodPicture->mY = 0x56;
        } else {
            work->mSecondFoodPicture->mY = gCutParams->mHeight / 2 + 0x54;
        }
        work->mSecondFoodPicture->mPriority = 0x19;
        second = gCutParams;
        SetImagePictureRect(work->mSecondFoodPicture, second->mSecondX, second->mSecondY, second->mSecondWidth,
                            second->mSecondHeight);
        work->mSecondFoodPicture->mQuad->mPaletteNumber = gCutParams->mUnk_12;
    }
    work->mCutterPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSp00Files, 0, -1, 0);
    cutter = gCutParams;
    work->mCutterPicture->mX = cutter->mWidth / 2 + 0x4c - cutter->mSliceWidth;
    work->mCutterPicture->mY = 0x4c;
    work->mCutterPicture->mPriority = 0xb;
    work->mCutterShadowPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSp00Files, 1, -1, 0);
    work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
    work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
    work->mCutterShadowPicture->mPriority = 0xc;
    work->mCutterShadowPicture->mAlpha = 8;
    work->mGripPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gCutSp00Files, 2, -1, 0);
    grip = gCutParams;
    work->mGripPicture->mX = grip->mWidth / 2 + 0x68 - grip->mSliceWidth;
    work->mGripPicture->mY = 0x80;
    work->mGripPicture->mPriority = 0xb;
}

void CutWaitStart(void) {
    struct CutWork *work;
    s32 frame;
    struct CutParams *params;
    struct Picture *cutter;
    s32 remaining;
    s32 dropY;
    s32 alpha;
    struct RandomState *random;
    s32 extra;
    struct RandomState *stageRandom;
    s32 stageExtra;

    work = GetCurrentTask();
    frame = work->mStateFrames;
    if (frame < 0x1e) {
        work->mStateFrames = frame + 1;
        params = gCutParams;
        work->mCutterPicture->mX = params->mWidth / 2 + 0x4c - params->mSliceWidth;
        cutter = work->mCutterPicture;
        remaining = 0x1e - work->mStateFrames;
        cutter->mX = cutter->mX - (remaining << 7) / 0x1e;
        dropY = (0x1e - work->mStateFrames) * 0x94;
        work->mCutterPicture->mY = dropY / 0x1e + 0x4c;
        work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
        work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
        alpha = work->mStateFrames * 0x1f;
        work->mGripPicture->mAlpha = alpha / 0x1e;
        return;
    }
    GetCooking()->mUnk_1c = 0;
    if (IsIntroPlaying() != 0) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_RUNNING);
    work->mDistanceLimit = gCutParams->mDistancePerCut;
    if (GetCooking()->mCookMode == 4) {
        if (gCutParams->mUseRandomDistance != 0) {
            stageRandom = GetRandomState();
            stageRandom->mValue = stageRandom->mMultiplier * stageRandom->mValue + stageRandom->mIncrement;
            stageExtra = gCutParams->mDistancePerCut * ((u16) (((stageRandom->mValue >> 0x10) * 2) >> 0x10) + 1);
            work->mDistanceLimit = work->mDistanceLimit + stageExtra / 2;
        }
    } else if (gCutParams->mUseRandomDistance != 0) {
        random = GetRandomState();
        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
        extra = gCutParams->mDistancePerCut * (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
        work->mDistanceLimit = work->mDistanceLimit + extra / 2;
    }
    ShowYaji(work->mGripPicture->mX, 0x80, 0, 0);
    work->mUpdateCallback = CutPlay;
}

void CutPlay(void) {
    struct CutWork *work;
    struct TouchState *touch;
    s32 finished;
    s32 moved;
    s32 drag;
    s32 touchY;
    s32 lastY;
    struct RandomState *random;
    s32 extra;
    struct RandomState *stageRandom;
    s32 stageExtra;
    s32 limit;
    s32 cuts;
    struct CutParams *params;
    struct CutParams *grip;
    s32 nudge;
    s32 eased;
    s32 state;
    s32 settle;
    s32 settled;
    s32 offset;
    struct CutParams *picture;
    s32 kind;
    struct CutParams *second;
    s32 push;
    s32 shade;

    work = GetCurrentTask();
    touch = GetTouch();
    finished = 0;
    moved = 0;
    if (touch->mTouch == 1) {
        if (touch->mX >= work->mGripPicture->mX - 0x20 && touch->mX <= work->mGripPicture->mX + 0x20 &&
            (drag = work->mDragState) <= 1) {
            if (drag == CUT_DRAG_IDLE) {
                SetYajiState(YAJI_STATE_HIDE2);
                work->mPrevTouchY = touch->mY;
                work->mNudgeY = 0;
                work->mDragState = CUT_DRAG_ACTIVE;
                work->mGripOffsetY = touch->mY - 0x80;
                work->mCutSoundDirection = 0;
            } else {
                touchY = touch->mY;
                lastY = work->mPrevTouchY;
                if (lastY != touchY) {
                    work->mGripOffsetY = work->mGripOffsetY + (touchY - lastY);
                    work->mNudgeY = work->mNudgeY + (touch->mY - work->mPrevTouchY);
                    if (work->mNudgeY > 4) {
                        work->mNudgeY = 4;
                    }
                    if (work->mNudgeY < -4) {
                        work->mNudgeY = -4;
                    }
                    if (work->mPrevTouchY < touch->mY && work->mGripOffsetY < 0x10) {
                        moved = touch->mY - work->mPrevTouchY;
                        if (moved >= 4 && work->mCutSoundDirection != CUT_SOUND_DOWN) {
                            PlaySoundEffect(0x43);
                            work->mCutSoundDirection = CUT_SOUND_DOWN;
                        }
                    } else if (work->mPrevTouchY > touch->mY && work->mGripOffsetY > -0x10 &&
                               (moved = work->mPrevTouchY - touch->mY) >= 4 &&
                               work->mCutSoundDirection != CUT_SOUND_UP) {
                        PlaySoundEffect(0x43);
                        work->mCutSoundDirection = CUT_SOUND_UP;
                    }
                    work->mDragDistance = work->mDragDistance + moved;
                    work->mPrevTouchY = touch->mY;
                }
                if (work->mDragDistance >= work->mDistanceLimit) {
                    work->mDragDistance = 0;
                    work->mDistanceLimit = gCutParams->mDistancePerCut;
                    if (GetCooking()->mCookMode == 4) {
                        if (gCutParams->mUseRandomDistance != 0) {
                            stageRandom = GetRandomState();
                            stageRandom->mValue =
                                stageRandom->mMultiplier * stageRandom->mValue + stageRandom->mIncrement;
                            stageExtra =
                                gCutParams->mDistancePerCut * ((u16) (((stageRandom->mValue >> 0x10) * 2) >> 0x10) + 1);
                            work->mDistanceLimit = work->mDistanceLimit + stageExtra / 2;
                        }
                    } else if (gCutParams->mUseRandomDistance != 0) {
                        random = GetRandomState();
                        random->mValue = random->mMultiplier * random->mValue + random->mIncrement;
                        extra = gCutParams->mDistancePerCut * (u16) (((random->mValue >> 0x10) * 3) >> 0x10);
                        work->mDistanceLimit = work->mDistanceLimit + extra / 2;
                    }
                    CutSlice();
                    limit = gCutParams->mCutLimit;
                    cuts = work->mCutCount;
                    if (cuts >= limit) {
                        finished = 1;
                    } else {
                        work->mDragState = CUT_DRAG_DONE;
                        params = gCutParams;
                        work->mCutterPicture->mX =
                            params->mWidth / 2 + 0x4c - params->mSliceWidth * (work->mCutCount + 1);
                        work->mCutterShadowPicture->mX = work->mCutterPicture->mX + 4;
                        grip = gCutParams;
                        work->mGripPicture->mX = grip->mWidth / 2 + 0x68 - grip->mSliceWidth * (work->mCutCount + 1);
                    }
                }
            }
            if (work->mGripOffsetY > 0x10) {
                work->mGripOffsetY = 0x10;
            }
            if (work->mGripOffsetY < -0x10) {
                work->mGripOffsetY = -0x10;
            }
        } else {
            nudge = work->mNudgeY;
            if (nudge < 0) {
                work->mNudgeY = nudge + 1;
            }
            eased = work->mNudgeY;
            if (eased > 0) {
                work->mNudgeY = eased - 1;
            }
        }
    } else {
        state = work->mDragState;
        if (state == CUT_DRAG_DONE) {
            ShowYaji(work->mGripPicture->mX, 0x80, finished, finished);
        } else if (state == CUT_DRAG_ACTIVE) {
            SetYajiState(YAJI_STATE_BLINK_LATER);
        }
        work->mDragState = CUT_DRAG_IDLE;
        settle = work->mNudgeY;
        if (settle < 0) {
            work->mNudgeY = settle + 1;
        }
        settled = work->mNudgeY;
        if (settled > 0) {
            work->mNudgeY = settled - 1;
        }
    }
    work->mGripPicture->mY = work->mGripOffsetY + 0x80;
    offset = work->mNudgeY;
    work->mCutterPicture->mY = offset / 2 + 0x4c;
    work->mCutterShadowPicture->mY = work->mCutterPicture->mY + 4;
    work->mFoodPicture->mY = 0x54 - gCutParams->mHeight / 2 + work->mNudgeY;
    picture = gCutParams;
    if (picture->mSecondWidth != 0) {
        kind = gCutKind;
        if (kind == 1 || kind == 8) {
            work->mSecondFoodPicture->mY = work->mNudgeY + 0x56;
        } else {
            work->mSecondFoodPicture->mY = picture->mHeight / 2 + 0x54 + work->mNudgeY;
        }
    }
    second = gCutParams;
    if (second->mSecondWidth != 0) {
        work->mSecondFoodPicture->mHeight = second->mSecondHeight - work->mNudgeY;
        push = work->mNudgeY;
        if (push >= 0) {
            shade = (0x1f - push) & 0xff;
            SetPictureColor(work->mSecondFoodPicture, shade, shade, shade);
        }
    }
    if (finished != 1 && GetClockState() != CLOCK_TIME_UP) {
        return;
    }
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = CutWaitEnd;
}
