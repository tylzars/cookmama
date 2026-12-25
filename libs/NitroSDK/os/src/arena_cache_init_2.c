#include "arena_cache_init_2.h"
#include "code_02005be0.h"
#include "code_02005c60.h"
#include "code_02005fd0.h"
#include "code_02006110.h"
#include "code_02005fec.h"
#include "code_0200622c.h"
#include "code_02006c1c.h"
#include "code_02014fd4.h"
#include "vram_lock_init_and_release.h"

void OS_InitLock(void);
void OS_InitThread(void);
void CARD_Init(void);
void PM_Init(void);
void OS_InitIrqTable(void);
void OS_InitException(void);
void PXI_Init(void);
void OS_SetIrqStackChecker(void);

void OS_Init(void) {
    OS_InitArena();
    PXI_Init();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    OS_SetIrqStackChecker();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    OS_InitThread();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
}
