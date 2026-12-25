#include "sound_lock_init_and_command_channel.h"
#include "types.h"
#include "thread_scheduler_2.h"

extern u32 sSndInitialized;
void SND_CommandInit(void);
void func_020057c8(OSMutex *mutex);
extern OSMutex sSndMutex;
void SND_AlarmInit(void);

void SND_Init(void) {
    if (sSndInitialized != 0) {
        return;
    }
    sSndInitialized = 1;
    func_020057c8(&sSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
