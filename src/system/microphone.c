#include "system/microphone.h"
#include "fixed_arctangent.h"
#include "widgets/yaji.h"
#include "system/keys.h"
#include "cooking/stage_message.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "microphone_last_sample_address.h"
#include "microphone_init_and_sampling.h"
#include "power_management_commands.h"
#include "system/task_and_memory_block.h"
#include "menu/step_select.h"
#include "graphics/picture.h"
#include "graphics/shapes_display_and_picture_setup.h"
#include "graphics/shape_drawing.h"
#include "system/text_lines_files_and_fades.h"
#include "system/sound_renderers_memory_and_picture_loading.h"
#include "system/sound_playback.h"
#include "system/game_init_scene_change_and_save_data.h"
#include "system/changed_save_write_and_language.h"
#include "system/task_list_save_and_start_up.h"
#include "widgets/clock_bubble_and_picture_helpers.h"
#include "widgets/piece_counter.h"
#include "widgets/button.h"
#include "system/touch.h"
#include "steps/cut.h"
#include "system/random_font_files_and_number_text.h"
#include "graphics/vram_pool.h"
#include "registers.h"

s8 gMicSample;
s32 gMicWaitFrames;
struct MemoryBlock *gMicSampleBuffer;
PMSleepCallbackInfo gMicSleepCallbackInfo;
struct MicParamView gMicAutoParam;

void InitMic(void) {
    MIC_Init();
    PM_SetAmp(1);
    PM_SetAmpGain(2);
    gMicSampleBuffer = AllocMemory(0x80, 0, 0x20);
    gMicSleepCallbackInfo.mCallback = ResetMicWaitFrames;
    gMicSleepCallbackInfo.mArg = NULL;
    PM_AppendPostSleepCallback(&gMicSleepCallbackInfo);
}

void ResetMicWaitFrames(void *arg) {
    gMicWaitFrames = 0;
}

void StartMicSampling(void) {
    gMicAutoParam.mType = MICROPHONE_SAMPLE_SIGNED_8BIT;
    gMicAutoParam.mBuffer = gMicSampleBuffer;
    gMicAutoParam.mSize = 0x80;
    gMicAutoParam.mRate = 0x105d;
    gMicAutoParam.mLoopEnable = TRUE;
    gMicAutoParam.mFullCallback = NULL;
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
    struct SceneTask *task;

    task = GetCurrentTask();
    StartMicSampling();
    task->mUpdateCallback = UpdateMicSample;
    task->mExitCallback = StopMicSampling;
}
