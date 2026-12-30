#include "arena_cache_init_2.h"
#include "interrupt_stack_checker_setup.h"
#include "formatted_print_and_word_locking.h"
#include "thread_scheduler.h"
#include "arena_init_and_bound_queries.h"
#include "reserved_timer_flags.h"
#include "vblank_alarm_init.h"
#include "tick_counter.h"
#include "reset_owner_info_and_mac_address.h"
#include "memory_interface_init_and_card_dma.h"
#include "arm_fifo_init.h"
#include "card_init_rom_read_and_backup_commands.h"
#include "cartridge_slot_init_and_pullout.h"
#include "exception_handler_and_timer_setup.h"
#include "interrupt_table_init.h"
#include "power_management_commands.h"
#include "vram_lock_init_and_release.h"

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
