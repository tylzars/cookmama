#pragma once

#include "types.h"

// Values of MBiParam.mMode: the parent side is set up here, the child side is never entered in this build.
enum {
    MULTIBOOT_MODE_PARENT = 1,
    MULTIBOOT_MODE_CHILD = 2,
};

int MBi_SendMP(void *data, u32 size, u32 childMask);
