#include "code_02007228.h"

s32 SND_CountFreeCommand(void);
s32 SND_CountReservedCommand(void);
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void SNDi_CallAlarmHandler(int alarmNo);

// Counts the records that were sent and not yet taken back.
s32 SND_CountWaitingCommand(void) {
    s32 free;

    free = SND_CountFreeCommand();
    return 0x100 - free - SND_CountReservedCommand();
}

// Runs the alarm handler for data with interrupts off.
void PxiFifoCallback(u32 tag, u32 data) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(data);
    OS_RestoreInterrupts(enabled);
}
