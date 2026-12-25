#include "power_management_commands.h"
#include "code_0200386c.h"
#include "code_0200b284.h"
#include "code_0200b6a8.h"
#include "code_0200b810.h"
#include "code_0200ba3c.h"
#include "code_02014cf0.h"

void OS_SpinWait(u32 a);
u32 PM_SetBackLight(u32 target, u32 powerSwitch);
u32 OS_RestoreInterrupts(u32 a);
void OS_Halt(void);
u32 OS_DisableInterrupts(void);
extern PMSleepCallbackInfo *PMi_PreSleepCallbackList;
extern PMSleepCallbackInfo *PMi_PostSleepCallbackList;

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
            PMi_SetLCDPower(1, 1, 1, 0);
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
