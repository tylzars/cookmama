#include "build_info.h"
#include "code_020010ac.h"

u8 data_020c2ec0[24];
u8 data_020c2ed8[40];

#pragma define_section BUILD_INFO_TEXT ".text"                                                                         \
                                       ".bss" abs32 RWX
#pragma section BUILD_INFO_TEXT begin

Unk02000b4c BuildInfo = {
    data_020c2ec0, data_020c2ed8, &gVramLockId, &gVramLockId, (void *) 0x02117500,
    NULL,          0x03007532,    0xdec00621,   0x2106c0de,   "[SDK+NINTENDO:BACKUP]",
};

#pragma section BUILD_INFO_TEXT end
