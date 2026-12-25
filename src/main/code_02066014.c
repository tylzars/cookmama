#include "main/code_02066014.h"
#include "code_020015b0.h"
#include "main/code_02000b44.h"
#include "main/code_020187d8.h"
#include "main/code_020194b8.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c078.h"
#include "main/code_0201c690.h"
#include "main/code_0201d884.h"
#include "main/code_02020080.h"
#include "main/code_02020d60.h"
#include "main/code_02027e0c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_020552c0.h"
#include "main/code_0205d8ec.h"
#include "main/code_020654ec.h"
#include "main/code_0206ce88.h"
#include "main/code_0206da6c.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*gSpringRollNextScene)();

void (*gSpringRollStateFuncs[9])(void) = {
    AdvanceSpringRollPlaceWrap, AdvanceSpringRollAddFilling, AdvanceSpringRollFoldRight,
    AdvanceSpringRollFoldTop,   AdvanceSpringRollFoldBottom, AdvanceSpringRollDrawLine,
    AdvanceSpringRollFoldOver,  AdvanceSpringRollSlideOut,   NopSpringRollState};
struct PictureFiles gSpringRollKsp02Files;
struct PictureFiles gSpringRollFontFiles;

s32 SpringRollLoadScreen(void) {
    s32 power;
    struct BackgroundFileNames background = {
        {3, "data/com/bg/MG_bg02_a00a.NCGR", "data/com/bg/MG_bg02_a00a.NCLR", "data/com/bg/MG_bg02_a00a.NSCR"},
        0,
        0,
        1};

    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    LoadBackground(&background, NULL);
    LoadCookUBackgrounds();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1900;
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 9, 0, 0);
    power = reg_GX_POWCNT & ~0x8000;
    reg_GX_POWCNT = power;
    return power;
}

void SpringRollLoad(void) {
    struct PictureFileNames names[2] = {
        {{0, 0, "data/yama/sp/MG047_sp00.NCBR", "data/yama/sp/MG047_sp00.NCER", "data/yama/sp/MG047_sp00.NANR",
          "data/yama/sp/MG047_sp00.NCLR"}},
        {{0, 0, "data/com/obj/MG_a_ksp02.NCBR", "data/com/obj/MG_a_ksp02.NCER", 0, "data/com/obj/MG_a_ksp02.NCLR"}},
    };

    LoadPictureFiles(&names[0], &gSpringRollSp00Files);
    LoadPictureFiles(&names[1], &gSpringRollKsp02Files);
    CreateCookUPictures(0);
    LoadYaji();
    LoadFontFiles(FONT_SCREEN_SUB, &gSpringRollFontFiles);
}

void SpringRollRelease(void) {
    s32 i;
    struct PictureFiles *files;

    files = &gSpringRollSp00Files;
    i = 0;
    do {
        ReleasePictureFiles(files);
        i++;
        files++;
    } while (i < 3);
}

void SpringRollStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    PrintStepTitle(&gSpringRollFontFiles);
    AddTask(InitClock, 0x15);
    SetClockFrameCount(0x834);
    ShowPieceCounter(0x2f, 5);
    SpringRollCreatePictures();
    *updateCallback = SpringRollWaitStart;
}

void SpringRollCreatePictures(void) {
    struct Unk02066a10X *work;
    struct Picture *fillingSource;
    s32 count;
    s32 x;
    s32 anim;
    struct Picture *backPicture;
    s32 i;

    work = GetCurrentTask();
    fillingSource = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollSp00Files, 1, -1, 0);
    count = 0;
    x = 0x40;
    fillingSource->mX = x;
    fillingSource->mY = 0x30;
    fillingSource->mPriority = 0x1e;
    anim = -1;
    do {
        backPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollKsp02Files, 2, anim, 0);
        backPicture->mX = x;
        backPicture->mY = 0x30;
        count++;
        backPicture->mPriority = 0x28;
        x += 0x80;
    } while (count < 2);
    work->mWrapPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollSp00Files, 0, -1, 0);
    work->mWrapPicture->mX = 0x88;
    work->mWrapPicture->mY = 0x88;
    work->mWrapPicture->mPriority = 0x16;
    work->mWrapPicture->mAlpha = 0;
    work->mFillingPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollSp00Files, 4, -1, 0);
    work->mFillingPicture->mX = 0x88;
    work->mFillingPicture->mY = 0x88;
    i = 0;
    work->mFillingPicture->mPriority = 0x14;
    work->mFillingPicture->mAlpha = i;
    do {
        work->mWrapTasks[i] = AddTask(SpringRollWrapInit, 0x10);
        work->mWrapTasks[i]->mUnk_20 = (struct Unk0206c5e8W *) i;
        i++;
    } while (i < 5);
}

