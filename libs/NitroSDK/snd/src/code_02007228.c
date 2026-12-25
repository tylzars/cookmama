#include "code_02007228.h"

s32 func_020072b8(void);
s32 func_02007278(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void SNDi_CallAlarmHandler(int alarmNo);

// Counts the records that were sent and not yet taken back.
s32 SND_CountWaitingCommand(void) {
    s32 free;

    free = func_020072b8();
    return 0x100 - free - func_02007278();
}

// Runs the alarm handler for data with interrupts off.
void PxiFifoCallback(u32 tag, u32 data) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(data);
    OS_RestoreInterrupts(enabled);
}
