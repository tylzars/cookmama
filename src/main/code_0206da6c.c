#include "fixed_arctangent.h"
#include "main/code_0206da6c.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_0200af20.h"
#include "code_0200af30.h"
#include "power_management_commands.h"
#include "main/code_02000b44.h"
#include "main/code_0201803c.h"
#include "main/code_02018efc.h"
#include "main/code_02018d50.h"
#include "main/code_0201a04c.h"
#include "main/code_0201c9a8.h"
#include "main/code_0201e130.h"
#include "main/code_0201f48c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_02037b8c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206e6a4.h"
#include "registers.h"

void (*gStageMessageNextScene)();
struct PictureFiles gStageMessageFiles;
struct KeyState gKeys;
u16 gKeyHeldFrames[12];
s8 gMicSample;
struct Unk0202e6ac *gMicSampleBuffer;
s32 gMicWaitFrames;
PMSleepCallbackInfo gMicSleepCallbackInfo;
struct Unk02113978 gMicAutoParam;

void InitMic(void) {
    MIC_Init();
    PM_SetAmp(1);
    PM_SetAmpGain(2);
    gMicSampleBuffer = AllocMemory(0x80, 0, 0x20);
    gMicSleepCallbackInfo.mCallback = (PMSleepCallback) ResetMicWaitFrames;
    gMicSleepCallbackInfo.mArg = NULL;
    PM_AppendPostSleepCallback(&gMicSleepCallbackInfo);
}

void ResetMicWaitFrames(void) {
    gMicWaitFrames = 0;
}

void StartMicSampling(void) {
    gMicAutoParam.mUnk_00 = 2;
    gMicAutoParam.mUnk_04 = gMicSampleBuffer;
    gMicAutoParam.mUnk_08 = 0x80;
    gMicAutoParam.mUnk_0c = 0x105d;
    gMicAutoParam.mUnk_10 = TRUE;
    gMicAutoParam.mUnk_14 = 0;
    if (MIC_StartAutoSampling((MICAutoParam *) (&gMicAutoParam)) == 0) {
        return;
    }
    OS_Terminate();
}

void StopMicSampling(void) {
    if (MIC_StopAutoSampling() == 0) {
        return;
    }
    OS_Terminate();
}

void UpdateMicSample(void) {
    s32 frames;
    s8 *sample;

    frames = gMicWaitFrames;
    if (frames < 0x1e) {
        gMicWaitFrames = frames + 1;
        gMicSample = 0;
        return;
    }
    sample = MIC_GetLastSamplingAddress();
    if (!sample) {
        gMicSample = 0;
    } else {
        gMicSample = *sample;
    }
}

s32 GetMicSample(void) {
    return gMicSample;
}

void StartMicTask(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    StartMicSampling();
    task->mUnk_00 = UpdateMicSample;
    task->mUnk_14 = StopMicSampling;
}

void UpdateKeys(void) {
    gKeys.mDown = ((*(vu16 *) 0x4000130 | *(vu16 *) 0x27fffa8) ^ 0x2fff) & 0x2fff;
    UpdateKeyPressAndRepeat();
    gKeys.mPressedOrRepeat = gKeys.mRepeat & 0xf0;
    gKeys.mPressedOrRepeat = gKeys.mPressedOrRepeat | (u16) (gKeys.mPressed & 0x2f0f);
}

void UpdateKeyPressAndRepeat(void) {
    s32 bit;
    s32 mask;

    mask = 1;
    for (bit = 0; bit < 0xc; bit++) {
        if ((gKeys.mDown & mask) != 0) {
            gKeyHeldFrames[bit]++;
            if (gKeyHeldFrames[bit] == 1) {
                gKeys.mPressed |= mask;
                gKeys.mRepeat |= mask;
            } else {
                gKeys.mPressed &= ~mask;
                if (gKeyHeldFrames[bit] == 0x1e || gKeyHeldFrames[bit] == 0x32 || gKeyHeldFrames[bit] == 0x3c) {
                    gKeys.mRepeat |= mask;
                } else if (gKeyHeldFrames[bit] == 0x41) {
                    gKeys.mRepeat |= mask;
                    gKeyHeldFrames[bit] = 0x3c;
                } else {
                    gKeys.mRepeat &= ~mask;
                }
            }
        } else {
            gKeys.mPressed &= ~mask;
            gKeys.mRepeat &= ~mask;
            gKeyHeldFrames[bit] = 0;
        }
        mask <<= 1;
    }
}

