#pragma once

#include "types.h"

#define MULTIBOOT_PARENT_RECEIVE_DATA_SIZE 8

u32 MB_SetParentCommParam(u32 sendDataSize, u32 maxChildren);
