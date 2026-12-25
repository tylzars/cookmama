#pragma once

#include "types.h"

struct ButtonWork;

extern struct ButtonWork *gButtonTasks[0x10];

void ShowButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
struct ButtonWork *ShowKeptButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
void ShowDisabledButton(s32 slot, void *files, s32 x, s32 y, s32 cell);
s32 FindFreeButtonSlot(s32 slot);
s32 GetAndClosePressedButton(void);
void CloseButton(s32 slot);
void EnableButton(s32 slot);
void AdvanceButtonDelay(void);
void AdvanceButtonGrow(void);
void AdvanceButtonPulse(void);
void AdvanceButtonShrink(void);
void ButtonExit(struct ButtonWork *work);