s32 GetKeys(s32 index) {
    return ((u16 *) &gKeys)[index];
}

void StageMessageInit(void) {
    struct Unk02008cf8B *task;

    task = GetCurrentTask();
    gStageMessageNextScene = NULL;
    StageMessageInitDisplay();
    StageMessageLoad();
    AddTask(AdvanceFadeIn, 0xff01);
    AddTask(UpdateTouch, 5);
    AddTask(UpdateKeys, 5);
    AddCommonTasks(0);
    AddTask(StageMessageStart, 0x10);
    task->mUnk_00 = StageMessageUpdate;
    task->mUnk_14 = StageMessageExit;
    SetDisplaysOn(1);
}

void StageMessageUpdate(void) {
    struct Unk02008cf8B *task;
    void (*next)();

    task = GetCurrentTask();
    next = gStageMessageNextScene;
    if (next != NULL) {
        task->mUnk_1c = next;
        task->mUnk_00 = FadeOutToNextScene;
        gStageMessageNextScene = NULL;
    }
}

void StageMessageExit(void) {
    FreeAllPictures();
    StageMessageRelease();
}

s32 StageMessageInitDisplay(void) {
    ResetDisplayAndVramPools();
    InitDisplayAndVramPools();
    *(volatile s32 *) 0x4000000 = (*(volatile s32 *) 0x4000000 & ~0x1f00) | 0x1100;
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    ((vu16 *) HW_BG_PLTT)[0] = 0xffff;
    ((vu16 *) HW_DB_BG_PLTT)[0] = 0xffff;
    return 0x5000400;
}

void StageMessageLoad(void) {
    struct PictureFileNames names = {
        {0, 0, "data/yama/sp/MG_mess00*.NCBR", "data/yama/sp/MG_mess000.NCER", 0, "data/yama/sp/MG_mess000.NCLR"}};

    LoadPictureFiles(&names, &gStageMessageFiles);
}

void StageMessageRelease(void) {
    ReleasePictureFiles(&gStageMessageFiles);
}

void StageMessageStart(void) {
    void (**handler)();

    handler = GetCurrentTask();
    StageMessageCreatePictures();
    *handler = StageMessageWaitFadeIn;
}

void StageMessageCreatePictures(void) {
    struct StageMessageWork *work;
    struct CookingState *scene;

    work = GetCurrentTask();
    scene = GetCooking();
    work->mCell0Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles, 0, -1, PICTURE_SCALED);
    work->mCell0Picture->mX = 0x80;
    work->mCell0Picture->mY = 0x60;
    work->mCell0Picture->mScaleX = 0;
    work->mCell0Picture->mScaleY = 0;
    work->mRemainingPicture =
        CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles,
                      scene->mStage.mStageCount + 2 - scene->mStage.mStageIndex, -1, PICTURE_SCALED);
    work->mRemainingPicture->mX = 0x80;
    work->mRemainingPicture->mY = 0x60;
    work->mRemainingPicture->mScaleX = 0;
    work->mRemainingPicture->mScaleY = 0;
    work->mCell1Picture = CreatePicture(PICTURE_KIND_3D_CELL, &gStageMessageFiles, 1, -1, PICTURE_SCALED);
    work->mCell1Picture->mX = 0x80;
    work->mCell1Picture->mY = 0x60;
    work->mCell1Picture->mScaleX = 0;
    work->mCell1Picture->mScaleY = 0;
}

void StageMessageWaitFadeIn(void) {
    void (**handler)();

    handler = GetCurrentTask();
    if (IsFadingIn() == 0) {
        *handler = StageMessagePopIn;
    }
}

