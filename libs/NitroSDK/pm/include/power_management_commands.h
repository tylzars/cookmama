#pragma once

#include "types.h"
#include "registers.h"
#include "console_type_detection.h"
#include "thread_scheduler.h"

#define PM_PXI_TAG 8
#define PM_SHARED_FRAME_COUNT ((vu32 *) 0x027ffc3c)
#define PM_SHARED_WORD_C40 ((vu16 *) 0x027ffc40)
#define PM_IRQ_ALL 0x3fffff
#define PM_IRQ_VCOUNT 0x8
#define PM_IRQ_FIFO_RECV 0x40000
#define PM_IRQ_BIT20 0x100000
#define PM_RETRY_WAIT 0xa3a47
#define FRAME_CALLBACK_PREPARE 0
#define FRAME_CALLBACK_FINISH 1
#define FRAME_CALLBACK_AFTER_WAIT 2
#define FRAME_CALLBACK_FRAME_END 3
#define KEY_STREAM_SEEK_START 0
#define KEY_STREAM_SEEK_CURRENT 1
#define KEY_STREAM_SEEK_HIGHEST_WRITTEN 2
#define DOG_CAMERA_MODE3_HOLD 0
#define DOG_CAMERA_MODE3_ITEM 1
#define DOG_CAMERA_MODE3_DOGS 2
#define DISPLAY_BG0_DEFAULT_PRIORITY 0
#define DISPLAY_BG1_DEFAULT_PRIORITY 1
#define DISPLAY_BG23_DEFAULT_PRIORITY 2
#define BG23_MODE_TEXT 1
#define BG23_MODE_AFFINE 2
#define BG23_MODE_AFFINE_NO_CHAR_BASE 3
#define BG23_MODE_256_BMP 4
#define BG23_MODE_DC_BMP 5
#define BG23_MODE_NONE 6
#define BRIGHTNESS_FADE_FADED 0
#define BRIGHTNESS_FADE_TO_CLEAR 1
#define BRIGHTNESS_FADE_CLEAR 2
#define BRIGHTNESS_FADE_TO_FADED 3
#define BRIGHTNESS_LEVEL_CLEAR 0
#define BRIGHTNESS_LEVEL_FADED 0x10
#define DISPLAY_3D_CLEAR_COLOR 0x5000
#define INPUT_REPEAT_DELAY_FRAMES 0x14
#define INPUT_REPEAT_INTERVAL_FRAMES 8
#define HEAP_GROUP_TAG_COUNT 8
#define EASE_ONE 0x1000
#define EASE_HALF 0x800
#define OAM_BUFFER_CLEAR_VALUE 0xc0
#define CIRCLE_WIPE_LINE_COUNT 0xc0
#define CIRCLE_WIPE_MAX_RADIUS 0xff000
#define VRAM_TRANSFER_TASK_COUNT 0x30
#define DOG_EMITTER_SLOT_COUNT 7
#define HEAP_CALL_NO_OVERLAY -1
// Values of the sw argument of the power and backlight commands.
#define POWER_SWITCH_ARG_OFF 0
#define POWER_SWITCH_ARG_ON 1

typedef void (*PMCallback)(u32 result, void *arg);

typedef void (*PMSleepCallback)(void *arg);

typedef struct PMSleepCallbackInfo {
    /* 00 */ PMSleepCallback mCallback;
    /* 04 */ void *mArg;
    /* 08 */ struct PMSleepCallbackInfo *mNext;
} PMSleepCallbackInfo;

// Values of the status argument of PMi_SetLEDAsync.
enum {
    LED_STATUS_ARG_ON = 1,
    LED_STATUS_ARG_SECOND,
    LED_STATUS_ARG_THIRD,
};

// Utility commands PMi_SetLEDAsync sends.
enum {
    LED_COMMAND_ON = 1,
    LED_COMMAND_FOR_THIRD_STATUS,
    LED_COMMAND_FOR_SECOND_STATUS,
};

typedef struct PMiWork {
    // Nonzero while a command is in flight.
    /* 00 */ volatile s32 mLock;
    // Called once with the reply result when the command finishes; 0 when there is none.
    /* 04 */ PMCallback mCallback;
    // Second argument of mCallback.
    /* 08 */ void *mCallbackArg;
    // Where the reply byte of the get-LED-pattern command (0x67) is stored.
    /* 0c */ u32 *mWork;
} PMiWork;

// One per register number 0 to 3: where a register read puts the reply byte.
typedef struct PMData16 {
    // Cleared when a read is requested and set to 1 when its reply arrives; nothing reads it.
    /* 00 */ u16 mFlag;
    /* 02 */ u8 mUnk_02[2];
    // Where the reply byte is stored; 0 when the caller gave none.
    /* 04 */ u16 *mBuffer;
} PMData16;

extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern u32 PMi_LCDCount;
extern PMData16 PMi_RegisterBuffer[5];
extern volatile s32 PMi_SleepEndFlag;
extern volatile s32 PMi_SyncFlag;
extern PMiWork PMi_Work;
extern u16 data_020c4c0c;
extern OSMutex data_020c4c34;

void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info);
void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info);
void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info);
void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info);
void PMi_ExecuteList(PMSleepCallbackInfo *list);
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
BOOL PM_GetLCDPower(void);
BOOL PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync);
void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern);
void PMi_SendPxiData(u32 data);
u32 PM_GetBackLight(u32 *top, u32 *bottom);
u32 PM_SetAmpGain(u32 gain);
u32 PM_SetAmp(u32 status);
u32 PM_ForceToPowerOff(void);
u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg);
u32 PM_SetBackLight(u32 target, u32 powerSwitch);
u32 PM_SetBackLightAsync(u32 target, u32 sw, PMCallback callback, void *arg);
u32 PMi_SetLED(u32 status);
u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg);
u32 PMi_WriteRegister(u16 registerAddr, u16 data);
u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg);
u32 PMi_ReadRegister(u16 registerAddr, u16 *buffer);
u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg);
u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg);
s32 PMi_SendSleepStart(u32 trigger, u16 keyIntrData);
void PMi_CommonCallback(s32 tag, s32 data, s32 err, s32 unused);
void PM_Init(void);
void PMi_CallCallbackAndUnlock(u32 result);
void PMi_DummyCallback(u32 result, void *arg);
void PMi_WaitBusy(void);
BOOL PMi_Lock(void);

static inline u32 ReadVblankCount(void) {
    return SYSTEM_WORK_PTR->mVblankCount;
}
