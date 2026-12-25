#pragma once

#include "types.h"
#include "main/code_0201662c.h"

struct WirelessWork;

extern s32 gSavedInterrupts;
extern u16 data_020c627c[];
extern u16 data_020c628c[];
extern struct WirelessWork gWirelessStorage;
extern u8 gWmSystemBuffer[];
extern void *gMultiBootFileBuffer;

void FinishWireless(void);
void InitWirelessWork(void);
s32 CompareBytes(u8 *first, u8 *second, s32 size);
void CopyBytes(void *dest, u8 *source, s32 size);
void RestoreSavedInterrupts(void);
void SaveAndDisableInterrupts(void);
void *FreeMultiBootFileBuffer(void);