void StageMessagePopIn(void) {
    struct StageMessageWork *work;
    u16 scale;
    s32 frame;
    s32 shrink;
    s32 grow;
    struct Picture *cell1;
    struct Picture *remaining;
    struct Picture *cell0;

    work = GetCurrentTask();
    scale = 0x1000;
    work->mStateFrames = work->mStateFrames + 1;
    frame = work->mStateFrames;
    if (frame <= 9) {
        grow = frame * 0x1800;
        scale = grow / 9;
    } else if (frame <= 0xc) {
        shrink = frame - 9 << 0xb;
        scale = 0x1800 - shrink / 3;
    }
    work->mCell1Picture->mScaleY = scale;
    cell1 = work->mCell1Picture;
    cell1->mScaleX = cell1->mScaleY;
    work->mRemainingPicture->mScaleY = work->mCell1Picture->mScaleX;
    remaining = work->mRemainingPicture;
    remaining->mScaleX = remaining->mScaleY;
    work->mCell0Picture->mScaleY = work->mRemainingPicture->mScaleX;
    cell0 = work->mCell0Picture;
    cell0->mScaleX = cell0->mScaleY;
    if (work->mStateFrames != 0x3c) {
        return;
    }
    gStageMessageNextScene = GetCooking()->mStepInfo->mSceneFunc;
    work->mRemoveRequested = TRUE;
}

// Yaji: the MG_yaji00 pictures, up to ten shown in numbered slots.
void LoadYaji(void) {
    struct PictureFileNames names = {{0, 0, "data/com/obj/MG_yaji00.NCBR", "data/com/obj/MG_yaji00.NCER",
                                      "data/com/obj/MG_yaji00.NANR", "data/com/obj/MG_yaji00.NCLR"}};

    LoadPictureFiles(&names, gYajiFiles);
    CreateFirstYaji(gYajiFiles);
    gYajiTasks[0]->mExitCallback = FirstYajiExit;
}

void CreateFirstYaji(void *files) {
    CreateYaji(files, 0);
}

void CreateSharedYaji(s32 slot) {
    CreateYaji(gYajiFiles, slot);
}

void CreateYaji(void *files, s32 slot) {
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (gYajiTasks[slot]) {
        return;
    }
    ((struct Unk0206de84Z **) gYajiTasks)[slot] = (struct Unk0206de84Z *) AddTask(UpdateYaji, 0x12);
    ((struct Unk0206de84Z **) gYajiTasks)[slot]->mUnk_1c = files;
    ((struct Unk0206de84Z **) gYajiTasks)[slot]->mUnk_24 = 0;
    ((struct Unk0206de84Z **) gYajiTasks)[slot]->mUnk_2c = slot;
    ((struct Unk0206de84Z **) gYajiTasks)[slot]->mUnk_14 = YajiExit;
}

void ShowYaji(s32 x, s32 y, s32 cell, s32 anim) {
    ShowYajiEx(x, y, cell, anim, 0);
}

// A negative cell shows the yaji and starts its blinking later.
void ShowYajiEx(s32 x, s32 y, s32 cell, s32 anim, s32 slot) {
    s32 delayed;

    delayed = 0;
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (!gYajiTasks[slot]) {
        return;
    }
    FreePictureAndClearPointer(&gYajiTasks[slot]->mPicture);
    if (cell < 0) {
        cell *= -1;
        delayed = 1;
    }
    gYajiTasks[slot]->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gYajiTasks[slot]->mFiles, cell, anim, 0);
    gYajiTasks[slot]->mPicture->mX = x;
    gYajiTasks[slot]->mPicture->mY = y;
    gYajiTasks[slot]->mPicture->mPriority = 0xa;
    gYajiTasks[slot]->mPicture->mAlpha = 0;
    gYajiTasks[slot]->mState = delayed == 1 ? -1 : 1;
}

void ShowYajiAnim0(s32 x, s32 y) {
    ShowYajiAnim0Ex(x, y, 0);
}

