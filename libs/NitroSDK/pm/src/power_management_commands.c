#include "power_management_commands.h"
#include "thread_scheduler.h"
#include "card_request_and_task_thread.h"
#include "thread_mutex.h"
#include "reset_owner_info_and_mac_address.h"
#include "arm_fifo_init.h"
#include "arm_fifo_messaging.h"
#include "interrupt_handlers_and_enable_mask.h"
#include "cartridge_access_and_detection.h"
#include "console_type_detection.h"

BOOL PMi_Lock(void) {
    u32 enabled = OS_DisableInterrupts();

    if (PMi_Work.mLock != 0) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    PMi_Work.mLock = 1;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

void PMi_WaitBusy(void) {
    volatile s32 *lock = &PMi_Work.mLock;

    while (*lock != 0) {
    }
}

void PMi_DummyCallback(u32 result, void *arg) {
    *(u32 *) arg = result;
}

void PMi_CallCallbackAndUnlock(u32 result) {
    PMCallback cb;
    void *arg;
    s32 lock;
    lock = (&PMi_Work)->mLock;
    cb = (&PMi_Work)->mCallback;
    arg = (&PMi_Work)->mCallbackArg;
    if (lock != 0) {
        (&PMi_Work)->mLock = 0;
    }
    if (cb == NULL) {
        return;
    }
    (&PMi_Work)->mCallback = NULL;
    cb(result, arg);
}

PMSleepCallbackInfo *PMi_PreSleepCallbackList;

volatile s32 PMi_SleepEndFlag;
OSMutex data_020c4c34;
u16 data_020c4c0c;
PMiWork PMi_Work;

volatile s32 PMi_SyncFlag;
PMSleepCallbackInfo *PMi_PostSleepCallbackList;

void PM_Init(void) {
    s32 slotIndex;

    if (data_020c4c0c != 0) {
        return;
    }
    data_020c4c0c = TRUE;
    PMi_Work.mLock = 0;
    PMi_Work.mCallback = NULL;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
        PMi_RegisterBuffer[slotIndex].mFlag = 0;
    }
    OS_InitMutex(&data_020c4c34);
    PMi_LCDCount = *PM_SHARED_FRAME_COUNT;
}

void PMi_CommonCallback(s32 tag, s32 data, s32 err, s32 unused) {
    u16 pxiCommand;
    u16 reply;
    u32 *work;
    s32 slotIndex;
    u16 *buffer;
    u16 value;

    if (err != 0) {
        PMi_CallCallbackAndUnlock(2);
        return;
    }
    pxiCommand = (data & 0x7f00) >> 8;
    reply = data & 0xff;
    if (pxiCommand >= 0x70 && pxiCommand <= 0x74) {
        slotIndex = pxiCommand - 0x70;
        buffer = PMi_RegisterBuffer[slotIndex].mBuffer;
        value = reply & 0xff;
        if (buffer) {
            *buffer = value;
        }
        PMi_RegisterBuffer[slotIndex].mFlag = 1;
        reply = 0;
    } else if (pxiCommand == 0x60) {
        PMi_SyncFlag = TRUE;
    } else if (pxiCommand == 0x62) {
        PMi_SleepEndFlag = TRUE;
    } else if (pxiCommand == 0x67) {
        work = PMi_Work.mWork;
        if (work) {
            *work = reply;
        }
        reply = 0;
    }
    PMi_CallCallbackAndUnlock(reply);
}

s32 PMi_SendSleepStart(u32 trigger, u16 keyIntrData) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_SyncFlag = FALSE;
    PMi_SendPxiData(0x03006000);
    while (PMi_SyncFlag == 0) {
    }
    PMi_SyncFlag = FALSE;
    PMi_SleepEndFlag = FALSE;
    PMi_SetLCDPower(0, 2, FALSE, FALSE);
    PMi_SendPxiData((trigger & 0xff) | 0x02006100);
    PMi_SendPxiData((keyIntrData & 0xffff) | 0x01010000);
    return 0;
}

u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_SendPxiData(((number >> 16) & 0xff) | 0x02006300);
    PMi_SendPxiData((number & 0xffff) | 0x01010000);
    return 0;
}

u32 PMi_ReadRegisterAsync(u32 registerAddr, u16 *buffer, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_RegisterBuffer[registerAddr].mFlag = 0;
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_RegisterBuffer[registerAddr].mBuffer = buffer;
    PMi_SendPxiData((registerAddr & 0xff) | 0x03006500);
    return 0;
}

