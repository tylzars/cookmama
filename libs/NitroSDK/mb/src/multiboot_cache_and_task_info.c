#include "multiboot_cache_and_task_info.h"
#include "types.h"
#include "code_0200e04c.h"

int WM_SetLifeTime(WirelessMessageCallback callback, u32 tableNumber, u32 camLifeTime, u32 frameLifeTime,
                   u16 mpLifeTime);
extern u16 mbi_life_table_no;
void MBi_CheckWmErrcode(u16 a, s32 b);
s32 WM_SetIndCallback(void (*callback)(void *));
void MBi_ParentCallback(WirelessMessage *a);
extern u16 mbi_life_mp;
extern u16 mbi_life_frame;
extern u16 mbi_life_cam;

void MBi_OnInitializeDone(void) {
    s32 a;

    a = WM_SetIndCallback((void (*)(void *)) MBi_ParentCallback);
    MBi_CheckWmErrcode(0x80, a);
    a = WM_SetLifeTime(MBi_ParentCallback, mbi_life_table_no, mbi_life_cam, mbi_life_frame, mbi_life_mp);
    MBi_CheckWmErrcode(0x1d, a);
}