void ShowYajiAnim0Ex(s32 x, s32 y, s32 slot) {
    ShowYajiAnimEx(x, y, 0, slot);
}

void ShowYajiAnim8(s32 x, s32 y) {
    ShowYajiAnim8Ex(x, y, 0);
}

void ShowYajiAnim8Ex(s32 x, s32 y, s32 slot) {
    ShowYajiAnimEx(x, y, 8, slot);
}

void ShowYajiAnimEx(s32 x, s32 y, s32 anim, s32 slot) {
    if (slot >= 0xa) {
        OS_Terminate();
    }
    if (!gYajiTasks[slot]) {
        return;
    }
    FreePictureAndClearPointer(&gYajiTasks[slot]->mPicture);
    gYajiTasks[slot]->mPicture = CreatePicture(PICTURE_KIND_3D_CELL, gYajiTasks[slot]->mFiles, 0, anim, 0);
    gYajiTasks[slot]->mPicture->mX = x;
    gYajiTasks[slot]->mPicture->mY = y;
    gYajiTasks[slot]->mPicture->mPriority = 0xa;
    gYajiTasks[slot]->mState = 8;
}

void SetYajiState(s32 state) {
    SetYajiStateEx(state, 0);
}

void SetYajiStateEx(s32 state, s32 slot) {
    struct Unk0206dbb0Z *yaji;
    s32 current;
    s32 size1;
    s32 size3;
    s32 size5;
    s32 size;

    if (slot >= 0xa) {
        OS_Terminate();
    }
    yaji = ((struct Unk0206dbb0Z **) gYajiTasks)[slot];
    if (!yaji) {
        return;
    }
    current = yaji->mUnk_24;
    if (current == 0) {
        return;
    }
    if (current == 7 || current < 0) {
        size1 = state < 0 ? -state : state;
        if (size1 == 1) {
            return;
        }
        size3 = state < 0 ? -state : state;
        if (size3 == 3) {
            return;
        }
        size5 = state < 0 ? -state : state;
        if (size5 == 5) {
            return;
        }
    }
    size = state < 0 ? -state : state;
    if (current != size) {
        yaji->mUnk_28 = 0;
        ((struct Unk0206dbb0Z **) gYajiTasks)[slot]->mUnk_24 = state;
    }
}

void UpdateYaji(void) {
    struct Unk0206da6cY *work;

    work = GetCurrentTask();
    if (work->mUnk_24 != YAJI_STATE_BLINKING) {
        if (work->mUnk_24 == YAJI_STATE_HIDE2 || work->mUnk_24 == YAJI_STATE_HIDE4 ||
            work->mUnk_24 == YAJI_STATE_HIDE6) {
            work->mUnk_20->mAlpha = 0;
            work->mUnk_24 = YAJI_STATE_HIDDEN;
        } else if (work->mUnk_24 == YAJI_STATE_START_BLINK) {
            work->mUnk_24 = YAJI_STATE_BLINKING;
        } else if (work->mUnk_24 == YAJI_STATE_SHOW) {
            work->mUnk_20->mAlpha = 0x1f;
            work->mUnk_24 = YAJI_STATE_SHOWN;
        } else if (work->mUnk_24 == YAJI_STATE_RESTART) {
            SetPictureAnim(work->mUnk_20, 8);
            work->mUnk_20->mAlpha = 0x1f;
            work->mUnk_24 = YAJI_STATE_SHOWN;
        } else if (work->mUnk_24 < 0) {
            if (GetClockState() != CLOCK_STOPPED) {
                work->mUnk_28++;
                if (work->mUnk_28 >= 0xb4) {
                    work->mUnk_28 = 0;
                    work->mUnk_24 = -work->mUnk_24;
                }
                return;
            }
        }
    } else {
        work->mUnk_28++;
        if (work->mUnk_28 >= 0x20) {
            work->mUnk_28 = 0;
        }
        work->mUnk_20->mAlpha = FX_SinIdx((work->mUnk_28 << 0xf) / 32) * 0x1f / 0x1000;
    }
}
