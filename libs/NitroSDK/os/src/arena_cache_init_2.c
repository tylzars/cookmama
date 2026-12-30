#include "arena_cache_init_2.h"
#include "arena_init_and_bound_queries.h"
#include "reserved_timer_flags.h"
#include "vblank_alarm_init.h"
#include "tick_counter.h"
#include "reset_owner_info_and_mac_address.h"
#include "memory_interface_init_and_card_dma.h"
#include "cartridge_slot_init_and_pullout.h"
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
