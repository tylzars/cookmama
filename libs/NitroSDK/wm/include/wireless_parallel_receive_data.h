#pragma once

#include "types.h"
#include "multiboot_parent_events_and_receive.h"

WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid);
s32 WM_GetMPReceiveBufferSize(void);
