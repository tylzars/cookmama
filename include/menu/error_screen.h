#pragma once

#include "multiboot_communication.h"
#include "types.h"

extern s32 gErrorMessageIndex;

s32 InitErrorScreenDisplay(void);
void LoadErrorMessageBg(void);
void NopErrorScreenLoad(void);
void LoadErrorScreen(void);
void NopErrorScreenExit(void);
void SetupSaveReadErrorScreen(void);
void SetupSaveWriteErrorScreen(void);
void NopErrorScreenUpdate(void);
