#include "arena_cache_init_2.h"
#include "code_02005be0.h"
#include "code_02005c60.h"
#include "code_02005fd0.h"
#include "code_0200622c.h"
#include "code_02006c1c.h"
#include "code_0201525c.h"
#include "vram_lock_init_and_release.h"

void OS_InitLock(void);
void func_02004e34(void);
void CARD_Init(void);
void PM_Init(void);
void OS_InitIrqTable(void);
void OS_InitException(void);
void func_02007f64(void);
void func_02003838(void);

void OS_Init(void) {
    OS_InitArena();
    func_02007f64();
    OS_InitLock();
    OS_InitArenaEx();
    OS_InitIrqTable();
    func_02003838();
    OS_InitException();
    MI_Init();
    OS_InitVAlarm();
    OSi_InitVramExclusive();
    func_02004e34();
    OS_InitReset();
    CTRDG_Init();
    CARD_Init();
    PM_Init();
}
