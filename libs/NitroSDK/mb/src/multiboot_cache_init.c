#include "thread_scheduler.h"
#include "terminate_by_endless_halt.h"
#include "file_path_and_open_close_commands.h"
#include "archive_register_load_and_async_end.h"
#include "multiboot_cache_init.h"
#include "multiboot_communication.h"
#include "wireless_link_level_and_channels.h"

void MBi_InitCache(void *table) {
    MI_CpuFill8(table, 0, sizeof(MBiCacheList));
}
