#pragma once

#include "types.h"
#include "code_020100d4.h"

WMMpRecvData *WM_ReadMPData(WMMpRecvHeader *header, u32 aid);
s32 WM_GetMPReceiveBufferSize(void);