u32 PMi_ReadRegister(u16 registerAddr, u16 *buffer) {
    s32 sendStatus;
    s32 replyCode;

    sendStatus = PMi_ReadRegisterAsync(registerAddr, buffer, (PMCallback) PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

u32 PMi_WriteRegisterAsync(u32 registerAddr, u32 data, PMCallback callback, void *arg) {
    if (PMi_Lock() == 0) {
        return 1;
    }
    PMi_Work.mCallback = callback;
    PMi_Work.mCallbackArg = arg;
    PMi_SendPxiData((registerAddr & 0xff) | 0x02006400);
    PMi_SendPxiData((data & 0xffff) | 0x01010000);
    return 0;
}

u32 PMi_WriteRegister(u16 registerAddr, u16 data) {
    s32 sendStatus;
    s32 replyCode;

    sendStatus = PMi_WriteRegisterAsync(registerAddr, data, (PMCallback) PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

u32 PMi_SetLEDAsync(u32 status, PMCallback callback, void *arg) {
    u32 utilityCommand;

    switch (status) {
        case LED_STATUS_ARG_ON:
            utilityCommand = LED_COMMAND_ON;
            break;
        case LED_STATUS_ARG_THIRD:
            utilityCommand = LED_COMMAND_FOR_THIRD_STATUS;
            break;
        case LED_STATUS_ARG_SECOND:
            utilityCommand = LED_COMMAND_FOR_SECOND_STATUS;
            break;
        default:
            utilityCommand = 0;
            break;
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(utilityCommand, callback, arg);
}

u32 PMi_SetLED(u32 status) {
    u32 replyCode;
    u32 sendStatus;

    sendStatus = PMi_SetLEDAsync(status, PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

u32 PM_SetBackLightAsync(u32 target, u32 sw, PMCallback callback, void *arg) {
    u32 utilityCommand;

    utilityCommand = 0;
    if (target == 0) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 6;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 7;
        }
    } else if (target == 1) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 4;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 5;
        }
    } else if (target == 2) {
        if (sw == POWER_SWITCH_ARG_ON) {
            utilityCommand = 8;
        }
        if (sw == POWER_SWITCH_ARG_OFF) {
            utilityCommand = 9;
        }
    }
    if (utilityCommand == 0) {
        return 0xffff;
    }
    return PM_SendUtilityCommandAsync(utilityCommand, callback, arg);
}

u32 PM_SetBackLight(u32 target, u32 powerSwitch) {
    s32 sendStatus;
    s32 replyCode;

    sendStatus = PM_SetBackLightAsync(target, powerSwitch, (PMCallback) PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg) {
    return PM_SendUtilityCommandAsync(0xe, callback, arg);
}

// Sends the power-off utility command (14) and waits for the reply.
u32 PM_ForceToPowerOff(void) {
    u32 replyCode;
    u32 sendStatus;

    sendStatus = PM_ForceToPowerOffAsync(PMi_DummyCallback, &replyCode);
    if (sendStatus != 0) {
        return sendStatus;
    }
    PMi_WaitBusy();
    return replyCode;
}

// Writes register 2 and waits for the reply; start-up code passes 1 after initialising the microphone.
u32 PM_SetAmp(u32 status) {
    return PMi_WriteRegister(2, status);
}

// Writes register 3 and waits for the reply; the microphone set-up passes 3.
u32 PM_SetAmpGain(u32 gain) {
    return PMi_WriteRegister(3, gain);
}

// Reads register 0 and stores bit 0x8 through top and bit 0x4 through bottom as 0 or 1. Returns the read result.
u32 PM_GetBackLight(u32 *top, u32 *bottom) {
    u16 registerValue;
    u32 result;

    result = PMi_ReadRegister(0, &registerValue);
    if (result != 0) {
        return result;
    }
    if (top != NULL) {
        *top = (registerValue & 8) != 0 ? 1 : 0;
    }
    if (bottom != NULL) {
        *bottom = (registerValue & 4) != 0 ? 1 : 0;
    }
    return result;
}

// Sends one word on tag 8, retrying until the FIFO accepts it.
void PMi_SendPxiData(u32 data) {
    while (PXI_SendWordByFifo(8, data, 0) != 0) {
    }
}

void PM_GoSleepMode(u32 trigger, u32 logic, u32 keyPattern) {
    u32 irq;
    u32 mask;
    BOOL lcd;
    u32 top;
    u32 bottom;
    u32 forceOff = 0;
    u32 dispCnt;
    u32 subDispCnt;
    volatile u32 vblankCount;
    u32 sleepParam;
    u16 ime;

    PMi_ExecuteList(PMi_PreSleepCallbackList);
    ime = reg_OS_IME;
    reg_OS_IME = forceOff;
    irq = OS_DisableInterrupts();
    mask = OS_DisableIrqMask(0x3fffff);
    OS_SetIrqMask(0x40000);
    OS_RestoreInterrupts(irq);
    reg_OS_IME;
    reg_OS_IME = 1;
    if (trigger & 8) {
        if (SYSTEM_WORK_PTR->mWmBootBuf.mBootType == 2) {
            trigger &= ~8;
        }
    }
    if (trigger & 0x10) {
        if (CTRDG_IsExisting() == 0) {
            trigger &= ~0x10;
        }
    }
    dispCnt = reg_GX_DISPCNT;
    subDispCnt = reg_GXS_DB_DISPCNT;
    lcd = PM_GetLCDPower();
    PM_GetBackLight(&top, &bottom);
    PM_SetBackLight(2, 0);
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    while (vblankCount == ReadVblankCount()) {
    }
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    reg_GX_DISPCNT &= ~0x30000;
    reg_GXS_DB_DISPCNT &= ~0x10000;
    while (vblankCount == ReadVblankCount()) {
    }
    vblankCount = SYSTEM_WORK_PTR->mVblankCount;
    while (vblankCount == ReadVblankCount()) {
    }
    sleepParam = (u16) (trigger | (top << 5) | (bottom << 6));
    logic = logic | keyPattern;
    while (PMi_SendSleepStart(sleepParam, logic) != 0) {
    }
    OS_Halt();
    OS_SpinWait(0x332340);
    if (trigger & 8) {
        if (reg_OS_IF & 0x100000) {
            forceOff = 1;
        }
    }
    if (forceOff == 0) {
        if (lcd == 1) {
            PMi_SetLCDPower(1, 1, TRUE, FALSE);
        } else {
            PMi_SetLED(1);
        }
        reg_GX_DISPCNT = dispCnt;
        reg_GXS_DB_DISPCNT = subDispCnt;
    }
    OS_DisableInterrupts();
    OS_SetIrqMask(mask);
    OS_RestoreInterrupts(irq);
    reg_OS_IME;
    reg_OS_IME = ime;
    if (forceOff != 0) {
        PM_ForceToPowerOff();
    }
    PMi_ExecuteList(PMi_PostSleepCallbackList);
}

BOOL PMi_SetLCDPower(u32 sw, u32 led, u32 skip, u32 isSync) {
    switch (sw) {
        case 1:
            if (skip == 0) {
                if (SYSTEM_WORK_PTR->mVblankCount - PMi_LCDCount <= 7) {
                    return FALSE;
                }
            }
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, NULL, NULL);
                }
            }
            reg_GX_POWCNT |= 1;
            break;
        case 0:
            reg_GX_POWCNT &= ~1;
            PMi_LCDCount = SYSTEM_WORK_PTR->mVblankCount;
            if (led != 0) {
                if (isSync != 0) {
                    PMi_SetLED(led);
                } else {
                    PMi_SetLEDAsync(led, NULL, NULL);
                }
            }
            break;
    }
    return TRUE;
}

// Returns bit 0 of reg_GX_POWCNT: 1 while the screens are powered.
BOOL PM_GetLCDPower(void) {
    return (reg_GX_POWCNT & 1) != 0 ? TRUE : FALSE;
}

// Puts info first in *listp.
void PMi_PrependList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    if (listp != NULL) {
        info->mNext = *listp;
        *listp = info;
    }
}

