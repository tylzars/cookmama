#pragma once

#include "types.h"

s32 WM_SetMPDataToPortEx(void (*callback)(void *), void *arg, void *sendData, s32 sendDataSize, u16 destBitmap,
                         u16 port, u16 prio);