void SpringRollWaitStart(void) {
    void (**updateCallback)();

    updateCallback = GetCurrentTask();
    if (IsIntroPlaying() != 0) {
        return;
    }
    SetClockState(CLOCK_RUNNING);
    *updateCallback = SpringRollPlay;
}

void SpringRollPlay(void) {
    struct SpringRollWork *work;

    work = GetCurrentTask();
    gSpringRollStateFuncs[work->mState]();
    if (work->mState == 7) {
        return;
    }
    if (work->mStep == 2) {
        return;
    }
    if (GetClockState() != CLOCK_TIME_UP && work->mDoneCount != 5) {
        return;
    }
    work->mStateFrames = 0;
    SetClockState(CLOCK_STOPPED);
    work->mUpdateCallback = SpringRollWaitEnd;
}

void SpringRollWaitEnd(void) {
    struct Unk020668f4Z *work;
    s32 doneCount;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        doneCount = work->mDoneCount;
        if (doneCount == 5) {
            RecordStepResult(0);
        } else if (doneCount >= 4) {
            RecordStepResult(1);
        } else {
            RecordStepResult(2);
        }
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (GetStepStatus() == 3) {
        gSpringRollNextScene = AdvanceCooking;
        work->mRemoveRequested = TRUE;
    }
}

void SpringRollWrapInit(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    work->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, &gSpringRollSp00Files, 0, -1, 0);
    work->mPicture->mX = (work->mIndex << 1) + 0xc0;
    work->mPicture->mY = 0x30;
    work->mPicture->mPriority = work->mIndex + 0x1e;
    work->mUpdateCallback = AdvanceSpringRollWrap;
}

void AdvanceSpringRollWrap(void) {
    struct StuffCabbageLeafWork *work;

    work = GetCurrentTask();
    if (work->mHideRequested == TRUE) {
        work->mPicture->mAlpha = 0;
        work->mHideRequested = FALSE;
    }
}

void AdvanceSpringRollPlaceWrap(void) {
    struct Unk020667c8X *work;

    work = GetCurrentTask();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0xc0, 0x30);
        work->mStateFrames = 1;
    }
    if (IsPicturePressed(work->mWrapTasks[work->mDoneCount]->mPicture, 0) == 0) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mWrapTasks[work->mDoneCount]->mHideRequested = TRUE;
    work->mWrapPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollAddFilling(void) {
    struct Unk020666f8Y *work;
    struct TouchPoint *touch;
    s32 touchY;
    struct Rect touchRect;
    struct Unk020666f8W fillingRect;

    work = GetCurrentTask();
    touch = GetPressedTouch();
    if (work->mStateFrames == 0) {
        ShowYajiAnim0(0x40, 0x30);
        work->mStateFrames = 1;
    }
    if (touch->mPressed != 1) {
        return;
    }
    touchRect.mRight = touch->mX;
    touchRect.mLeft = touchRect.mRight;
    touchRect.mBottom = touch->mY;
    touchY = touchRect.mBottom;
    fillingRect.mLeft = 0x18;
    fillingRect.mRight = 0x68;
    touchRect.mTop = touchY;
    fillingRect.mTop = 8;
    fillingRect.mBottom = 0x58;
    if (DoRectsOverlap(&touchRect, (struct Rect *) (&fillingRect)) != TRUE) {
        return;
    }
    PlaySoundEffect(0xb);
    work->mStateFrames = 0;
    work->mFillingPicture->mAlpha = 0x1f;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldRight(void) {
    struct Unk02066550Z *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchX;
    u32 touchY;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0xa0, 0x88, 2, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0xb0) {
            return;
        }
        if (startX > 0xc0) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x70) {
            return;
        }
        if (startY > 0xa0) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mPrevTouchX = touch->mX;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX > work->mPrevTouchX) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY >= 0x70 && touchY <= 0xa0) {
            if (touchX <= 0x88) {
                SetPictureAnim(work->mWrapPicture, 0);
                SetPictureAnim(work->mFillingPicture, 1);
                PlaySoundEffect(0x21);
                work->mStep = 2;
            }
            work->mPrevTouchX = touch->mX;
            return;
        }
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldTop(void) {
    struct Unk02066218Z *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x84, 0x70, 1, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x6c) {
            return;
        }
        if (startX > 0x9c) {
            return;
        }
        startY = touch->mY;
        if (startY > 0x60) {
            return;
        }
        if (startY < 0x50) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY < work->mPrevTouchY) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x6c && touchX <= 0x9c) {
            if (touchY >= 0x88) {
                SetPictureAnim(work->mWrapPicture, 2);
                PlaySoundEffect(0x21);
                work->mStep = 2;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollFoldBottom(void) {
    struct Unk02066218Z *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    u32 touchY;
    u32 touchX;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x84, 0xa0, 0, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x6c) {
            return;
        }
        if (startX > 0x9c) {
            return;
        }
        startY = touch->mY;
        if (startY < 0xb0) {
            return;
        }
        if (startY > 0xc0) {
            return;
        }
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchY = touch->mY;
        if (touchY > work->mPrevTouchY) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
            return;
        }
        touchX = touch->mX;
        if (touchX >= 0x6c && touchX <= 0x9c) {
            if (touchY <= 0x88) {
                SetPictureAnim(work->mWrapPicture, 3);
                PlaySoundEffect(0x21);
                work->mStep = 2;
            }
            work->mPrevTouchY = touch->mY;
            return;
        }
        work->mStep = 0;
        SetYajiState(YAJI_STATE_START_BLINK);
        return;
    }
    if (IsPictureAnimFinished(work->mWrapPicture) == 0) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mState = work->mState + 1;
}

