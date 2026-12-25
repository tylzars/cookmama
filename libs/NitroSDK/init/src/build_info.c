#include "build_info.h"

#pragma define_section BUILD_INFO_TEXT ".text"                                                                         \
                                       ".bss" abs32 RWX
#pragma section BUILD_INFO_TEXT begin

BuildInfoLayout BuildInfo = {
    ARM9_BSS_START + 0x380,
    ARM9_BSS_START + 0x398,
    ARM9_BSS_START,
    ARM9_BSS_START,
    (void *) 0x02117500,
    NULL,
    0x03007532,
    0xdec00621,
    0x2106c0de,
    "[SDK+NINTENDO:BACKUP]",
};

#pragma section BUILD_INFO_TEXT end
