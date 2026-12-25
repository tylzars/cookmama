#pragma once

#include "registers.h"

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

typedef void (*PMCallback)(u32 result, void *arg);

typedef void (*PMSleepCallback)(void *arg);

typedef struct PMSleepCallbackInfo {
    /* 00 */ PMSleepCallback mCallback;
    /* 04 */ void *mArg;
    /* 08 */ struct PMSleepCallbackInfo *mNext;
} PMSleepCallbackInfo;

void PMi_ExecuteList(PMSleepCallbackInfo *list);
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info);
BOOL PM_GetLCDPower(void);
BOOL PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync);