void AdvanceSpringRollDrawLine(void) {
    struct Unk02066014Z *work;
    struct TouchState *touch;
    s32 step;
    u32 startX;
    u32 startY;
    struct Unk02066014X *startMark;
    u32 touchY;
    u32 touchX;
    s32 offset;
    struct Unk02066014X *mark;

    work = GetCurrentTask();
    touch = GetTouch();
    if (work->mStateFrames == 0) {
        ShowYaji(0x70, 0x88, 1, -1);
        work->mStateFrames = 1;
    }
    step = work->mStep;
    if (step == 0) {
        if (touch->mTouch != 1) {
            return;
        }
        startX = touch->mX;
        if (startX < 0x58) {
            return;
        }
        if (startX > 0x88) {
            return;
        }
        startY = touch->mY;
        if (startY < 0x68) {
            return;
        }
        if (startY > 0x78) {
            return;
        }
        PlaySoundEffect(0x1c);
        startMark = (struct Unk02066014X *) AddTask(SpringRollTrailInit, 0x10);
        startMark->mX = 0x70;
        startMark->mY = touch->mY + 8;
        SetYajiState(YAJI_STATE_HIDE2);
        work->mStep = 1;
        work->mPrevTouchY = touch->mY;
        return;
    }
    if (step == 1) {
        if (touch->mTouch != 1) {
            work->mStep = 0;
            SetYajiState(YAJI_STATE_START_BLINK);
        } else {
            touchY = touch->mY;
            if (touchY < work->mPrevTouchY) {
                work->mStep = 0;
                SetYajiState(YAJI_STATE_START_BLINK);
            } else {
                touchX = touch->mX;
                if (touchX >= 0x58 && touchX <= 0x88) {
                    if (touchY >= 0xa0) {
                        work->mStep = 2;
                    }
                    if (touch->mY - work->mPrevTouchY >= 1) {
                        for (offset = 0;; offset += 2) {
                            if (touch->mY - offset <= work->mPrevTouchY) {
                                break;
                            }
                            mark = (struct Unk02066014X *) AddTask(SpringRollTrailInit, 0x10);
                            mark->mX = 0x70;
                            mark->mY = touch->mY - offset + 8;
                            if (mark->mY > 0xa0) {
                                mark->mY = 0xa0;
                            }
                        }
                    }
                    work->mPrevTouchY = touch->mY;
                } else {
                    work->mStep = 0;
                    SetYajiState(YAJI_STATE_START_BLINK);
                }
            }
        }
        if (work->mStep == 1) {
            return;
        }
        StopSound(0x1c);
        return;
    }
    work->mStateFrames = work->mStateFrames + 1;
    if (work->mStateFrames <= 0x20) {
        return;
    }
    work->mStateFrames = 0;
    work->mStep = 0;
    work->mState = work->mState + 1;
}
