#include "main/code_0206e510.h"
#include "fixed_arctangent.h"
#include "main/code_0206da04.h"
#include "main/code_0206e37c.h"
#include "main/code_0206df94.h"
#include "code_02006440.h"
#include "code_020084c8.h"
#include "code_0200af20.h"
#include "code_0200af30.h"
#include "power_management_commands.h"
#include "main/code_02000b44.h"
#include "main/code_0201a04c.h"
#include "main/code_0202ae20.h"
#include "main/code_0202bb04.h"
#include "main/code_0202c648.h"
#include "main/code_0202dfd8.h"
#include "main/code_0202ec14.h"
#include "main/code_0203773c.h"
#include "main/code_0206ce88.h"
#include "main/code_0206d580.h"
#include "main/code_0206e6a4.h"
#include "main/code_0206ed6c.h"
#include "main/code_0206e94c.h"
#include "main/code_0206eaec.h"
#include "registers.h"

s8 gMicSample;
s32 gMicWaitFrames;
struct Unk0202e6ac *gMicSampleBuffer;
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
    struct Unk0202f834Z *task;

    task = GetCurrentTask();
    StartMicSampling();
    task->mUpdateCallback = UpdateMicSample;
    task->mExitCallback = StopMicSampling;
}
