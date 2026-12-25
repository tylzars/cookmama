#include "card_backup_identify_and_requests.h"
#include "code_0200d6f4.h"
#include "console_type_detection.h"
#include "thread_scheduler_2.h"

u32 CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8000000, 0);
    reg_MI_MCCNT1 = (SYSTEM_WORK_PTR->mRomHeader.mRomCtrl & ~0x7000000 | 0xa7000000) & ~0x1fff;
    while ((reg_MI_MCCNT1 & 0x800000) == 0) {
    }
    return reg_MI_MCD1;
}
