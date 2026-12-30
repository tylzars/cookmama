#include "thread_mutex.h"
#include "sound_command_queue.h"
#include "sound_lock_init_and_command_channel.h"
#include "types.h"
#include "thread_scheduler.h"

u32 sSndInitialized;
OSMutex sSndMutex;

void SND_Init(void) {
    if (sSndInitialized != 0) {
        return;
    }
    sSndInitialized = 1;
    OS_InitMutex(&sSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
