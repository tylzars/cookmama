#include "code_02007130.h"

s32 PXI_SendWordByFifo(s32 fifotag, u32 data, BOOL err);
u32 OS_DisableInterrupts(void);
extern SNDCommand *sFreeListEnd;
u32 OS_RestoreInterrupts(u32 a);
extern SNDCommand *sFreeList;

// Sends the request-command-processing message until the FIFO takes it.
void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {
    }
}

SNDCommand *AllocCommand(void) {
    u32 enabled = OS_DisableInterrupts();
    SNDCommand *command = sFreeList;
    SNDCommand *next;

    if (command == NULL) {
        OS_RestoreInterrupts(enabled);
        return NULL;
    }
    next = command->mNext;
    sFreeList = next;
    if (next == NULL) {
        sFreeListEnd = NULL;
    }
    OS_RestoreInterrupts(enabled);
    return command;
}