// Puts info last in *listp.
void PMi_AppendList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *last;
    PMSleepCallbackInfo *next;

    if (listp == NULL) {
        return;
    }
    last = *listp;
    if (last == NULL) {
        info->mNext = NULL;
        *listp = info;
        return;
    }
    next = last->mNext;
    while (next != NULL) {
        last = next;
        next = next->mNext;
    }
    info->mNext = next;
    last->mNext = info;
}

// Unlinks info from *listp.
void PMi_DeleteList(PMSleepCallbackInfo **listp, PMSleepCallbackInfo *info) {
    PMSleepCallbackInfo *current;
    PMSleepCallbackInfo *previous;

    if (listp == NULL) {
        return;
    }
    current = *listp;
    previous = current;
    while (current != NULL) {
        if (current == info) {
            if (current == previous) {
                *listp = current->mNext;
            } else {
                previous->mNext = current->mNext;
            }
            return;
        }
        previous = current;
        current = current->mNext;
    }
}

// Calls PMSleepCallbackInfo.mCallback with mArg for each entry of the list.
void PMi_ExecuteList(PMSleepCallbackInfo *list) {
    for (; list != NULL; list = list->mNext) {
        list->mCallback(list->mArg);
    }
}

u32 PMi_LCDCount;
PMData16 PMi_RegisterBuffer[5];

void PM_PrependPreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_PrependList(&PMi_PreSleepCallbackList, info);
}

void PM_AppendPostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_AppendList(&PMi_PostSleepCallbackList, info);
}

void PM_DeletePreSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList(&PMi_PreSleepCallbackList, info);
}

void PM_DeletePostSleepCallback(PMSleepCallbackInfo *info) {
    PMi_DeleteList(&PMi_PostSleepCallbackList, info);
}
