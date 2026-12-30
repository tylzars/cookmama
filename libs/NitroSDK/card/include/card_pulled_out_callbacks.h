#pragma once

#include "registers.h"

typedef u32 (*CARDPulledOutCallback)(void);

void CARD_TerminateForPulledOut(void);
void CARDi_PulledOutCallback(u32 tag, u32 data, BOOL err);
void CARD_InitPulledOutCallback(void);
