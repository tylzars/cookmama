#include "sound_command_alarm_and_bank_data.h"
#include "code_02007130.h"
#include "code_02007228.h"
#include "code_020072f8.h"
#include "code_020076c0.h"

BOOL IsCommandAvailable(void);

// Returns a record from the free list. When there is none and flags bit 0 is set, it flushes or collects replies until
// one is free; without the bit it returns 0.
SNDCommand *SND_AllocCommand(u32 flags) {
    SNDCommand *allocated;

    if (IsCommandAvailable() == 0) {
        return 0;
    }
    allocated = AllocCommand();
    if (allocated != 0) {
        return allocated;
    }
    if ((flags & 1) == 0) {
        return 0;
    }
    if (SND_CountWaitingCommand() > 0) {
        while (SND_RecvCommandReply(0) != 0) {
        }
        allocated = AllocCommand();
        if (allocated != 0) {
            return allocated;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    do {
        SND_RecvCommandReply(1);
        allocated = AllocCommand();
    } while (allocated == 0);
    return allocated;
}
