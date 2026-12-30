#include "rom_read_done_callback.h"
#include "thread_scheduler.h"
#include "archive_register_load_and_async_end.h"

void FSi_OnRomReadDone(void *arg) {
    FS_NotifyArchiveAsyncEnd(arg, 0);
}
