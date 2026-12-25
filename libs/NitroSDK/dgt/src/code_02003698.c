#include "code_02003698.h"

u32 OS_DisableInterrupts(void);
extern char HW_DTCM[];
u32 OS_RestoreInterrupts(u32 a);
extern Unk027e0000 OSi_IrqThreadQueue;
void OS_SleepThread(u16 *queue);

void OS_WaitIrq(s32 clear, s32 irqFlags) {
    u32 v1 = OS_DisableInterrupts();
    struct Unk02003698 *v3;
    u32 *v2;

    if (clear != 0) {
        ((struct Unk02003698 *) HW_DTCM)->mUnk_3ff8 &= ~irqFlags;
    }
    OS_RestoreInterrupts(v1);
    v3 = (struct Unk02003698 *) HW_DTCM;
    if ((irqFlags & v3->mUnk_3ff8) != 0) {
        return;
    }
    v2 = &v3->mUnk_3ff8;
    do {
        OS_SleepThread(&OSi_IrqThreadQueue.mUnk_00);
    } while ((irqFlags & *v2) == 0);
}
